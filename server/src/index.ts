/**
 * Phantasy Star Zero (psz-decomp) Online Multi-Play Relay Server
 * Cloudflare Workers + Durable Objects (WebSocket Hibernation API)
 *
 * Implements PSZ's authentic Nintendo DS Mode 2 (Local Wireless / WM) star topology:
 *   - LobbyDO: tracks open hosted party rooms & their 80-byte PSZ gameInfo beacons.
 *   - RoomDO:  manages a 4-slot party (slot 0 = Host, slots 1..3 = Clients).
 *              * Host -> RoomDO binary frame: broadcast to all Clients prefixed with [0x00].
 *              * Client k -> RoomDO binary frame: forwarded to Host prefixed with [k].
 *              PSZ's real Host code (FUN_020badc8) processes & rebroadcasts client packets
 *              verbatim, matching retail DS Local Wireless 1:1.
 */

export interface Env {
  LOBBY: DurableObjectNamespace;
  ROOM: DurableObjectNamespace;
}

interface RoomListing {
  id: string;
  beacon: string; // base64-encoded 80-byte PSZ WM gameInfo
  players: number;
  allowEntry: boolean;
  updatedAt: number;
  hostCode?: string;
  hostName?: string;
  friendsOnly?: boolean;
}

interface RoomListingWire extends RoomListing {
  isFriend?: boolean;
}

interface WsAttachment {
  slot: number; // 0 = Host, 1..3 = Client, -1 = unassigned
  role: "host" | "client" | "scanner";
  roomId?: string;
  channel?: string;
  beacon?: string;
  allowEntry?: boolean;
  hostCode?: string;
  playerName?: string;
  friendsOnly?: boolean;
  friends?: string[];
  scanMode?: "all" | "friends";
}

const ROOM_TTL_MS = 30_000;
const MAX_ROOMS_RETURNED = 4; // ov013 displays up to 4 parties per scan
const MAX_FRIEND_ROOMS = 16;
const MAX_FRIENDS_FILTER = 64;

function normalizeFriendCode(raw: string | null | undefined): string {
  if (!raw) return "";
  const digits = raw.replace(/[^0-9]/g, "");
  return digits.length === 12 ? digits : "";
}

function parseFriendsList(raw: string | string[] | null | undefined): string[] {
  const items = Array.isArray(raw)
    ? raw
    : typeof raw === "string"
      ? raw.split(",")
      : [];
  const out: string[] = [];
  const seen = new Set<string>();
  for (const item of items) {
    const fc = normalizeFriendCode(item);
    if (fc && !seen.has(fc)) {
      seen.add(fc);
      out.push(fc);
      if (out.length >= MAX_FRIENDS_FILTER) break;
    }
  }
  return out;
}

function sanitizeName(raw: string | null | undefined): string {
  if (!raw) return "";
  return raw.replace(/[^\x20-\x7e]/g, "").trim().slice(0, 24);
}

function corsHeaders(): Record<string, string> {
  return {
    "Access-Control-Allow-Origin": "*",
    "Access-Control-Allow-Methods": "GET, POST, OPTIONS",
    "Access-Control-Allow-Headers": "Content-Type",
  };
}

function generateRoomId(): string {
  const bytes = new Uint8Array(6);
  crypto.getRandomValues(bytes);
  return Array.from(bytes, (b) => b.toString(16).padStart(2, "0")).join("");
}

export default {
  async fetch(request: Request, env: Env): Promise<Response> {
    const url = new URL(request.url);

    if (request.method === "OPTIONS") {
      return new Response(null, { status: 204, headers: corsHeaders() });
    }

    if (url.pathname === "/" || url.pathname === "/health") {
      return new Response(
        JSON.stringify({ ok: true, service: "psz-relay", protocol: 1 }),
        { headers: { "Content-Type": "application/json", ...corsHeaders() } },
      );
    }

    // Lobby channel (Phase 1 default: "public"; Phase 2 can pass ?channel=<passphrase-hash>)
    const channel = (url.searchParams.get("channel") || "public").slice(0, 64);
    const lobbyId = env.LOBBY.idFromName(`lobby:${channel}`);
    const lobby = env.LOBBY.get(lobbyId);

    // HTTP room list endpoint (helpful for debugging / web status)
    if (url.pathname === "/rooms") {
      return lobby.fetch("https://lobby/list");
    }

    // WebSocket endpoints:
    //   /ws/scan?channel=...           -> scan open rooms in Lobby
    //   /ws/host?channel=...           -> create a new RoomDO and attach as Host (slot 0)
    //   /ws/join/<roomId>?channel=...  -> attach to existing RoomDO as Client (slot 1..3)
    if (request.headers.get("Upgrade")?.toLowerCase() !== "websocket") {
      return new Response("Expected WebSocket Upgrade", { status: 426, headers: corsHeaders() });
    }

    if (url.pathname === "/ws/scan") {
      return lobby.fetch(request);
    }

    if (url.pathname === "/ws/host") {
      const roomId = generateRoomId();
      const room = env.ROOM.get(env.ROOM.idFromName(roomId));
      const fwdUrl = new URL(request.url);
      fwdUrl.pathname = "/host";
      fwdUrl.searchParams.set("roomId", roomId);
      fwdUrl.searchParams.set("channel", channel);
      return room.fetch(new Request(fwdUrl.toString(), request));
    }

    if (url.pathname.startsWith("/ws/join/")) {
      const roomId = url.pathname.slice("/ws/join/".length).replace(/[^a-zA-Z0-9_-]/g, "");
      if (!roomId) {
        return new Response("Missing roomId", { status: 400 });
      }
      const room = env.ROOM.get(env.ROOM.idFromName(roomId));
      const fwdUrl = new URL(request.url);
      fwdUrl.pathname = "/join";
      fwdUrl.searchParams.set("roomId", roomId);
      fwdUrl.searchParams.set("channel", channel);
      return room.fetch(new Request(fwdUrl.toString(), request));
    }

    return new Response("Not Found", { status: 404, headers: corsHeaders() });
  },
};

/**
 * LobbyDO: tracks currently open parties and pushes updates to scanning clients.
 */
export class LobbyDO implements DurableObject {
  private rooms = new Map<string, RoomListing>();

  constructor(private ctx: DurableObjectState) {}

  private prune(): void {
    const now = Date.now();
    for (const [id, r] of this.rooms) {
      if (now - r.updatedAt > ROOM_TTL_MS || !r.allowEntry || r.players >= 4 || r.players <= 0) {
        this.rooms.delete(id);
      }
    }
  }

  private roomsForScanner(friends: string[], scanMode: "all" | "friends"): RoomListingWire[] {
    this.prune();
    const fset = new Set(friends);
    const list: RoomListingWire[] = [];
    for (const r of this.rooms.values()) {
      const isFriend = Boolean(r.hostCode && fset.has(r.hostCode));
      if (scanMode === "friends") {
        if (!isFriend) continue;
      } else {
        if (r.friendsOnly && !isFriend) continue;
      }
      list.push({ ...r, isFriend });
    }
    list.sort((a, b) => {
      if (Boolean(a.isFriend) !== Boolean(b.isFriend)) {
        return a.isFriend ? -1 : 1;
      }
      return b.updatedAt - a.updatedAt;
    });
    const cap = scanMode === "friends" ? MAX_FRIEND_ROOMS : MAX_ROOMS_RETURNED;
    return list.slice(0, cap);
  }

  private openRooms(): RoomListingWire[] {
    return this.roomsForScanner([], "all");
  }

  private broadcastRooms(): void {
    for (const ws of this.ctx.getWebSockets()) {
      const att = (ws.deserializeAttachment() as WsAttachment | null) ?? null;
      const friends = att?.friends ?? [];
      const scanMode = att?.scanMode === "friends" ? "friends" : "all";
      const payload = JSON.stringify({ t: "rooms", rooms: this.roomsForScanner(friends, scanMode) });
      try {
        ws.send(payload);
      } catch {
        try { ws.close(1011, "send error"); } catch { /* ignore */ }
      }
    }
  }

  async fetch(request: Request): Promise<Response> {
    const url = new URL(request.url);

    if (request.headers.get("Upgrade")?.toLowerCase() === "websocket") {
      const pair = new WebSocketPair();
      const client = pair[0];
      const server = pair[1];
      const friends = parseFriendsList(url.searchParams.get("friends"));
      const scanMode: "all" | "friends" = url.searchParams.get("mode") === "friends" ? "friends" : "all";
      this.ctx.acceptWebSocket(server);
      server.serializeAttachment({
        slot: -1,
        role: "scanner",
        friends,
        scanMode,
      } satisfies WsAttachment);
      server.send(JSON.stringify({ t: "rooms", rooms: this.roomsForScanner(friends, scanMode) }));
      return new Response(null, { status: 101, webSocket: client });
    }

    if (url.pathname === "/list") {
      return new Response(JSON.stringify({ rooms: this.openRooms() }), {
        headers: { "Content-Type": "application/json", ...corsHeaders() },
      });
    }

    if (url.pathname === "/upsert" && request.method === "POST") {
      const body = (await request.json()) as Partial<RoomListing>;
      if (body.id && typeof body.beacon === "string") {
        if (body.allowEntry === false || (body.players ?? 0) <= 0 || (body.players ?? 0) >= 4) {
          this.rooms.delete(body.id);
        } else {
          this.rooms.set(body.id, {
            id: body.id,
            beacon: body.beacon,
            players: body.players ?? 1,
            allowEntry: body.allowEntry ?? true,
            updatedAt: Date.now(),
            hostCode: normalizeFriendCode(body.hostCode),
            hostName: sanitizeName(body.hostName),
            friendsOnly: Boolean(body.friendsOnly),
          });
        }
        this.broadcastRooms();
      }
      return new Response("ok");
    }

    if (url.pathname === "/remove" && request.method === "POST") {
      const body = (await request.json()) as { id?: string };
      if (body.id) {
        this.rooms.delete(body.id);
        this.broadcastRooms();
      }
      return new Response("ok");
    }

    return new Response("Not Found", { status: 404 });
  }

  async webSocketMessage(ws: WebSocket, message: string | ArrayBuffer): Promise<void> {
    if (typeof message !== "string") return;
    try {
      const msg = JSON.parse(message) as { t?: string; friends?: string[] | string; mode?: string };
      if (msg.t === "scan") {
        const prev = (ws.deserializeAttachment() as WsAttachment | null) ?? { slot: -1, role: "scanner" as const };
        const friends = msg.friends !== undefined ? parseFriendsList(msg.friends) : (prev.friends ?? []);
        const scanMode: "all" | "friends" =
          msg.mode === "friends" ? "friends" : msg.mode === "all" ? "all" : (prev.scanMode ?? "all");
        ws.serializeAttachment({ ...prev, friends, scanMode } satisfies WsAttachment);
        ws.send(JSON.stringify({ t: "rooms", rooms: this.roomsForScanner(friends, scanMode) }));
      }
    } catch {
      /* ignore malformed */
    }
  }

  async webSocketClose(ws: WebSocket): Promise<void> {
    try { ws.close(); } catch { /* ignore */ }
  }
}

/**
 * RoomDO: 4-slot PSZ party relay (slot 0 = Host, slots 1..3 = Clients).
 */
export class RoomDO implements DurableObject {
  private roomId = "";
  private channel = "public";
  private beacon = "";
  private allowEntry = true;
  private hostCode = "";
  private hostName = "";
  private friendsOnly = false;

  constructor(private ctx: DurableObjectState, private env: Env) {}

  private getLobby(): DurableObjectStub {
    return this.env.LOBBY.get(this.env.LOBBY.idFromName(`lobby:${this.channel}`));
  }

  private getSocketsBySlot(): Map<number, WebSocket> {
    const map = new Map<number, WebSocket>();
    for (const ws of this.ctx.getWebSockets()) {
      const att = ws.deserializeAttachment() as WsAttachment | null;
      if (att && att.slot >= 0 && att.slot < 4) {
        map.set(att.slot, ws);
      }
    }
    return map;
  }

  private rehydrateFromHost(sockets: Map<number, WebSocket>): void {
    const hostWs = sockets.get(0);
    if (!hostWs) return;
    const att = hostWs.deserializeAttachment() as WsAttachment | null;
    if (!att) return;
    if (!this.roomId && att.roomId) this.roomId = att.roomId;
    if (att.channel) this.channel = att.channel;
    if (!this.beacon && att.beacon) this.beacon = att.beacon;
    if (typeof att.allowEntry === "boolean") this.allowEntry = att.allowEntry;
    if (!this.hostCode && att.hostCode) this.hostCode = att.hostCode;
    if (!this.hostName && att.playerName) this.hostName = att.playerName;
    if (typeof att.friendsOnly === "boolean") this.friendsOnly = att.friendsOnly;
  }

  private persistHostState(hostWs: WebSocket): void {
    hostWs.serializeAttachment({
      slot: 0,
      role: "host",
      roomId: this.roomId,
      channel: this.channel,
      beacon: this.beacon,
      allowEntry: this.allowEntry,
      hostCode: this.hostCode,
      playerName: this.hostName,
      friendsOnly: this.friendsOnly,
    } satisfies WsAttachment);
  }

  private broadcastPeers(excludeWs?: WebSocket): void {
    const sockets = this.getSocketsBySlot();
    const peers: Array<{ slot: number; fc: string; name: string }> = [];
    for (const [slot, ws] of sockets) {
      if (excludeWs && ws === excludeWs) continue;
      const att = ws.deserializeAttachment() as WsAttachment | null;
      peers.push({
        slot,
        fc: att?.hostCode ?? "",
        name: att?.playerName ?? "",
      });
    }
    peers.sort((a, b) => a.slot - b.slot);
    const payload = JSON.stringify({ t: "peers", peers });
    for (const [, ws] of sockets) {
      if (excludeWs && ws === excludeWs) continue;
      try { ws.send(payload); } catch { /* ignore */ }
    }
  }

  private async syncLobby(): Promise<void> {
    const sockets = this.getSocketsBySlot();
    this.rehydrateFromHost(sockets);
    if (!this.roomId) return;
    const hasHost = sockets.has(0);
    const lobby = this.getLobby();
    if (!hasHost || !this.beacon) {
      await lobby.fetch("https://lobby/remove", {
        method: "POST",
        body: JSON.stringify({ id: this.roomId }),
      });
    } else {
      await lobby.fetch("https://lobby/upsert", {
        method: "POST",
        body: JSON.stringify({
          id: this.roomId,
          beacon: this.beacon,
          players: sockets.size,
          allowEntry: this.allowEntry,
          hostCode: this.hostCode,
          hostName: this.hostName,
          friendsOnly: this.friendsOnly,
        }),
      });
    }
  }

  async fetch(request: Request): Promise<Response> {
    const url = new URL(request.url);
    const roomId = url.searchParams.get("roomId") || this.roomId;
    const channel = url.searchParams.get("channel") || this.channel || "public";
    const reqFc = normalizeFriendCode(url.searchParams.get("fc"));
    const reqName = sanitizeName(url.searchParams.get("name"));
    const reqFriendsOnly = url.searchParams.get("vis") === "friends";
    if (roomId) this.roomId = roomId;
    this.channel = channel;

    const pair = new WebSocketPair();
    const client = pair[0];
    const server = pair[1];
    const sockets = this.getSocketsBySlot();

    if (url.pathname === "/host") {
      if (sockets.has(0)) {
        return new Response("Room already has a host", { status: 409 });
      }
      this.allowEntry = true;
      this.hostCode = reqFc;
      this.hostName = reqName;
      this.friendsOnly = reqFriendsOnly;
      this.ctx.acceptWebSocket(server);
      this.persistHostState(server);
      server.send(JSON.stringify({ t: "hosted", room: this.roomId, slot: 0 }));
      this.broadcastPeers();
      return new Response(null, { status: 101, webSocket: client });
    }

    if (url.pathname === "/join") {
      this.rehydrateFromHost(sockets);
      const hostWs = sockets.get(0);
      if (!hostWs || !this.allowEntry) {
        return new Response("Room closed or unavailable", { status: 410 });
      }
      let assigned = -1;
      for (let s = 1; s < 4; s++) {
        if (!sockets.has(s)) {
          assigned = s;
          break;
        }
      }
      if (assigned < 0) {
        return new Response("Room full", { status: 409 });
      }
      this.ctx.acceptWebSocket(server);
      server.serializeAttachment({
        slot: assigned,
        role: "client",
        roomId: this.roomId,
        channel: this.channel,
        hostCode: reqFc,
        playerName: reqName,
      } satisfies WsAttachment);
      server.send(JSON.stringify({
        t: "joined",
        room: this.roomId,
        slot: assigned,
        hostCode: this.hostCode,
        hostName: this.hostName,
      }));
      try {
        hostWs.send(JSON.stringify({ t: "peer_join", slot: assigned, fc: reqFc, name: reqName }));
      } catch { /* ignore */ }
      this.broadcastPeers();
      await this.syncLobby();
      return new Response(null, { status: 101, webSocket: client });
    }

    return new Response("Not Found", { status: 404 });
  }

  async webSocketMessage(ws: WebSocket, message: string | ArrayBuffer): Promise<void> {
    const att = ws.deserializeAttachment() as WsAttachment | null;
    if (!att || att.slot < 0) return;
    if (!this.roomId && att.roomId) this.roomId = att.roomId;
    if (att.channel) this.channel = att.channel;

    if (typeof message === "string") {
      try {
        const msg = JSON.parse(message) as {
          t?: string;
          beacon?: string;
          allow?: boolean;
          fc?: string;
          name?: string;
          vis?: string;
        };
        if (att.slot === 0 && msg.t === "beacon" && typeof msg.beacon === "string") {
          this.beacon = msg.beacon;
          if (typeof msg.fc === "string") {
            const fc = normalizeFriendCode(msg.fc);
            if (fc) this.hostCode = fc;
          }
          if (typeof msg.name === "string") {
            const nm = sanitizeName(msg.name);
            if (nm) this.hostName = nm;
          }
          if (msg.vis === "friends" || msg.vis === "public") {
            this.friendsOnly = msg.vis === "friends";
          }
          this.persistHostState(ws);
          this.broadcastPeers();
          await this.syncLobby();
        } else if (att.slot === 0 && msg.t === "entry" && typeof msg.allow === "boolean") {
          this.allowEntry = msg.allow;
          this.persistHostState(ws);
          await this.syncLobby();
        } else if (att.slot === 0 && msg.t === "ping") {
          await this.syncLobby();
        }
      } catch {
        /* ignore malformed control JSON */
      }
      return;
    }

    // Binary MP payload: wrap with 1-byte sender slot prefix [from_slot, ...payload]
    const src = new Uint8Array(message);
    if (src.byteLength === 0 || src.byteLength > 2048) return;
    const framed = new Uint8Array(1 + src.byteLength);
    framed[0] = att.slot & 0xff;
    framed.set(src, 1);

    const sockets = this.getSocketsBySlot();
    if (att.slot === 0) {
      // Host -> broadcast to all Clients (slots 1..3)
      for (const [slot, peer] of sockets) {
        if (slot !== 0) {
          try { peer.send(framed.buffer); } catch { /* ignore */ }
        }
      }
    } else {
      // Client -> send directly to Host (slot 0); Host's PSZ code dispatches & rebroadcasts
      const hostWs = sockets.get(0);
      if (hostWs) {
        try { hostWs.send(framed.buffer); } catch { /* ignore */ }
      }
    }
  }

  async webSocketClose(ws: WebSocket): Promise<void> {
    const att = ws.deserializeAttachment() as WsAttachment | null;
    try { ws.close(); } catch { /* ignore */ }
    if (!att || att.slot < 0) return;
    if (!this.roomId && att.roomId) this.roomId = att.roomId;
    if (att.channel) this.channel = att.channel;

    const sockets = this.getSocketsBySlot();
    if (att.slot === 0) {
      // Host left -> disconnect all clients & remove room from lobby
      for (const [slot, peer] of sockets) {
        if (slot !== 0 && peer !== ws) {
          try {
            peer.send(JSON.stringify({ t: "host_left" }));
            peer.close(1000, "host disconnected");
          } catch { /* ignore */ }
        }
      }
      this.beacon = "";
      this.allowEntry = false;
      await this.syncLobby();
    } else {
      const hostWs = sockets.get(0);
      if (hostWs && hostWs !== ws) {
        try {
          hostWs.send(JSON.stringify({ t: "peer_leave", slot: att.slot }));
        } catch { /* ignore */ }
      }
      this.broadcastPeers(ws);
      await this.syncLobby();
    }
  }

  async webSocketError(ws: WebSocket): Promise<void> {
    await this.webSocketClose(ws);
  }
}
