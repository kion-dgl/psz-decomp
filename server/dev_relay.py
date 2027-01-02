#!/usr/bin/env python3
"""Zero-dependency local Python WebSocket relay matching server/src/index.ts 1:1.

Used for local LAN multiplayer testing and automated 2-player CI verification
without needing wrangler or external pip packages (pure Python 3 stdlib).

Usage:
  python3 server/dev_relay.py --host 0.0.0.0 --port 8787
"""
from __future__ import annotations

import argparse
import asyncio
import base64
import hashlib
import json
import secrets
import struct
import time
from urllib.parse import parse_qs, urlparse

WS_MAGIC = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"


class WsConn:
    def __init__(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter):
        self.reader = reader
        self.writer = writer
        self.closed = False

    async def send_frame(self, opcode: int, data: bytes):
        if self.closed:
            return
        hdr = bytearray([0x80 | (opcode & 0x0F)])
        n = len(data)
        if n < 126:
            hdr.append(n)
        elif n < 65536:
            hdr.append(126)
            hdr.extend(struct.pack("!H", n))
        else:
            hdr.append(127)
            hdr.extend(struct.pack("!Q", n))
        try:
            self.writer.write(bytes(hdr) + data)
            await self.writer.drain()
        except Exception:
            self.closed = True

    async def send_text(self, obj: dict):
        await self.send_frame(0x1, json.dumps(obj, separators=(",", ":")).encode("utf-8"))

    async def send_binary(self, data: bytes):
        await self.send_frame(0x2, data)

    async def recv_frame(self):
        while not self.closed:
            b1, b2 = await self.reader.readexactly(2)
            op = b1 & 0x0F
            masked = (b2 & 0x80) != 0
            ln = b2 & 0x7F
            if ln == 126:
                ln = struct.unpack("!H", await self.reader.readexactly(2))[0]
            elif ln == 127:
                ln = struct.unpack("!Q", await self.reader.readexactly(8))[0]
            mask = await self.reader.readexactly(4) if masked else b""
            payload = bytearray(await self.reader.readexactly(ln))
            if masked:
                for i in range(ln):
                    payload[i] ^= mask[i & 3]
            if op == 0x8:
                self.closed = True
                return None, b""
            if op == 0x9:
                await self.send_frame(0xA, bytes(payload))
                continue
            if op == 0xA:
                continue
            return op, bytes(payload)
        return None, b""

    async def close(self):
        if not self.closed:
            self.closed = True
            try:
                self.writer.write(b"\x88\x00")
                await self.writer.drain()
            except Exception:
                pass
        try:
            self.writer.close()
        except Exception:
            pass


def normalize_fc(raw: str | None) -> str:
    if not raw:
        return ""
    digits = "".join(ch for ch in str(raw) if ch.isdigit())
    return digits if len(digits) == 12 else ""


def parse_friends_list(raw) -> set[str]:
    if isinstance(raw, list):
        items = raw
    elif isinstance(raw, str):
        items = raw.split(",")
    else:
        items = []
    out: set[str] = set()
    for it in items:
        fc = normalize_fc(it)
        if fc:
            out.add(fc)
            if len(out) >= 64:
                break
    return out


def sanitize_name(raw: str | None) -> str:
    if not raw:
        return ""
    return "".join(ch for ch in str(raw) if 32 <= ord(ch) <= 126).strip()[:24]


class Room:
    def __init__(self, room_id: str, channel: str, host_code: str = "", host_name: str = "", friends_only: bool = False):
        self.id = room_id
        self.channel = channel
        self.beacon = ""
        self.allow_entry = True
        self.host_code = host_code
        self.host_name = host_name
        self.friends_only = friends_only
        self.updated_at = time.time()
        self.slots: dict[int, WsConn] = {}
        self.peer_meta: dict[int, dict[str, str]] = {}


class RelayServer:
    def __init__(self):
        self.rooms: dict[str, Room] = {}
        # channel -> { ws: {"friends": set[str], "mode": "all"|"friends"} }
        self.scanners: dict[str, dict[WsConn, dict]] = {}

    def open_rooms(self, channel: str, friends: set[str] | None = None, mode: str = "all"):
        fset = friends or set()
        out = []
        for r in self.rooms.values():
            if r.channel == channel and 0 in r.slots and r.beacon and r.allow_entry and len(r.slots) < 4:
                is_friend = bool(r.host_code and r.host_code in fset)
                if mode == "friends":
                    if not is_friend:
                        continue
                else:
                    if r.friends_only and not is_friend:
                        continue
                out.append({
                    "id": r.id,
                    "beacon": r.beacon,
                    "players": len(r.slots),
                    "allowEntry": r.allow_entry,
                    "updatedAt": int(r.updated_at * 1000),
                    "hostCode": r.host_code,
                    "hostName": r.host_name,
                    "friendsOnly": r.friends_only,
                    "isFriend": is_friend,
                })
        out.sort(key=lambda x: (0 if x["isFriend"] else 1, -x["updatedAt"]))
        cap = 16 if mode == "friends" else 4
        return out[:cap]

    async def broadcast_lobby(self, channel: str):
        for ws, meta in list(self.scanners.get(channel, {}).items()):
            rooms = self.open_rooms(channel, meta.get("friends"), meta.get("mode", "all"))
            await ws.send_text({"t": "rooms", "rooms": rooms})

    async def broadcast_peers(self, room: Room):
        peers = []
        for s in sorted(room.slots.keys()):
            pm = room.peer_meta.get(s, {})
            peers.append({"slot": s, "fc": pm.get("fc", ""), "name": pm.get("name", "")})
        msg = {"t": "peers", "peers": peers}
        for peer in list(room.slots.values()):
            await peer.send_text(msg)

    async def handle_client(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter):
        try:
            req_line = (await reader.readline()).decode("utf-8", errors="replace").strip()
            if not req_line:
                writer.close()
                return
            parts = req_line.split(" ")
            method, target = parts[0], parts[1] if len(parts) > 1 else "/"
            headers = {}
            while True:
                ln = (await reader.readline()).decode("utf-8", errors="replace").strip()
                if not ln:
                    break
                if ":" in ln:
                    k, v = ln.split(":", 1)
                    headers[k.strip().lower()] = v.strip()

            parsed = urlparse(target)
            qs = parse_qs(parsed.query)
            channel = (qs.get("channel", ["public"])[0] or "public")[:64]

            if headers.get("upgrade", "").lower() != "websocket":
                if parsed.path in ("/", "/health"):
                    body = json.dumps({"ok": True, "service": "psz-relay-dev", "protocol": 1}).encode()
                elif parsed.path == "/rooms":
                    body = json.dumps({"rooms": self.open_rooms(channel)}).encode()
                else:
                    writer.write(b"HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n")
                    await writer.drain()
                    writer.close()
                    return
                writer.write(
                    b"HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
                    b"Access-Control-Allow-Origin: *\r\n"
                    + f"Content-Length: {len(body)}\r\n\r\n".encode()
                    + body
                )
                await writer.drain()
                writer.close()
                return

            key = headers.get("sec-websocket-key", "")
            accept = base64.b64encode(hashlib.sha1((key + WS_MAGIC).encode()).digest()).decode()
            writer.write(
                b"HTTP/1.1 101 Switching Protocols\r\n"
                b"Upgrade: websocket\r\n"
                b"Connection: Upgrade\r\n"
                + f"Sec-WebSocket-Accept: {accept}\r\n\r\n".encode()
            )
            await writer.drain()
            ws = WsConn(reader, writer)

            if parsed.path == "/ws/scan":
                friends = parse_friends_list(qs.get("friends", [""])[0])
                scan_mode = "friends" if qs.get("mode", ["all"])[0] == "friends" else "all"
                meta = {"friends": friends, "mode": scan_mode}
                self.scanners.setdefault(channel, {})[ws] = meta
                await ws.send_text({"t": "rooms", "rooms": self.open_rooms(channel, friends, scan_mode)})
                try:
                    while True:
                        op, data = await ws.recv_frame()
                        if op is None:
                            break
                        if op == 0x1:
                            m = json.loads(data.decode("utf-8"))
                            if m.get("t") == "scan":
                                if "friends" in m:
                                    meta["friends"] = parse_friends_list(m.get("friends"))
                                if m.get("mode") in ("all", "friends"):
                                    meta["mode"] = m["mode"]
                                await ws.send_text({"t": "rooms", "rooms": self.open_rooms(channel, meta["friends"], meta["mode"])})
                finally:
                    self.scanners.get(channel, {}).pop(ws, None)
                    await ws.close()
                return

            if parsed.path == "/ws/host":
                rid = secrets.token_hex(6)
                host_fc = normalize_fc(qs.get("fc", [""])[0])
                host_name = sanitize_name(qs.get("name", [""])[0])
                friends_only = (qs.get("vis", ["public"])[0] == "friends")
                room = Room(rid, channel, host_fc, host_name, friends_only)
                room.slots[0] = ws
                room.peer_meta[0] = {"fc": host_fc, "name": host_name}
                self.rooms[rid] = room
                print(f"[relay] Host created room {rid} (channel={channel}, fc={host_fc}, vis={'friends' if friends_only else 'public'})", flush=True)
                await ws.send_text({"t": "hosted", "room": rid, "slot": 0})
                await self.broadcast_peers(room)
                try:
                    while True:
                        op, data = await ws.recv_frame()
                        if op is None:
                            break
                        if op == 0x1:
                            m = json.loads(data.decode("utf-8"))
                            t = m.get("t")
                            if t == "beacon" and isinstance(m.get("beacon"), str):
                                room.beacon = m["beacon"]
                                if isinstance(m.get("fc"), str):
                                    fc = normalize_fc(m["fc"])
                                    if fc:
                                        room.host_code = fc
                                        room.peer_meta[0]["fc"] = fc
                                if isinstance(m.get("name"), str):
                                    nm = sanitize_name(m["name"])
                                    if nm:
                                        room.host_name = nm
                                        room.peer_meta[0]["name"] = nm
                                if m.get("vis") in ("friends", "public"):
                                    room.friends_only = (m["vis"] == "friends")
                                room.updated_at = time.time()
                                await self.broadcast_peers(room)
                                await self.broadcast_lobby(channel)
                            elif t == "entry" and isinstance(m.get("allow"), bool):
                                room.allow_entry = m["allow"]
                                room.updated_at = time.time()
                                await self.broadcast_lobby(channel)
                        elif op == 0x2 and data:
                            framed = bytes([0]) + data
                            for s, peer in list(room.slots.items()):
                                if s != 0:
                                    await peer.send_binary(framed)
                finally:
                    room.slots.pop(0, None)
                    for s, peer in list(room.slots.items()):
                        await peer.send_text({"t": "host_left"})
                        await peer.close()
                    self.rooms.pop(rid, None)
                    print(f"[relay] Host closed room {rid}", flush=True)
                    await self.broadcast_lobby(channel)
                    await ws.close()
                return

            if parsed.path.startswith("/ws/join/"):
                rid = parsed.path[len("/ws/join/"):]
                room = self.rooms.get(rid)
                if not room or 0 not in room.slots or not room.allow_entry:
                    await ws.send_text({"t": "error", "msg": "room unavailable"})
                    await ws.close()
                    return
                slot = next((s for s in (1, 2, 3) if s not in room.slots), -1)
                if slot < 0:
                    await ws.send_text({"t": "error", "msg": "room full"})
                    await ws.close()
                    return
                client_fc = normalize_fc(qs.get("fc", [""])[0])
                client_name = sanitize_name(qs.get("name", [""])[0])
                room.slots[slot] = ws
                room.peer_meta[slot] = {"fc": client_fc, "name": client_name}
                room.updated_at = time.time()
                print(f"[relay] Client joined room {rid} as slot {slot} (fc={client_fc})", flush=True)
                await ws.send_text({
                    "t": "joined",
                    "room": rid,
                    "slot": slot,
                    "hostCode": room.host_code,
                    "hostName": room.host_name,
                })
                if 0 in room.slots:
                    await room.slots[0].send_text({"t": "peer_join", "slot": slot, "fc": client_fc, "name": client_name})
                await self.broadcast_peers(room)
                await self.broadcast_lobby(room.channel)
                try:
                    while True:
                        op, data = await ws.recv_frame()
                        if op is None:
                            break
                        if op == 0x2 and data:
                            host = room.slots.get(0)
                            if host:
                                await host.send_binary(bytes([slot]) + data)
                finally:
                    room.slots.pop(slot, None)
                    room.peer_meta.pop(slot, None)
                    room.updated_at = time.time()
                    host = room.slots.get(0)
                    if host:
                        await host.send_text({"t": "peer_leave", "slot": slot})
                    await self.broadcast_peers(room)
                    print(f"[relay] Client slot {slot} left room {rid}", flush=True)
                    await self.broadcast_lobby(room.channel)
                    await ws.close()
                return

            await ws.close()
        except (asyncio.IncompleteReadError, ConnectionResetError, BrokenPipeError):
            pass
        except Exception as e:
            print(f"[relay] connection error: {e}", flush=True)


async def run_server(host: str, port: int):
    relay = RelayServer()
    srv = await asyncio.start_server(relay.handle_client, host, port)
    print(f"[psz-relay-dev] Listening on ws://{host}:{port}", flush=True)
    async with srv:
        await srv.serve_forever()


def main():
    ap = argparse.ArgumentParser(description="Local dev WebSocket relay for PSZ Multi-Play")
    ap.add_argument("--host", default="127.0.0.1")
    ap.add_argument("--port", type=int, default=8787)
    args = ap.parse_args()
    asyncio.run(run_server(args.host, args.port))


if __name__ == "__main__":
    main()
