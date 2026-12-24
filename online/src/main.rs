#![forbid(unsafe_code)]
use axum::{
    Router,
    extract::{
        State,
        ws::{Message, WebSocket, WebSocketUpgrade},
    },
    response::{Html, IntoResponse},
    routing::get,
};
use futures_util::{SinkExt, StreamExt};
use jpeg_encoder::{ColorType, Encoder};
use kora_realtime::RealtimeHub;
use rand::Rng;
use std::{io, net::Ipv4Addr, sync::Arc, time::Duration};
use tokio::{
    io::{AsyncReadExt, AsyncWriteExt},
    net::{TcpListener, windows::named_pipe::ServerOptions},
    process::Command,
    sync::{Semaphore, watch},
    time::timeout,
};

#[derive(Clone)]
struct Room {
    hub: RealtimeHub,
    seat: Arc<Semaphore>,
    invite: Arc<str>,
    video: watch::Sender<Arc<Vec<u8>>>,
}

const BUTTONS: u16 = 0x2eff; // game directions, face buttons, Start, dash, switch and guard
fn pad(text: &str) -> Option<u16> {
    let value = text.parse::<u16>().ok()?;
    (value & !BUTTONS == 0).then_some(value)
}

async fn guest(socket: WebSocket, room: Room) {
    let (mut tx, mut rx) = socket.split();
    let Ok(Some(Ok(Message::Text(ticket)))) = timeout(Duration::from_secs(5), rx.next()).await
    else {
        return;
    };
    if ticket != room.invite.as_ref() {
        return;
    }
    let Ok(_seat) = room.seat.try_acquire() else {
        let _ = tx.send(Message::Text("busy".into())).await;
        return;
    };
    if tx.send(Message::Text("ready".into())).await.is_err() {
        return;
    }
    room.hub.join_room("game", "guest", "controller 2").await;
    println!("Player 2 connected");
    let mut frames = room.video.subscribe();
    let mut video = tokio::spawn(async move {
        while frames.changed().await.is_ok() {
            let frame = frames.borrow_and_update().clone();
            if !matches!(
                timeout(
                    Duration::from_secs(2),
                    tx.send(Message::Binary((*frame).clone()))
                )
                .await,
                Ok(Ok(()))
            ) {
                break;
            }
        }
    });
    let _ = room.hub.publish("pad", "0").await;
    loop {
        tokio::select! {
            _=&mut video=>break,
            result=timeout(Duration::from_secs(3),rx.next())=>{
                let Ok(Some(Ok(Message::Text(text))))=result else{break};
                let Some(keys)=pad(&text) else{break};
                room.hub.heartbeat("game","guest").await;
                if room.hub.publish("pad",&keys.to_string()).await.is_err(){break}
            }
        }
    }
    video.abort();
    let _ = room.hub.publish("pad", "off").await;
    room.hub.leave_room("game", "guest").await;
    println!("Player 2 disconnected");
}

async fn upgrade(State(room): State<Room>, ws: WebSocketUpgrade) -> impl IntoResponse {
    ws.max_message_size(128)
        .max_frame_size(128)
        .on_upgrade(move |socket| guest(socket, room))
}

async fn bridge(
    pipe: tokio::net::windows::named_pipe::NamedPipeServer,
    room: Room,
    mut events: tokio::sync::broadcast::Receiver<String>,
) -> io::Result<()> {
    pipe.connect().await?;
    let (mut read, mut write) = tokio::io::split(pipe);
    let send_input = async {
        loop {
            let value = match events.recv().await {
                Ok(s) => pad(&s).map(|p| p | 0x8000).unwrap_or(0),
                Err(tokio::sync::broadcast::error::RecvError::Lagged(_)) => {
                    events = events.resubscribe();
                    0
                }
                Err(_) => return Ok(()),
            };
            write.write_all(&value.to_le_bytes()).await?;
        }
    };
    let stream = async {
        let w = read.read_u16_le().await?;
        let h = read.read_u16_le().await?;
        if !matches!((w, h), (960, 540) | (2560, 1440)) {
            return Err(io::Error::other("unexpected video size"));
        }
        println!("Game connected at {w}x{h}");
        let mut pixels = vec![0; w as usize * h as usize * 4];
        loop {
            read.read_exact(&mut pixels).await?;
            if room.video.receiver_count() == 0 {
                continue;
            }
            let (raw, jpeg) = tokio::task::spawn_blocking(move || {
                let mut jpeg = Vec::new();
                let result = Encoder::new(&mut jpeg, 78).encode(&pixels, w, h, ColorType::Bgra);
                (pixels, result.map(|_| jpeg))
            })
            .await?;
            pixels = raw;
            room.video
                .send_replace(Arc::new(jpeg.map_err(io::Error::other)?));
        }
    };
    tokio::select! {r=send_input=>r,r=stream=>r}
}

fn private(ip: Ipv4Addr) -> bool {
    ip.is_loopback()
        || ip.is_private()
        || (ip.octets()[0] == 100 && (64..128).contains(&ip.octets()[1]))
}

#[tokio::main(worker_threads = 3)]
async fn main() -> io::Result<()> {
    let mut args = std::env::args().skip(1);
    let mut address = args.next().unwrap_or_default();
    if address.is_empty() {
        println!("Type this PC's LAN or private VPN IPv4 address. Press Enter for a local test.");
        io::stdin().read_line(&mut address)?;
    }
    let ip = if address.trim().is_empty() {
        Ipv4Addr::LOCALHOST
    } else {
        address.trim().parse().map_err(io::Error::other)?
    };
    if !private(ip) {
        return Err(io::Error::other(
            "Choose a local, LAN or private VPN IPv4 address",
        ));
    }
    let args: Vec<_> = args.collect();
    let pipe_id = format!("{:032x}", rand::thread_rng().r#gen::<u128>());
    let pipe = ServerOptions::new()
        .first_pipe_instance(true)
        .reject_remote_clients(true)
        .in_buffer_size(16 * 1024 * 1024)
        .create(format!(r"\\.\pipe\tmnt-{pipe_id}"))?;
    let room = Room {
        hub: RealtimeHub::new(),
        seat: Arc::new(Semaphore::new(1)),
        invite: format!("{:032x}", rand::thread_rng().r#gen::<u128>()).into(),
        video: watch::channel(Arc::new(Vec::new())).0,
    };
    let events = room.hub.subscribe("pad").await;
    let app = Router::new()
        .route("/", get(|| async { Html(include_str!("../guest.html")) }))
        .route("/play", get(upgrade))
        .with_state(room.clone());
    let listener = TcpListener::bind((ip, 7582)).await?;
    let mut game = Command::new(std::env::current_dir()?.join("TMNT2_HD.exe"))
        .args(args)
        .env("TMNT_GAME_PIPE", pipe_id)
        .spawn()?;
    println!(
        "Private invite for Player 2 (expires when game closes)\nhttp://{ip}:7582/#{}",
        room.invite
    );
    println!("Host selects TRAINING > ONLINE P2 or enters story character select first.");
    tokio::select! {
        result=axum::serve(listener,app).into_future()=>result,
        result=game.wait()=>{result?;Ok(())},
        result=bridge(pipe,room,events)=>match result{
            Err(e) if matches!(e.kind(),io::ErrorKind::BrokenPipe|io::ErrorKind::UnexpectedEof)=>Ok(()),
            r=>r,
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn inputs() {
        assert_eq!(pad("32"), Some(32));
        for s in ["65535", "32768", "-1", "abc", "256"] {
            assert_eq!(pad(s), None)
        }
    }
    #[test]
    fn addresses() {
        assert!(!private(Ipv4Addr::UNSPECIFIED));
        assert!(!private(Ipv4Addr::new(8, 8, 8, 8)));
        assert!(private(Ipv4Addr::LOCALHOST))
    }
}
