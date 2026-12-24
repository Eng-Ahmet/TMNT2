//! Discovery is request/response. Only waiting hosts answer, and clients
//! connect exclusively to the address that sent a fresh matching reply.
use super::{LIMIT, fail};
use kora_realtime::RealtimeHub;
use rand::Rng;
use std::{
    io,
    net::{Ipv4Addr, SocketAddr, SocketAddrV4},
    time::{Duration, Instant},
};
use tokio::{
    io::{AsyncReadExt, AsyncWriteExt},
    net::{TcpListener, TcpStream, UdpSocket},
    sync::{mpsc, watch},
    time::{interval, timeout},
};

const GAME: u16 = 7583;
const DISCOVERY: u16 = 7584;
const QUERY: &[u8; 8] = b"TM2FIND4";
const ANSWER: &[u8; 8] = b"TM2ROOM4";
const TTL: Duration = Duration::from_secs(4);
const MAX: usize = 12;
pub type View = [u32; 32];
pub type Command = (u32, u32);

#[derive(Clone, Copy)]
pub struct Network {
    ip: Ipv4Addr,
    mask: u32,
}
impl Network {
    pub fn parse(arg: &str) -> Option<Self> {
        let (ip, mask) = arg.split_once('/')?;
        let ip: Ipv4Addr = ip.parse().ok()?;
        let mask = u32::from(mask.parse::<Ipv4Addr>().ok()?);
        if !(ip.is_private() || ip.is_link_local())
            || mask.leading_ones() < 8
            || mask.leading_ones() > 30
            || (!mask).count_ones() != mask.trailing_zeros()
        {
            return None;
        }
        Some(Self { ip, mask })
    }
    pub fn test() -> Self {
        Self {
            ip: Ipv4Addr::LOCALHOST,
            mask: u32::MAX,
        }
    }
    fn destination(self) -> SocketAddrV4 {
        SocketAddrV4::new(Ipv4Addr::from(u32::from(self.ip) | !self.mask), DISCOVERY)
    }
    fn contains(self, addr: Ipv4Addr) -> bool {
        if self.ip.is_loopback() {
            return addr == self.ip;
        }
        (addr.is_private() || addr.is_link_local())
            && addr != self.ip
            && (u32::from(self.ip) ^ u32::from(addr)) & self.mask == 0
    }
}
#[derive(Clone, Copy)]
struct Entry {
    id: u32,
    ip: Ipv4Addr,
    seen: Instant,
    ms: u32,
}
fn parse_reply(buf: &[u8], nonce: &[u8]) -> Option<u32> {
    if buf.len() != 17 || !(1..=3).contains(&buf[16]) || &buf[..8] != ANSWER || &buf[8..12] != nonce
    {
        return None;
    }
    let id = u32::from_le_bytes(buf[12..16].try_into().ok()?);
    (100000..1000000).contains(&id).then_some(id)
}
fn update(list: &mut Vec<Entry>, entry: Entry) {
    list.retain(|r| entry.seen.duration_since(r.seen) < TTL);
    if let Some(old) = list.iter_mut().find(|r| r.id == entry.id) {
        if old.ip == entry.ip || (entry.ms & 65535) < (old.ms & 65535) {
            *old = entry
        }
    } else if list.len() < MAX {
        list.push(entry)
    }
}
pub struct Session {
    pub links: Vec<TcpStream>,
    pub seat: u8,
    pub total: u8,
}
pub struct Room {
    pub ui: watch::Sender<View>,
    pub networks: Vec<Network>,
    pub hash: String,
    pub hub: RealtimeHub,
}
impl Room {
    fn status(&self, phase: u32, id: u32, seat: u32, total: u32, flags: u32, ms: u32) {
        let mut v = [0; 32];
        v[..6].copy_from_slice(&[phase, id, seat, flags, ms, total]);
        self.ui.send_replace(v);
    }
    fn listing(&self, entries: &[Entry], notice: u32) {
        let mut v = [0; 32];
        v[6] = notice;
        v[7] = entries.len() as u32;
        for (i, e) in entries.iter().enumerate() {
            v[8 + i * 2] = e.id;
            v[9 + i * 2] = e.ms
        }
        self.ui.send_replace(v);
    }
    fn nearby(&self, addr: SocketAddr) -> Option<Ipv4Addr> {
        match addr {
            SocketAddr::V4(v) if self.networks.iter().any(|net| net.contains(*v.ip())) => {
                Some(*v.ip())
            }
            _ => None,
        }
    }
    async fn browse(
        &self,
        commands: &mut mpsc::Receiver<Command>,
        mut notice: u32,
    ) -> io::Result<(u32, Option<Ipv4Addr>)> {
        let mut entries: Vec<Entry> = Vec::new();
        let udp = UdpSocket::bind((
            if self
                .networks
                .first()
                .is_some_and(|net| net.ip.is_loopback())
            {
                Ipv4Addr::LOCALHOST
            } else {
                Ipv4Addr::UNSPECIFIED
            },
            0,
        ))
        .await?;
        udp.set_broadcast(true)?;
        let mut every = interval(Duration::from_millis(900));
        let mut query = [0; 12];
        query[..8].copy_from_slice(QUERY);
        let mut sent = Instant::now();
        let mut buf = [0; 64];
        loop {
            tokio::select! {
                _=every.tick()=>{
                    entries.retain(|e|e.seen.elapsed()<TTL);
                    rand::thread_rng().fill(&mut query[8..]);
                    sent=Instant::now();
                    let mut sent_any=false;
                    for n in &self.networks{
                        sent_any|=udp.send_to(&query,n.destination()).await.is_ok();
                    }
                    if !sent_any {notice=1}
                    self.listing(&entries,notice)
                }
                r=udp.recv_from(&mut buf)=>{
                    let Ok((size,source))=r else{continue};
                    if source.port()!=DISCOVERY {continue}
                    let Some(ip)=self.nearby(source) else{continue};
                    let Some(id)=parse_reply(&buf[..size],&query[8..]) else{continue};
                    let ms=(sent.elapsed().as_millis() as u32).min(9999) | ((buf[16] as u32)<<16);
                    update(&mut entries, Entry{id,ip,seen:Instant::now(),ms});
                    self.listing(&entries,notice)
                }
                cmd=commands.recv()=>match cmd{
                    Some((1,_)) if !self.networks.is_empty()=>return Ok((rand::thread_rng().gen_range(100000..1000000),None)),
                    Some((2,id))=>if let Some(e)=entries.iter().find(|e|e.id==id&&e.seen.elapsed()<TTL){return Ok((id,Some(e.ip)))},
                    Some((5,_))=>{notice=0;every.reset_immediately()},
                    Some(_)=>{},
                    None=>return Err(fail("Closed"))
                }
            }
        }
    }
    async fn host(&self, id: u32, commands: &mut mpsc::Receiver<Command>) -> io::Result<Session> {
        let bind = if self.networks[0].ip.is_loopback() {
            Ipv4Addr::LOCALHOST
        } else {
            Ipv4Addr::UNSPECIFIED
        };
        let udp = UdpSocket::bind((bind, DISCOVERY)).await?;
        let tcp = TcpListener::bind((bind, GAME)).await?;
        let mut sockets: Vec<TcpStream> = Vec::new();
        let mut ready = 0u8;
        let mut every = interval(Duration::from_millis(66));
        every.set_missed_tick_behavior(tokio::time::MissedTickBehavior::Skip);
        let auth = format!("LAN4{id:08}{}", self.hash);
        let mut buf = [0; 80];
        let mut ms = 0u32;
        self.status(1, id, 1, 1, 0, 0);
        loop {
            tokio::select! {
                packet=udp.recv_from(&mut buf), if sockets.len()<3=>{
                    let Ok((12,source))=packet else{continue};
                    if self.nearby(source).is_some() && &buf[..8]==QUERY{
                        buf[..8].copy_from_slice(ANSWER);buf[12..16].copy_from_slice(&id.to_le_bytes());
                        buf[16]=sockets.len() as u8+1;
                        let _=udp.send_to(&buf[..17],source).await;
                    }
                }
                conn=tcp.accept(), if sockets.len()<3=>{
                    let (mut link,peer)=conn?;
                    let SocketAddr::V4(here)=link.local_addr()? else {continue};
                    if self.nearby(peer).is_none()||!self.networks.iter().any(|n|n.ip==*here.ip()){continue}
                    if !matches!(timeout(Duration::from_secs(2),link.read_exact(&mut buf[..76])).await,Ok(Ok(_))) {continue}
                    if buf[..12]!=auth.as_bytes()[..12] {continue}
                    if &buf[..76]!=auth.as_bytes(){
                        let _=link.write_u8(2).await;
                        continue
                    }
                    link.set_nodelay(true)?;
                    if link.write_u8(1).await.is_ok() { sockets.push(link); }
                }
                _=every.tick()=>{
                    let mut start=false;
                    while let Ok((cmd,_))=commands.try_recv(){
                        match cmd {
                            3 if !sockets.is_empty()=>ready^=1,
                            4=>start=true,
                            6=>return Err(io::ErrorKind::Interrupted.into()),
                            _=>{}
                        }
                    }
                    if commands.is_closed(){return Err(fail("Closed"))}
                    let total=sockets.len() as u8+1;
                    let previous=ready;
                    let mut worst=0;
                    let mut dropped=None;
                    for (i,s) in sockets.iter_mut().enumerate(){
                        let packet=[0,i as u8+2,total,previous,ms as u8,(ms>>8) as u8];
                        let sent=Instant::now();
                        let answer=timeout(Duration::from_secs(3),async{
                            s.write_all(&packet).await?;
                            s.read_u8().await
                        }).await;
                        match answer {
                            Ok(Ok(0))=>{},
                            Ok(Ok(1))=>ready^=1<<(i+1),
                            _=>{dropped=Some(i);break}
                        }
                        worst=worst.max(sent.elapsed().as_millis().min(9999) as u32);
                    }
                    ms=worst;
                    if let Some(i)=dropped{
                        sockets.remove(i);
                        ready=0;
                        self.status(if sockets.is_empty(){1}else{3},id,1,sockets.len() as u32+1,0,ms);
                        continue;
                    }
                    self.status(if total==1{1}else{3},id,1,total as u32,ready as u32,ms);
                    if start && total>=2 && ready==previous && ready==(1<<total)-1{
                        for (i,s) in sockets.iter_mut().enumerate(){
                            s.write_all(&[1,i as u8+2,total,ready,ms as u8,(ms>>8) as u8]).await?;
                        }
                        return Ok(Session{links:sockets,seat:1,total});
                    }
                }
            }
        }
    }

    async fn guest(
        &self,
        id: u32,
        ip: Ipv4Addr,
        commands: &mut mpsc::Receiver<Command>,
    ) -> io::Result<Session> {
        self.status(2, id, 2, 1, 0, 0);
        let auth = format!("LAN4{id:08}{}", self.hash);
        let mut s = timeout(Duration::from_secs(4), TcpStream::connect((ip, GAME))).await??;
        s.set_nodelay(true)?;
        s.write_all(auth.as_bytes()).await?;
        match timeout(LIMIT, s.read_u8()).await?? {
            1 => {}
            2 => return Err(io::ErrorKind::InvalidData.into()),
            _ => return Err(fail("Unavailable")),
        }
        let mut action = 0;
        loop {
            let mut packet = [0u8; 6];
            timeout(LIMIT, s.read_exact(&mut packet)).await??;
            let [op, seat, total, ready, low, high] = packet;
            if op > 1
                || !(2..=4).contains(&total)
                || !(2..=total).contains(&seat)
                || ready >> total != 0
            {
                return Err(fail("Invalid lobby"));
            }
            self.status(
                3,
                id,
                seat as u32,
                total as u32,
                ready as u32,
                u16::from_le_bytes([low, high]) as u32,
            );
            if op == 1 {
                if ready != (1 << total) - 1 {
                    return Err(fail("Not ready"));
                }
                return Ok(Session {
                    links: vec![s],
                    seat,
                    total,
                });
            }
            while let Ok((cmd, _)) = commands.try_recv() {
                match cmd {
                    3 => action ^= 1,
                    6 => return Err(io::ErrorKind::Interrupted.into()),
                    _ => {}
                }
            }
            s.write_u8(action).await?;
            action = 0;
        }
    }

    pub async fn run(
        &self,
        commands: &mut mpsc::Receiver<Command>,
        mut notice: u32,
    ) -> io::Result<Session> {
        loop {
            let (id, ip) = self.browse(commands, notice).await?;
            let result = if let Some(ip) = ip {
                self.guest(id, ip, commands).await
            } else {
                self.host(id, commands).await
            };
            match result {
                Ok(session) => {
                    for p in 1..=session.total {
                        self.hub
                            .join_room(
                                "lan",
                                &format!("p{p}"),
                                if p == 1 { "host" } else { "guest" },
                            )
                            .await;
                    }
                    self.hub.publish("phase", "playing").await.ok();
                    self.ui.send_modify(|v| v[0] = 4);
                    return Ok(session);
                }
                Err(e) => {
                    notice = match e.kind() {
                        io::ErrorKind::InvalidData => 3,
                        io::ErrorKind::Interrupted => 0,
                        io::ErrorKind::AddrInUse => 4,
                        _ => 2,
                    }
                }
            }
        }
    }
}
#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn adapters() {
        let lan = Network::parse("192.168.3.8/255.255.255.0").unwrap();
        assert_eq!(lan.destination().to_string(), "192.168.3.255:7584");
        assert!(lan.contains(Ipv4Addr::new(192, 168, 3, 22)));
        assert!(!lan.contains(Ipv4Addr::new(192, 168, 4, 22)));
        assert!(Network::parse("8.8.8.8/255.255.255.0").is_none());
        assert!(Network::parse("10.0.0.1/255.0.255.0").is_none());
    }
    #[test]
    fn discovery() {
        let mut b = *b"TM2ROOM4abcd0000\x01";
        b[12..16].copy_from_slice(&432109u32.to_le_bytes());
        assert_eq!(parse_reply(&b, b"abcd"), Some(432109));
        assert_eq!(parse_reply(&b, b"zzzz"), None);
        assert!(parse_reply(&b[..15], b"abcd").is_none());
        let e = Entry {
            id: 432109,
            ip: Ipv4Addr::LOCALHOST,
            seen: Instant::now(),
            ms: 1,
        };
        let mut list = vec![e];
        update(&mut list, e);
        assert_eq!(list.len(), 1);
        update(
            &mut list,
            Entry {
                id: 123456,
                seen: e.seen + TTL,
                ..e
            },
        );
        assert_eq!(list.len(), 1)
    }
}

#[cfg(test)]
mod loopback {
    use super::*;
    fn room(
        hash: &str,
    ) -> (
        Room,
        mpsc::Sender<Command>,
        mpsc::Receiver<Command>,
        watch::Receiver<View>,
    ) {
        let (ui, view) = watch::channel([0; 32]);
        let (tx, rx) = mpsc::channel(10);
        (
            Room {
                ui,
                networks: vec![Network::test()],
                hash: hash.repeat(64),
                hub: RealtimeHub::new(),
            },
            tx,
            rx,
            view,
        )
    }
    async fn wait_for(v: &mut watch::Receiver<View>, check: impl Fn(&View) -> bool) -> View {
        timeout(Duration::from_secs(5), async {
            loop {
                let s = *v.borrow_and_update();
                if check(&s) {
                    return s;
                }
                v.changed().await.unwrap();
            }
        })
        .await
        .expect("Timed out waiting for lobby phase")
    }
    #[tokio::test]
    async fn discover_mismatch_leave_and_rejoin() {
        let (host, h, mut hr, mut hv) = room("a");
        let (guest, g, mut gr, mut gv) = room("a");
        let (old, o, mut or, mut ov) = room("b");
        let ht = tokio::spawn(async move { host.run(&mut hr, 0).await });
        h.send((1, 0)).await.unwrap();
        let host_id = wait_for(&mut hv, |s| s[0] == 1).await[1];
        let ot = tokio::spawn(async move { old.run(&mut or, 0).await });
        wait_for(&mut ov, |s| s[8] == host_id).await;
        o.send((2, host_id)).await.unwrap();
        wait_for(&mut ov, |s| s[6] == 3).await;
        ot.abort();
        let gt = tokio::spawn(async move { guest.run(&mut gr, 0).await });
        wait_for(&mut gv, |s| s[8] == host_id).await;
        g.send((2, host_id)).await.unwrap();
        wait_for(&mut gv, |s| s[0] == 3).await;
        wait_for(&mut hv, |s| s[0] == 3).await;
        h.send((3, 0)).await.unwrap();
        h.send((4, 0)).await.unwrap();
        wait_for(&mut gv, |s| s[3] == 1).await;
        g.send((6, 0)).await.unwrap();
        wait_for(&mut gv, |s| s[0] == 0).await;
        wait_for(&mut hv, |s| s[0] == 1 && s[3] == 0).await;
        let new_id = wait_for(&mut hv, |s| s[0] == 1).await[1];
        wait_for(&mut gv, |s| s[8] == new_id).await;
        g.send((2, new_id)).await.unwrap();
        wait_for(&mut gv, |s| s[0] == 3).await;
        let mut more = Vec::new();
        for n in 3..=4 {
            let (r, tx, mut rx, mut v) = room("a");
            let task = tokio::spawn(async move { r.run(&mut rx, 0).await });
            wait_for(&mut v, |s| s[8] == new_id && s[9] >> 16 == n - 1).await;
            tx.send((2, new_id)).await.unwrap();
            wait_for(&mut v, |s| s[0] == 3 && s[2] == n).await;
            tx.send((3, 0)).await.unwrap();
            more.push((tx, task));
        }
        h.send((3, 0)).await.unwrap();
        g.send((3, 0)).await.unwrap();
        wait_for(&mut hv, |s| s[3] == 15 && s[5] == 4).await;
        h.send((4, 0)).await.unwrap();
        wait_for(&mut hv, |s| s[0] == 4).await;
        wait_for(&mut gv, |s| s[0] == 4).await;
        let room = ht.await.unwrap().unwrap();
        assert_eq!((room.seat, room.total, room.links.len()), (1, 4, 3));
        for (i, (_, task)) in more.into_iter().enumerate() {
            assert_eq!(task.await.unwrap().unwrap().seat, i as u8 + 3);
        }
        assert_eq!(gt.await.unwrap().unwrap().seat, 2);
    }
}
