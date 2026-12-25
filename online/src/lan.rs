#![forbid(unsafe_code)]
mod rooms;
use kora_realtime::RealtimeHub;
use rand::Rng;
use rooms::{Network, Room, View};
use std::{
    io,
    path::Path,
    time::{Duration, Instant},
};
use tokio::{
    io::{AsyncReadExt, AsyncWriteExt},
    net::{
        TcpStream,
        windows::named_pipe::{NamedPipeServer, ServerOptions},
    },
    process::{Child, Command},
    sync::{mpsc, watch},
    time::timeout,
};
const LIMIT: Duration = Duration::from_secs(8);
fn fail(s: &str) -> io::Error {
    io::Error::other(s)
}

// Guests submit only their own input. The host checks the event and game
// state of every seat before releasing the same input vector to everyone.
const RECORD: usize = 0x464;
async fn play(
    mut room: rooms::Session,
    mut pipe: NamedPipeServer,
    child: &mut Child,
) -> io::Result<()> {
    let mut tick = 0u32;
    let mut ms = 0u32;
    let mut last = Instant::now();
    let mut seq = 0u32;
    let host = room.seat == 1;
    let total = room.total as usize;
    loop {
        let mut a = [0u8; 16];
        tokio::select! {
            r=timeout(Duration::from_secs(60),pipe.read_exact(&mut a))=>{
                if let Err(e)=r? {
                    if matches!(e.kind(),io::ErrorKind::BrokenPipe|io::ErrorKind::UnexpectedEof)
                        && matches!(timeout(Duration::from_secs(2),child.wait()).await,Ok(Ok(status)) if status.success()) {
                        return Ok(())
                    }
                    return Err(e);
                }
            }
            r=child.wait()=>{return if r?.success(){Ok(())}else{Err(fail("Game stopped unexpectedly."))}}
        }
        seq += 1;
        let tag = u32::from_le_bytes(a[4..8].try_into().unwrap());
        if u32::from_le_bytes(a[..4].try_into().unwrap()) != seq || tag > 5 {
            return Err(fail("Bad local event."));
        }
        validate(&a, &a, !host)?;
        let mut record = [0u8; RECORD];
        let mut frame = [0u8; 32];
        let wait = Duration::from_secs(if tag == 0 && tick > 1 { 20 } else { 55 });
        if host {
            if tag == 3 {
                timeout(LIMIT, pipe.read_exact(&mut record)).await??;
            }
            frame[..16].copy_from_slice(&a);
            for (i, s) in room.links.iter_mut().enumerate() {
                let mut b = [0u8; 16];
                timeout(wait, s.read_exact(&mut b)).await??;
                if let Err(e) = validate(&a, &b, true) {
                    eprintln!("LAN tick {tick} local {a:?} P{} {b:?}", i + 2);
                    return Err(e);
                }
                let index = 16 + i * 4;
                frame[index..index + 4].copy_from_slice(&b[8..12]);
            }
            frame[28..].copy_from_slice(&ms.to_le_bytes());
            for s in &mut room.links {
                timeout(LIMIT, s.write_all(&frame)).await??;
                if tag == 3 {
                    timeout(LIMIT, s.write_all(&record)).await??;
                }
            }
        } else {
            let s = &mut room.links[0];
            timeout(LIMIT, s.write_all(&a)).await??;
            timeout(wait, s.read_exact(&mut frame)).await??;
            validate(&a, frame[..16].try_into().unwrap(), false)?;
            for i in 1..4 {
                let mut b = a;
                let data = &frame[12 + i * 4..16 + i * 4];
                b[8..12].copy_from_slice(data);
                validate(&a, &b, true)?;
                if (i >= total && data != [0; 4])
                    || (i + 1 == room.seat as usize && data != &a[8..12])
                {
                    return Err(fail("Unexpected seat input"));
                }
            }
            if tag == 3 {
                timeout(LIMIT, s.read_exact(&mut record)).await??;
            }
        }
        if tag == 0 {
            tick += 1;
            if tick == 1 || tick % 60 == 0 {
                ms = 0;
                for link in &mut room.links {
                    ms = ms.max(timeout(LIMIT, ping(link)).await??);
                }
                if tick % 300 == 0 {
                    println!(
                        "LAN synchronized {tick} ticks, {} ms, {ms} ms RTT",
                        last.elapsed().as_millis()
                    );
                    last = Instant::now()
                }
            }
        }
        let mut reply = [0u8; 20];
        reply[..4].copy_from_slice(&frame[8..12]);
        reply[4..16].copy_from_slice(&frame[16..28]);
        reply[16..].copy_from_slice(&ms.to_le_bytes());
        pipe.write_all(&reply).await?;
        if tag == 3 {
            pipe.write_all(&record).await?;
        }
    }
}
fn validate(a: &[u8; 16], b: &[u8; 16], host: bool) -> io::Result<()> {
    if a[..8] != b[..8] || a[12..] != b[12..] {
        return Err(fail("Players went out of sync. The session stopped."));
    }
    let tag = u32::from_le_bytes(b[4..8].try_into().unwrap());
    let keys = u32::from_le_bytes(b[8..12].try_into().unwrap());
    let allowed = if tag != 0 {
        1
    } else if host {
        0x2eff
    } else {
        0xfffff
    };
    if keys & !allowed != 0 {
        return Err(fail("Invalid controller message."));
    }
    Ok(())
}
async fn ping(s: &mut TcpStream) -> io::Result<u32> {
    let now = Instant::now();
    s.write_u8(0x5a).await?;
    if s.read_u8().await? != 0x5a {
        return Err(fail("Bad ping"));
    }
    s.write_u8(0xa5).await?;
    if s.read_u8().await? != 0xa5 {
        return Err(fail("Bad pong"));
    }
    Ok(now.elapsed().as_millis().min(9999) as u32)
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn matching() {
        let a = [0; 16];
        let mut b = a;
        assert!(validate(&a, &b, true).is_ok());
        for i in [0, 4, 12] {
            b = a;
            b[i] = 1;
            assert!(validate(&a, &b, true).is_err())
        }
        b = a;
        b[9] = 1;
        assert!(validate(&a, &b, true).is_err());
        assert!(validate(&a, &b, false).is_ok());
    }
}

// The native UI talks to this private pipe. Every exchange is local and
// independent of discovery or remote timeouts. Once both players commit,
// the same pipe carries synchronized controller events.
async fn control(
    pipe: &mut NamedPipeServer,
    state: watch::Receiver<View>,
    tx: mpsc::Sender<rooms::Command>,
) -> io::Result<()> {
    loop {
        let mut bytes = [0; 8];
        pipe.read_exact(&mut bytes).await?;
        let cmd = u32::from_le_bytes(bytes[..4].try_into().unwrap());
        let index = u32::from_le_bytes(bytes[4..].try_into().unwrap());
        if (1..=6).contains(&cmd) {
            let _ = tx.try_send((cmd, index));
        }
        let view = *state.borrow();
        let mut reply = [0; 128];
        for (chunk, word) in reply.chunks_exact_mut(4).zip(view) {
            chunk.copy_from_slice(&word.to_le_bytes());
        }
        pipe.write_all(&reply).await?;
        if view[0] == 4 {
            return Ok(());
        }
    }
}
async fn launch() -> io::Result<i32> {
    let qa = std::env::args().nth(1);
    let guest_test = std::env::args().nth(2).as_deref() == Some("guest");
    if let Some(q) = &qa {
        if !matches!(q.as_str(), "-coopqa" | "-localqa" | "-raceqa")
            || !std::env::current_dir()?.ends_with(Path::new("UltraAudit/game"))
        {
            return Err(fail("Use isolated replay folders."));
        }
    }
    let hash = std::env::var("TMNT_LAN_BUILD").unwrap_or_default();
    if hash.len() != 64 || !hash.bytes().all(|b| b.is_ascii_hexdigit()) {
        return Err(fail("Use run_tmnt2_lan.bat"));
    }
    let networks = if qa.is_some() {
        vec![Network::test()]
    } else {
        std::env::var("TMNT_LAN_IPS")
            .unwrap_or_default()
            .split(',')
            .filter_map(Network::parse)
            .collect()
    };
    let (ui, view) = watch::channel([0; 32]);
    let (tx, mut rx) = mpsc::channel(16);
    let rooms = Room {
        ui,
        networks,
        hash,
        hub: RealtimeHub::new(),
    };
    let id = format!("{:032x}", rand::thread_rng().r#gen::<u128>());
    let mut pipe = ServerOptions::new()
        .first_pipe_instance(true)
        .reject_remote_clients(true)
        .create(format!(r"\\.\pipe\tmnt-lan-{id}"))?;
    let mut game = Command::new(std::env::current_dir()?.join("TMNT2_HD.exe"));
    game.env_remove("TMNT_GAME_PIPE")
        .env("TMNT_LAN_PIPE", id)
        .args(["-wnd", "-dbg", "-noeval", "-lanmenu"])
        .arg(if qa.is_some() { "-qhd" } else { "-desktop" });
    if std::env::var_os("TMNT2_SAFE_VIDEO").is_none() {
        game.args(["-detail2x", "-msaa4", "-sharp"]);
    }
    if let Some(q) = &qa {
        game.args(["-sceneqa", "-trainingqa", "-lanqa", q]);
        if q == "-raceqa" {
            game.arg("-localqa");
        }
        match std::env::args().nth(3).as_deref() {
            Some("3") => {
                game.arg("-threeqa");
            }
            Some("4") => {
                game.arg("-fourqa");
            }
            _ => {}
        }
        if guest_test {
            game.arg("-guestqa");
        }
    }
    let mut child = game.spawn()?;
    tokio::select! {
        r=timeout(Duration::from_secs(45),pipe.connect())=>r??,
        _=child.wait()=>return Err(fail("Game stopped before entering multiplayer."))
    }
    let notice = if std::env::var_os("TMNT_LAN_DISCONNECTED").is_some() {
        2
    } else {
        0
    };
    let session = {
        let controls = control(&mut pipe, view, tx);
        tokio::pin!(controls);
        tokio::select! {
            r=rooms.run(&mut rx,notice)=>{
                let pair=r?;
                timeout(LIMIT,controls).await??;
                pair
            },
            _=&mut controls=>{
                let status=child.wait().await?;
                return Ok(status.code().unwrap_or(1))
            }
            result=child.wait()=>return Ok(result?.code().unwrap_or(1))
        }
    };
    println!("LAN paired as P{} of {}", session.seat, session.total);
    let result = play(session, pipe, &mut child).await;
    if let Err(e) = &result {
        eprintln!("LAN session ended: {e}")
    }
    let exit = timeout(Duration::from_secs(12), child.wait()).await??;
    Ok(if qa.is_some() && result.is_err() {
        1
    } else {
        exit.code().unwrap_or(1)
    })
}
#[tokio::main(worker_threads = 2)]
async fn main() -> io::Result<()> {
    let code = launch().await?;
    if code != 0 {
        std::process::exit(code)
    }
    Ok(())
}
