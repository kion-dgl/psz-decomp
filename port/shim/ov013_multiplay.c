/* Clean-room ov013 Multi-Play Lobby & ARM9 Mode 2 session helpers.
 *
 * Implements the Ghidra-missed ov013 GameState[4] Update/Exit/page-factory/UI
 * callbacks plus the missing ARM9 Mode 2 lobby command & session-start helpers
 * (0x02073278, 0x020732c4, 0x0207331c, 0x02073328, 0x02074d30, 0x020b2f48,
 * 0x020dd7ec) so PSZ's native Multi-Play UI runs end-to-end over our WebSocket
 * relay shim (net_wm_shim.c).
 */
#include "port_host_api.h"

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *dst, int c, unsigned long n);

/* ---- Shared ARM9 & ov013 globals ---- */
extern u8    DAT_overlay_13__0211fa08[];
extern u8    DAT_overlay_13__0211fac0[];
extern u8    DAT_0211a208[];
extern u8    DAT_0211a210[];
extern u8    DAT_0211a51c[];
extern u8    DAT_0211a9c4[];
extern void *DAT_02108c84;

/* ---- External ov013 functions (from src/ov013/) ---- */
extern void *FUN_overlay_13__0211e640(void *self);
extern void *FUN_overlay_13__0211eb40(s32 page_id, void *arg);
extern void *FUN_overlay_13__0211eb5c(void *self, s32 mode);
extern void  FUN_overlay_13__0211effc(void *st);
extern void  FUN_overlay_13__0211f01c(void *ui);

/* ---- External ARM9 functions (from src/arm9/ & shims) ---- */
extern void *FUN_020ba894(u32 size);
extern void  FUN_020c2d94(s32 type, s32 dir, s32 speed);
extern s32   FUN_020c2e38(void);
extern s32   FUN_020c2e14(s32 a0);
extern void  FUN_02084bc4(void *obj);
extern void  FUN_02084bd0(void *obj, s32 v);
extern void  FUN_02084bd8(void *obj, s32 v);
extern void  FUN_02084be0(void *obj, s32 v);
extern s32   FUN_02084be4(void *obj);
extern void  FUN_020c0c58(void);
extern u64   FUN_020c0c68(void);
extern void  FUN_020c0ca8(void *out12);
extern void *FUN_020c0788(void);
extern void  FUN_020c4434(void *buf);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *mgr);
extern s32   FUN_020870e8(void *mgr, void *out);
extern s32   FUN_020b07b0(void *mgr);
extern s32   FUN_020b08a0(void *mgr);
extern void  FUN_02085f0c(void *player, s32 a1, s32 a2, u32 *mask, s32 a4);
extern s32   FUN_0207315c(void);
extern s32   FUN_02073120(void);
extern s32   FUN_02073198(void);
extern s32   FUN_02073218(s32 slot);
extern s32   FUN_02073310(void);
extern void  FUN_020730a8(void);
extern s32   FUN_02073f60(void *obj, s32 a1, s32 a2, s32 a3);
extern void  FUN_0200d0e4(s32 a0);
extern void *FUN_0200d16c(void);
extern void  FUN_0200d3a4(void *mgr, s32 gs, s32 a2);
extern void  FUN_020907f8(void);
extern void  FUN_02093b74(void);
extern void  FUN_020afe88(void *obj);
extern void  FUN_0204f2d4(void);
extern void  FUN_020876f4(void);
extern void  FUN_0203e70c(void);
extern void  FUN_02033be0(void *obj);
extern void  FUN_020c1988(s32 a0);
extern void  FUN_02090bd4(void);
extern void *FUN_0204f3b8(void);
extern void  FUN_0204f3d4(void *obj);
extern void  FUN_0208772c(void);
extern void  FUN_02088634(void);
extern s32   FUN_020bbf6c(u32 mask);
extern s32   FUN_020bbf94(u32 mask);
extern void  FUN_020c193c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void  FUN_020b2234(void *dst, void *cmd);
extern void *FUN_020a4448(void);
extern void  FUN_020a48d4(void *obj);
extern s32   FUN_020bb0bc(void);
extern s32   FUN_020bb0ec(s32 idx);
extern s32   FUN_020bb128(void);
extern void  FUN_02036094(void *pkt);
extern void  FUN_020360a4(void *pkt, s32 cat, s32 sub, s32 size);
extern void  FUN_020bce3c(void *pkt);
extern u8   *FUN_020a0ce8(void);
extern u32   FUN_020a1368(void *obj);
extern void  FUN_0205fdd8(u32 *tbl, u32 poly);
extern u32   FUN_0205fea4(u32 *tbl, const void *buf, u32 len);

/* ---- ARM9 Mode 2 / Lobby Helpers ---- */

/* 0x02074d30: Queue pending Mode 2 command byte on Mode 2 controller object */
s32 FUN_02074d30(u8 *obj, s32 action) {
    if (!obj) return 0;
    if ((s8)obj[40] != 0) return 0;
    if (action == 4) {
        obj[41] = 0;
    }
    obj[40] = (u8)action;
    return 1;
}

/* 0x02073278: Dispatch Mode 2 / Mode 3 lobby command (1=host, 2=scan, 3=stop, 4=lock_entry) */
s32 FUN_02073278(s32 action, s32 a1, s32 a2) {
    s8 mode = (s8)DAT_0211a210[4];
    if (mode == 2) {
        u8 *obj = *(u8 **)(DAT_0211a210 + 36);
        if (!obj) return 0;
        return FUN_02074d30(obj, action);
    }
    if (mode == 3) {
        void *obj = *(void **)(DAT_0211a210 + 40);
        if (!obj) return 0;
        return FUN_02073f60(obj, action, a1, a2);
    }
    return 0;
}

/* 0x020732c4: Broadcast cat=6 sub=0 party ready/start state (0, 1, or 2) */
void FUN_020732c4(s32 val) {
    u8 pkt[8];
    if (val != 0 && val != 1 && val != 2) return;
    FUN_02036094(pkt);
    FUN_020360a4(pkt, 6, 0, 8);
    *(s32 *)(pkt + 4) = val;
    FUN_020bce3c(pkt);
}

/* 0x0207331c: Clear party ready/start state flag */
void FUN_0207331c(void) {
    DAT_0211a210[5] = 0;
}

/* 0x02073328: Broadcast cat=6 sub=1 friend/character profile on entering Dairon City */
void FUN_02073328(void) {
    s8 mode = (s8)DAT_0211a210[4];
    s32 send_flag = 0;
    s32 include_profile = 0;

    if (mode == 2) {
        send_flag = 1;
        include_profile = 1;
    } else if (mode == 3) {
        s32 st = FUN_02084be4(DAT_0211a51c);
        if (st == 0) {
            send_flag = 1;
            include_profile = 1;
        } else if (st == 1) {
            send_flag = 1;
        }
    }
    if (send_flag != 1) return;

    u8 pkt[64];
    u8 fc12[12];
    FUN_020c0ca8(fc12);
    FUN_02036094(pkt);
    *(u16 *)(pkt + 28) = 0;
    *(u16 *)(pkt + 46) = 0;
    FUN_020c4434(pkt + 48);
    FUN_020360a4(pkt, 6, 1, 64);
    *(s32 *)(pkt + 4) = FUN_02073198();
    {
        u64 uid = FUN_020c0c68();
        *(u32 *)(pkt + 8) = (u32)(uid & 0xffffffffu);
        *(u32 *)(pkt + 12) = (u32)(uid >> 32);
    }
    if (include_profile == 1) {
        memcpy(pkt + 16, fc12, 12);
        {
            const u16 *name = (const u16 *)FUN_020c0788();
            int i;
            for (i = 0; i < 9; i++) {
                *(u16 *)(pkt + 28 + i * 2) = name[i];
            }
            *(u16 *)(pkt + 46) = name[9];
        }
        {
            const u8 *save = (const u8 *)FUN_020870c4(FUN_02086e3c());
            int i;
            pkt[48] = save[0];
            pkt[49] = save[1];
            for (i = 0; i < 7; i++) {
                *(u16 *)(pkt + 50 + i * 2) = *(const u16 *)(save + 2 + i * 2);
            }
        }
    }
    FUN_020bce3c(pkt);
}

/* 0x020b2f48: Broadcast cat=10 sub=0 player visual/equipment snapshot on entering City */
void FUN_020b2f48(void) {
    u8 pkt[52];
    u8 *base = FUN_020a0ce8();
    u8 *ch = base + 236;
    memset(pkt, 0, sizeof(pkt));
    pkt[0] = 13; /* 52 bytes / 4 */
    pkt[1] = 0;
    pkt[2] = 10; /* cat 10 */
    pkt[3] = 0;  /* sub 0 */
    *(u32 *)(pkt + 4)  = *(u32 *)(ch + 144);
    *(u32 *)(pkt + 8)  = *(u32 *)(ch + 148);
    *(s32 *)(pkt + 12) = (s32)(*(s16 *)(ch + 142));
    *(u32 *)(pkt + 16) = (u32)(*(u8 *)(ch + 160));
    *(u32 *)(pkt + 20) = *(u32 *)(ch + 0);
    *(u32 *)(pkt + 24) = (u32)(*(u16 *)(ch + 126) & 0x7fffu);
    *(u32 *)(pkt + 28) = (u32)(*(u16 *)(ch + 128) & 0x7fffu);
    *(u32 *)(pkt + 32) = (u32)(*(u16 *)(ch + 134) & 0x7fffu);
    *(u32 *)(pkt + 36) = (u32)(*(u16 *)(ch + 136) & 0x7fffu);
    *(u32 *)(pkt + 40) = (u32)(*(u16 *)(ch + 140) & 0x7fffu);
    *(u32 *)(pkt + 44) = FUN_020a1368(FUN_020a0ce8() + 36);
    *(u32 *)(pkt + 48) = (u32)(*(u8 *)(ch + 153));
    FUN_020bce3c(pkt);
}

/* 0x020dd7ec: Clear bit 0 of header[32] and compute CRC32 over first 60 bytes into [60] */
void FUN_020dd7ec(u8 *buf) {
    u32 tbl[256];
    *(u32 *)(buf + 32) &= ~1u;
    FUN_0205fdd8(tbl, 0xedb88320u);
    *(u32 *)(buf + 60) = FUN_0205fea4(tbl, buf, 60u);
}

/* ---- ov013 Multi-Play Lobby Page Factories & Helpers ---- */

/* 0x0211eaec: Create page with mode=1 (88 bytes) */
void *FUN_overlay_13__0211eaec(void) {
    void *p = FUN_020ba894(88u);
    if (p) return FUN_overlay_13__0211eb5c(p, 1);
    return (void *)0;
}

/* 0x0211eb00: Create page with mode=0 (88 bytes) */
void *FUN_overlay_13__0211eb00(void) {
    void *p = FUN_020ba894(88u);
    if (p) return FUN_overlay_13__0211eb5c(p, 0);
    return (void *)0;
}

/* 0x0211eb14: Create room-list page (320 bytes) */
void *FUN_overlay_13__0211eb14(void) {
    void *p = FUN_020ba894(320u);
    if (p) return FUN_overlay_13__0211e640(p);
    return (void *)0;
}

/* 0x0211f04c: Trigger transition fade with clamped fade_type */
void FUN_overlay_13__0211f04c(u8 *ui, s32 dir, s32 type) {
    if (type >= 0 && type < 3) {
        *(s32 *)(ui + 16) = type;
    }
    FUN_020c2d94(*(s32 *)(ui + 16), dir, 2);
}

/* 0x0211f064: Returns 1 if UI sub_state accepts input (0 or 4) */
s32 FUN_overlay_13__0211f064(u8 *ui) {
    s16 s = *(s16 *)(ui + 8);
    return (s == 0 || s == 4) ? 1 : 0;
}

/* ---- Host-driven Multi-Play Lobby / Direct Friend Join hooks ---- */
static s32 g_ov013_pending_action = 0;    /* 1=Host, 2=Scan, 3=DirectJoin, 4=Back */
static s32 g_ov013_direct_join_auto = 0;  /* Auto-select room 0 once armed direct-join room arrives */

s32 psz_port_lobby_action(s32 action) {
    u8 *st = DAT_overlay_13__0211fac0;
    if (action < 1 || action > 4) return 0;
    if (*(s32 *)(st + 12) != 0) return 0;
    if (FUN_overlay_13__0211f064(st + 44) == 0) return 0;
    g_ov013_pending_action = action;
    return 1;
}

/* 0x0211f078: Reset Multi-Play lobby state back to top-level Form/Join choice */
void FUN_overlay_13__0211f078(void) {
    g_ov013_pending_action = 0;
    g_ov013_direct_join_auto = 0;
    FUN_0207331c();
    *(s32 *)(DAT_overlay_13__0211fac0 + 12) = 0;
    *(s32 *)(DAT_overlay_13__0211fac0 + 20) = 0;
    *(s32 *)(DAT_overlay_13__0211fac0 + 32) = -1;
    FUN_02084bc4(DAT_0211a51c);
}

/* 0x0211f150: Test bit in 256-bit progress flag bitset */
s32 FUN_overlay_13__0211f150(const u32 *bitset, s32 bit) {
    if (bit < 0 || bit >= 256) return 0;
    return (bitset[bit >> 5] & (1u << (bit & 31))) ? 1 : 0;
}

/* 0x0211f09c: Register local player's unlock bitmask before starting Multi-Play session */
void FUN_overlay_13__0211f09c(void) {
    u8 player[100];
    FUN_020c0c58();
    FUN_020c4434(player);
    FUN_020c4434(player + 16);
    if (FUN_020870e8(FUN_02086e3c(), player) != 0) {
        u8 *save = (u8 *)FUN_020870c4(FUN_02086e3c());
        u32 mask = 0;
        if (FUN_overlay_13__0211f150((const u32 *)(save + 0xd4c), 52)) mask |= 1u;
        if (*(s32 *)(save + 0xd30) > 0) mask |= 2u;
        if (FUN_overlay_13__0211f150((const u32 *)(save + 0xd4c), 41)) mask |= 4u;
        if (FUN_overlay_13__0211f150((const u32 *)(save + 0xd4c), 42)) mask |= 8u;
        {
            void *mgr = FUN_02086e3c();
            s32 a1 = FUN_020b07b0(FUN_02086e3c());
            s32 a2 = FUN_020b08a0(mgr);
            FUN_02085f0c(player, a1, a2, &mask, 0);
        }
    }
}

/* 0x0211f2d4: GameState[4] (ov013 Multi-Play Lobby) Exit */
void FUN_overlay_13__0211f2d4(void) {
    s32 next_gs = *(s32 *)(DAT_overlay_13__0211fac0 + 32);
    if (next_gs == 1) {
        FUN_02073328();
        FUN_020b2f48();
        FUN_0200d0e4(0);
    } else if (next_gs == 3) {
        DAT_0211a208[0] = 2;
        FUN_020730a8();
    } else if (next_gs == 6) {
        FUN_020730a8();
    }
    FUN_overlay_13__0211effc(DAT_overlay_13__0211fac0 + 12);
    FUN_020907f8();
    FUN_02093b74();
    FUN_020afe88(DAT_0211a9c4);
    FUN_0204f2d4();
    FUN_020876f4();
    FUN_0203e70c();
    if (DAT_02108c84) {
        FUN_02033be0(DAT_02108c84);
    }
    FUN_020c1988(0);
    FUN_02090bd4();
}

/* Helper to invoke deleting destructor (vtable[5]) on ov013 page objects */
typedef s32  (*PageBtnFn)(void *self, void *cmd);
typedef s32  (*PageDirFn)(void *self, void *cmd, s32 dir);
typedef void (*PageTickFn)(void *self, void *cmd);
typedef void (*PageDtorFn)(void *self);

static void ov013_destroy_page(u8 *st) {
    void *page = *(void **)(st + 48);
    if (page) {
        void **vtbl = *(void ***)page;
        PageDtorFn dtor = (PageDtorFn)vtbl[5];
        dtor(page);
        *(void **)(st + 48) = (void *)0;
    }
}

/* 0x0211f36c: GameState[4] (ov013 Multi-Play Lobby) Update */
void FUN_overlay_13__0211f36c(void) {
    u8 *st = DAT_overlay_13__0211fac0;
    u32 cmd[2];
    {
        void *e = FUN_0204f3b8();
        FUN_0204f3d4(e);
    }
    FUN_0208772c();
    FUN_02088634();

    cmd[0] = *(u32 *)(DAT_overlay_13__0211fa08 + 8);
    cmd[1] = *(u32 *)(DAT_overlay_13__0211fa08 + 12);

    if (*(void **)(st + 48) != (void *)0) {
        if (FUN_overlay_13__0211f064(st + 44) != 0) {
            void *page = *(void **)(st + 48);
            void **vtbl = *(void ***)page;
            if (g_ov013_pending_action != 0 && *(s32 *)(st + 12) == 0) {
                s32 act = g_ov013_pending_action;
                g_ov013_pending_action = 0;
                if (act == 1 || act == 2 || act == 3) {
                    *(s32 *)(st + 16) = (act == 1) ? 0 : 1;
                    g_ov013_direct_join_auto = (act == 3) ? 1 : 0;
                    ((PageBtnFn)vtbl[0])(page, cmd);
                    FUN_020c193c(0, 0, 0, 0, -1);
                    *(s32 *)(st + 36) = 1;
                } else if (act == 4) {
                    ((PageBtnFn)vtbl[1])(page, cmd);
                    FUN_020c193c(0, 1, 0, 0, -1);
                    *(s32 *)(st + 40) = 1;
                }
            } else if (g_ov013_direct_join_auto != 0 && *(s32 *)(st + 12) == 2 && FUN_020bb0bc() >= 1) {
                g_ov013_direct_join_auto = 0;
                *(s32 *)(st + 20) = 0;
                ((PageBtnFn)vtbl[0])(page, cmd);
                FUN_020c193c(0, 0, 0, 0, -1);
                *(s32 *)(st + 36) = 1;
            } else if (FUN_020bbf6c(1u) != 0) {
                if (((PageBtnFn)vtbl[0])(page, cmd) != 0) {
                    FUN_020c193c(0, 0, 0, 0, -1);
                    *(s32 *)(st + 36) = 1;
                }
            } else if (FUN_020bbf6c(2u) != 0) {
                if (((PageBtnFn)vtbl[1])(page, cmd) != 0) {
                    FUN_020c193c(0, 1, 0, 0, -1);
                    *(s32 *)(st + 40) = 1;
                }
            } else if (FUN_020bbf94(64u) != 0) {
                if (((PageDirFn)vtbl[2])(page, cmd, 0) != 0) {
                    FUN_020c193c(0, 2, 0, 0, -1);
                }
            } else if (FUN_020bbf94(128u) != 0) {
                if (((PageDirFn)vtbl[2])(page, cmd, 1) != 0) {
                    FUN_020c193c(0, 2, 0, 0, -1);
                }
            } else if (FUN_020bbf94(32u) != 0) {
                if (((PageDirFn)vtbl[2])(page, cmd, 2) != 0) {
                    FUN_020c193c(0, 2, 0, 0, -1);
                }
            } else if (FUN_020bbf94(16u) != 0) {
                if (((PageDirFn)vtbl[2])(page, cmd, 3) != 0) {
                    FUN_020c193c(0, 2, 0, 0, -1);
                }
            }
        }
        {
            void *page = *(void **)(st + 48);
            void **vtbl = *(void ***)page;
            ((PageTickFn)vtbl[3])(page, cmd);
        }
        if (FUN_overlay_13__0211f064(st + 44) != 0) {
            FUN_020b2234(st + 52, cmd);
        }
    }

    {
        void *a = FUN_020a4448();
        if (a) FUN_020a48d4(a);
    }

    switch (*(s16 *)(st + 52)) {
        case 2:
            if (FUN_020c2e38() == 0) {
                *(s16 *)(st + 52) = 3;
            }
            break;
        case 3:
            FUN_020b2234(st + 52, DAT_overlay_13__0211fa08 + 8);
            break;
        case 4:
            *(s32 *)(st + 44) = (s32)(*(s16 *)(st + 54));
            ov013_destroy_page(st);
            *(void **)(st + 48) = FUN_overlay_13__0211eb40(*(s32 *)(st + 44), *(void **)(st + 56));
            break;
        case 5:
        case 6:
        case 7: {
            s16 c0 = *(s16 *)cmd;
            if (c0 >= 5 && c0 <= 7) {
                FUN_overlay_13__0211f04c(st + 44, 2, c0 - 5);
            }
            if (FUN_020c2e38() == 0) {
                *(s32 *)(st + 44) = (s32)(*(s16 *)(st + 54));
                ov013_destroy_page(st);
                *(void **)(st + 48) = FUN_overlay_13__0211eb40(*(s32 *)(st + 44), *(void **)(st + 56));
                *(s16 *)(st + 52) = 2;
                FUN_020c2d94(*(s32 *)(st + 60), 1, 2);
            }
            break;
        }
        case 8:
        case 9:
        case 10: {
            s16 c0 = *(s16 *)cmd;
            if (c0 >= 8 && c0 <= 10) {
                FUN_overlay_13__0211f04c(st + 44, 2, c0 - 8);
            }
            if (FUN_020c2e38() == 0) {
                if (*(void **)(st + 48) != (void *)0) {
                    ov013_destroy_page(st);
                } else {
                    *(s32 *)(st + 44) = (s32)(*(s16 *)(st + 54));
                    *(void **)(st + 48) = FUN_overlay_13__0211eb40(*(s32 *)(st + 44), *(void **)(st + 56));
                    *(s16 *)(st + 52) = 2;
                    FUN_020c2d94(*(s32 *)(st + 60), 1, 2);
                }
            }
            break;
        }
        default:
            break;
    }

    if (*(s32 *)(st + 32) == -1) {
        switch (*(s32 *)(st + 12)) {
            case 0: /* Select Form Party (mode 0) or Join Party (mode 1) */
                if (*(s32 *)(st + 36) != 0) {
                    s32 mode = *(s32 *)(st + 16);
                    if (mode == 0) {
                        if (FUN_02073278(1, 0, 0) == 1) {
                            *(s32 *)(st + 12) = 1;
                            FUN_02084bd8(DAT_0211a51c, 1);
                            FUN_02084bd0(DAT_0211a51c, 1);
                            FUN_02084be0(DAT_0211a51c, 0);
                        }
                    } else if (mode == 1) {
                        if (FUN_02073278(2, 0, 0) == 1) {
                            *(s32 *)(st + 24) = 0;
                            *(s32 *)(st + 12) = 2;
                            FUN_02084bd8(DAT_0211a51c, 1);
                            FUN_02084bd0(DAT_0211a51c, 1);
                            FUN_02084be0(DAT_0211a51c, 0);
                        }
                    }
                } else if (*(s32 *)(st + 40) != 0) {
                    *(s32 *)(st + 32) = 3;
                }
                break;

            case 1: /* Hosting room: wait for >= 2 players & A confirm */
                if (*(s32 *)(st + 40) != 0) {
                    if (FUN_02073278(3, 0, 0) == 1) {
                        FUN_overlay_13__0211f078();
                    }
                } else if (FUN_0207315c() >= 2 && *(s32 *)(st + 36) != 0) {
                    if (FUN_02073278(4, 0, 0) == 1) {
                        FUN_020c193c(0, 6, 0, 0, -1);
                        FUN_overlay_13__0211f09c();
                        FUN_020732c4(1);
                        *(s32 *)(st + 28) = 0;
                        *(s32 *)(st + 12) = 4;
                    }
                }
                break;

            case 2: /* Scanning rooms: select room with A */
                if (*(s32 *)(st + 40) != 0) {
                    if (FUN_02073278(3, 0, 0) == 1) {
                        FUN_overlay_13__0211f078();
                    }
                } else if (FUN_020bb0bc() >= 1) {
                    s32 t = *(s32 *)(st + 24) + 1;
                    *(s32 *)(st + 24) = t;
                    if (t >= 900) {
                        *(s32 *)(st + 24) = 0;
                        FUN_020bb128();
                    } else if (*(s32 *)(st + 36) != 0) {
                        if (FUN_020bb0ec(*(s32 *)(st + 20)) == 1) {
                            *(s32 *)(st + 12) = 3;
                        }
                    }
                } else {
                    *(s32 *)(st + 24) = 0;
                }
                break;

            case 3: /* Client joined room: wait for Host ready signal */
                if (FUN_02073120() == 0) {
                    *(s32 *)(st + 12) = 5;
                } else if (*(s32 *)(st + 40) != 0) {
                    if (FUN_02073278(3, 0, 0) == 1) {
                        FUN_overlay_13__0211f078();
                    }
                } else {
                    s32 rs = FUN_02073310();
                    if (rs == 1 || rs == 2) {
                        FUN_020c193c(0, 6, 0, 0, -1);
                        FUN_overlay_13__0211f09c();
                        *(s32 *)(st + 28) = 0;
                        *(s32 *)(st + 12) = 4;
                    }
                }
                break;

            case 4: /* Party locked: Host confirms departure -> 30-frame countdown -> City */
                if (FUN_02073310() == 2) {
                    s32 t = *(s32 *)(st + 28);
                    if (t < 30) {
                        t++;
                        *(s32 *)(st + 28) = t;
                    }
                    if (*(s32 *)(st + 28) >= 30) {
                        *(s32 *)(st + 32) = 1;
                    }
                } else if (*(s32 *)(st + 16) == 0) {
                    if (*(s32 *)(st + 40) != 0) {
                        if (FUN_02073278(3, 0, 0) == 1) {
                            FUN_overlay_13__0211f078();
                        }
                    } else if (FUN_0207315c() >= 2 && *(s32 *)(st + 36) != 0) {
                        FUN_020732c4(2);
                    }
                } else if (*(s32 *)(st + 16) == 1) {
                    if (FUN_02073120() == 0) {
                        *(s32 *)(st + 12) = 5;
                    } else if (FUN_02073218(0) == 0) {
                        if (FUN_02073278(3, 0, 0) == 1) {
                            *(s32 *)(st + 12) = 5;
                        }
                    }
                }
                break;

            case 5: /* Disconnect / error notice */
                if (*(s32 *)(st + 36) != 0) {
                    if (FUN_02073278(3, 0, 0) == 1) {
                        FUN_overlay_13__0211f078();
                    }
                }
                break;

            default:
                break;
        }

        *(s32 *)(st + 36) = 0;
        *(s32 *)(st + 40) = 0;
        if (*(s32 *)(st + 32) != -1) {
            FUN_020c2d94(0, 0, 0);
        }
    } else {
        if (FUN_020c2e14(0) != 0) {
            FUN_0200d3a4(FUN_0200d16c(), *(s32 *)(st + 32), 0);
            FUN_overlay_13__0211f01c(st + 44);
        }
    }
}
