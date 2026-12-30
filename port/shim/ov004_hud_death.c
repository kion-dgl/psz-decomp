/* Native port implementations for ov004 HUD[7]: Death / Return to City Menu
 * (0x02127594..0x02127ad8).
 *
 * Implements all 12 functions in the range:
 *   0x02127594 (Enter), 0x02127610 (Update), 0x02127640 (Exit),
 *   0x02127688 (ctor),  0x0212769c (dtor),   0x02127720 (init),
 *   0x02127754 (tick),  0x0212790c (textboxes), 0x02127984 (prompt),
 *   0x021279c8 (yes/no), 0x02127a4c (input), 0x02127aa0 (cursor).
 */
typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

extern u8 g_ov004_mem[];
extern u8 g_arm9_mem[];

#define OV4_PTR(addr)  (g_ov004_mem + ((u32)(addr) - 0x0211e640u))
#define OV4_U32(addr)  (*(u32 *)OV4_PTR(addr))
#define OV4_S32(addr)  (*(s32 *)OV4_PTR(addr))
#define OV4_PV(addr)   (*(void **)OV4_PTR(addr))

#define ARM9_PTR(addr) (g_arm9_mem + ((u32)(addr) - 0x02000000u))
#define ARM9_PV(addr)  (*(void **)ARM9_PTR(addr))

typedef struct {
    u16 h[4];
    s32 xy[2];
} DeathDrawCmd;

/* ARM9 external callees (signatures verified against src/arm9/, port/shim/,
 * and port/build/w2c/psz_game-impl.h) */
extern int         FUN_02033400(void *, u32);
extern int         FUN_0203ae60(void *);
extern void       *FUN_0205e0c4(void);
extern void        FUN_0206557c(u32, void *, u32);
extern void        FUN_02071d0c(void *);
extern void       *FUN_02072af0(void);
extern int         FUN_02072c20(void *, int, int);
extern void       *FUN_02077930(void);
extern u32         FUN_02077d98(void *);
extern void       *FUN_02077e34(void *, u32, u32, u32);
extern int         FUN_02084bf8(const void *);
extern const void *FUN_0208efa8(void *, u32, int, int);
extern void       *FUN_0208f068(void);
extern void        FUN_020a8e54(u32);
extern void       *FUN_020ba894(u32);
extern void        FUN_020ba8ac(void *);
extern int         FUN_020bbf6c(u32);
extern void        FUN_020c193c(u32, u32, int, u32, int);
extern void       *FUN_020c1fc8(void);
extern s32         FUN_020c2438(void *, const void *, const void *, u32);
extern int         FUN_020c2608(void *, s32);
extern void        FUN_020c2624(void *, s32 *);
extern void       *FUN_020c2b50(void *);
extern void       *FUN_020c2b68(void *);
extern void        FUN_020c2b84(void *, const void *, u32, u32, u32);
extern void        FUN_020c2c4c(void *);
extern int         FUN_020c2c80(void *);
extern int         FUN_020c2d94(int, int, int);
extern int         FUN_020c2e38(void);
extern void        FUN_020c32b4(const void *, s32);
extern void       *FUN_020c3564(void *);
extern void        FUN_020c35ac(void *, int);
extern void        FUN_020c35d4(void *, const void *);
extern void        FUN_020c3788(void *, const void *, int, int, u32);
extern void        FUN_020c38f0(void *, u32);

/* Existing banked src/ov004/ callees */
extern void        FUN_overlay_4__0212b904(int);
extern void        FUN_overlay_4__0212b934(void);
extern void        FUN_overlay_4__0212b958(void);

/* Forward declarations for functions defined in this file */
void  FUN_overlay_4__02127594(void);
void  FUN_overlay_4__02127610(void);
void  FUN_overlay_4__02127640(void);
void *FUN_overlay_4__02127688(u8 *self);
void *FUN_overlay_4__0212769c(u8 *self);
void  FUN_overlay_4__02127720(u8 *self);
void  FUN_overlay_4__02127754(u8 *self);
void  FUN_overlay_4__0212790c(u8 *self);
void  FUN_overlay_4__02127984(u8 *self);
void  FUN_overlay_4__021279c8(u8 *self);
void  FUN_overlay_4__02127a4c(u8 *self);
void  FUN_overlay_4__02127aa0(u8 *self);

/* ============================================================================
 * 0x02127594: HUD[7] Death / Return to City Menu Enter
 * ============================================================================ */
void FUN_overlay_4__02127594(void) {
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
    if (!OV4_PV(0x02197ee4u)) {
        void *p = FUN_020ba894(4u);
        if (p) {
            p = FUN_020c2b50(p);
        }
        OV4_PV(0x02197ee4u) = p;
    }
    if (OV4_PV(0x02197ee4u)) {
        FUN_020c2c4c(OV4_PV(0x02197ee4u));
    }
    {
        u16 cur = (u16)(*(volatile u16 *)0x0400100eu & 0x43u);
        *(volatile u16 *)0x0400100eu = (u16)(cur | 0x1014u);
    }
    if (OV4_PV(0x02197ee4u)) {
        FUN_020c2c4c(OV4_PV(0x02197ee4u));
        FUN_020c2b84(OV4_PV(0x02197ee4u), OV4_PTR(0x0212e970u), 7u, 3u, 5u);
    }
    OV4_U32(0x02197ee0u) = 0u;
    if (!OV4_PV(0x02197edcu)) {
        void *p = FUN_020ba894(0x1cu);
        if (p) {
            p = FUN_overlay_4__02127688((u8 *)p);
        }
        OV4_PV(0x02197edcu) = p;
    }
}

/* ============================================================================
 * 0x02127610: HUD[7] Death / Return to City Menu Update
 * ============================================================================ */
void FUN_overlay_4__02127610(void) {
    if (OV4_U32(0x02197ee0u) == 0u) {
        if (FUN_020c2c80(OV4_PV(0x02197ee4u)) == 0) {
            return;
        }
        OV4_U32(0x02197ee0u) = 1u;
        FUN_overlay_4__02127720((u8 *)OV4_PV(0x02197edcu));
    }
    FUN_overlay_4__02127754((u8 *)OV4_PV(0x02197edcu));
}

/* ============================================================================
 * 0x02127640: HUD[7] Death / Return to City Menu Exit
 * ============================================================================ */
void FUN_overlay_4__02127640(void) {
    {
        void *ctrl = OV4_PV(0x02197edcu);
        if (ctrl) {
            FUN_overlay_4__0212769c((u8 *)ctrl);
            FUN_020ba8ac(ctrl);
            OV4_PV(0x02197edcu) = (void *)0;
        }
    }
    {
        void *bg = OV4_PV(0x02197ee4u);
        if (bg) {
            FUN_020c2c4c(bg);
            FUN_020c2b68(bg);
            FUN_020ba8ac(bg);
            OV4_PV(0x02197ee4u) = (void *)0;
        }
    }
    /* Clear Sub-BG1 text tilemap so death prompt text never bleeds over */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
}

/* ============================================================================
 * 0x02127688: Death Menu Controller Constructor (0x1c bytes)
 * ============================================================================ */
void *FUN_overlay_4__02127688(u8 *self) {
    *(void **)(self + 0x00) = (void *)0;
    *(void **)(self + 0x04) = (void *)0;
    *(s32  *)(self + 0x08) = -1;
    *(s32  *)(self + 0x0c) = -1;
    *(u32  *)(self + 0x10) = 0u;
    *(s32  *)(self + 0x14) = 0;
    *(u32  *)(self + 0x18) = 0u;
    return self;
}

/* ============================================================================
 * 0x0212769c: Death Menu Controller Destructor
 * ============================================================================ */
void *FUN_overlay_4__0212769c(u8 *self) {
    FUN_02077e34(FUN_02077930(), 0u, 0u, 0u);

    if ((*(u32 *)(self + 0x18) & 2u) != 0u) {
        FUN_020c38f0(*(void **)(self + 0x04), 0u);
    }
    if ((*(u32 *)(self + 0x18) & 1u) != 0u) {
        FUN_020c38f0(*(void **)(self + 0x00), 0u);
    }
    {
        void *tb = *(void **)(self + 0x04);
        if (tb) {
            void (**vt)(void *) = *(void (***)(void *))tb;
            if (vt && vt[1]) {
                vt[1](tb);
            }
            *(void **)(self + 0x04) = (void *)0;
        }
    }
    {
        void *tb = *(void **)(self + 0x00);
        if (tb) {
            void (**vt)(void *) = *(void (***)(void *))tb;
            if (vt && vt[1]) {
                vt[1](tb);
            }
            *(void **)(self + 0x00) = (void *)0;
        }
    }

    FUN_020c2624(FUN_020c1fc8(), (s32 *)(self + 0x08));
    FUN_020c2624(FUN_020c1fc8(), (s32 *)(self + 0x0c));

    if (FUN_02084bf8(ARM9_PTR(0x0211a51cu)) != 0) {
        FUN_overlay_4__0212b934();
    }
    return self;
}

/* ============================================================================
 * 0x02127720: Death Menu Controller Init (allocate textboxes & initial prompt)
 * ============================================================================ */
void FUN_overlay_4__02127720(u8 *self) {
    {
        void *p = FUN_020ba894(0x3cu);
        if (p) {
            p = FUN_020c3564(p);
        }
        *(void **)(self + 0x00) = p;
    }
    {
        void *p = FUN_020ba894(0x3cu);
        if (p) {
            p = FUN_020c3564(p);
        }
        *(void **)(self + 0x04) = p;
    }
    FUN_overlay_4__0212790c(self);
    FUN_overlay_4__02127984(self);
}

/* ============================================================================
 * 0x02127754: Death Menu Controller Main Update
 * ============================================================================ */
void FUN_overlay_4__02127754(u8 *self) {
    if (*(s32 *)(self + 0x0c) == -1 && *(s32 *)(self + 0x08) != -1) {
        *(s32 *)(self + 0x0c) = FUN_020c2438(
            FUN_020c1fc8(), OV4_PTR(0x0212e988u), OV4_PTR(0x0212e9a0u), 2u);
        if (FUN_02084bf8(ARM9_PTR(0x0211a51cu)) != 0) {
            FUN_overlay_4__0212b904(*(s32 *)(self + 0x0c));
        }
    }
    if (*(s32 *)(self + 0x08) == -1) {
        *(s32 *)(self + 0x08) = FUN_020c2438(
            FUN_020c1fc8(), OV4_PTR(0x0212e9b4u), OV4_PTR(0x0212e9ccu), 2u);
    }

    if (*(u32 *)(self + 0x10) != 3u) {
        void *pl = ARM9_PV(0x02108d04u);
        if (pl && FUN_0203ae60(pl) == 0) {
            if (FUN_02072c20(FUN_02072af0(), 0, 1) != 0) {
                *(u32 *)(self + 0x10) = 3u;
            }
        }
    }

    switch (*(u32 *)(self + 0x10)) {
    case 0u:
        if (FUN_020c2608(FUN_020c1fc8(), *(s32 *)(self + 0x08)) != 0 &&
            FUN_020c2608(FUN_020c1fc8(), *(s32 *)(self + 0x0c)) != 0) {
            FUN_020c2d94(2, 1, 0);
            *(u32 *)(self + 0x10) = 1u;
            FUN_overlay_4__02127984(self);
        }
        break;
    case 1u:
        if (FUN_020c2e38() == 0 && FUN_020bbf6c(1u) != 0) {
            FUN_020c193c(0u, 0u, 0, 0u, -1);
            FUN_overlay_4__021279c8(self);
        }
        break;
    case 2u:
        FUN_overlay_4__02127a4c(self);
        FUN_overlay_4__02127aa0(self);
        {
            void *pl = ARM9_PV(0x02108d04u);
            if (pl &&
                (*(u32 *)(self + 0x18) & 0x10u) == 0u &&
                FUN_0203ae60(pl) != 0 &&
                FUN_020bbf6c(1u) != 0) {
                FUN_020c193c(0u, 0u, 0, 0u, -1);
                if (*(s32 *)(self + 0x14) == 0) {
                    *(u32 *)(self + 0x18) |= 0x10u;
                    FUN_02033400(ARM9_PV(0x02108c68u), 9u);
                    FUN_02072c20(FUN_02072af0(), 0, 1);
                    FUN_020a8e54(3u);
                    *(u32 *)(self + 0x10) = 3u;
                } else {
                    *(u32 *)(self + 0x10) = 0u;
                }
            }
        }
        break;
    default:
        break;
    }

    if (FUN_02084bf8(ARM9_PTR(0x0211a51cu)) != 0 && *(u32 *)(self + 0x10) != 3u) {
        FUN_overlay_4__0212b958();
    }

    if (*(u32 *)(self + 0x10) == 2u) {
        DeathDrawCmd cmd;
        FUN_02071d0c(&cmd);
        cmd.h[0] = 3u;
        cmd.xy[0] = 0x00012000;
        cmd.xy[1] = 0x0016e000;
        FUN_020c32b4(&cmd, *(s32 *)(self + 0x08));
    }
}

/* ============================================================================
 * 0x0212790c: Configure Primary & Secondary Textboxes
 * ============================================================================ */
void FUN_overlay_4__0212790c(u8 *self) {
    if (*(void **)(self + 0x00)) {
        u32 desc[8];
        int i;
        FUN_020c35ac(*(void **)(self + 0x00), 1);
        for (i = 0; i < 8; i++) {
            desc[i] = ((const u32 *)OV4_PTR(0x0212de8cu))[i];
        }
        FUN_020c35d4(*(void **)(self + 0x00), desc);
        FUN_020c38f0(*(void **)(self + 0x00), 0u);
        *(u32 *)(self + 0x18) |= 1u;
    }
    if (*(void **)(self + 0x04)) {
        u32 desc[8];
        int i;
        FUN_020c35ac(*(void **)(self + 0x04), 1);
        for (i = 0; i < 8; i++) {
            desc[i] = ((const u32 *)OV4_PTR(0x0212deacu))[i];
        }
        FUN_020c35d4(*(void **)(self + 0x04), desc);
        FUN_020c38f0(*(void **)(self + 0x04), 0u);
        *(u32 *)(self + 0x18) |= 2u;
    }
}

/* ============================================================================
 * 0x02127984: Show Initial Death Message
 * ============================================================================ */
void FUN_overlay_4__02127984(u8 *self) {
    void *msg_tbl;
    FUN_020c38f0(*(void **)(self + 0x00), 0u);
    FUN_020c38f0(*(void **)(self + 0x04), 0u);
    msg_tbl = FUN_0208f068();
    if (msg_tbl) {
        u32 lang = FUN_02077d98(FUN_02077930());
        const void *text = FUN_0208efa8(msg_tbl, lang, 0, 0x1e);
        FUN_020c3788(*(void **)(self + 0x00), text, 0, 6, 2u);
    }
}

/* ============================================================================
 * 0x021279c8: Show Return-to-City Yes/No Choice Menu
 * ============================================================================ */
void FUN_overlay_4__021279c8(u8 *self) {
    void *msg_tbl;
    FUN_020c38f0(*(void **)(self + 0x00), 0u);
    FUN_020c38f0(*(void **)(self + 0x04), 0u);
    msg_tbl = FUN_0208f068();
    if (msg_tbl) {
        u32 lang = FUN_02077d98(FUN_02077930());
        const void *text;
        text = FUN_0208efa8(msg_tbl, lang, 0, 0x1f);
        FUN_020c3788(*(void **)(self + 0x00), text, 0, 0, 2u);
        text = FUN_0208efa8(msg_tbl, lang, 0, 0x0e);
        FUN_020c3788(*(void **)(self + 0x04), text, 0x32, 0, 2u);
        text = FUN_0208efa8(msg_tbl, lang, 0, 0x0f);
        FUN_020c3788(*(void **)(self + 0x04), text, 0x32, 0x0d, 2u);
        *(u32 *)(self + 0x10) = 2u;
    }
}

/* ============================================================================
 * 0x02127a4c: Handle Up/Down Cursor Input
 * ============================================================================ */
void FUN_overlay_4__02127a4c(u8 *self) {
    if (FUN_020bbf6c(0x40u) != 0) {
        if (*(s32 *)(self + 0x14) != 0) {
            *(s32 *)(self + 0x14) = 0;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
        }
    } else if (FUN_020bbf6c(0x80u) != 0) {
        if (*(s32 *)(self + 0x14) == 0) {
            *(s32 *)(self + 0x14) = 1;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
        }
    }
}

/* ============================================================================
 * 0x02127aa0: Draw Yes/No Selection Cursor Sprite
 * ============================================================================ */
void FUN_overlay_4__02127aa0(u8 *self) {
    DeathDrawCmd cmd;
    s32 y;
    FUN_02071d0c(&cmd);
    cmd.h[0] = 1u;
    cmd.xy[0] = 0x00030000;
    y = *(s32 *)(self + 0x14) * 13 + 0x123;
    cmd.xy[1] = (s32)((u32)y << 12);
    FUN_020c32b4(&cmd, *(s32 *)(self + 0x08));
}

/* ============================================================================
 * Single-Screen Port Query Helper for HUD[7] Death / Return-to-City Dialog
 * ============================================================================ */
static void death_decode_text(char *dst, int cap, const void *raw) {
    const u8 *s = (const u8 *)raw;
    int oi = 0;
    if (!dst || cap <= 0) return;
    if (!s) { dst[0] = '\0'; return; }
    while (*s && oi < cap - 1) {
        u8 c = *s++;
        if (c == '\r') continue;
        if (c == '\n') {
            dst[oi++] = '\n';
        } else if (c >= 0x20u && c <= 0x7eu) {
            dst[oi++] = (char)c;
        } else if (c == 0x81u && *s) {
            u8 c2 = *s++;
            if (c2 == 0x40u) dst[oi++] = ' ';
            else if (c2 == 0x42u) dst[oi++] = '.';
            else if (c2 == 0x41u || c2 == 0x43u) dst[oi++] = ',';
            else if (c2 == 0x46u) dst[oi++] = ':';
            else if (c2 == 0x48u) dst[oi++] = '?';
            else if (c2 == 0x49u) dst[oi++] = '!';
            else if (c2 == 0x5bu || c2 == 0x5cu || c2 == 0x7cu) dst[oi++] = '-';
            else if (c2 == 0x66u || c2 == 0x67u) dst[oi++] = '\'';
            else if (c2 == 0x68u) dst[oi++] = '"';
            else if (c2 == 0x69u || c2 == 0x6au) dst[oi++] = '(';
            else if (c2 == 0x6bu) dst[oi++] = ')';
        } else if (c == 0x82u && *s) {
            u8 c2 = *s++;
            if (c2 >= 0x4fu && c2 <= 0x58u) dst[oi++] = (char)('0' + (c2 - 0x4fu));
            else if (c2 >= 0x60u && c2 <= 0x79u) dst[oi++] = (char)('A' + (c2 - 0x60u));
            else if (c2 >= 0x81u && c2 <= 0x9au) dst[oi++] = (char)('a' + (c2 - 0x81u));
        } else if (c >= 0x80u && *s) {
            s++;
        }
    }
    while (oi > 0 && (dst[oi - 1] == ' ' || dst[oi - 1] == '\n')) oi--;
    dst[oi] = '\0';
}

void psz_ov4_query_death_ui(s32 *out_state, s32 *out_cursor,
                            char *out_msg, int msg_cap,
                            char *out_choices, int ch_cap) {
    u8 *ctrl = (u8 *)OV4_PV(0x02197edcu);
    s32 st = ctrl ? (s32)(*(u32 *)(ctrl + 0x10)) : 0;
    s32 cur = ctrl ? *(s32 *)(ctrl + 0x14) : 0;
    void *msg_tbl = FUN_0208f068();
    u32 lang = FUN_02077d98(FUN_02077930());

    if (out_state) *out_state = st;
    if (out_cursor) *out_cursor = cur;
    if (out_msg && msg_cap > 0) out_msg[0] = '\0';
    if (out_choices && ch_cap > 0) out_choices[0] = '\0';

    if (st == 2) {
        if (msg_tbl && out_msg && msg_cap > 0) {
            death_decode_text(out_msg, msg_cap, FUN_0208efa8(msg_tbl, lang, 0, 0x1f));
        }
        if (out_msg && msg_cap > 0 && !out_msg[0]) {
            const char *fb = "Return to the city?";
            int i = 0;
            while (fb[i] && i < msg_cap - 1) { out_msg[i] = fb[i]; i++; }
            out_msg[i] = '\0';
        }
        if (out_choices && ch_cap > 0) {
            char c0[64], c1[64];
            c0[0] = '\0'; c1[0] = '\0';
            if (msg_tbl) {
                death_decode_text(c0, (int)sizeof(c0), FUN_0208efa8(msg_tbl, lang, 0, 0x0e));
                death_decode_text(c1, (int)sizeof(c1), FUN_0208efa8(msg_tbl, lang, 0, 0x0f));
            }
            if (!c0[0]) { c0[0] = 'Y'; c0[1] = 'e'; c0[2] = 's'; c0[3] = '\0'; }
            if (!c1[0]) { c1[0] = 'N'; c1[1] = 'o'; c1[2] = '\0'; }
            int oi = 0, j = 0;
            while (c0[j] && oi < ch_cap - 2) out_choices[oi++] = c0[j++];
            if (oi < ch_cap - 1) out_choices[oi++] = '\n';
            j = 0;
            while (c1[j] && oi < ch_cap - 1) out_choices[oi++] = c1[j++];
            out_choices[oi] = '\0';
        }
    } else {
        if (msg_tbl && out_msg && msg_cap > 0) {
            death_decode_text(out_msg, msg_cap, FUN_0208efa8(msg_tbl, lang, 0, 0x1e));
        }
        if (out_msg && msg_cap > 0 && !out_msg[0]) {
            const char *fb = "You have fallen!";
            int i = 0;
            while (fb[i] && i < msg_cap - 1) { out_msg[i] = fb[i]; i++; }
            out_msg[i] = '\0';
        }
    }
}
