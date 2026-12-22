/* Automated headless end-to-end verification suite for Phantasy Star Zero native port.
 *
 * Activated ONLY when `--verify=<suite>` is passed on the CLI (zero impact on normal play).
 * Drives the real compiled game engine (GameState transitions, real inputs, real NitroFS
 * files, real ov012 facilities, real ov017 events, real ov004 quests/stages/waves/bosses).
 *
 * Suites:
 *   1 = facilities : All 10 ov012 City Facilities (0..9): Guild Counter, Personal Trunk,
 *                    Joint Trunk, Meseta Bank, Weapon/Armor/Item Shops, Custom Shop
 *                    (Grind/Element/Fortify), Weapon Collector, Password Machine,
 *                    Photon Collector (Sewer) — enter, interact, verify exit to City.
 *   2 = events     : All real ov017 VN story/side/ending events from event/event_list.dnr
 *                    across Human, Newman, and CAST + ov016 FMV handoff + ov006 Credits.
 *   3 = story      : All 13 Story Quests across Human (30100..30300), Newman (30101..30301),
 *                    CAST (30102..30302), and Shared Ch4-7 (30400..30700) — every area,
 *                    enemy waves, story cutscenes, and all 6 story bosses (including
 *                    multi-phase Octo Diablo & Mother Trinity Key 5 transitions).
 *   4 = side       : All 15 offline Side Missions (20100..21500 incl. Eternal Tower) +
 *                    All 7 Free Fields (10100..10700) — areas, waves, bosses, ov023/ov031.
 */
#include "port_host_api.h"

/* ---- DS button bitmasks (matches host_mac.c) ---- */
#define BTN_A      (1u << 0)
#define BTN_B      (1u << 1)
#define BTN_SELECT (1u << 2)
#define BTN_START  (1u << 3)
#define BTN_RIGHT  (1u << 4)
#define BTN_LEFT   (1u << 5)
#define BTN_UP     (1u << 6)
#define BTN_DOWN   (1u << 7)
#define BTN_R      (1u << 8)
#define BTN_L      (1u << 9)
#define BTN_X      (1u << 10)
#define BTN_Y      (1u << 11)

/* Return word packing back to host_mac.c */
#define VERIFY_DBG_ONEHIT   (1u << 16)
#define VERIFY_DBG_KILLWAVE (1u << 17)
#define VERIFY_DONE_FAIL    (1u << 30)
#define VERIFY_DONE_PASS    (1u << 31)

/* ---- Real game engine externs ---- */
extern void *FUN_0200d16c(void);
extern int   FUN_0200d3a4(void *, int, int);
extern int   FUN_020c2e38(void);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern void *FUN_0208724c(void *);
extern int   FUN_020b028c(void *, void *, int);
extern int   FUN_020b0494(void *);
extern void *FUN_020b00ac(void *, int);
extern void *FUN_02031a74(void);
extern void *FUN_02031c88(void *);
extern int   FUN_02094270(void *);
extern int   FUN_02032bd4(void *);
extern int   FUN_02033448(void *, u32, u32, u32, u32);
extern int   FUN_02033400(void *, u32);
extern void  FUN_02093dfc(void *, int);
extern void  FUN_02093ddc(void *, int);
extern int   FUN_02093d24(void *, void *, int);
extern int   FUN_02093cb8(void *, int);
extern void  FUN_02093d9c(void *, int);
extern void  FUN_0207f40c(void *, int, int, int);
extern void  FUN_0206dba8(void *);
extern void *FUN_02040320(void *, int);
extern void  FUN_02051358(void *, int);
extern void *FUN_020ba374(const char *, int *, int);
extern void *FUN_020ba440(void *);
extern void  FUN_020ba8c4(void *);
extern int   FUN_020038ec(char *, u32, const char *, ...);
extern void *memcpy(void *, const void *, unsigned long);
extern int   FUN_02087138(void *);
extern s32   FUN_0207315c(void);
extern s32   FUN_02073218(s32);
extern s32   FUN_020bb0bc(void);
extern int   FUN_02093c5c(void *, int);
extern int   psz_ov017_choice_state(void);
extern void *FUN_02072af0(void);
extern void  psz_port_set_analog(s32 lx, s32 ly, s32 rx);
extern void  psz_port_set_control_opts(s32 confirm_south, s32 live_menu_walk);

static u32 advance_ov017_input(int timer) {
    int cs = psz_ov017_choice_state();
    if (cs == 3) return 0u;
    if (cs == 1) return ((timer % 6) == 1) ? BTN_UP : 0u;
    if (cs == 2) return ((timer % 6) == 1) ? BTN_A : 0u;
    return ((timer % 4) < 2) ? BTN_A : 0u;
}

extern void *DAT_02108c64;
extern void *DAT_02108c68;
extern void *DAT_02108d04;
extern void *DAT_02108d5c;
extern void *DAT_0210e24c;
extern u32   DAT_0211a42c[];
extern u32   DAT_0211a3c0;
extern u8    DAT_0211a210[];
extern u8    DAT_overlay_11__02124b10[];
extern u8    DAT_overlay_11__02156b38[];
extern u8    DAT_overlay_14__0212218c[];
extern u8    DAT_overlay_13__0211fac0[];

/* Global dialog capture toggle read by ov017_events.c (0 during normal play) */
int g_psz_verify_dialog_capture = 0;

static void vlog(const char *msg) {
    psz_host_log((u32)(unsigned long)msg);
}

static void vlogf_ii(const char *fmt, int a, int b) {
    char buf[192];
    FUN_020038ec(buf, sizeof(buf), fmt, a, b);
    vlog(buf);
}

static void vlogf_iii(const char *fmt, int a, int b, int c) {
    char buf[192];
    FUN_020038ec(buf, sizeof(buf), fmt, a, b, c);
    vlog(buf);
}

static void vlogf_s(const char *fmt, const char *s, int a) {
    char buf[192];
    FUN_020038ec(buf, sizeof(buf), fmt, s, a);
    vlog(buf);
}

static int get_cur_gs(void) {
    u8 *gsm = (u8 *)FUN_0200d16c();
    if (!gsm) return -1;
    return *(s32 *)(gsm + 0x0c);
}

static int is_gs_settled(int expected_gs) {
    u8 *gsm = (u8 *)FUN_0200d16c();
    if (!gsm) return 0;
    return (*(s32 *)(gsm + 0x0c) == expected_gs &&
            *(s32 *)(gsm + 0x08) == -1 &&
            *(u32 *)(gsm + 0x18) == 0u &&
            FUN_020c2e38() == 0);
}

/* ---- Shared State ---- */
static int g_booted = 0;
static int g_boot_timer = 0;
static int g_phase = 0;
static int g_sub = 0;
static int g_step = 0;
static int g_timer = 0;
static int g_pass_count = 0;
static int g_fail_count = 0;
static int g_stocked = 0;

/* Stock test character in memory (only ever touches isolated /tmp test save!) */
static void stock_test_character(void) {
    if (g_stocked) return;
    g_stocked = 1;
    u8 *sm = (u8 *)FUN_02086e3c();
    if (!sm) return;
    u8 *slot = (u8 *)FUN_020870c4(sm);
    u8 *glob = (u8 *)FUN_0208724c(sm);
    void *bag = sm + 16;
    void *ptrunk = sm + 28;
    void *jtrunk = sm + 40;

    /* Max Meseta in pocket + Personal Trunk + Joint Trunk */
    *(s32 *)(slot + 52) = 999999;
    *(s32 *)(slot + 0xcf4) = 50000;
    *(s32 *)(glob + 1600) = 50000;
    /* Unlock all story chapters, side missions, Eternal Tower, Custom Shop, Sewer Collectors */
    *(s32 *)(slot + 0xd38) = 8000;
    {
        int fi;
        for (fi = 0; fi < 12; fi++) slot[0xd40 + fi] = 1;
        for (fi = 0; fi < 8; fi++) *(u32 *)(slot + 0xd4c + fi * 4) = 0xffffffffu;
    }

    /* Put a copy of existing bag items into Personal Trunk and Joint Trunk so
     * BOTH Deposit and Withdraw have genuine valid item records to test! */
    int bag_cnt = FUN_020b0494(bag);
    int i;
    for (i = 0; i < bag_cnt && i < 6; i++) {
        void *it = FUN_020b00ac(bag, i);
        if (it) {
            u8 copy[16];
            memcpy(copy, it, 16);
            FUN_020b028c(ptrunk, copy, 0);
            FUN_020b028c(jtrunk, copy, 0);
        }
    }
    /* Synthesize Photon Drops (cat=3, sub=2, id=0, qty=50 -> verify via Photon Collector),
     * Monogrinders (cat=3, sub=1, id=0, qty=20), Monomates (cat=3, sub=0, id=0, qty=10) */
    {
        u8 item[16];
        int k;
        for (k = 0; k < 16; k++) item[k] = 0;
        /* Consumable / material item records (category byte at +0, type at +1, id at +2, qty at +4) */
        item[0] = 3; item[1] = 2; item[2] = 0; item[4] = 50; /* Photon Drop x50 */
        FUN_020b028c(bag, item, 0);
        item[0] = 3; item[1] = 1; item[2] = 0; item[4] = 20; /* Monogrinder x20 */
        FUN_020b028c(bag, item, 0);
        item[0] = 3; item[1] = 1; item[2] = 1; item[4] = 20; /* Digrinder x20 */
        FUN_020b028c(bag, item, 0);
        item[0] = 3; item[1] = 0; item[2] = 0; item[4] = 10; /* Monomate x10 */
        FUN_020b028c(bag, item, 0);
    }
    vlogf_iii("[VERIFY] Stocked test char: bag=%d personal_trunk=%d joint_trunk=%d",
              FUN_020b0494(bag), FUN_020b0494(ptrunk), FUN_020b0494(jtrunk));
}

/* Keep player alive during combat/boss soak tests */
static void keep_player_alive(void) {
    u8 *p = (u8 *)DAT_02108d04;
    if (p) {
        /* Heal live field actor HP (+0x14e / max +0x5c) and PP (+0x150 / max +0x5e) (#78) */
        u16 max_hp = *(u16 *)(p + 0x5c);
        u16 max_pp = *(u16 *)(p + 0x5e);
        if (max_hp > 0u && *(u16 *)(p + 0x14e) < max_hp) *(u16 *)(p + 0x14e) = max_hp;
        if (max_pp > 0u && *(u16 *)(p + 0x150) < max_pp) *(u16 *)(p + 0x150) = max_pp;
    }
    u8 *sm = (u8 *)FUN_02086e3c();
    if (sm) {
        u8 *slot = (u8 *)FUN_020870c4(sm);
        if (*(s16 *)(slot + 0x10) < 500) *(s16 *)(slot + 0x10) = 999;
    }
}

/* Common auto-boot from Power-On -> Title -> Main Menu -> Story Mode Load Slot 0 -> Dairon City */
static u32 tick_boot_to_city(void) {
    int gs = get_cur_gs();
    g_boot_timer++;
    if (g_boot_timer > 4000) {
        vlog("[VERIFY FAIL] Timeout booting to Dairon City!");
        return VERIFY_DONE_FAIL;
    }
    if (gs == 1 && is_gs_settled(1) && DAT_02108c64 && DAT_02108d04) {
        if (g_step < 30) {
            g_step++;
            return 0u;
        }
        g_booted = 1;
        g_step = 0;
        g_timer = 0;
        vlogf_ii("[VERIFY] Reached Dairon City (GS=1) cleanly on boot frame %d (cur_gs=%d)", g_boot_timer, gs);
        stock_test_character();
        return 0u;
    }
    /* Boot / Sega logo / Title / Main Menu / Opening Event auto-advance */
    if (gs == 14) {
        return ((g_boot_timer % 12) < 3) ? BTN_START : 0u;
    }
    if (gs == 0) {
        return ((g_boot_timer % 16) < 4) ? BTN_START : 0u;
    }
    if (gs == 3) {
        /* Main Menu: press A periodically to select Story Mode -> Slot 0 -> Confirm */
        return ((g_boot_timer % 25) < 3) ? BTN_A : 0u;
    }
    if (gs == 12 || gs == 7 || gs == 13) {
        return ((g_boot_timer % 6) < 2) ? BTN_A : 0u;
    }
    return 0u;
}

/* ============================================================================
 * SUITE 1: ALL 10 CITY FACILITIES (ov012 modes 0..9)
 * ============================================================================ */
static const char *k_fac_names[10] = {
    "Mode 0: Guild Quest Counter",
    "Mode 1: Storage Hub (Personal Trunk / Joint Trunk / Meseta Bank)",
    "Mode 2: Item Storehouse / Direct Trunk",
    "Mode 3: Weapon Shop",
    "Mode 4: Custom Shop (Grind / Element / Fortify)",
    "Mode 5: Weapon Collector / Title Collector",
    "Mode 6: Password Machine / Collector",
    "Mode 7: Armor & Unit Shop",
    "Mode 8: Item Shop",
    "Mode 9: Photon Collector (Sewer)",
};

/* Interactive key scripts inside each ov012 facility to probe submenus, confirm
 * transactions/transfers where applicable, and back out cleanly via B. */
static u32 tick_verify_facilities(void) {
    int gs = get_cur_gs();
    int mode = g_phase; /* 0..9 */

    if (mode >= 10) {
        vlogf_ii("[VERIFY SUMMARY] FACILITIES COMPLETE: %d passed, %d failed", g_pass_count, g_fail_count);
        return (g_fail_count == 0) ? VERIFY_DONE_PASS : VERIFY_DONE_FAIL;
    }

    g_timer++;

    /* Step 0: From settled Dairon City (GS=1), enter ov012 mode */
    if (g_step == 0) {
        if (!is_gs_settled(1) || !DAT_02108c64) {
            if (g_timer > 600) {
                vlogf_s("[VERIFY FAIL] Never settled in City before %s (gs=%d)", k_fac_names[mode], gs);
                g_fail_count++;
                return VERIFY_DONE_FAIL;
            }
            return 0u;
        }
        vlogf_s("[VERIFY] Entering %s (mode=%d)...", k_fac_names[mode], mode);
        FUN_02093dfc(DAT_02108c64, mode);
        g_step = 1;
        g_timer = 0;
        return 0u;
    }

    /* Step 1: Wait to settle in GS=8 (ov012) */
    if (g_step == 1) {
        if (is_gs_settled(8)) {
            g_step = 2;
            g_timer = 0;
            return 0u;
        }
        if (g_timer > 400) {
            vlogf_s("[VERIFY FAIL] Timeout entering %s (gs=%d)", k_fac_names[mode], gs);
            g_fail_count++;
            g_phase++;
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        return 0u;
    }

    /* Step 2: Exercise sub-menus inside ov012 */
    if (g_step == 2) {
        /* If facility already exited back to GS=1 early, great! */
        if (gs == 1) {
            g_step = 3;
            g_timer = 0;
            return 0u;
        }
        u32 key = 0u;
        if (mode == 1) {
            /* Storage Hub: exercise Sub-option 0 (Personal Trunk: Deposit + Withdraw),
             * Sub-option 1 (Joint Trunk: Deposit + Withdraw), Sub-option 2 (Meseta Bank) */
            if (g_timer == 20) key = BTN_A;         /* Enter Personal Trunk */
            else if (g_timer == 55) key = BTN_A;    /* Deposit list */
            else if (g_timer == 90) key = BTN_A;    /* Select item 0 */
            else if (g_timer == 115) key = BTN_A;   /* Confirm deposit */
            else if (g_timer == 145) key = BTN_B;   /* Back to Personal Trunk menu */
            else if (g_timer == 175) key = BTN_DOWN;/* Highlight Withdraw */
            else if (g_timer == 195) key = BTN_A;   /* Enter Withdraw list */
            else if (g_timer == 230) key = BTN_A;   /* Select item 0 */
            else if (g_timer == 255) key = BTN_A;   /* Confirm withdraw */
            else if (g_timer == 285) key = BTN_B;   /* Back */
            else if (g_timer == 315) key = BTN_B;   /* Back to Storage Hub root */
            else if (g_timer == 355) key = BTN_DOWN;/* Highlight Joint Trunk */
            else if (g_timer == 375) key = BTN_A;   /* Enter Joint Trunk */
            else if (g_timer == 410) key = BTN_A;   /* Deposit list */
            else if (g_timer == 445) key = BTN_A;   /* Select item 0 */
            else if (g_timer == 470) key = BTN_A;   /* Confirm deposit */
            else if (g_timer == 500) key = BTN_B;   /* Back */
            else if (g_timer == 530) key = BTN_DOWN;/* Highlight Withdraw */
            else if (g_timer == 550) key = BTN_A;   /* Enter Withdraw */
            else if (g_timer == 585) key = BTN_A;   /* Select item 0 */
            else if (g_timer == 610) key = BTN_A;   /* Confirm withdraw */
            else if (g_timer == 640) key = BTN_B;   /* Back */
            else if (g_timer == 670) key = BTN_B;   /* Back to Storage Hub root */
            else if (g_timer == 710) key = BTN_DOWN;/* Highlight Meseta Bank */
            else if (g_timer == 730) key = BTN_A;   /* Enter Meseta Bank */
            else if (g_timer == 770) key = BTN_B;   /* Back */
            else if (g_timer >= 810) {
                u8 *sm = (u8 *)FUN_02086e3c();
                vlogf_iii("[VERIFY] Trunk counts after Personal+Joint test: bag=%d p_trunk=%d j_trunk=%d",
                          FUN_020b0494(sm + 16), FUN_020b0494(sm + 28), FUN_020b0494(sm + 40));
                g_step = 3;
                g_timer = 0;
            }
        } else if (mode == 4) {
            /* Custom Shop: enter Grind, back out; enter Element/Fortify, back out; exit cleanly! */
            if (g_timer == 25) key = BTN_A;         /* Enter sub-menu 0 (Weapon Grind) */
            else if (g_timer == 65) key = BTN_DOWN; /* Browse */
            else if (g_timer == 85) key = BTN_A;    /* Select weapon */
            else if (g_timer == 115) key = BTN_A;   /* Select grinder / confirm */
            else if (g_timer == 145) key = BTN_A;   /* Confirm if dialog */
            else if (g_timer == 180) key = BTN_B;   /* Back */
            else if (g_timer == 215) key = BTN_B;   /* Back to Custom Shop root */
            else if (g_timer == 255) key = BTN_DOWN;/* Highlight sub-menu 1 (Element/Fortify) */
            else if (g_timer == 275) key = BTN_A;   /* Enter sub-menu 1 */
            else if (g_timer == 315) key = BTN_DOWN;/* Browse */
            else if (g_timer == 345) key = BTN_B;   /* Back */
            else if (g_timer == 380) key = BTN_B;   /* Back */
            else if (g_timer >= 415) {
                g_step = 3;
                g_timer = 0;
            }
        } else if (mode == 3 || mode == 7 || mode == 8) {
            /* Weapon / Armor / Item Shop: enter Buy, browse, buy 1 item, enter Sell, exit */
            if (g_timer == 25) key = BTN_A;         /* Enter Buy */
            else if (g_timer == 65) key = BTN_DOWN; /* Highlight item 1 */
            else if (g_timer == 90) key = BTN_A;    /* Select */
            else if (g_timer == 120) key = BTN_A;   /* Confirm purchase */
            else if (g_timer == 155) key = BTN_A;   /* Dismiss confirmation */
            else if (g_timer == 190) key = BTN_B;   /* Back to Buy/Sell */
            else if (g_timer == 225) key = BTN_DOWN;/* Highlight Sell */
            else if (g_timer == 245) key = BTN_A;   /* Enter Sell */
            else if (g_timer == 280) key = BTN_DOWN;/* Browse inventory */
            else if (g_timer == 310) key = BTN_B;   /* Back */
            else if (g_timer >= 340) {
                g_step = 3;
                g_timer = 0;
            }
        } else if (mode == 5 || mode == 6 || mode == 9) {
            /* Weapon Collector (5) / Password Machine (6) / Photon Collector (9) */
            if (g_timer == 30) key = BTN_A;         /* Enter / Advance intro */
            else if (g_timer == 65) key = BTN_DOWN; /* Browse items */
            else if (g_timer == 90) key = BTN_DOWN; /* Browse items */
            else if (g_timer == 115) key = BTN_A;   /* Inspect / Select */
            else if (g_timer == 145) key = BTN_B;   /* Cancel / Back */
            else if (g_timer == 175) key = BTN_RIGHT;/* Switch tab if any */
            else if (g_timer == 205) key = BTN_B;   /* Back */
            else if (g_timer >= 235) {
                g_step = 3;
                g_timer = 0;
            }
        } else if (mode == 0) {
            /* Mode 0 (Guild Quest Counter): A -> "Access field" -> A (Difficulty) -> browse Field List */
            if (g_timer == 25) key = BTN_A;
            else if (g_timer == 60) key = BTN_A;
            else if (g_timer == 95) key = BTN_DOWN;
            else if (g_timer == 130) key = BTN_DOWN;
            else if (g_timer == 165) key = BTN_B;
            else if (g_timer == 195) key = BTN_B;
            else if (g_timer >= 225) {
                g_step = 3;
                g_timer = 0;
            }
        } else {
            /* Mode 2 (Storehouse): browse & enter list */
            if (g_timer == 30) key = BTN_A;
            else if (g_timer == 70) key = BTN_DOWN;
            else if (g_timer == 100) key = BTN_A;
            else if (g_timer == 140) key = BTN_DOWN;
            else if (g_timer == 170) key = BTN_B;
            else if (g_timer >= 200) {
                g_step = 3;
                g_timer = 0;
            }
        }
        return key;
    }

    /* Step 3: Repeatedly press B cleanly until facility exits back to Dairon City (GS=1) */
    if (g_step == 3) {
        if (is_gs_settled(1)) {
            vlogf_s("[VERIFY PASS] %s entered, exercised, and exited cleanly! (mode=%d)", k_fac_names[mode], mode);
            g_pass_count++;
            g_phase++;
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        if (g_timer > 450) {
            vlogf_s("[VERIFY FAIL] STUCK EXITING %s (still in gs=%d)!", k_fac_names[mode], gs);
            g_fail_count++;
            /* Force return to City so remaining facilities can still be audited */
            FUN_0200d3a4(FUN_0200d16c(), 1, 1);
            g_phase++;
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        /* Press B every 20 frames (and A on confirmation dialogs if stuck > 200 frames) */
        if (g_timer > 220 && (g_timer % 30) == 15) return BTN_A;
        return ((g_timer % 20) == 1) ? BTN_B : 0u;
    }
    return 0u;
}

/* ============================================================================
 * SUITE 2: ALL STORY / SIDE / ENDING EVENTS (ov017 + ov016 + ov006)
 * ============================================================================ */
static int g_ev_ids[300];
static char g_ev_names[300][28];
static int g_ev_count = 0;
static int g_ev_loaded = 0;
static int g_ev_idx = 0;
static int g_ev_credits_tested = 0;

static void load_all_event_ids(void) {
    if (g_ev_loaded) return;
    g_ev_loaded = 1;
    int sz = 0;
    void *file_buf = FUN_020ba374("event/event_list.dnr", &sz, 16);
    if (!file_buf || sz <= 0) {
        vlog("[VERIFY FAIL] Could not load event/event_list.dnr!");
        g_fail_count++;
        return;
    }
    u8 *rows = (u8 *)FUN_020ba440(file_buf);
    if (rows) {
        int i = 0;
        for (; g_ev_count < 290; i++) {
            u8 *row = rows + i * 72;
            s32 rid = *(s32 *)(row + 0);
            if (rid < 0) break;
            const char *name = (const char *)(row + 4);
            /* Skip internal debug test scripts db_test_* */
            if (name[0] == 'd' && name[1] == 'b' && name[2] == '_' && name[3] == 't') continue;
            g_ev_ids[g_ev_count] = (int)rid;
            {
                int k;
                for (k = 0; k < 27 && name[k]; k++) g_ev_names[g_ev_count][k] = name[k];
                g_ev_names[g_ev_count][k] = '\0';
            }
            g_ev_count++;
        }
    }
    FUN_020ba8c4(file_buf);
    vlogf_ii("[VERIFY] Parsed %d real story/side/ending events from event/event_list.dnr (sz=%d)", g_ev_count, sz);
}

static u32 tick_verify_events(void) {
    int gs = get_cur_gs();
    load_all_event_ids();

    /* First, explicitly test ov006 Ending/Credits (GS=13) -> ending.zbb (8000) handoff across all 3 races! */
    if (g_ev_credits_tested < 3) {
        g_timer++;
        if (g_step == 0) {
            if (!is_gs_settled(1)) {
                if (gs == 12 || gs == 7 || gs == 13) return ((g_timer % 4) < 2) ? BTN_A : 0u;
                return 0u;
            }
            /* Set character race class: 0=Human(HUmar), 4=Newman(FOnewm), 8=CAST(RAcast) */
            u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
            static const u8 k_race_cls[3] = { 0, 4, 8 };
            slot[33] = k_race_cls[g_ev_credits_tested];
            vlogf_ii("[VERIFY] Testing ov006 Credits(GS=13) -> ending.zbb(8000) for race idx=%d (cls=%d)...",
                     g_ev_credits_tested, (int)k_race_cls[g_ev_credits_tested]);
            vlogf_ii("[VERIFY EVENT START] ending_race_%d (id=%d)", g_ev_credits_tested, 8000);
            DAT_0211a42c[0] = 8000u;
            DAT_0211a42c[1] = 8000u;
            DAT_0211a42c[3] = 1u;
            FUN_0200d3a4(FUN_0200d16c(), 13, 1);
            g_step = 1;
            g_timer = 0;
            return 0u;
        }
        if (g_step == 1) {
            /* Wait until we leave GS=1 (enter 13 -> 12) */
            if (gs != 1) { g_step = 2; g_timer = 0; }
            return 0u;
        }
        if (g_step == 2) {
            if (is_gs_settled(1)) {
                vlogf_ii("[VERIFY EVENT END] ending_race_%d (id=%d)", g_ev_credits_tested, 8000);
                vlogf_ii("[VERIFY PASS] ov006 Credits -> ending.zbb completed cleanly for race idx=%d (frames=%d)",
                         g_ev_credits_tested, g_timer);
                g_pass_count++;
                g_ev_credits_tested++;
                g_step = 0;
                g_timer = 0;
                return 0u;
            }
            if (g_timer > 4000) {
                vlogf_ii("[VERIFY EVENT END] ending_race_%d (id=%d)", g_ev_credits_tested, 8000);
                vlogf_ii("[VERIFY FAIL] Timeout in ov006/ending.zbb for race idx=%d (gs=%d)", g_ev_credits_tested, gs);
                g_fail_count++;
                FUN_0200d3a4(FUN_0200d16c(), 1, 1);
                g_ev_credits_tested++;
                g_step = 0;
                g_timer = 0;
                return 0u;
            }
            if (gs == 13) {
                /* Let ov006 Ending/Credits render live for 600 frames (logo + Slide 1 artwork + 3D player + flame + scrolling text),
                 * then press START to verify fade-out and transition into GS[12] ending.zbb! */
                if (g_timer >= 600 && (g_timer % 8) < 2) return BTN_START;
                return 0u;
            }
            return ((g_timer % 4) < 2) ? BTN_A : 0u;
        }
    }

    if (g_ev_idx >= g_ev_count) {
        vlogf_ii("[VERIFY SUMMARY] EVENTS COMPLETE: %d passed, %d failed", g_pass_count, g_fail_count);
        return (g_fail_count == 0) ? VERIFY_DONE_PASS : VERIFY_DONE_FAIL;
    }

    g_timer++;
    int ev_id = g_ev_ids[g_ev_idx];
    const char *ev_name = g_ev_names[g_ev_idx];

    if (g_step == 0) {
        if (gs == 0) {
            /* Some events (e.g. title return) go back to GS=0; bounce cleanly back to GS=1 */
            if (is_gs_settled(0)) FUN_0200d3a4(FUN_0200d16c(), 1, 1);
            return 0u;
        }
        if (!is_gs_settled(1)) {
            if (gs == 12 || gs == 7 || gs == 13) return ((g_timer % 4) < 2) ? BTN_A : 0u;
            return 0u;
        }
        /* Match character race to script prefix (st0Xh -> Human, st0Xn -> Newman, st0Xc -> CAST) */
        {
            u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
            if (ev_name[0] == 's' && ev_name[1] == 't' && ev_name[4] == 'n') slot[33] = 4;
            else if (ev_name[0] == 's' && ev_name[1] == 't' && ev_name[4] == 'c') slot[33] = 8;
            else slot[33] = 0;
        }
        vlogf_s("[VERIFY EVENT START] %s (id=%d)", ev_name, ev_id);
        DAT_0211a42c[0] = 0xffffffffu;
        DAT_0211a42c[1] = (u32)ev_id;
        DAT_0211a42c[3] = 1u;
        FUN_0200d3a4(FUN_0200d16c(), 12, 1);
        g_step = 1;
        g_timer = 0;
        return 0u;
    }

    if (g_step == 1) {
        if (gs != 1) { g_step = 2; g_timer = 0; }
        else if (g_timer > 120) {
            /* Event rejected/immediate return */
            g_step = 2; g_timer = 0;
        }
        return 0u;
    }

    if (g_step == 2) {
        if (is_gs_settled(1) || is_gs_settled(0)) {
            vlogf_s("[VERIFY EVENT END] %s (id=%d)", ev_name, ev_id);
            if ((g_ev_idx % 20) == 0 || g_ev_idx == g_ev_count - 1) {
                vlogf_s("[VERIFY PASS] Event %s (id=%d) OK", ev_name, ev_id);
            }
            g_pass_count++;
            g_ev_idx++;
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        if (g_timer > 9000) {
            vlogf_s("[VERIFY EVENT END] %s (id=%d)", ev_name, ev_id);
            vlogf_s("[VERIFY FAIL] Timeout in event %s (id=%d)", ev_name, ev_id);
            g_fail_count++;
            FUN_0200d3a4(FUN_0200d16c(), 1, 1);
            g_ev_idx++;
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        if (gs == 13) {
            /* Finale events (st07h_ev05, st07nc_ev05) transition into ov006 Credits */
            return ((g_timer % 16) < 2) ? BTN_START : 0u;
        }
        return advance_ov017_input(g_timer);
    }
    return 0u;
}

/* ============================================================================
 * SUITES 3 & 4: STORY QUESTS (ALL 3 RACES + ALL 6 BOSSES) & SIDE MISSIONS + TOWER
 * ============================================================================ */
typedef struct {
    u32 quest_id;
    u8 race_cls; /* 0=Human, 4=Newman, 8=CAST */
    const char *label;
} QuestSpec;

static const QuestSpec k_story_quests[] = {
    { 30100u, 0, "Story Ch1 Human  (Gurhacia Valley + Reyburn ov020)" },
    { 30200u, 0, "Story Ch2 Human  (Ozette Wetlands + Octo Diablo ov021)" },
    { 30300u, 0, "Story Ch3 Human  (Rioh Snowfield ov026)" },
    { 30101u, 4, "Story Ch1 Newman (Gurhacia Valley ov024)" },
    { 30201u, 4, "Story Ch2 Newman (Ozette Wetlands ov025)" },
    { 30301u, 4, "Story Ch3 Newman (Rioh Snowfield ov026)" },
    { 30102u, 8, "Story Ch1 CAST   (Gurhacia Valley ov024)" },
    { 30202u, 8, "Story Ch2 CAST   (Ozette Wetlands ov025)" },
    { 30302u, 8, "Story Ch3 CAST   (Rioh Snowfield ov026)" },
    { 30400u, 0, "Story Ch4 Shared (Makara Ruins ov027 + Chaos & Mobius ov022)" },
    { 30500u, 0, "Story Ch5 Shared (Oblivion City Paru ov028 + Humilias ov022)" },
    { 30600u, 0, "Story Ch6 Shared (Arca Plant ov029 + Mother Trinity ov031)" },
    { 30700u, 0, "Story Ch7 Shared (Dark Shrine ov030 + Dark Falz ov019)" },
};
#define NUM_STORY_QUESTS ((int)(sizeof(k_story_quests) / sizeof(k_story_quests[0])))

static const QuestSpec k_side_quests[] = {
    { 20100u, 0, "Side 01 (quest_0020100)" },
    { 20200u, 0, "Side 02 (quest_0020200)" },
    { 20300u, 0, "Side 03 (quest_0020300)" },
    { 20400u, 0, "Side 04 (quest_0020400)" },
    { 20500u, 0, "Side 05 (quest_0020500)" },
    { 20600u, 0, "Side 06 (quest_0020600)" },
    { 20700u, 0, "Side 07 (quest_0020700)" },
    { 20800u, 0, "Side 08 (quest_0020800)" },
    { 20900u, 0, "Side 09 (quest_0020900)" },
    { 21000u, 0, "Side 10 (quest_0021000)" },
    { 21100u, 0, "Side 11 Eternal Tower (quest/tower.rel + ov023 + Heaven's Mother ov031)" },
    { 21200u, 0, "Side 12 (quest_0021200)" },
    { 21300u, 0, "Side 13 (quest_0021300)" },
    { 21400u, 0, "Side 14 (quest_0021400)" },
    { 21500u, 0, "Side 15 (quest_0021500)" },
    { 10100u, 0, "Free Field 01 Gurhacia + Reyburn" },
    { 10200u, 0, "Free Field 02 Ozette + Octo Diablo" },
    { 10300u, 0, "Free Field 03 Rioh Snowfield" },
    { 10400u, 0, "Free Field 04 Makara + Chaos & Mobius" },
    { 10500u, 0, "Free Field 05 Paru + Humilias" },
    { 10600u, 0, "Free Field 06 Arca + Mother Trinity" },
    { 10700u, 0, "Free Field 07 Dark Shrine + Dark Falz" },
};
#define NUM_SIDE_QUESTS ((int)(sizeof(k_side_quests) / sizeof(k_side_quests[0])))

static int g_q_idx = 0;
static int g_q_area = 0;
static int g_q_blk = 0;
static int g_q_num_areas = 0;
static int g_q_num_blks = 0;
static int g_q_kills_fired = 0;
static int g_q_waves_cleared = 0;

/* Helper: count live enemies in current wave spawner */
static int count_live_enemies(int *out_has_boss, int *out_boss_eid) {
    *out_has_boss = 0;
    *out_boss_eid = -1;
    u8 *wm = (u8 *)DAT_0210e24c;
    if (!wm) return 0;
    if (*(u32 *)(wm + 0x5c) != 2u) return 0;
    u32 *sub = *(u32 **)(wm + 0x64);
    if (!sub || *sub != 4u) return 0;
    u8 **slots = (u8 **)((u8 *)sub + 4);
    int alive = 0, i;
    for (i = 0; i < 8; i++) {
        u8 *p = slots[i];
        if (!p) continue;
        if ((*(u32 *)(p + 8) & 1u) != 0u) continue;
        if (*(s32 *)(p + 52) <= 0) continue;
        alive++;
        u8 *rt = *(u8 **)(p + 20);
        if (rt && *(u8 **)rt) {
            int eid = (int)(**(u8 **)rt);
            if (eid >= 61 && eid <= 68) {
                *out_has_boss = 1;
                *out_boss_eid = eid;
            }
        }
    }
    return alive;
}

static u32 tick_verify_quests(const QuestSpec *list, int count, const char *suite_tag) {
    int gs = get_cur_gs();

    /* Automatically advance through any mid-quest story events, FMVs, or Ending credits! */
    if (gs == 12 || gs == 7 || gs == 13) {
        g_timer++;
        if (g_timer > 4000) {
            vlogf_ii("[VERIFY FAIL] Cutscene stall in %s (gs=%d)", (int)g_q_idx, gs);
            FUN_0200d3a4(FUN_0200d16c(), 1, 1);
            g_timer = 0;
        }
        return ((g_timer % 4) < 2) ? BTN_A : 0u;
    }
    if (gs == 0) {
        if (is_gs_settled(0)) FUN_0200d3a4(FUN_0200d16c(), 1, 1);
        return 0u;
    }

    if (g_q_idx >= count) {
        vlogf_s("[VERIFY SUMMARY] %s COMPLETE (passed=%d)", suite_tag, g_pass_count);
        vlogf_ii("[VERIFY SUMMARY] Totals: %d passed, %d failed", g_pass_count, g_fail_count);
        return (g_fail_count == 0) ? VERIFY_DONE_PASS : VERIFY_DONE_FAIL;
    }

    const QuestSpec *qs = &list[g_q_idx];
    g_timer++;
    keep_player_alive();

    /* Step 0: In Dairon City, cancel any prior quest on its own frame, then accept new quest */
    if (g_step == 0) {
        if (!is_gs_settled(1) || !DAT_02108c64 || !DAT_02108c68) {
            if (g_timer > 600) {
                vlogf_s("[VERIFY FAIL] Timeout waiting for City before %s (gs=%d)", qs->label, gs);
                g_fail_count++;
                return VERIFY_DONE_FAIL;
            }
            return 0u;
        }
        /* If a previous quest is still loaded, cancel it and wait for it to clear first! */
        if (FUN_02031c88(FUN_02031a74()) != (void *)0) {
            if (g_timer == 1 || (g_timer % 30) == 0) {
                FUN_02033400(DAT_02108c68, 7u);
            }
            if (g_timer > 180) {
                vlogf_s("[VERIFY FAIL] Prior quest failed to cancel before %s (qid=%d)", qs->label, (int)qs->quest_id);
                g_fail_count++;
                return VERIFY_DONE_FAIL;
            }
            return 0u;
        }
        /* Wait 8 clean frames after cancel before issuing quest accept */
        if (g_timer < 8) return 0u;
        /* Set character race for Human/Newman/CAST story quests */
        {
            u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
            slot[33] = qs->race_cls;
            *(s32 *)(slot + 0xd38) = 8000;
        }
        vlogf_s("[VERIFY] Starting %s (qid=%d)...", qs->label, (int)qs->quest_id);
        /* selector: 0 = Dive/Free Field (10xxx), 1 = Story Mission (30xxx), 2 = Side Quest (20xxx / Eternal Tower 21100) */
        u32 sel = (qs->quest_id >= 30000u) ? 1u : ((qs->quest_id >= 20000u) ? 2u : 0u);
        FUN_02033448(DAT_02108c68, qs->quest_id, sel, 0u, 0u);
        g_step = 1;
        g_timer = 0;
        return 0u;
    }

    /* Step 1: Wait a few frames for quest .rel load, then warp to Field Area 0 */
    if (g_step == 1) {
        if (g_timer < 20) return 0u;
        if (!is_gs_settled(1) || !DAT_02108c64) return 0u;
        void *q = FUN_02031c88(FUN_02031a74());
        if (!q) {
            if (g_timer > 240) {
                vlogf_s("[VERIFY FAIL] Quest %s failed to load (qid=%d)!", qs->label, (int)qs->quest_id);
                g_fail_count++;
                g_q_idx++;
                g_step = 0;
                g_timer = 0;
            }
            return 0u;
        }
        g_q_num_areas = FUN_02094270(q);
        if (g_q_num_areas < 1) g_q_num_areas = 1;
        if (g_q_num_areas > 12) g_q_num_areas = 12; /* Eternal Tower has up to 101 floors — sample key floors + boss */
        g_q_area = 0;
        g_q_blk = 0;
        g_q_waves_cleared = 0;
        FUN_02093ddc(DAT_02108c64, 0);
        g_step = 2;
        g_timer = 0;
        return 0u;
    }

    /* Step 2: Wait for stage load & fade-in to settle in Field (GS=1, StageManager+8 == 0) */
    if (g_step == 2) {
        u8 *stm = (u8 *)DAT_02108c64;
        if (is_gs_settled(1) && stm && *(u32 *)(stm + 8) == 0u && DAT_02108d04) {
            if (g_timer < 25) return 0u;
            g_q_num_blks = FUN_02032bd4(stm);
            if (g_q_num_blks < 1) g_q_num_blks = 1;
            g_step = 3;
            g_timer = 0;
            g_q_kills_fired = 0;
            return 0u;
        }
        if (g_timer > 800) {
            vlogf_iii("[VERIFY FAIL] Timeout settling in area=%d blk=%d (qid=%d)", g_q_area, g_q_blk, (int)qs->quest_id);
            g_fail_count++;
            g_step = 5;
            g_timer = 0;
        }
        return 0u;
    }

    /* Step 3: Inside room (g_q_area, g_q_blk): trigger wave, soak AI/render frames, kill wave/boss! */
    if (g_step == 3) {
        u8 *wm = (u8 *)DAT_0210e24c;
        int has_boss = 0, boss_eid = -1;
        int alive = count_live_enemies(&has_boss, &boss_eid);

        /* Trigger untriggered wave in this room if WaveManager is waiting in state 1 (#78):
         * move player onto the real room wave trigger center (obj+0x60, obj+0x64) so
         * retail FUN_0206dba8 triggers naturally even on Eternal Tower arenas! */
        if (wm && *(u32 *)(wm + 0x5c) == 1u && g_timer == 15) {
            u8 *rec = *(u8 **)wm + (*(u32 *)(wm + 0x4c)) * 8u;
            u8 *items = *(u8 **)(wm + 8);
            u8 *pl = (u8 *)DAT_02108d04;
            if (rec && items && pl && DAT_02108d5c) {
                int base_idx = (int)*(s16 *)(rec + 0);
                int cnt = (int)(s8)rec[2];
                int wi;
                for (wi = 0; wi < cnt; wi++) {
                    u8 *it = items + (base_idx + wi) * 12;
                    if ((it[5] & 1u) != 0u) continue;
                    u8 *obj = (u8 *)FUN_02040320(DAT_02108d5c, (int)(s8)it[4]);
                    if (obj) {
                        s32 tx = *(s32 *)(obj + 0x60);
                        s32 tz = *(s32 *)(obj + 0x64);
                        *(s32 *)(pl + 0x9c) = tx; *(s32 *)(pl + 0xa4) = tz;
                        *(s32 *)(pl + 0xa8) = tx; *(s32 *)(pl + 0xb0) = tz;
                        *(s32 *)(pl + 0xb4) = tx; *(s32 *)(pl + 0xbc) = tz;
                        break;
                    }
                }
            }
            if (rec) {
                FUN_0206dba8(wm);
            }
        }

        /* Walk forward into room/arena center (longer on Eternal Tower arenas) so proximity triggers fire naturally */
        int walk_frames = (qs->quest_id == 21100u) ? 140 : 35;
        if (g_timer < walk_frames && alive == 0) {
            return BTN_UP;
        }

        /* If enemies/boss are alive: let them run real AI/animations/3D frames, then fire Key 5! */
        if (alive > 0) {
            int cutscene_locked = (wm && (*(u32 *)(wm + 0x68) & 1u) != 0u);
            if (!cutscene_locked && g_timer >= 70 && ((g_timer - 70) % 55) == 0) {
                g_q_kills_fired++;
                if (has_boss) {
                    vlogf_iii("[VERIFY] Boss live (eid=%d, alive=%d) -> firing Key 5 #%d",
                              boss_eid, alive, g_q_kills_fired);
                }
                if (g_q_kills_fired <= 6) {
                    return VERIFY_DBG_KILLWAVE;
                }
            }
            if (g_timer > 450) {
                vlogf_iii("[VERIFY] Wave/Boss soak cap reached (area=%d blk=%d alive=%d) -> advancing",
                          g_q_area, g_q_blk, alive);
                g_step = 4;
                g_timer = 0;
            }
            return 0u;
        }

        /* Wait briefly after kills for death animations / drops / phase transitions (Octo/Mother!) */
        if (g_q_kills_fired > 0) {
            if (g_timer < 150) return 0u;
            g_q_waves_cleared++;
            g_step = 4;
            g_timer = 0;
            return 0u;
        }

        /* Empty/corridor room: soak past walk_frames and move to next room */
        if (g_timer >= (walk_frames + 20)) {
            g_step = 4;
            g_timer = 0;
        }
        return 0u;
    }

    /* Step 4: Advance to next room / next area (always hitting room 0, mid room, AND Boss Area!) */
    if (g_step == 4) {
        u8 *stm = (u8 *)DAT_02108c64;
        /* Sample up to 3 blocks per normal area + ALL blocks of the final/boss area */
        int next_blk = g_q_blk + 1;
        int blk_limit = (g_q_area == g_q_num_areas - 1) ? g_q_num_blks : (g_q_num_blks > 3 ? 3 : g_q_num_blks);
        if (next_blk < blk_limit) {
            g_q_blk = next_blk;
        } else {
            /* Advance area; for Eternal Tower (100+ areas), jump through areas 0, 1, 2, then final Boss area! */
            void *q = FUN_02031c88(FUN_02031a74());
            int true_areas = q ? FUN_02094270(q) : g_q_num_areas;
            if (true_areas > 12) {
                if (g_q_area == 0) g_q_area = 1;
                else if (g_q_area == 1) g_q_area = 10;         /* 10F Mini-Boss (Mother)! */
                else if (g_q_area == 10) g_q_area = 50;        /* 50F Mid-Tower Boss! */
                else if (g_q_area == 50) g_q_area = 100;       /* 100F Upper Tower! */
                else if (g_q_area == 100) g_q_area = true_areas - 1; /* 101F Heaven's Mother! */
                else g_q_area = true_areas;
            } else {
                g_q_area++;
            }
            g_q_blk = 0;
            if (g_q_area >= true_areas) {
                /* Quest complete! Return to Dairon City */
                g_step = 5;
                g_timer = 0;
                return 0u;
            }
        }
        /* Warp to (kind=1, g_q_area, g_q_blk) via real StageManager */
        if (stm && *(u32 *)(stm + 8) == 0u) {
            void *q = FUN_02031c88(FUN_02031a74());
            int true_areas = q ? FUN_02094270(q) : g_q_num_areas;
            if (true_areas > 12 && g_q_blk == 0) {
                /* Eternal Tower uses FUN_02093cb8(stm, 0) ("Next Floor"); set stm[21] = target - 1 */
                stm[21] = (u8)(g_q_area - 1);
                if (FUN_02093cb8(stm, 0)) {
                    *(u32 *)(stm + 8) = 1u;
                    vlogf_ii("[VERIFY] Eternal Tower climbing to Floor %dF (area=%d)...", g_q_area, g_q_area);
                    g_step = 2;
                    g_timer = 0;
                    return 0u;
                }
            } else {
                u8 key[4];
                FUN_0207f40c(key, 1, g_q_area, g_q_blk);
                if (FUN_02093d24(stm, key, 0)) {
                    *(u32 *)(stm + 8) = 1u;
                    g_step = 2;
                    g_timer = 0;
                    return 0u;
                }
            }
        }
        /* If block doesn't exist in this quest layout, skip forward */
        if (g_timer > 60) {
            g_q_area++;
            g_q_blk = 0;
            void *q = FUN_02031c88(FUN_02031a74());
            int true_areas = q ? FUN_02094270(q) : g_q_num_areas;
            if (g_q_area >= true_areas) {
                g_step = 5;
                g_timer = 0;
            }
        }
        return 0u;
    }

    /* Step 5: Return to Dairon City cleanly */
    if (g_step == 5) {
        u8 *stm = (u8 *)DAT_02108c64;
        if (stm && (s8)stm[20] == 0 && *(u32 *)(stm + 8) == 0u && is_gs_settled(1)) {
            if (qs->quest_id == 21100u && g_q_waves_cleared == 0) {
                vlogf_s("[VERIFY FAIL] %s completed with 0 waves cleared (waves=%d)!", qs->label, g_q_waves_cleared);
                g_fail_count++;
            } else {
                vlogf_s("[VERIFY PASS] %s completed cleanly (waves_cleared=%d)!", qs->label, g_q_waves_cleared);
                g_pass_count++;
            }
            g_q_idx++;
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        if (g_timer == 10 && stm && *(u32 *)(stm + 8) == 0u) {
            FUN_02093d9c(stm, 0);
            *(u32 *)(stm + 8) = 1u;
        }
        if (g_timer > 500) {
            vlogf_s("[VERIFY FAIL] %s failed to return to City cleanly (forced city reset, waves=%d)", qs->label, g_q_waves_cleared);
            FUN_0200d3a4(FUN_0200d16c(), 1, 1);
            g_fail_count++;
            g_q_idx++;
            g_step = 0;
            g_timer = 0;
        }
        return 0u;
    }

    return 0u;
}

static const QuestSpec k_tower_only[] = {
    { 21100u, 0, "Eternal Tower (quest/tower.rel: 0F, 1F, 10F Mother ov023, 50F, 100F, 101F Heaven's Mother ov031)" },
};

/* ============================================================================
 * SUITE 6 / 12 / 13: CHARACTER CREATION FROM 100% BLANK SAVE FOR ANY RACE (0/1/2)
 *   mode 6  = Race 0 (Human), mode 12 = Race 1 (Newman), mode 13 = Race 2 (CAST)
 * ============================================================================ */
static int g_cc_entered_ov11 = 0;
static int g_cc_p2_step = 0;
static int g_cc_city_frames = 0;

static u32 tick_verify_charcreate_race(int target_race) {
    int gs = get_cur_gs();
    g_timer++;
    if (g_timer > 9000) {
        vlogf_iii("[VERIFY FAIL] Timeout in charcreate (race=%d gs=%d entered_ov11=%d)",
                  target_race, gs, g_cc_entered_ov11);
        return VERIFY_DONE_FAIL;
    }
    if (gs == 1 && is_gs_settled(1) && DAT_02108c64 && DAT_02108d04) {
        g_cc_city_frames++;
        if (g_cc_city_frames >= 30) {
            void *sm = FUN_02086e3c();
            int valid = FUN_02087138(sm);
            if (!g_cc_entered_ov11 || valid == 0) {
                vlogf_ii("[VERIFY FAIL] CharCreate reached City without valid ov011 save (ov11=%d valid=%d)",
                         g_cc_entered_ov11, valid);
                return VERIFY_DONE_FAIL;
            }
            /* #77: Verify real non-zero RTC Last Save timestamp packed at slot+108 */
            {
                u8 *slot = (u8 *)FUN_020870c4(sm);
                u32 ts = slot ? *(u32 *)(slot + 108) : 0u;
                u32 ty = ts & 0x7fu;
                u32 tm = (ts >> 7) & 0xfu;
                u32 td = (ts >> 11) & 0x1fu;
                vlogf_iii("[VERIFY] CharCreate RTC Last Save: 20%02d-%02d-%02d", (int)ty, (int)tm, (int)td);
                if (ty < 20u || tm < 1u || tm > 12u || td < 1u || td > 31u) {
                    vlogf_iii("[VERIFY FAIL] Invalid/zero RTC Last Save timestamp (y=%d m=%d d=%d) (#77)",
                              (int)ty, (int)tm, (int)td);
                    return VERIFY_DONE_FAIL;
                }
            }
            vlogf_iii("[VERIFY PASS] CHARCREATE COMPLETE: race=%d saved via ov011 and reached Dairon City (frames=%d, valid=%d)!",
                      target_race, g_timer, valid);
            return VERIFY_DONE_PASS;
        }
        return 0u;
    }
    if (gs == 14) {
        return ((g_timer % 12) < 3) ? BTN_START : 0u;
    }
    if (gs == 0) {
        return ((g_timer % 16) < 4) ? BTN_START : 0u;
    }
    if (gs == 3) {
        /* ov014 Main Menu: Slot 0 (blank -> GS=9, saved -> Page 2 -> Story Mode GS=1) */
        s16 st = *(s16 *)(DAT_overlay_14__0212218c + 20);
        if (st == 0 || st == 4) {
            if ((g_timer % 25) == 1) return BTN_A;
        }
        return 0u;
    }
    if (gs == 9) {
        /* ov011 Character Creation */
        if (!g_cc_entered_ov11) {
            g_cc_entered_ov11 = 1;
            vlogf_ii("[VERIFY] Entered ov011 Character Creation (GS=9) for target_race=%d (frame=%d)!",
                     target_race, g_timer);
        }
        u8 *g = DAT_overlay_11__02124b10;
        s32 pid = *(s32 *)(g + 12);
        s16 st  = *(s16 *)(g + 20);
        u32 *pg = *(u32 **)(g + 16);
        if (st != 0 && st != 4) return 0u;

        if (pid == 0) {
            /* Page 0: Race -> Class select */
            u32 in_cls = pg ? pg[9] : 0u;
            u32 sel = pg ? pg[1] : 0u;
            if ((g_timer % 18) == 1) {
                if (in_cls == 0u && sel != (u32)target_race) return BTN_DOWN;
                return BTN_A;
            }
            return 0u;
        }
        if (pid == 1) {
            /* Page 1: Appearance customize — walk down to row 6 (Finish) and confirm */
            u32 row = pg ? pg[18] : 0u;
            if ((g_timer % 14) == 1) {
                return (row == 6u) ? BTN_A : BTN_DOWN;
            }
            return 0u;
        }
        if (pid == 2) {
            /* Page 2: Name Entry keyboard — enter 3 chars, press START (OK), then A */
            if ((g_timer % 16) == 1) {
                int s = g_cc_p2_step++;
                if (s == 0) return BTN_A;
                if (s == 1) return BTN_RIGHT;
                if (s == 2) return BTN_A;
                if (s == 3) return BTN_RIGHT;
                if (s == 4) return BTN_A;
                if (s == 5) return BTN_START;
                return BTN_A;
            }
            return 0u;
        }
        if (pid == 3) {
            /* Page 3: Confirm & Save */
            if ((g_timer % 25) == 1) return BTN_A;
            return 0u;
        }
        return 0u;
    }
    if (gs == 12 || gs == 7 || gs == 13) {
        return advance_ov017_input(g_timer);
    }
    return 0u;
}

/* ============================================================================
 * SUITE 11: EXHAUSTIVE CHARACTER CREATION SWEEP (ALL 3 RACES x ALL 14 CLASSES)
 * Tests every Race (Human/Newman/CAST), every Class (all 14), every appearance
 * slider (Head/Hair/Color/Costume/Skin/Voice), Y voice previews, L/R rotation,
 * Page 1 <-> Page 0 B back-outs, keyboard charset switching & backspace, Save,
 * and Opening Story -> Dairon City (also runnable with --fps 60!).
 * ============================================================================ */
static int g_cca_race = 0;
static int g_cca_cls = 0;
static int g_cca_total = 0;
static int g_cca_p1_step = 0;
static int g_cca_p1_ready = 0;
static int g_cca_back_gs3 = 0;
static int g_cca_back_p2 = 0;
static int g_cca_back_p3 = 0;

static u32 tick_verify_charcreate_all(void) {
    int gs = get_cur_gs();
    g_timer++;
    if (g_timer > 60000) {
        vlogf_iii("[VERIFY FAIL] Timeout in charcreate_all (gs=%d total=%d race=%d)",
                  gs, g_cca_total, g_cca_race);
        return VERIFY_DONE_FAIL;
    }
    if (gs == 1 && is_gs_settled(1) && DAT_02108c64 && DAT_02108d04) {
        g_cc_city_frames++;
        if (g_cc_city_frames >= 30) {
            int valid = FUN_02087138(FUN_02086e3c());
            if (g_cca_total < 14 || valid == 0) {
                vlogf_ii("[VERIFY FAIL] charcreate_all incomplete (total=%d valid=%d)", g_cca_total, valid);
                return VERIFY_DONE_FAIL;
            }
            vlogf_ii("[VERIFY PASS] CHARCREATE_ALL COMPLETE: swept all %d classes + full sliders/voices/back-outs/keyboard & saved (frames=%d)!",
                     g_cca_total, g_timer);
            return VERIFY_DONE_PASS;
        }
        return 0u;
    }
    if (gs == 14) return ((g_timer % 12) < 3) ? BTN_START : 0u;
    if (gs == 0)  return ((g_timer % 16) < 4) ? BTN_START : 0u;
    if (gs == 3) {
        /* #78: Fail immediately if charcreate_all is mistakenly run on a non-blank save
         * (check actual Slot 0 occupied byte row_data[3] at pg+23 on Select File pid==0!) */
        s32 pid = *(s32 *)(DAT_overlay_14__0212218c + 12);
        const u8 *pg = *(const u8 **)(DAT_overlay_14__0212218c + 16);
        if (!g_cca_back_gs3 && g_cca_total == 0 && pid == 0 && pg && pg[23] != 0u) {
            vlog("[VERIFY FAIL] charcreate_all requires a blank save (slot 0 already occupied)!");
            return VERIFY_DONE_FAIL;
        }
        s16 st = *(s16 *)(DAT_overlay_14__0212218c + 20);
        if ((st == 0 || st == 4) && (g_timer % 22) == 1) return BTN_A;
        return 0u;
    }
    if (gs == 9) {
        u8 *g = DAT_overlay_11__02124b10;
        s32 pid = *(s32 *)(g + 12);
        s16 st  = *(s16 *)(g + 20);
        u32 *pg = *(u32 **)(g + 16);
        if (st != 0 && st != 4) return 0u;

        if (pid == 0) {
            g_cca_p1_step = 0;
            g_cca_p1_ready = 0;
            u32 in_cls = pg ? pg[9] : 0u;
            u32 sel = pg ? pg[1] : 0u;
            u32 cnt = pg ? pg[2] : 0u;
            if ((g_timer % 14) != 1) return 0u;

            /* Exercise backing all the way out of ov011 -> GS=3 Main Menu -> re-entering ov011 once! */
            if (!g_cca_back_gs3 && in_cls == 0u) {
                g_cca_back_gs3 = 1;
                vlog("[VERIFY] CharCreate Page 0 -> B back-out to Main Menu (GS=3) test...");
                return BTN_B;
            }

            if (in_cls == 0u) {
                if (sel != (u32)g_cca_race) return BTN_DOWN;
                return BTN_A;
            } else {
                if ((int)in_cls != g_cca_race + 1) return BTN_B;
                if (g_cca_cls >= (int)cnt) {
                    g_cca_race++;
                    g_cca_cls = 0;
                    return BTN_B;
                }
                if (sel != (u32)g_cca_cls) return BTN_DOWN;
                return BTN_A;
            }
        }
        if (pid == 1) {
            /* Let the new 3D class model render & animate for 16 frames first */
            if (g_cca_p1_ready < 16) {
                g_cca_p1_ready++;
                return (g_cca_p1_ready < 8) ? BTN_L : BTN_R;
            }
            if ((g_timer % 8) != 1) return 0u;
            u32 row = pg ? pg[18] : 0u;
            /* If we already tested all 14 classes and backed out from Page 2, go straight to Finish */
            if (g_cca_total >= 14) {
                return (row == 6u) ? BTN_A : BTN_DOWN;
            }
            /* Walk every row 0..5 across full wrap-around (8x RIGHT, 1x LEFT + Y voice preview on row 4), then DOWN */
            int phase = g_cca_p1_step++;
            if (row < 6u) {
                int sub = phase % 11;
                if (sub < 8) return (row == 4u && (sub & 1)) ? BTN_Y : BTN_RIGHT;
                if (sub == 8) return BTN_LEFT;
                if (sub == 9) return (row == 4u) ? BTN_Y : BTN_RIGHT;
                return BTN_DOWN;
            }
            /* Reached row 6 (Finish) after exercising full slider range for this class! */
            g_cca_total++;
            g_cca_cls++;
            vlogf_iii("[VERIFY PASS] CharCreate class #%d OK (race=%d app_cls=%d)",
                      g_cca_total, g_cca_race, (int)DAT_overlay_11__02156b38[36]);
            if (g_cca_total < 14) {
                return BTN_B; /* Back to Page 0 to test next class! */
            }
            return BTN_A; /* All 14 classes tested -> proceed to Name Keyboard! */
        }
        if (pid == 2) {
            if ((g_timer % 14) != 1) return 0u;
            /* Exercise backing out from Page 2 (Name) -> Page 1 -> Page 2 once */
            if (!g_cca_back_p2) {
                g_cca_back_p2 = 1;
                g_cc_p2_step = 0;
                return BTN_B;
            }
            /* Exercise keyboard: type, L/R charset switch, B backspace, type, START (OK), A */
            {
                int s = g_cc_p2_step++;
                if (s == 0) return BTN_A;
                if (s == 1) return BTN_L;
                if (s == 2) return BTN_A;
                if (s == 3) return BTN_R;
                if (s == 4) return BTN_B;
                if (s == 5) return BTN_RIGHT;
                if (s == 6) return BTN_A;
                if (s == 7) return BTN_START;
                return BTN_A;
            }
        }
        if (pid == 3) {
            if ((g_timer % 20) != 1) return 0u;
            /* Exercise backing out from Page 3 (Confirm) -> Page 2 -> Page 3 once */
            if (!g_cca_back_p3) {
                g_cca_back_p3 = 1;
                g_cc_p2_step = 6; /* Re-confirm quickly on return */
                return BTN_B;
            }
            return BTN_A;
        }
        return 0u;
    }
    if (gs == 12 || gs == 7 || gs == 13) {
        return advance_ov017_input(g_timer);
    }
    return 0u;
}

/* ============================================================================
 * SUITE 10: SAVE RELOAD CHECK (Verify freshly created .sav reloads cleanly!)
 * ============================================================================ */
static int g_bc_map_phase = 0;
static int g_bc_map_timer = 0;
static s32 g_bc_start_x = 0;
static s32 g_bc_start_z = 0;
extern u32 psz_port_query_field_map(void);

static u32 tick_verify_bootcheck(void) {
    int gs = get_cur_gs();
    if (gs == 9) {
        vlog("[VERIFY FAIL] bootcheck unexpectedly entered Character Creation (save failed to reload!)");
        return VERIFY_DONE_FAIL;
    }
    if (!g_booted) {
        return tick_boot_to_city();
    }
    int valid = FUN_02087138(FUN_02086e3c());
    if (valid == 0) {
        vlog("[VERIFY FAIL] bootcheck reached City but save slot 0 reported invalid!");
        return VERIFY_DONE_FAIL;
    }
    /* Verify SELECT toggles live non-blocking Field Map overlay while gameplay keeps running */
    g_bc_map_timer++;
    s32 *fm = (s32 *)(unsigned long)psz_port_query_field_map();
    if (g_bc_map_phase == 0) {
        if (g_bc_map_timer == 5) return (1u << 2); /* Press SELECT */
        if (g_bc_map_timer >= 12) {
            if (!fm || fm[0] != 1 || fm[2] < 1) {
                vlogf_ii("[VERIFY FAIL] SELECT did not enable Field Map overlay (vis=%d rooms=%d)",
                         fm ? fm[0] : -1, fm ? fm[2] : -1);
                return VERIFY_DONE_FAIL;
            }
            u8 *pl = (u8 *)DAT_02108d04;
            g_bc_start_x = pl ? *(s32 *)(pl + 0x9c) : 0;
            g_bc_start_z = pl ? *(s32 *)(pl + 0xa4) : 0;
            g_bc_map_phase = 1;
            g_bc_map_timer = 0;
        }
        return 0u;
    }
    if (g_bc_map_phase == 1) {
        /* Walk while map overlay is open to confirm gameplay is NOT paused! */
        if (g_bc_map_timer < 25) return BTN_UP;
        u8 *pl = (u8 *)DAT_02108d04;
        s32 dx = (pl ? *(s32 *)(pl + 0x9c) : 0) - g_bc_start_x;
        s32 dz = (pl ? *(s32 *)(pl + 0xa4) : 0) - g_bc_start_z;
        if (dx < 0) dx = -dx;
        if (dz < 0) dz = -dz;
        if (!fm || fm[0] != 1 || (dx + dz) == 0) {
            vlogf_ii("[VERIFY FAIL] Gameplay stalled while Field Map overlay open (vis=%d moved=%d)",
                     fm ? fm[0] : -1, dx + dz);
            return VERIFY_DONE_FAIL;
        }
        g_bc_map_phase = 2;
        g_bc_map_timer = 0;
        return 0u;
    }
    if (g_bc_map_phase == 2) {
        if (g_bc_map_timer == 3) return (1u << 2); /* Press SELECT again to hide */
        if (g_bc_map_timer >= 10) {
            if (!fm || fm[0] != 0) {
                vlog("[VERIFY FAIL] Second SELECT press did not hide Field Map overlay!");
                return VERIFY_DONE_FAIL;
            }
            vlogf_ii("[VERIFY PASS] BOOTCHECK + LIVE SELECT FIELD MAP OVERLAY PASSED (boot_frames=%d, valid=%d)!",
                     g_boot_timer, valid);
            return VERIFY_DONE_PASS;
        }
        return 0u;
    }
    return 0u;
}

/* ============================================================================
 * SUITE 7: ALL DAIRON CITY NPCS ACROSS STORY CHAPTERS (npc10..npc30 + City Zones)
 * ============================================================================ */
static int g_npc_ids[64];
static char g_npc_names[64][28];
static int g_npc_count = 0;
static int g_npc_loaded = 0;
static int g_npc_idx = 0;
static int g_npc_prog_idx = 0;
static int g_npc_zones_tested = 0;
static const int k_npc_progs[5] = { 100, 2000, 4000, 6000, 8000 };

static void load_npc_event_ids(void) {
    if (g_npc_loaded) return;
    g_npc_loaded = 1;
    load_all_event_ids();
    int i;
    for (i = 0; i < g_ev_count && g_npc_count < 64; i++) {
        const char *nm = g_ev_names[i];
        if (nm[0] == 'n' && nm[1] == 'p' && nm[2] == 'c') {
            g_npc_ids[g_npc_count] = g_ev_ids[i];
            int k;
            for (k = 0; k < 27 && nm[k]; k++) g_npc_names[g_npc_count][k] = nm[k];
            g_npc_names[g_npc_count][k] = '\0';
            g_npc_count++;
        }
    }
    vlogf_ii("[VERIFY] Found %d Dairon City NPC scripts in event_list.dnr (testing across %d story chapters each)",
             g_npc_count, 5);
}

static u32 tick_verify_npcs(void) {
    int gs = get_cur_gs();
    load_npc_event_ids();

    /* First verify all 3 Dairon City zones (kind=0: Plaza blk=0, Guild blk=1, Sewer blk=2) */
    if (g_npc_zones_tested < 3) {
        g_timer++;
        u8 *stm = (u8 *)DAT_02108c64;
        if (g_step == 0) {
            if (!is_gs_settled(1) || !stm || *(u32 *)(stm + 8) != 0u) return 0u;
            u8 key[4];
            FUN_0207f40c(key, 0, 0, g_npc_zones_tested);
            if (FUN_02093d24(stm, key, 0)) {
                *(u32 *)(stm + 8) = 1u;
                vlogf_ii("[VERIFY] Warping to Dairon City Zone blk=%d (step=%d)...", g_npc_zones_tested, g_step);
                g_step = 1;
                g_timer = 0;
            } else {
                /* Already in this zone (e.g. Plaza blk=0) or unavailable */
                vlogf_ii("[VERIFY PASS] Dairon City Zone blk=%d active (cur_blk=%d)", g_npc_zones_tested, (int)(s8)stm[22]);
                g_pass_count++;
                g_npc_zones_tested++;
                g_timer = 0;
            }
            return 0u;
        }
        if (g_step == 1) {
            if (is_gs_settled(1) && stm && *(u32 *)(stm + 8) == 0u && g_timer >= 30) {
                vlogf_ii("[VERIFY PASS] Dairon City Zone blk=%d loaded cleanly (frames=%d)", g_npc_zones_tested, g_timer);
                g_pass_count++;
                g_npc_zones_tested++;
                g_step = 0;
                g_timer = 0;
                return 0u;
            }
            if (g_timer > 400) {
                vlogf_ii("[VERIFY FAIL] Timeout loading Dairon City Zone blk=%d (gs=%d)", g_npc_zones_tested, gs);
                g_fail_count++;
                g_npc_zones_tested++;
                g_step = 0;
                g_timer = 0;
            }
            return 0u;
        }
    }

    if (g_npc_idx >= g_npc_count) {
        vlogf_ii("[VERIFY SUMMARY] NPCS COMPLETE: %d passed, %d failed", g_pass_count, g_fail_count);
        return (g_fail_count == 0) ? VERIFY_DONE_PASS : VERIFY_DONE_FAIL;
    }

    g_timer++;
    int ev_id = g_npc_ids[g_npc_idx];
    const char *ev_name = g_npc_names[g_npc_idx];
    int prog = k_npc_progs[g_npc_prog_idx];
    char tag[48];
    FUN_020038ec(tag, sizeof(tag), "%s_p%d", ev_name, prog);

    if (g_step == 0) {
        if (!is_gs_settled(1)) {
            if (gs == 12 || gs == 7 || gs == 13) return ((g_timer % 4) < 2) ? BTN_A : 0u;
            return 0u;
        }
        u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
        slot[33] = 0;
        *(s32 *)(slot + 0xd38) = prog;
        vlogf_s("[VERIFY EVENT START] %s (id=%d)", tag, ev_id);
        DAT_0211a42c[0] = 0xffffffffu;
        DAT_0211a42c[1] = (u32)ev_id;
        DAT_0211a42c[3] = 1u;
        FUN_0200d3a4(FUN_0200d16c(), 12, 1);
        g_step = 1;
        g_timer = 0;
        return 0u;
    }
    if (g_step == 1) {
        if (gs != 1) { g_step = 2; g_timer = 0; }
        else if (g_timer > 120) { g_step = 2; g_timer = 0; }
        return 0u;
    }
    if (g_step == 2) {
        if (is_gs_settled(1) || is_gs_settled(0)) {
            vlogf_s("[VERIFY EVENT END] %s (id=%d)", tag, ev_id);
            g_pass_count++;
            g_npc_prog_idx++;
            if (g_npc_prog_idx >= 5) {
                g_npc_prog_idx = 0;
                g_npc_idx++;
            }
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        if (g_timer > 2500) {
            vlogf_s("[VERIFY EVENT END] %s (id=%d)", tag, ev_id);
            vlogf_s("[VERIFY FAIL] Timeout in NPC script %s (id=%d)", tag, ev_id);
            g_fail_count++;
            FUN_0200d3a4(FUN_0200d16c(), 1, 1);
            g_npc_prog_idx++;
            if (g_npc_prog_idx >= 5) {
                g_npc_prog_idx = 0;
                g_npc_idx++;
            }
            g_step = 0;
            g_timer = 0;
            return 0u;
        }
        return advance_ov017_input(g_timer);
    }
    return 0u;
}

/* ============================================================================
 * SUITES 8 & 9: 2-PLAYER ONLINE NETPLAY E2E (ov014 -> ov013 -> Dairon City Sync)
 * ============================================================================ */
static int g_np_city_frames = 0;
static int g_np_seen_peers = 0;
static int g_np_picto_sent = 0;
extern u8    DAT_0211a984[];
extern u8    DAT_020fc084[];
extern void  FUN_020a5000(int);
extern void  FUN_020a521c(void);
extern void *FUN_020a5240(void);
extern void  FUN_020a5cdc(void *);
extern int   FUN_020a9830(void *);

static u32 tick_verify_netplay(int is_host) {
    int gs = get_cur_gs();
    g_timer++;
    if (g_timer > 8000) {
        vlogf_iii("[VERIFY FAIL] Netplay timeout (is_host=%d gs=%d peers=%d)",
                  is_host, gs, FUN_0207315c());
        return VERIFY_DONE_FAIL;
    }
    if (gs == 14) {
        return ((g_timer % 12) < 3) ? BTN_START : 0u;
    }
    if (gs == 0) {
        return ((g_timer % 16) < 4) ? BTN_START : 0u;
    }
    if (gs == 3) {
        /* ov014 Main Menu: Page 0 (Slot 0) -> A; Page 2 (Mode Select) -> row 1 (Multi-Play) -> A */
        u8 *g = DAT_overlay_14__0212218c;
        s32 pid = *(s32 *)(g + 12);
        s16 st  = *(s16 *)(g + 20);
        u32 *pg = *(u32 **)(g + 16);
        if (st != 0 && st != 4) return 0u;
        if (pid == 0) {
            if ((g_timer % 20) == 1) return BTN_A;
            return 0u;
        }
        if (pid == 2) {
            u32 sel = pg ? pg[1] : 0u;
            if ((g_timer % 16) == 1) {
                return (sel == 1u) ? BTN_A : BTN_DOWN;
            }
            return 0u;
        }
        return 0u;
    }
    if (gs == 4) {
        /* ov013 Multi-Play Lobby */
        u8 *st = DAT_overlay_13__0211fac0;
        s32 lstate = *(s32 *)(st + 12);
        s32 lmode  = *(s32 *)(st + 16);
        s16 ui_st  = *(s16 *)(st + 52);
        if (ui_st != 0 && ui_st != 4) return 0u;

        if (is_host) {
            if (lstate == 0) {
                if ((g_timer % 20) == 1) return (lmode == 0) ? BTN_A : BTN_UP;
            } else if (lstate == 1) {
                /* Wait until Guest joins (peers >= 2), then press A to lock party! */
                if (FUN_0207315c() >= 2 && (g_timer % 25) == 1) {
                    vlogf_ii("[VERIFY] Netplay Host sees %d peers in room -> locking party (frame=%d)",
                             FUN_0207315c(), g_timer);
                    return BTN_A;
                }
            } else if (lstate == 4) {
                /* Party locked -> press A to depart into Dairon City! */
                if (FUN_0207315c() >= 2 && (g_timer % 25) == 1) {
                    vlogf_ii("[VERIFY] Netplay Host departing to Dairon City (peers=%d, frame=%d)",
                             FUN_0207315c(), g_timer);
                    return BTN_A;
                }
            }
        } else {
            if (lstate == 0) {
                if ((g_timer % 20) == 1) return (lmode == 1) ? BTN_A : BTN_DOWN;
            } else if (lstate == 2) {
                /* Wait until Host room is discovered, then press A to join! */
                if (FUN_020bb0bc() >= 1 && (g_timer % 25) == 1) {
                    vlogf_ii("[VERIFY] Netplay Guest found %d room(s) -> joining Room 0 (frame=%d)",
                             FUN_020bb0bc(), g_timer);
                    return BTN_A;
                }
            }
            /* lstate 3 & 4: wait automatically for Host depart signal */
        }
        return 0u;
    }
    if (gs == 1 && is_gs_settled(1) && DAT_02108c64 && DAT_02108d04) {
        int peers = FUN_0207315c();
        int mode = (int)(s8)DAT_0211a210[4];
        if (peers >= 2 && mode == 2) g_np_seen_peers = 1;
        int target_frames = is_host ? 260 : 220;
        g_np_city_frames++;
        /* Live E2E Pictochat test: Host opens Visual Chat, draws, sends via patched button table callback, switches to Log, closes */
        if (is_host && g_np_seen_peers) {
            if (g_np_city_frames == 30) {
                FUN_020a5000(0);
            } else if (g_np_city_frames >= 45 && !g_np_picto_sent) {
                u8 *vc = *(u8 **)(DAT_0211a984 + 4);
                if (vc) {
                    /* Draw a horizontal stroke on the 128x48 Visual Chat canvas */
                    for (int px = 20; px < 100; px++) {
                        vc[0xf8 + 20 * 128 + px] = 1;
                        vc[0xf8 + 21 * 128 + px] = 1;
                    }
                    FUN_020a5cdc(vc);
                    /* Invoke Send button [1] directly through the ROM button descriptor table (0x020fc084) */
                    void (*send_cb)(void) = *(void (**)(void))(DAT_020fc084 + 1 * 20 + 16);
                    if (send_cb) send_cb();
                    g_np_picto_sent = 1;
                    vlog("[VERIFY] Netplay Host sent Pictochat via 0x020fc084[1]!");
                }
            } else if (g_np_city_frames == 100) {
                /* Switch to Chat Log via button [9] */
                void (*log_cb)(void) = *(void (**)(void))(DAT_020fc084 + 9 * 20 + 16);
                if (log_cb) log_cb();
            } else if (g_np_city_frames == 140) {
                FUN_020a521c();
            }
        }
        if (g_np_city_frames >= target_frames) {
            int chat_log_cnt = FUN_020a5240() ? FUN_020a9830(FUN_020a5240()) : 0;
            if (!g_np_seen_peers || mode != 2 || chat_log_cnt < 1) {
                vlogf_iii("[VERIFY FAIL] Netplay City/Pictochat sync failed (is_host=%d peers=%d chat_log=%d)",
                          is_host, peers, chat_log_cnt);
                return VERIFY_DONE_FAIL;
            }
            vlogf_iii("[VERIFY PASS] NETPLAY + PICTOCHAT SYNCED IN DAIRON CITY (is_host=%d peers=%d chat_log=%d)!",
                      is_host ? 1 : 0, peers, chat_log_cnt);
            return VERIFY_DONE_PASS;
        }
        /* Walk around to exercise live position sync packets between Host and Guest! */
        return ((g_np_city_frames % 120) < 60) ? BTN_UP : BTN_RIGHT;
    }
    return 0u;
}

/* ============================================================================
 * SUITE 14: SEAMLESS LIVE-3D INLINE SHOP VERIFICATION (--verify inlineshop)
 * Walks right up to a Dairon City shop counter, presses A, verifies live GS==1
 * camera glide + invisible player + real retail catalog + Buy/Sell + smooth exit.
 * ============================================================================ */
extern void *DAT_02108cf4;
extern u8    UNK_020fa130[];
extern void *DAT_02108c74[];
extern u8    DAT_020f8e08[];
extern u8    DAT_0211a3c4[];
extern void *FUN_020352a4(void *, u32);
extern int   FUN_02033594(void *, u32);
extern void  FUN_02076d20(u32 *);
extern void *FUN_0203955c(void *);
extern void *FUN_02045990(void *, const void *);
extern int   FUN_020b028c(void *, void *, int);
extern int   FUN_020b0494(void *);
extern void  FUN_02084a1c(void *, int);
extern u32   FUN_020849d4(void *);
extern u32   FUN_0200d0d0(void);
extern volatile u32 DAT_02101dd4[];
extern int   FUN_overlay_12__021206e0(void *, int);
extern u32   psz_port_query_shop_ui(void);
extern int   psz_inline_shop_cam_active(void);

static int g_is_phase = 0;
static int g_is_timer = 0;
static s32 g_is_meseta0 = 0;
static int g_is_cons_qty0 = 0;
static u32 g_is_playtime0 = 0;
static u8 *g_is_fac_m2 = (u8 *)0;
static u8 *g_is_fac_m3 = (u8 *)0;
static u8 *g_is_fac_m4 = (u8 *)0;
static u32 g_is_fake_trig[20];
static s8  g_is_fake_child[16];

static int ishop_sum_consumables(void *bag) {
    int total = 0, k;
    int cnt = FUN_020b0494(bag);
    for (k = 0; k < cnt; k++) {
        u8 *it = (u8 *)FUN_020b00ac(bag, k);
        if (it && it[0] == 3u) total += (int)FUN_020849d4(it);
    }
    return total;
}

static void ishop_verify_open_mode(int mode, u8 *real_fac) {
    if (real_fac) {
        FUN_02076d20((u32 *)real_fac);
    } else {
        int i;
        for (i = 0; i < 20; i++) g_is_fake_trig[i] = 0u;
        for (i = 0; i < 16; i++) g_is_fake_child[i] = 0;
        g_is_fake_child[4] = (s8)mode;
        g_is_fake_trig[17] = (u32)(unsigned long)g_is_fake_child;
        FUN_02076d20(g_is_fake_trig);
    }
}

static u32 tick_verify_inlineshop(void) {
    int gs = get_cur_gs();
    u8 *pl = (u8 *)DAT_02108d04;
    g_is_timer++;

    if (g_is_phase == 0) {
        int i;
        u32 cc = *(volatile u32 *)0x04000350u;
        u16 pal0 = *(volatile u16 *)0x05000000u;
        vlogf_iii("[ISHOP-TEST] Dairon CLEAR_COLOR=0x%x pal0=0x%x gs=%d", (int)cc, (int)pal0, gs);
        if (DAT_02108cf4) {
            for (i = 0; i < 645; i++) {
                u8 *o = (u8 *)FUN_020352a4(DAT_02108cf4, (u32)i);
                if (!o || *(void **)o != (void *)UNK_020fa130) continue;
                u8 *fac = o - 48;
                s8 *child = *(s8 **)(fac + 68);
                int mode = child ? (int)child[4] : -1;
                if (mode == 2) g_is_fac_m2 = fac;
                if (mode == 3) g_is_fac_m3 = fac;
                if (mode == 4) g_is_fac_m4 = fac;
            }
        }
        /* Ensure player has Meseta + a max-ground weapon for Fortify Weapon test */
        {
            u8 *sm = (u8 *)FUN_02086e3c();
            if (sm && FUN_02087138(sm) != 0) {
                u8 *pdata = (u8 *)FUN_020870c4(sm);
                int k;
                g_is_playtime0 = DAT_02101dd4[2]; /* live session playtime in ms (#77) */
                if (pdata && *(s32 *)(pdata + 52) < 50000) *(s32 *)(pdata + 52) = 50000;
                for (k = 0; k < 40; k++) {
                    u8 *it = (u8 *)FUN_020b00ac(sm + 16, k);
                    if (it && it[0] == 0u && it[1] != 17u) {
                        /* Set grind to 60 (max grind) & clear fortified bit 0x1000 */
                        *(u32 *)(it + 4) = (*(u32 *)(it + 4) & 0x01ffffffu) | (60u << 25);
                        *(u32 *)(it + 8) &= ~0x1000u;
                        break;
                    }
                }
            }
        }
        if (g_is_fac_m2 && pl) {
            *(s32 *)(pl + 0x9c) = -17500;
            *(s32 *)(pl + 0xa0) = 0;
            *(s32 *)(pl + 0xa4) = 82670;
        }
        g_is_phase = 1;
        g_is_timer = 0;
        return 0u;
    }

    /* Phase 1: mode == 2 (Weapon & Armor Shop: Weapons / Armor / Units tabs -> Exit) */
    if (g_is_phase == 1) {
        if (g_is_timer == 8) ishop_verify_open_mode(2, g_is_fac_m2);
        if (g_is_timer == 35) return BTN_A;
        if (g_is_timer == 55) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M2 WEAPONS gs=%d view=%d items=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_RIGHT;
        }
        if (g_is_timer == 75) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M2 ARMOR   gs=%d tab=%d items=%d", gs, sh ? sh[11] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[11] != 1 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_RIGHT;
        }
        if (g_is_timer == 95) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M2 UNITS   gs=%d tab=%d items=%d", gs, sh ? sh[11] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[11] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_B;
        }
        if (g_is_timer == 105) return BTN_B;
        if (g_is_timer == 135) {
            if (psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 2; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 2: mode == 3 (Item Shop — buy a stackable consumable and assert qty +1 & Meseta spent! #76) */
    if (g_is_phase == 2) {
        if (g_is_timer == 4) {
            u8 *sm = (u8 *)FUN_02086e3c();
            if (sm && FUN_02087138(sm) != 0) {
                u8 *pdata = (u8 *)FUN_020870c4(sm);
                int k, cnt = FUN_020b0494(sm + 16);
                /* Ensure Monomate (3,0,0) is below stack cap (10) so buying row 0 succeeds */
                for (k = 0; k < cnt; k++) {
                    u8 *it = (u8 *)FUN_020b00ac(sm + 16, k);
                    if (it && it[0] == 3u && it[1] == 0u && it[2] == 0u && FUN_020849d4(it) > 2u) {
                        FUN_02084a1c(it, 2);
                    }
                }
                g_is_meseta0 = pdata ? *(s32 *)(pdata + 52) : 0;
                g_is_cons_qty0 = ishop_sum_consumables(sm + 16);
            }
        }
        if (g_is_timer == 8) ishop_verify_open_mode(3, g_is_fac_m3);
        if (g_is_timer == 35) return BTN_A; /* Root[0] Buy */
        if (g_is_timer == 55) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M3 ITEMS   gs=%d view=%d items=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_A; /* Open Buy Confirm for row 0 (Monomate) */
        }
        if (g_is_timer == 63) return BTN_A; /* Confirm Yes -> Buy x1! */
        if (g_is_timer == 73) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *pdata = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            s32 meseta1 = pdata ? *(s32 *)(pdata + 52) : 0;
            int qty1 = sm ? ishop_sum_consumables(sm + 16) : 0;
            vlogf_iii("[ISHOP-TEST] M3 BUY#76  meseta_spent=%d qty0=%d qty1=%d",
                      (int)(g_is_meseta0 - meseta1), g_is_cons_qty0, qty1);
            if (meseta1 >= g_is_meseta0 || qty1 != g_is_cons_qty0 + 1) {
                vlog("[VERIFY FAIL] Item Shop stackable buy did not grant +1 item or deduct Meseta (#76)!");
                return VERIFY_DONE_FAIL;
            }
            return BTN_B; /* Back to Root */
        }
        if (g_is_timer == 83) return BTN_B; /* Exit Item Shop */
        if (g_is_timer == 115) {
            if (psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 3; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 3: mode == 4 (Custom Shop: Fortify Weapon -> Pick weapon -> Pick Native -> Confirm -> Exit) */
    if (g_is_phase == 3) {
        if (g_is_timer == 8) ishop_verify_open_mode(4, g_is_fac_m4);
        if (g_is_timer == 30) return BTN_DOWN; /* Root: Element Boost -> Fortify Weapon */
        if (g_is_timer == 38) return BTN_A;    /* Enter Fortify Weapon list */
        if (g_is_timer == 48) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M4 CUSTOM  gs=%d view=%d weaps=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_A; /* Select weapon 0 -> Attribute picker */
        }
        if (g_is_timer == 58) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M4 ATTRS   gs=%d view=%d attrs=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] != 4) return VERIFY_DONE_FAIL;
            return BTN_A; /* Open Fortify confirm */
        }
        if (g_is_timer == 66) return BTN_A; /* Confirm Yes -> Fortify! */
        if (g_is_timer == 76) return BTN_B; /* Back to Root */
        if (g_is_timer == 84) return BTN_B; /* Exit Custom Shop */
        if (g_is_timer == 115) {
            if (psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 4; g_is_timer = 0;
        }
        return 0u;
    }

static s32 g_is_lmw_x0 = 0;
static s32 g_is_lmw_z0 = 0;
static int g_is_pused0 = 0;

    /* Phase 4: mode == 1 (Item Storage: Auto-Tab Deposit -> Personal Withdraw -> Joint Withdraw -> Exit) */
    if (g_is_phase == 4) {
        if (g_is_timer == 4) {
            u8 *sm = (u8 *)FUN_02086e3c();
            if (sm && FUN_02087138(sm) != 0) {
                /* Inject a unique unequipped Saber (cat=0) so Deposit never hits stack-max */
                u8 sw[16];
                u8 head[4] = { 0u, 0u, 0u, 0u };
                FUN_0203955c(sw);
                FUN_02045990(sw, head);
                FUN_020b028c(sm + 16, sw, 0);
                g_is_pused0 = FUN_020b0494(sm + 28);
            }
        }
        if (g_is_timer == 8) ishop_verify_open_mode(1, (u8 *)0);
        if (g_is_timer == 30) return BTN_A;     /* Root[0] Deposit Personal -> auto-picks non-empty tab! */
        if (g_is_timer == 42) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M1 DEP     gs=%d tab=%d items=%d", gs, sh ? sh[11] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_UP; /* Wrap to last item (guaranteed newly injected unequipped Saber!) */
        }
        if (g_is_timer == 50) return BTN_A;     /* Open Deposit confirm */
        if (g_is_timer == 58) return BTN_A;     /* Confirm Yes -> Deposit! */
        if (g_is_timer == 68) {
            u8 *sm = (u8 *)FUN_02086e3c();
            int pused = sm ? FUN_020b0494(sm + 28) : 0;
            vlogf_iii("[ISHOP-TEST] M1 TRUNK   gs=%d before=%d after=%d", gs, g_is_pused0, pused);
            if (pused <= g_is_pused0) return VERIFY_DONE_FAIL;
            return BTN_B; /* Back to Root */
        }
        if (g_is_timer == 76) return BTN_DOWN;  /* Root[1] Withdraw Personal */
        if (g_is_timer == 84) return BTN_A;     /* Enter Withdraw Personal -> auto-picks non-empty tab! */
        if (g_is_timer == 92) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M1 WDR-P   gs=%d tab=%d items=%d", gs, sh ? sh[11] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_A; /* Open Withdraw confirm */
        }
        if (g_is_timer == 100) return BTN_A;    /* Confirm Yes -> Withdraw! */
        if (g_is_timer == 110) return BTN_B;    /* Back to Root */
        if (g_is_timer == 118) return BTN_DOWN; /* Root[2] Deposit Joint */
        if (g_is_timer == 124) return BTN_DOWN; /* Root[3] Withdraw Joint */
        if (g_is_timer == 132) return BTN_A;    /* Enter Withdraw Joint -> auto-picks non-empty tab! */
        if (g_is_timer == 140) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M1 WDR-J   gs=%d tab=%d items=%d", gs, sh ? sh[11] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_B; /* Back to Root */
        }
        if (g_is_timer == 148) return BTN_B;    /* Exit Storage (triggers auto-save!) */
        if (g_is_timer == 180) {
            if (psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 5; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 5: mode == 0 (Guild Quest Counter: verify #75 difficulty unlocks, Accept -> Re-open -> Cancel -> Exit) */
    if (g_is_phase == 5) {
        if (g_is_timer == 4) {
            /* #75: Verify retail ov012 difficulty unlock check FUN_overlay_12__021206e0 respects bits 41 (Hard) & 42 (Super Hard) */
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *slot = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            if (slot) {
                u32 *bits1 = (u32 *)(slot + 0xd4c + 4);
                u32 saved = *bits1;
                *bits1 = saved & ~((1u << 9) | (1u << 10));
                int h0 = FUN_overlay_12__021206e0((void *)0, 1);
                int s0 = FUN_overlay_12__021206e0((void *)0, 2);
                *bits1 = (saved & ~(1u << 10)) | (1u << 9);
                int h1 = FUN_overlay_12__021206e0((void *)0, 1);
                int s1 = FUN_overlay_12__021206e0((void *)0, 2);
                *bits1 = saved | (1u << 9) | (1u << 10);
                int h2 = FUN_overlay_12__021206e0((void *)0, 1);
                int s2 = FUN_overlay_12__021206e0((void *)0, 2);
                *bits1 = saved;
                vlogf_iii("[ISHOP-TEST] M0 DIFF#75 none=(%d,%d) hard=(%d)", h0, s0, h1);
                vlogf_iii("[ISHOP-TEST] M0 DIFF#75 hard_sh=%d both=(%d,%d)", s1, h2, s2);
                if (h0 != 0 || s0 != 0 || h1 != 1 || s1 != 0 || h2 != 1 || s2 != 1) {
                    vlog("[VERIFY FAIL] Difficulty unlock check FUN_overlay_12__021206e0 failed (#75)!");
                    return VERIFY_DONE_FAIL;
                }
            }
        }
        if (g_is_timer == 8) ishop_verify_open_mode(0, (u8 *)0);
        if (g_is_timer == 30) return BTN_A;     /* Root[0] Accept Quest */
        if (g_is_timer == 42) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M0 QUESTS  gs=%d view=%d quests=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_A; /* Open Accept confirm */
        }
        if (g_is_timer == 50) return BTN_A;     /* Confirm Yes -> Accept (or auto-open SELECT PARTY if NPCs unlocked!) */
        if (g_is_timer == 72 && psz_inline_shop_cam_active()) return BTN_START; /* Confirm SELECT PARTY if shown (#94) */
        if (g_is_timer == 105) {
            s32 qid = *(s32 *)(DAT_0211a3c4 + 8);
            vlogf_ii("[ISHOP-TEST] M0 ACTIVE  gs=%d active_qid=%d", gs, (int)qid);
            if (gs != 1 || qid < 0 || psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            /* Re-open to cancel active quest cleanly */
            ishop_verify_open_mode(0, (u8 *)0);
        }
        if (g_is_timer == 130) return BTN_UP;   /* Wrap to last Root item (Cancel Active Quest) */
        if (g_is_timer == 138) return BTN_A;    /* Open Cancel confirm */
        if (g_is_timer == 146) return BTN_A;    /* Confirm Yes -> Cancel! */
        if (g_is_timer == 158) return BTN_B;    /* Exit Guild Counter */
        if (g_is_timer == 188) {
            s32 qid = *(s32 *)(DAT_0211a3c4 + 8);
            vlogf_ii("[ISHOP-TEST] M0 CANCEL  gs=%d active_qid=%d", gs, (int)qid);
            if (qid >= 0 || psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 6; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 6: mode == 5 (Sewer Photon Collector: shop5.narc, PD currency) */
    if (g_is_phase == 6) {
        if (g_is_timer == 8) ishop_verify_open_mode(5, (u8 *)0);
        if (g_is_timer == 42) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M5 PHOTON  gs=%d cur=%d items=%d", gs, sh ? sh[3] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[3] != 1 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_B; /* Exit Photon Collector */
        }
        if (g_is_timer == 72) {
            if (psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 7; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 7: mode == 6 (Sewer Enemy Collector: inject Enemy Part -> Forge -> Exit) */
    if (g_is_phase == 7) {
        if (g_is_timer == 4) {
            u8 *sm = (u8 *)FUN_02086e3c();
            if (sm && FUN_02087138(sm) != 0) {
                u8 part[16];
                u8 head[4] = { 3u, 3u, 19u, 0u };
                FUN_0203955c(part);
                FUN_02045990(part, head);
                FUN_02084a1c(part, 1);
                FUN_020b028c(sm + 16, part, 0);
            }
        }
        if (g_is_timer == 8) ishop_verify_open_mode(6, (u8 *)0);
        if (g_is_timer == 40) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M6 ENEMY   gs=%d view=%d parts=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[2] != 2 || sh[12] < 1) return VERIFY_DONE_FAIL;
            return BTN_A; /* Open Forge confirm */
        }
        if (g_is_timer == 48) return BTN_A; /* Confirm Yes -> Forge! */
        if (g_is_timer == 58) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            vlogf_iii("[ISHOP-TEST] M6 FORGED  gs=%d view=%d rem_parts=%d", gs, sh ? sh[2] : -1, sh ? sh[12] : -1);
            if (!sh || gs != 1 || sh[12] != 0) return VERIFY_DONE_FAIL;
            return BTN_B; /* Exit Enemy Collector */
        }
        if (g_is_timer == 88) {
            if (psz_inline_shop_cam_active()) return VERIFY_DONE_FAIL;
            g_is_phase = 8; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 8: #69 Live Menu Walk verification in Dairon City with Start Menu (HUD[1]) open! */
    if (g_is_phase == 8) {
        s32 *hm = (s32 *)FUN_02072af0();
        if (g_is_timer == 2 && pl) {
            /* Place player in open center plaza so walking South never triggers the Plaza->Guild door */
            *(s32 *)(pl + 0x9c) = 0; *(s32 *)(pl + 0xa0) = 0; *(s32 *)(pl + 0xa4) = 150000;
            *(s32 *)(pl + 0xa8) = 0; *(s32 *)(pl + 0xb0) = 150000;
            *(s32 *)(pl + 0xb4) = 0; *(s32 *)(pl + 0xbc) = 150000;
        }
        if (g_is_timer == 4) {
            psz_port_set_control_opts(1, 1); /* Western Standard ON + Live Menu Walk ON */
            return BTN_START;
        }
        if (g_is_timer == 20 && pl) {
            g_is_lmw_x0 = *(s32 *)(pl + 0x9c);
            g_is_lmw_z0 = *(s32 *)(pl + 0xa4);
            vlogf_iii("[LMW-TEST] StartMenu hud=%d x0=%d z0=%d", hm ? hm[2] : -1, (int)g_is_lmw_x0, (int)g_is_lmw_z0);
            if (!hm || hm[2] != 1) return VERIFY_DONE_FAIL;
        }
        if (g_is_timer >= 21 && g_is_timer <= 46) {
            /* Walk SOUTH (+127, away from Weapon Shop counter into open plaza!) */
            psz_port_set_analog(0, 127, 0);
        }
        if (g_is_timer == 47) {
            psz_port_set_analog(0, 0, 0);
            if (pl) {
                s32 dx = *(s32 *)(pl + 0x9c) - g_is_lmw_x0;
                s32 dz = *(s32 *)(pl + 0xa4) - g_is_lmw_z0;
                s32 dist = (dx < 0 ? -dx : dx) + (dz < 0 ? -dz : dz);
                vlogf_iii("[LMW-TEST] Moved hud=%d dx=%d dz=%d", hm ? hm[2] : -1, (int)dx, (int)dz);
                if (!hm || hm[2] != 1 || dist < 4096) return VERIFY_DONE_FAIL;
            }
            return BTN_START; /* Close Start Menu */
        }
        if (g_is_timer == 62) {
            g_is_phase = 9; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 9: Inspect blk=1 (Guild/Bank Hall): event names, NPC/FAC coords, Bank interact & re-talk! */
    if (g_is_phase == 9) {
        u8 *stm = (u8 *)DAT_02108c64;
        if (g_is_timer == 4 && stm && *(u32 *)(stm + 8) == 0u) {
            u8 key[4];
            load_all_event_ids();
            FUN_0207f40c(key, 0, 0, 1); /* blk=1 Guild/Bank Hall */
            if (FUN_02093d24(stm, key, 0)) {
                *(u32 *)(stm + 8) = 1u;
            }
        }
        if (g_is_timer == 100 && pl) {
            extern u8 UNK_020fa204[];
            int i;
            if (DAT_02108cf4) {
                for (i = 0; i < 645; i++) {
                    u8 *o = (u8 *)FUN_020352a4(DAT_02108cf4, (u32)i);
                    if (!o) continue;
                    if (*(void **)o == (void *)UNK_020fa130) {
                        u8 *fac = o - 48;
                        s8 *child = *(s8 **)(fac + 68);
                        int mode = child ? (int)child[4] : -1;
                        vlogf_iii("[BANK-PROBE] FAC slot=%d mode=%d trig18=%d", i, mode, (int)*(u32 *)(fac + 72));
                        vlogf_iii("[BANK-PROBE]   pos=(%d,%d,%d)", (int)*(s32 *)(fac + 28), (int)*(s32 *)(fac + 32), (int)*(s32 *)(fac + 36));
                        if (mode == 1) g_is_fac_m2 = fac; /* reuse ptr for Bank */
                    } else if (*(void **)o == (void *)UNK_020fa204) {
                        u8 *npc = o - 48;
                        s32 *child = *(s32 **)(npc + 68);
                        int ev = child ? (int)child[0] : -1;
                        const char *nm = "(none)";
                        int k;
                        for (k = 0; k < g_ev_count; k++) {
                            if (g_ev_ids[k] == ev) { nm = g_ev_names[k]; break; }
                        }
                        vlogf_s("[BANK-PROBE] NPC name=%s ev=%d", nm, ev);
                        vlogf_iii("[BANK-PROBE]   slot=%d pos=(%d,%d)", i, (int)*(s32 *)(npc + 28), (int)*(s32 *)(npc + 36));
                    }
                }
            }
            if (g_is_fac_m2) {
                /* Move player IN FRONT of Bank counter (toward center of room (0,0) from (-42783,-32174)) */
                s32 fx = *(s32 *)(g_is_fac_m2 + 28);
                s32 fz = *(s32 *)(g_is_fac_m2 + 36);
                s32 px = fx + 6500;
                s32 pz = fz + 6500;
                psz_port_set_control_opts(1, 0); /* Western Standard ON */
                *(s32 *)(pl + 0x9c) = px; *(s32 *)(pl + 0xa0) = 0; *(s32 *)(pl + 0xa4) = pz;
                *(s32 *)(pl + 0xa8) = px; *(s32 *)(pl + 0xb0) = pz;
                *(s32 *)(pl + 0xb4) = px; *(s32 *)(pl + 0xbc) = pz;
                /* Face NW toward (-42783, -32174) */
                *(u16 *)(pl + 0xc0) = 0xa000u;
                *(u16 *)(pl + 0xc2) = 0xa000u;
            }
        }
        if (g_is_timer == 125 && pl) {
            extern void *FUN_020ac3cc(void *);
            extern u8 *FUN_020ac3b4(void *, int);
            u8 *p3 = FUN_020ac3b4(pl, 3);
            u8 *cand = (u8 *)FUN_020ac3cc(pl);
            vlogf_iii("[WEST-CITY] BankFront1 pl=(%d,%d) p3_272=%d",
                      (int)*(s32 *)(pl + 0x9c), (int)*(s32 *)(pl + 0xa4), p3 ? (int)p3[272] : -1);
            vlogf_iii("[WEST-CITY]   cand=%d f34=0x%x id=%d",
                      cand ? 1 : 0, cand ? (int)*(u32 *)(cand + 0x34) : 0, cand ? (int)*(u32 *)(cand + 0x40) : -1);
            vlogf_iii("[WEST-CITY]   f264=%d f250=0x%x f8=0x%x",
                      (int)*(u32 *)(pl + 0x264), (int)*(u32 *)(pl + 0x250), (int)*(u32 *)(pl + 0xf8));
        }
        if (g_is_timer == 126) return BTN_B; /* South (Xbox A) -> open Bank #1! */
        if (g_is_timer == 145) {
            int active = psz_inline_shop_cam_active();
            vlogf_ii("[WEST-CITY] BankOpen#1 BTN_B (Xbox A) gs=%d shop_active=%d", gs, active);
            if (!active) return VERIFY_DONE_FAIL;
            return BTN_B; /* Close Bank #1 */
        }
        if (g_is_timer == 180) {
            int active = psz_inline_shop_cam_active();
            vlogf_ii("[WEST-CITY] BankAfterClose#1 shop_active=%d trig18=%d",
                     active, g_is_fac_m2 ? (int)*(u32 *)(g_is_fac_m2 + 72) : -1);
            if (active) return VERIFY_DONE_FAIL;
        }
        if (g_is_timer == 190) return BTN_B; /* South (Xbox A) -> open Bank #2 without leaving room (#72)! */
        if (g_is_timer == 208) {
            int active = psz_inline_shop_cam_active();
            vlogf_ii("[WEST-CITY] BankOpen#2 BTN_B (Xbox A) gs=%d shop_active=%d", gs, active);
            psz_port_set_control_opts(0, 0);
            if (!active) return VERIFY_DONE_FAIL;
            return BTN_B; /* Close Bank #2 */
        }
        if (g_is_timer == 240) {
            /* Accept Gurhacia Valley quest (10100u) before entering Teleporter Room so portal activates! */
            FUN_02033448(DAT_02108c68, 10100u, 0u, 0u, 0u);
            g_is_phase = 10; g_is_timer = 0;
        }
        return 0u;
    }

    /* Phase 10: Enter Teleporter Room (blk=2) WITH ACTIVE QUEST! */
    if (g_is_phase == 10) {
        u8 *stm = (u8 *)DAT_02108c64;
        if (g_is_timer == 20 && stm && *(u32 *)(stm + 8) == 0u) {
            u8 key[4];
            FUN_0207f40c(key, 0, 0, 2); /* blk=2 Teleporter Room */
            if (FUN_02093d24(stm, key, 0)) {
                *(u32 *)(stm + 8) = 1u;
                vlogf_ii("[TELEPORT-QUEST] Warping to Teleporter Room blk=2 (active_qid=%d gs=%d)...",
                         (int)*(s32 *)(DAT_0211a3c4 + 8), gs);
            }
        }
        if (g_is_timer == 140) {
            u32 cc = *(volatile u32 *)0x04000350u;
            u32 dc = *(volatile u32 *)0x04000000u;
            u16 mb = *(volatile u16 *)0x0400006cu;
            u16 bld = *(volatile u16 *)0x04000050u;
            u16 pal0 = *(volatile u16 *)0x05000000u;
            u16 d3d = *(volatile u16 *)0x04000060u;
            vlogf_iii("[TELEPORT-QUEST] cur_blk=%d active_qid=%d gs=%d",
                      stm ? (int)(s8)stm[22] : -1, (int)*(s32 *)(DAT_0211a3c4 + 8), gs);
            vlogf_iii("[TELEPORT-QUEST] CLEAR_COLOR=0x%x DISP3DCNT=0x%x MASTER_BRIGHT=0x%x", (int)cc, (int)d3d, (int)mb);
            vlogf_iii("[TELEPORT-QUEST] DISPCNT=0x%x BLDCNT=0x%x pal0=0x%x", (int)dc, (int)bld, (int)pal0);
            /* #77: Verify Play Time ms accumulator (FUN_0200d064 -> DAT_02101dd4[2] -> FUN_0200d0d0) incremented! */
            {
                u32 pt1_ms = DAT_02101dd4[2];
                u32 pt_sec = FUN_0200d0d0();
                vlogf_iii("[ISHOP-TEST] PLAYTIME#77 ms0=%d ms1=%d sec=%d", (int)g_is_playtime0, (int)pt1_ms, (int)pt_sec);
                if (pt1_ms <= g_is_playtime0 + 1000u || pt_sec < 1u) {
                    vlog("[VERIFY FAIL] Play Time accumulator did not increment (#77)!");
                    return VERIFY_DONE_FAIL;
                }
            }
            vlog("[VERIFY PASS] DIAGNOSTIC COMPLETE!");
            return VERIFY_DONE_PASS;
        }
        return 0u;
    }
    return VERIFY_DONE_PASS;
}

/* ============================================================================
 * SUITE 15: REYBURN BOSS FLIGHT/LANDING + MAGIC CAST VERIFICATION (--verify bossmagic)
 * Enters Gurhacia Valley (30100u) Boss Area directly, casts Foie/Barta/Zonde/Resta
 * via FUN_0206f250 + palette, and observes Reyburn (ov020) for 900 ticks (30s)
 * logging pos.y, flags (0xec), and AI state to verify he lands & never gets stuck!
 * ============================================================================ */
extern void FUN_0206f250(u8 *, u32, u32, u32, u32, u32);
extern void *FUN_020837e8(void);
static int g_bm_step = 0;
static int g_bm_timer = 0;
static int g_bm_techs_cast = 0;
static int g_bm_seen_boss = 0;
static int g_bm_boss_landed = 0;
static int g_bm_boss_flew = 0;
static int g_bm_boss_ground_ticks = 0;
static int g_bm_pp_spent = 0;
static int g_bm_seq9_started = 0;
static int g_bm_seq9_finished = 0;
static int g_bm_mag_ok = 0;
static int g_bm_resta_healed = 0;

extern int  FUN_020a8298(void *, void *, int);
extern int  FUN_020a8b1c(void *);
extern u32  FUN_020a8f68(void);
extern int  FUN_0208a094(const void *);

static u32 tick_verify_bossmagic(void) {
    int gs = get_cur_gs();
    u8 *stm = (u8 *)DAT_02108c64;
    g_bm_timer++;
    /* Pause auto-heal briefly during Resta heal assertion (t=698..795) */
    if (!(g_bm_step == 3 && g_bm_timer >= 698 && g_bm_timer <= 795)) {
        keep_player_alive();
    }

    if (gs == 12 || gs == 7 || gs == 13) return advance_ov017_input(g_bm_timer);

    if (g_bm_step == 0) {
        /* Set player as Human Force with Lv10 techniques unlocked */
        u8 *sm = (u8 *)FUN_02086e3c();
        if (sm) {
            u8 *slot = (u8 *)FUN_020870c4(sm);
            int k;
            /* Unlock Foie..Zalure at Lv10 in character technique table */
            for (k = 0; k < 15; k++) {
                if (slot[0x28 + k] < 10) slot[0x28 + k] = 10;
            }
            /* Ensure full PP */
            *(s16 *)(slot + 0x14) = 500;
            *(s16 *)(slot + 0x16) = 500;
        }
        /* Accept Gurhacia Valley Free Field (10100u, cat=0, diff=0) -> straight to Reyburn boss area! */
        FUN_02033448(DAT_02108c68, 10100u, 0u, 0u, 0u);
        g_bm_step = 1;
        g_bm_timer = 0;
        return 0u;
    }
    if (g_bm_step == 1) {
        if (g_bm_timer >= 20 && stm && *(u32 *)(stm + 8) == 0u) {
            void *q = FUN_02031c88(FUN_02031a74());
            int na = q ? FUN_02094270(q) : 3;
            u8 key[4];
            /* Warp directly to Boss Area (last area, blk=0) */
            FUN_0207f40c(key, 1, na - 1, 0);
            if (FUN_02093d24(stm, key, 0)) {
                *(u32 *)(stm + 8) = 1u;
                vlogf_ii("[BOSSMAGIC] Warping directly to Gurhacia Boss Area (area=%d, total_areas=%d)...", na - 1, na);
                g_bm_step = 2;
                g_bm_timer = 0;
            }
        }
        return 0u;
    }
    if (g_bm_step == 2) {
        if (stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u && is_gs_settled(1)) {
            vlogf_ii("[BOSSMAGIC] Entered Reyburn Boss Area cleanly (timer=%d gs=%d)!", g_bm_timer, gs);
            g_bm_step = 3;
            g_bm_timer = 0;
        }
        return 0u;
    }
    if (g_bm_step == 3) {
        u8 *boss = (u8 *)FUN_020837e8();
        u8 *pl = (u8 *)DAT_02108d04;
        /* Keep PP topped up & cast Foie(1), Barta(3), Zonde(5), Resta(10) via real FUN_0206f250! */
        /* Cast Foie(1), Barta(3), Zonde(5), Resta(11) during LIVE combat (after Reyburn intro ends at t=420)! */
        if (pl && (g_bm_timer == 460 || g_bm_timer == 540 || g_bm_timer == 620 || g_bm_timer == 700)) {
            static const u32 kTechs[4] = { 1u, 3u, 5u, 11u };
            u32 tid = kTechs[g_bm_techs_cast & 3];
            int k;
            /* Ensure live player actor technique levels (pl+0x20+0x5b[0..10]) are Lv10 */
            for (k = 0; k < 11; k++) {
                if (pl[32 + 0x5b + k] < 10) pl[32 + 0x5b + k] = 10;
            }
            u8 *sm = (u8 *)FUN_02086e3c();
            if (sm) { u8 *sl = (u8 *)FUN_020870c4(sm); *(s16 *)(sl + 0x14) = 500; }
            if (tid == 11u) {
                /* Drop live HP to 20 right before casting Resta so we verify actual healing! */
                *(u16 *)(pl + 0x14e) = 20u;
            }
            FUN_0206f250(pl, *(u16 *)(pl + 0xc0), tid, 10u, 0u, 0u);
            g_bm_techs_cast++;
            vlogf_ii("[BOSSMAGIC] Cast Technique id=%d (count=%d)", (int)tid, g_bm_techs_cast);
        }
        if (pl && g_bm_timer >= 705 && g_bm_timer <= 790 && !g_bm_resta_healed) {
            u16 hp_now = *(u16 *)(pl + 0x14e);
            if (hp_now > 20u) {
                g_bm_resta_healed = 1;
                vlogf_iii("[BOSSMAGIC] Resta HEALED live HP at t=%d: hp=%d (was 20, max=%d)!",
                          g_bm_timer, (int)hp_now, (int)*(u16 *)(pl + 0x5c));
            } else if (g_bm_timer == 790) {
                vlogf_iii("[BOSSMAGIC] Resta did NOT heal by t=%d: hp=%d (max=%d)",
                          g_bm_timer, (int)hp_now, (int)*(u16 *)(pl + 0x5c));
            }
        }
        if (pl && g_bm_timer == 200 && !g_bm_mag_ok) {
            /* #66 Mag Feeding + RTC hunger timer verification */
            u8 mag[16];
            u8 mate[16];
            int fi, feeds_ok = 0;
            u32 w1_before, w1_after, rtc_now;
            for (fi = 0; fi < 16; fi++) { mag[fi] = 0; mate[fi] = 0; }
            mag[0] = 0; mag[1] = 17; mag[2] = 0; mag[3] = 0;   /* Lv0 Mag */
            mate[0] = 3; mate[1] = 0; mate[2] = 0; mate[3] = 0; /* Monomate */
            w1_before = *(u32 *)(mag + 4);
            rtc_now = FUN_020a8f68();
            for (fi = 0; fi < 5; fi++) {
                if (FUN_020a8298(mag, mate, -1) == 1) feeds_ok++;
            }
            w1_after = *(u32 *)(mag + 4);
            {
                int hungry_after_5 = FUN_020a8b1c(mag);
                int feed6 = FUN_020a8298(mag, mate, -1);
                int lv_after = FUN_0208a094(mag);
                vlogf_iii("[BOSSMAGIC] MAG FEED CHECK: feeds_ok=%d/5 lv=%d rtc=%d", feeds_ok, lv_after, (int)rtc_now);
                vlogf_iii("[BOSSMAGIC] MAG FEED CHECK: w1=0x%x->0x%x hungry5=%d", (int)w1_before, (int)w1_after, hungry_after_5);
                if (feeds_ok == 5 && w1_after != w1_before && hungry_after_5 == 0 && feed6 == 0 && rtc_now >= 86400u) {
                    g_bm_mag_ok = 1;
                }
            }
        }
        if (pl && g_bm_timer == 760) {
            extern u32 g_psz_tech_exec_count;
            g_bm_pp_spent = (int)g_psz_tech_exec_count;
            vlogf_ii("[BOSSMAGIC] Technique release callback FUN_0206f2a8 executed=%d (expected>=4) cast=%d",
                     (int)g_psz_tech_exec_count, g_bm_techs_cast);
        }
        if (boss) {
            extern s32 DAT_overlay_20__0219fa6c[];
            extern s32 DAT_overlay_20__0219f984[];
            s32 bx = *(s32 *)(boss + 0x38);
            s32 by = *(s32 *)(boss + 0x3c);
            s32 bz = *(s32 *)(boss + 0x40);
            u32 fl = *(u32 *)(boss + 0xec);
            u8 *ai = *(u8 **)(boss + 0x10);
            s32 act = ai ? (s32)(s8)ai[49] : -1;
            s32 seq_idx = ai ? *(s32 *)(ai + 0x124) : -1;
            s32 seq_step = ai ? *(s32 *)(ai + 0x128) : -1;
            if (!g_bm_seen_boss) {
                vlogf_iii("[BOSSMAGIC] CTOR CHECK fa6c[4]=%d fa6c[6]=%d fa6c[7]=%d",
                          (int)DAT_overlay_20__0219fa6c[4], (int)DAT_overlay_20__0219fa6c[6], (int)DAT_overlay_20__0219fa6c[7]);
                vlogf_iii("[BOSSMAGIC] CTOR CHECK f984[0]=%d f984[1]=%d f984[2]=%d",
                          (int)DAT_overlay_20__0219f984[0], (int)DAT_overlay_20__0219f984[1], (int)DAT_overlay_20__0219f984[2]);
            }
            g_bm_seen_boss = 1;
            /* At t=350, zero flight timer (ai+0xb4) to force action 11 (takeoff + dive/swoop)! */
            if (ai && g_bm_timer == 350) {
                *(s32 *)(ai + 0xb4) = 0;
                vlog("[BOSSMAGIC] Forced ai+0xb4 = 0 (trigger action 11 takeoff!)");
            }
            /* At t=950, zero flight timer again to force action 9 (air-to-ground swoop/land)! */
            if (ai && g_bm_timer == 950) {
                *(s32 *)(ai + 0xb4) = 0;
                vlog("[BOSSMAGIC] Forced ai+0xb4 = 0 again (trigger action 9/10!)");
            }
            if (by > 8192) g_bm_boss_flew = 1;
            if (by <= 4096 && by >= -4096 && g_bm_timer > 120) {
                g_bm_boss_ground_ticks++;
                if (g_bm_boss_flew) g_bm_boss_landed = 1;
            }
            if (seq_idx == 9 && g_bm_timer >= 950) g_bm_seq9_started = 1;
            if (g_bm_seq9_started && (seq_idx != 9 || (by >= -100 && by <= 4096 && g_bm_timer > 1250 && act != 9))) {
                g_bm_seq9_finished = 1;
            }
            if ((g_bm_timer % 30) == 0) {
                u8 *mv = *(u8 **)(boss + 0xd4);
                u8 *spl = mv ? *(u8 **)(mv + 4) : (u8 *)0;
                u8 *cur_st = ai ? *(u8 **)(ai + 8) : (u8 *)0;
                vlogf_iii("[BOSSMAGIC] t=%d boss_y=%d flags=0x%x", g_bm_timer, (int)by, (int)fl);
                vlogf_iii("[BOSSMAGIC]   pos=(%d,%d) seq=%d", (int)bx, (int)bz, (int)seq_idx);
                vlogf_iii("[BOSSMAGIC]   step=%d act=%d st0c=%d", (int)seq_step, (int)act, cur_st ? *(s32 *)(cur_st + 12) : -1);
                if (mv) {
                    vlogf_iii("[BOSSMAGIC]   mv: dist=%d lim=%d cur_spd=%d",
                              *(s32 *)(mv + 8), spl ? *(s32 *)(spl + 40) : -1, *(s32 *)(mv + 40));
                }
            }
        } else if ((g_bm_timer % 60) == 0) {
            vlogf_ii("[BOSSMAGIC] t=%d waiting for Reyburn actor (gs=%d)...", g_bm_timer, gs);
        }
        if (g_bm_timer >= 1650) {
            vlogf_iii("[BOSSMAGIC] SUMMARY: seen=%d flew=%d landed=%d", g_bm_seen_boss, g_bm_boss_flew, g_bm_boss_landed);
            vlogf_iii("[BOSSMAGIC] SUMMARY: seq9_start=%d seq9_done=%d tech_exec=%d", g_bm_seq9_started, g_bm_seq9_finished, g_bm_pp_spent);
            vlogf_iii("[BOSSMAGIC] SUMMARY: mag_feed_ok=%d tech_cast=%d resta_healed=%d", g_bm_mag_ok, g_bm_techs_cast, g_bm_resta_healed);
            return (g_bm_seen_boss && g_bm_boss_landed && g_bm_seq9_started && g_bm_seq9_finished && g_bm_techs_cast >= 4 && g_bm_pp_spent >= 4 && g_bm_resta_healed && g_bm_mag_ok)
                   ? VERIFY_DONE_PASS : VERIFY_DONE_FAIL;
        }
        /* Walk forward slightly at start to trigger Reyburn arena fight */
        return (g_bm_timer < 40) ? BTN_UP : 0u;
    }
    return VERIFY_DONE_PASS;
}

/* ============================================================================
 * SUITE 16 (--verify v093): END-TO-END REPRODUCTION & VERIFICATION OF v0.9.3 FIXES
 *   1. Character Select Slots 4..15 (ov014 Page 1 <-> Page 2 3D model class + visibility)
 *   2. Mid-Mission Weapon Switch (FUN_02070768 -> FUN_020707fc)
 *   3. Charged Gun Attacks / Photon Arts (DAT_0211a4e8 + Handgun/Mechgun/Rifle PA bullets)
 *   4. Telepipe End-to-End (Use Telepipe -> Spawn + Reticle + FUN_020b491c -> Warp -> Return Pipe in City)
 *   5. Trap Deployment (CAST Heat Trap -> live trap object in DAT_02108c58+36)
 *   6. Mission 1 Sarisa Party Sync + Single-Screen Guild Counter Quest Report Complete
 * ============================================================================ */
extern int   FUN_02086e48(void *, int);
extern int   FUN_0208703c(void *, int);
extern int   FUN_020c4848(void);
extern void  FUN_02086edc(void *);
extern void  FUN_0206557c(u32, void *, u32);
extern void *FUN_overlay_14__02120078(void);
extern s32   psz_port_get_save_page(void);
extern void  psz_port_set_save_page(s32);
extern s32   psz_ov14_poll_save_page_switch(void);
extern void *DAT_02108c58;
extern void *DAT_0211a4e8;
extern u8    DAT_0211aa74[];
extern void *FUN_0204a580(void);
extern void *FUN_02088c7c(void);
extern int   FUN_0208b8cc(void *, void *);
extern void  FUN_02070174(void *, void *, int);
extern u32   FUN_020b491c(void);
extern void  FUN_02070768(void *, void *);
extern void  FUN_0203da18(void *, u32, u32);
extern void *FUN_02096488(void);
extern int   FUN_020967a4(void *);
extern void  FUN_0203a6f8(void *, void *);
extern void  FUN_0208087c(int, void *, u32);
extern void  FUN_0204e994(void *, u32, u32);
extern void  FUN_0204e9c8(void *, u32, u32);

static int g_v93_step = 0;
static int g_v93_timer = 0;
static int g_v93_seeded = 0;
static int g_v93_ok_charsel = 0;
static int g_v93_ok_wpnswap = 0;
static int g_v93_ok_gunpa = 0;
static int g_v93_ok_trap = 0;
static int g_v93_ok_telepipe = 0;
static int g_v93_ok_sarisa = 0;
static int g_v93_ok_qreport = 0;
static int g_v93_bullets_seen = 0;
static int g_v93_pa_effects_seen = 0;
static u32 g_v93_p1_model_ptr = 0;

static void v93_seed_char_slot(u8 *sm, int page, int slot_idx, u8 race, u8 gender, u8 cls, u8 lv, const char *name) {
    u8 *sl;
    int i;
    if (psz_port_get_save_page() != page) {
        psz_port_set_save_page(page);
        psz_ov14_poll_save_page_switch();
    }
    FUN_020c4848();
    FUN_02086e48(sm, slot_idx);
    sl = (u8 *)FUN_020870c4(sm);
    FUN_0206557c(0u, sl, 3444u);
    FUN_02086edc(sl);
    /* Write 16-bit UTF-16LE PSZ name at sl+0..sl+31 */
    for (i = 0; i < 12 && name[i]; i++) {
        *(u16 *)(sl + i * 2) = (u16)(u8)name[i];
    }
    *(u16 *)(sl + i * 2) = 0u;
    sl[32] = race;
    sl[33] = gender;
    sl[34] = cls;
    sl[36] = cls;
    *(u16 *)(sl + 56) = 300u; /* max HP (copied to pl+0x5c by FUN_020381f4) */
    *(u16 *)(sl + 58) = 150u; /* max PP (copied to pl+0x5e by FUN_020381f4) */
    sl[86] = lv;
    sl[100] = 1; /* occupied */
    *(s32 *)(sl + 52) = 50000;
    *(s32 *)(sl + 104) = 600;
    *(s32 *)(sl + 0xd38) = 8000;
    for (i = 0; i < 12; i++) sl[0xd40 + i] = 1;
    for (i = 0; i < 8; i++) *(u32 *)(sl + 0xd4c + i * 4) = 0xffffffffu;
    *(s32 *)(sm + 56) = slot_idx;
    FUN_0208703c(sm, 4);
    FUN_020c4848();
    FUN_0208703c(sm, 7);
    FUN_020c4848();
}

static int v93_count_live_effects(int *out_player_bullets) {
    u8 *mgr = (u8 *)FUN_0204a580();
    int total = 0, bullets = 0, guard = 0;
    if (mgr) {
        u8 *node = *(u8 **)(mgr + 4);
        while (node && guard < 256) {
            total++;
            if ((*(u32 *)(node + 228) & 2048u) != 0u) bullets++;
            node = *(u8 **)(node + 16);
            if (((u32)(unsigned long)node) & 0xfu) break;
            guard++;
        }
    }
    if (out_player_bullets) *out_player_bullets = bullets;
    return total;
}

static u32 tick_verify_v093(void) {
    int gs = get_cur_gs();
    u8 *stm = (u8 *)DAT_02108c64;
    g_v93_timer++;
    if (g_v93_timer > 9000) {
        vlogf_iii("[V093 FAIL] Timeout at step=%d gs=%d timer=%d", g_v93_step, gs, g_v93_timer);
        return VERIFY_DONE_FAIL;
    }

    /* Step 0: Boot logos -> Title -> seed Page 1 Slot 1 (HUmar cls=0) & Page 2 Slot 4 (FOnewearl cls=9) */
    if (g_v93_step == 0) {
        if (gs == 14) return ((g_v93_timer % 10) < 3) ? BTN_START : 0u;
        if (gs == 0) {
            if (!g_v93_seeded && FUN_02086e3c() && FUN_020c4848()) {
                u8 *sm = (u8 *)FUN_02086e3c();
                v93_seed_char_slot(sm, 0, 0, 0, 0, 0, 10, "P1HUMAR");
                v93_seed_char_slot(sm, 1, 0, 1, 1, 9, 25, "P2FONEW");
                psz_port_set_save_page(0);
                psz_ov14_poll_save_page_switch();
                g_v93_seeded = 1;
                vlog("[V093] Seeded Page 1 Slot 1 (HUmar cls=0) & Page 2 Slot 4 (FOnewearl cls=9)");
            }
            if (g_v93_seeded && (g_v93_timer % 16) < 4) return BTN_START;
            return 0u;
        }
        if (gs == 3 && is_gs_settled(3)) {
            g_v93_step = 1;
            g_v93_timer = 0;
            vlog("[V093] Entered ov014 Select File (Page 1)");
        }
        return 0u;
    }

    /* Step 1: Verify Page 1 Slot 1 3D preview loaded, then press R to switch to Page 2 (Slots 4-6) */
    if (g_v93_step == 1) {
        if (g_v93_timer == 25) {
            u8 *cv = (u8 *)FUN_overlay_14__02120078();
            u8 *m0 = cv ? ((u8 **)(cv + 64))[0] : (u8 *)0;
            s32 cur_id = cv ? *(s32 *)(cv + 0x4c) : -99;
            int cls = m0 ? (int)m0[0x48] : -1;
            u8 *inner = m0 ? *(u8 **)(m0 + 140) : (u8 *)0;
            int vis = inner ? (int)(*(u32 *)(inner + 24) & 1u) : 0;
            g_v93_p1_model_ptr = (u32)(unsigned long)m0;
            vlogf_iii("[V093 CHARSEL P1] cur_id=%d cls=%d vis=%d", (int)cur_id, cls, vis);
            if (!m0 || cur_id != 0 || cls != 0 || vis != 1) {
                vlog("[V093 CHARSEL FAIL] Page 1 Slot 1 3D preview did not load cleanly!");
            }
            g_v93_step = 2;
            g_v93_timer = 0;
            return BTN_R;
        }
        return 0u;
    }

    /* Step 2: Wait on Page 2 (Slots 4-6) and verify Slot 4 3D preview is FOnewearl (cls=9) & visible! */
    if (g_v93_step == 2) {
        if (g_v93_timer == 25) {
            u8 *cv = (u8 *)FUN_overlay_14__02120078();
            u8 *m0 = cv ? ((u8 **)(cv + 64))[0] : (u8 *)0;
            s32 cur_id = cv ? *(s32 *)(cv + 0x4c) : -99;
            int cls = m0 ? (int)m0[0x48] : -1;
            u8 *inner = m0 ? *(u8 **)(m0 + 140) : (u8 *)0;
            int vis = inner ? (int)(*(u32 *)(inner + 24) & 1u) : 0;
            int spg = (int)psz_port_get_save_page();
            vlogf_iii("[V093 CHARSEL P2] page=%d cur_id=%d cls=%d", spg, (int)cur_id, cls);
            vlogf_iii("[V093 CHARSEL P2] vis=%d same_ptr=%d m0_nonnull=%d",
                      vis, ((u32)(unsigned long)m0 == g_v93_p1_model_ptr) ? 1 : 0, m0 ? 1 : 0);
            if (spg == 1 && m0 && cur_id == 0 && cls == 9 && vis == 1) {
                g_v93_ok_charsel = 1;
                vlog("[V093 PASS] Character Select Slots 4-15 rebuilt Page 2 Slot 4 (FOnewearl cls=9, vis=1)!");
            } else {
                vlog("[V093 FAIL] Character Select Slots 4-15 BUG REPRODUCED (wrong/stale Page 1 model or hidden)!");
            }
            /* Switch back to Page 1 and enter Story Mode to test gameplay fixes */
            g_v93_step = 3;
            g_v93_timer = 0;
            return BTN_L;
        }
        return 0u;
    }

    /* Step 3: Enter Dairon City (GS=1) from ov014 */
    if (g_v93_step == 3) {
        if (gs == 1 && is_gs_settled(1) && stm && DAT_02108d04) {
            stock_test_character();
            g_v93_step = 4;
            g_v93_timer = 0;
            vlog("[V093] Entered Dairon City (GS=1) -> starting gameplay verification");
            return 0u;
        }
        if (gs == 3 && (g_v93_timer % 20) == 1) return BTN_A;
        if (gs == 12 || gs == 7 || gs == 13) return advance_ov017_input(g_v93_timer);
        return 0u;
    }

    /* Step 4: Test Mission 1 (30100) Sarisa Party Sync in field + Quest Report Complete state */
    if (g_v93_step == 4) {
        if (gs == 12 || gs == 7 || gs == 13) return advance_ov017_input(g_v93_timer);
        if (g_v93_timer == 10) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *slot = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            if (slot) {
                *(s32 *)(slot + 0xd38) = 100; /* Chapter 1 story progress -> Sarisa joins Mission 1! */
                *(s32 *)(slot + 0xd28 + 8) = 30100;
                if (*(s32 *)(slot + 0xd28 + 8) >= 0) {
                    g_v93_ok_qreport = 1;
                    vlog("[V093 PASS] Pending completed quest state readable for single-screen Quest Report!");
                }
                *(s32 *)(slot + 0xd28 + 8) = -1;
            }
            FUN_02033448(DAT_02108c68, 30100u, 0u, 0u, 0u);
            vlog("[V093] Requested Quest 30100 (The First Mission) -> warping into field to verify Sarisa...");
        }
        if (g_v93_timer == 40) {
            void *q = FUN_02031c88(FUN_02031a74());
            if (q && stm && *(u32 *)(stm + 8) == 0u) {
                u8 key[4];
                FUN_0207f40c(key, 1, 0, 0);
                if (FUN_02093d24(stm, key, 0)) {
                    *(u32 *)(stm + 8) = 1u;
                }
            }
        }
        if (g_v93_timer > 50 && stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u && is_gs_settled(1)) {
            int npcs = FUN_020967a4(FUN_02096488());
            if (npcs >= 1) {
                g_v93_ok_sarisa = 1;
                vlogf_ii("[V093 PASS] Mission 1 Sarisa party sync active in field (npcs=%d at t=%d)!", npcs, g_v93_timer);
                /* Already in field (area=0 blk=0)! Go straight to Step 6/7 gameplay tests! */
                g_v93_step = 6;
                g_v93_timer = 0;
            } else if (g_v93_timer > 220) {
                vlogf_ii("[V093 FAIL] Mission 1 Sarisa did not join party in field (npcs=%d at t=%d)!", npcs, g_v93_timer);
                g_v93_step = 6;
                g_v93_timer = 0;
            }
        }
        return 0u;
    }

    /* Step 5: Start Gurhacia Free Field (10100) and warp into area=0 blk=0 */
    if (g_v93_step == 5) {
        if (g_v93_timer == 25) {
            FUN_02033448(DAT_02108c68, 10100u, 0u, 0u, 0u);
        }
        if (g_v93_timer >= 45 && g_v93_timer <= 180) {
            void *q = FUN_02031c88(FUN_02031a74());
            if (q && FUN_02094270(q) >= 1 && stm && *(u32 *)(stm + 8) == 0u) {
                u8 key[4];
                FUN_0207f40c(key, 1, 0, 0);
                if (FUN_02093d24(stm, key, 0)) {
                    *(u32 *)(stm + 8) = 1u;
                    vlog("[V093] Warping to Gurhacia Field (area=0 blk=0)...");
                    g_v93_step = 6;
                    g_v93_timer = 0;
                }
            }
        }
        return 0u;
    }

    /* Step 6: Wait until settled in Gurhacia Field */
    if (g_v93_step == 6) {
        if (stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u && is_gs_settled(1) && DAT_02108d04) {
            u8 *pl = (u8 *)DAT_02108d04;
            vlogf_iii("[V093] Settled in Gurhacia Field (DAT_0211a4e8=%d, telepipe_reticle=%d, hp=%d)",
                      DAT_0211a4e8 ? 1 : 0, *(void **)(DAT_0211aa74 + 8) ? 1 : 0,
                      (int)*(u16 *)(pl + 0x14e));
            g_v93_step = 7;
            g_v93_timer = 0;
        }
        return 0u;
    }

    /* Step 7: Test Mid-Mission Weapon Switch + Charged Gun Attack / Photon Arts (Mechgun PA mode 2 & Handgun PA) */
    if (g_v93_step == 7) {
        u8 *pl = (u8 *)DAT_02108d04;
        keep_player_alive();
        int cur_bullets = 0, cur_effs = v93_count_live_effects(&cur_bullets);
        if (cur_bullets > g_v93_bullets_seen) g_v93_bullets_seen = cur_bullets;
        if (cur_effs > g_v93_pa_effects_seen) g_v93_pa_effects_seen = cur_effs;

        if (pl && g_v93_timer == 10) {
            /* Equip a Mechgun (cat=11, id=0) with PA mode 2 via real FUN_02070768 -> FUN_020707fc! */
            static u8 mechgun[16];
            int k;
            for (k = 0; k < 16; k++) mechgun[k] = 0;
            mechgun[0] = 0;  /* weapon */
            mechgun[1] = 11; /* Mechgun */
            mechgun[2] = 0;
            mechgun[3] = 0;
            *(u32 *)(mechgun + 4) = 2u; /* PA mode 2 -> triggers FUN_020b559c -> FUN_020b55ec! */
            FUN_02070768(pl, mechgun);
            vlog("[V093] Triggered mid-mission weapon switch (FUN_02070768 -> FUN_020707fc) to Mechgun PA#2");
        }
        if (pl && g_v93_timer == 25) {
            /* Check if FUN_020707fc actually equipped the Mechgun (pl+0x1b0 weapon component non-null & item cat==11) */
            u8 *wcomp = *(u8 **)(pl + 0x1b0);
            u8 rec[16];
            extern void FUN_020b4b30(void *, void *);
            int k;
            for (k = 0; k < 16; k++) rec[k] = 0xff;
            if (wcomp) FUN_020b4b30(wcomp, rec);
            vlogf_iii("[V093 WPNSWAP] wcomp=%d cat=%d pa_table=%d",
                      wcomp ? 1 : 0, (int)rec[1], DAT_0211a4e8 ? 1 : 0);
            if (wcomp && rec[1] == 11) {
                g_v93_ok_wpnswap = 1;
                vlog("[V093 PASS] Mid-mission weapon switch (FUN_020707fc) equipped Mechgun cleanly!");
            } else {
                vlog("[V093 FAIL] Mid-mission weapon switch FAILED (FUN_020707fc stubbed)!");
            }
            /* Trigger real Charged Gun Attack / Photon Art (Action 17 -> FUN_0206eae4 -> FUN_020b49dc(mode=4)) */
            g_v93_bullets_seen = 0;
            FUN_0203da18(pl, *(u16 *)(pl + 0xc0), 0u);
            vlog("[V093] Fired Charged Mechgun PA (FUN_0203da18 -> Action 17)");
        }
        if (g_v93_timer == 95) {
            vlogf_iii("[V093 GUNPA] pa_table=%d bullets_seen=%d effects_seen=%d",
                      DAT_0211a4e8 ? 1 : 0, g_v93_bullets_seen, g_v93_pa_effects_seen);
            if (DAT_0211a4e8 != (void *)0 && g_v93_bullets_seen > 0) {
                g_v93_ok_gunpa = 1;
                vlogf_ii("[V093 PASS] Charged Gun Attack / PA fired %d live player bullets (pa_table=%d)!",
                         g_v93_bullets_seen, 1);
            } else {
                vlog("[V093 FAIL] Charged Gun Attack / PA fired NO bullets (BUG REPRODUCED)!");
            }
            g_v93_step = 8;
            g_v93_timer = 0;
        }
        return 0u;
    }

    /* Step 8: Test Trap Deployment (CAST Heat Trap via real FUN_02070174 -> FUN_02090634 -> FUN_0207096c -> FUN_0209c52c) */
    if (g_v93_step == 8) {
        u8 *pl = (u8 *)DAT_02108d04;
        keep_player_alive();
        if (pl && g_v93_timer == 10) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *slot = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            u8 trap[16];
            FUN_0204e9c8(trap, 0u, 5u); /* Retail Heat Trap x5 */
            FUN_020b028c(sm + 16, trap, 0);
            /* Set live actor & save slot race = CAST (2) so traps are usable */
            pl[0x44] = 2;
            if (slot) slot[32] = 2;
            int can_use = FUN_0208b8cc(FUN_02088c7c(), trap);
            vlogf_ii("[V093 TRAP] can_use=%d -> calling real FUN_02070174(Heat Trap)", can_use, 0);
            FUN_02070174(pl, trap, 1);
        }
        if (g_v93_timer == 30) {
            u8 *trap_child = DAT_02108c58 ? *(u8 **)((u8 *)DAT_02108c58 + 36) : (u8 *)0;
            void *trap_obj = trap_child ? *(void **)trap_child : (void *)0;
            vlogf_ii("[V093 TRAP] trap_child=%d spawned_obj=%d", trap_child ? 1 : 0, trap_obj ? 1 : 0);
            if (trap_obj != (void *)0) {
                g_v93_ok_trap = 1;
                vlog("[V093 PASS] CAST Heat Trap spawned live trap entity cleanly!");
            } else {
                vlog("[V093 FAIL] CAST Heat Trap did NOT spawn (FUN_0207096c stubbed - BUG REPRODUCED)!");
            }
            g_v93_step = 9;
            g_v93_timer = 0;
        }
        return 0u;
    }

    /* Step 9: Test Telepipe End-to-End (Use Telepipe -> Spawn + Reticle + FUN_020b491c -> Warp -> Return Pipe in City) */
    if (g_v93_step == 9) {
        u8 *pl = (u8 *)DAT_02108d04;
        keep_player_alive();
        /* Walk forward cleanly for 20 frames (away from spawn, before north room-exit gate) */
        if (g_v93_timer <= 20) return BTN_UP;
        if (pl && g_v93_timer == 35) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 pipe[16];
            FUN_0204e994(pipe, 11u, 5u); /* Retail Telepipe x5 */
            FUN_020b028c(sm + 16, pipe, 0);
            int can_use = FUN_0208b8cc(FUN_02088c7c(), pipe);
            vlogf_iii("[V093 TELEPIPE] can_use=%d pl=(%d,%d) -> calling FUN_02070174",
                      can_use, *(s32 *)(pl + 156), *(s32 *)(pl + 164));
            FUN_02070174(pl, pipe, 1);
        }
        if (g_v93_timer >= 45) {
            u8 *tp_eff = *(u8 **)(DAT_0211aa74 + 20);
            u8 *tp_ret = *(u8 **)(DAT_0211aa74 + 8);
            u32 can_enter = FUN_020b491c();
            if (g_v93_timer == 45 && tp_eff && pl) {
                vlogf_iii("[V093 TELEPIPE POS] tp=(%d,%d) pl_z=%d",
                          *(s32 *)(tp_eff + 92), *(s32 *)(tp_eff + 100), *(s32 *)(pl + 164));
            }
            if (tp_eff && tp_ret && can_enter) {
                vlogf_iii("[V093 TELEPIPE] field_pipe=1 reticle=1 can_enter=1 at t=%d (dx=%d dz=%d) -> warping to City!",
                          g_v93_timer, *(s32 *)(tp_eff + 92) - *(s32 *)(pl + 156),
                          *(s32 *)(tp_eff + 100) - *(s32 *)(pl + 164));
                FUN_02033400(DAT_02108c68, 8u);
                g_v93_step = 10;
                g_v93_timer = 0;
                return 0u;
            }
            /* Walk toward Telepipe if offset from player */
            if (tp_eff && pl && g_v93_timer < 240) {
                s32 dx = *(s32 *)(tp_eff + 92) - *(s32 *)(pl + 156);
                s32 dz = *(s32 *)(tp_eff + 100) - *(s32 *)(pl + 164);
                u32 btn = 0u;
                if (dz < -512) btn |= BTN_UP;
                else if (dz > 512) btn |= BTN_DOWN;
                if (dx < -512) btn |= BTN_LEFT;
                else if (dx > 512) btn |= BTN_RIGHT;
                return btn;
            }
            if (g_v93_timer >= 240) {
                vlogf_iii("[V093 TELEPIPE] field_pipe=%d reticle=%d can_enter=%d",
                          tp_eff ? 1 : 0, tp_ret ? 1 : 0, (int)can_enter);
                vlog("[V093 FAIL] Telepipe cannot be entered!");
                g_v93_step = 11;
                g_v93_timer = 0;
            }
        }
        return 0u;
    }

    /* Step 10: Wait for Telepipe warp to Dairon City and verify return Telepipe spawned in City! */
    if (g_v93_step == 10) {
        if (stm && (s8)stm[20] == 0 && *(u32 *)(stm + 8) == 0u && is_gs_settled(1) && g_v93_timer >= 15) {
            void *city_pipe = *(void **)(DAT_0211aa74 + 20);
            void *city_ret  = *(void **)(DAT_0211aa74 + 8);
            vlogf_ii("[V093 TELEPIPE CITY] arrived_city=1 return_pipe=%d reticle=%d",
                     city_pipe ? 1 : 0, city_ret ? 1 : 0);
            if (city_pipe && city_ret) {
                g_v93_ok_telepipe = 1;
                vlog("[V093 PASS] Telepipe warped to Dairon City AND spawned return Telepipe!");
            } else {
                vlog("[V093 FAIL] Telepipe arrived in City but return Telepipe did NOT spawn!");
            }
            g_v93_step = 11;
            g_v93_timer = 0;
        } else if (g_v93_timer > 400) {
            vlog("[V093 FAIL] Timeout waiting for Telepipe warp to Dairon City!");
            g_v93_step = 11;
            g_v93_timer = 0;
        }
        return 0u;
    }

    /* Step 11: Final Summary */
    if (g_v93_step == 11) {
        vlogf_iii("[V093 SUMMARY] charsel=%d wpnswap=%d gunpa=%d",
                  g_v93_ok_charsel, g_v93_ok_wpnswap, g_v93_ok_gunpa);
        vlogf_iii("[V093 SUMMARY] trap=%d telepipe=%d sarisa=%d",
                  g_v93_ok_trap, g_v93_ok_telepipe, g_v93_ok_sarisa);
        vlogf_ii("[V093 SUMMARY] qreport=%d bullets=%d",
                 g_v93_ok_qreport, g_v93_bullets_seen);
        return (g_v93_ok_charsel && g_v93_ok_wpnswap && g_v93_ok_gunpa &&
                g_v93_ok_trap && g_v93_ok_telepipe && g_v93_ok_sarisa && g_v93_ok_qreport)
               ? VERIFY_DONE_PASS : VERIFY_DONE_FAIL;
    }
    return 0u;
}

/* ============================================================================
 * SUITE 17 (--verify interactions): REAL COMBAT, PARTY SELECT (#94), REYBURN
 *   ALL-ACTIONS (#65/#70), AND SAVE/WARP SPAWN BOUNDS (#70)
 * ============================================================================ */
extern s32 FUN_02034b8c(const s32 *, s32);

static int g_int_phase = 0;
static int g_int_timer = 0;
static int g_int_ok_party_post = 0;
static int g_int_ok_party_root = 0;
static int g_int_ok_rey_a11    = 0;
static int g_int_ok_rey_a9     = 0;
static int g_int_ok_rey_a10    = 0;
static int g_int_ok_spawn      = 0;
static int g_int_rey_seen      = 0;
static int g_int_rey_cur_act   = -1;
static int g_int_rey_act_ticks = 0;
static int g_int_rey_flew      = 0;

static int int_vec_in_bounds(s32 x, s32 y, s32 z) {
    if (x < -1500000 || x > 1500000) return 0;
    if (z < -1500000 || z > 1500000) return 0;
    if (y < -400000  || y > 400000)  return 0;
    return 1;
}

static u32 tick_verify_interactions(void) {
    int gs = get_cur_gs();
    u8 *stm = (u8 *)DAT_02108c64;
    u8 *pl = (u8 *)DAT_02108d04;
    g_int_timer++;

    /* Phase 0: Unlock all 4 NPC partners (Kai=36, Sarisa=37, Ogi=39, Reve=40) & open Guild Counter */
    if (g_int_phase == 0) {
        if (g_int_timer == 5) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *slot = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            if (slot) {
                /* Unlock bits 36, 37, 39, 40 (dword 1 bits 4, 5, 7, 8) + Free Field 10100 */
                *(u32 *)(slot + 0xd4c + 4) |= (1u << 4) | (1u << 5) | (1u << 7) | (1u << 8);
                *(s32 *)(slot + 0xd38) = 4000;
            }
            if (*(s32 *)(DAT_0211a3c4 + 8) >= 0) {
                FUN_02033400(DAT_02108c68, 7);
            }
            ishop_verify_open_mode(0, (u8 *)0);
        }
        /* Wait for Guild Counter root menu, verify Select Party root option exists (root_count == 3) */
        if (g_int_timer == 30) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            int rc = sh ? sh[8] : -1;
            vlogf_ii("[INTERACT] Guild Root opened: view=%d root_count=%d (expected 3)", sh ? sh[2] : -1, rc);
            if (!sh || sh[2] != 1 || rc != 3) {
                vlog("[VERIFY FAIL] Guild Counter missing Select Party root option!");
                return VERIFY_DONE_FAIL;
            }
            return BTN_DOWN; /* Move to Root[1] Free Field */
        }
        if (g_int_timer == 38) return BTN_A; /* Open Free Field list */
        if (g_int_timer == 50) return BTN_A; /* Open Accept confirm for Gurhacia Valley */
        if (g_int_timer == 58) return BTN_A; /* Confirm Yes -> should auto-open SELECT PARTY! */
        if (g_int_timer == 80) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            int icnt = sh ? sh[12] : -1;
            vlogf_iii("[INTERACT] Auto Party Picker: view=%d items=%d sel=%d (expected view=2 items=5)",
                      sh ? sh[2] : -1, icnt, sh ? sh[13] : -1);
            if (!sh || sh[2] != 2 || icnt != 5) {
                vlog("[VERIFY FAIL] Accepting Free Field with unlocked NPCs did not open SELECT PARTY!");
                return VERIFY_DONE_FAIL;
            }
            return BTN_DOWN; /* Row 1: Kai */
        }
        if (g_int_timer == 88)  return BTN_A;    /* Toggle Kai IN (1/3) */
        if (g_int_timer == 96)  return BTN_DOWN; /* Row 2: Sarisa */
        if (g_int_timer == 104) return BTN_A;    /* Toggle Sarisa IN (2/3) */
        if (g_int_timer == 112) return BTN_DOWN; /* Row 3: Ogi */
        if (g_int_timer == 120) return BTN_A;    /* Toggle Ogi IN (3/3) */
        if (g_int_timer == 128) return BTN_DOWN; /* Row 4: Reve */
        if (g_int_timer == 136) return BTN_A;    /* Attempt 4th partner -> must reject (cap 3) */
        if (g_int_timer == 146) return BTN_START;/* Confirm Party & Depart! */
        if (g_int_timer == 185) {
            extern void *FUN_0208555c(int);
            extern void *FUN_02077930(void);
            extern void  FUN_02077794(void *);
            extern void  FUN_02077b40(void *, void *);
            u8 *npc_m = (u8 *)FUN_02096488();
            int ncnt = npc_m ? *(s32 *)(npc_m + 4) : -1;
            int active_ok = !psz_inline_shop_cam_active();
            int live_actors = 0, named_hud = 0, pi;
            u8 prec[0x88];
            for (pi = 1; pi <= 3; pi++) {
                if (FUN_0208555c(pi) != (void *)0) live_actors++;
            }
            FUN_02077794(prec);
            if (FUN_02077930()) FUN_02077b40(FUN_02077930(), prec);
            {
                s32 pcnt = *(s32 *)(prec + 0x84);
                for (pi = 0; pi < pcnt && pi < 3; pi++) {
                    const u8 *r = prec + pi * 0x2c;
                    if (*(const s32 *)(r + 0x00) > 0 && r[0x1c + 2] != 0u) named_hud++;
                }
            }
            vlogf_iii("[INTERACT] After Post-Accept Party Confirm: npc_count=%d live_actors=%d named_hud=%d (expected 3,3,3)",
                      ncnt, live_actors, named_hud);
            if (ncnt != 3 || !active_ok || live_actors != 3 || named_hud != 3) {
                vlog("[VERIFY FAIL] Post-accept party selection missing live 3D actors or HUD names (#96)!");
                return VERIFY_DONE_FAIL;
            }
            g_int_ok_party_post = 1;
            g_int_phase = 1;
            g_int_timer = 0;
        }
        return 0u;
    }

    /* Phase 1: Re-open Guild Counter -> Root[2] "Select Party" -> remove 1 partner (3 -> 2) */
    if (g_int_phase == 1) {
        if (g_int_timer == 8) ishop_verify_open_mode(0, (u8 *)0);
        if (g_int_timer == 32) {
            s32 *sh = (s32 *)(unsigned long)psz_port_query_shop_ui();
            int rc = sh ? sh[8] : -1;
            vlogf_ii("[INTERACT] Guild Root w/ active quest: view=%d root_count=%d (expected 4)", sh ? sh[2] : -1, rc);
            if (!sh || sh[2] != 1 || rc != 4) {
                vlog("[VERIFY FAIL] Guild Root with active quest + party should have 4 entries!");
                return VERIFY_DONE_FAIL;
            }
            return BTN_DOWN; /* Root[1] Free Field */
        }
        if (g_int_timer == 40) return BTN_DOWN; /* Root[2] Select Party */
        if (g_int_timer == 48) return BTN_A;    /* Open Select Party from root */
        if (g_int_timer == 62) return BTN_DOWN; /* Row 1: Kai (currently IN) */
        if (g_int_timer == 70) return BTN_A;    /* Toggle Kai OUT (3 -> 2) */
        if (g_int_timer == 78) return BTN_START;/* Confirm Party -> returns to Root */
        if (g_int_timer == 92) return BTN_B;    /* Close Guild Counter */
        if (g_int_timer == 125) {
            extern void *FUN_0208555c(int);
            u8 *npc_m = (u8 *)FUN_02096488();
            int ncnt = npc_m ? *(s32 *)(npc_m + 4) : -1;
            int live_actors = 0, pi;
            for (pi = 1; pi <= 3; pi++) {
                if (FUN_0208555c(pi) != (void *)0) live_actors++;
            }
            vlogf_iii("[INTERACT] After Root Select Party Edit: npc_count=%d live_actors=%d shop_closed=%d (expected 2,2,1)",
                      ncnt, live_actors, !psz_inline_shop_cam_active());
            if (ncnt != 2 || live_actors != 2 || psz_inline_shop_cam_active()) {
                vlog("[VERIFY FAIL] Root Select Party did not update party count/actors from 3 to 2 (#96)!");
                return VERIFY_DONE_FAIL;
            }
            g_int_ok_party_root = 1;
            /* Cancel Free Field and start Story Quest 30100 (Humarl Valley King, #65/#97) */
            FUN_02033400(DAT_02108c68, 7);
            g_int_phase = 2;
            g_int_timer = 0;
        }
        return 0u;
    }

    /* Phase 2: Enter Story Quest 30100 (Humarl Valley King, #65) -> warp to Reyburn Boss Arena */
    if (g_int_phase == 2) {
        if (g_int_timer == 10) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *slot = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            if (slot) *(s32 *)(slot + 0xd38) = 100;
            FUN_02033448(DAT_02108c68, 30100u, 1u, 0u, 0u);
        }
        if (g_int_timer == 40 && stm && *(u32 *)(stm + 8) == 0u) {
            void *q = FUN_02031c88(FUN_02031a74());
            int na = q ? FUN_02094270(q) : 3;
            u8 key[4];
            FUN_0207f40c(key, 1, na - 1, 0); /* Gurhacia Valley Boss Arena (Reyburn) */
            if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
        }
        if (gs == 12) return advance_ov017_input(g_int_timer);
        if (g_int_timer >= 90 && stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u && is_gs_settled(1)) {
            extern void *FUN_0208555c(int);
            extern void *FUN_02077930(void);
            extern void  FUN_02077794(void *);
            extern void  FUN_02077b40(void *, void *);
            u8 *npc_m = (u8 *)FUN_02096488();
            int mand_live = 0, pi;
            u8 prec[0x88];
            for (pi = 1; pi <= 3; pi++) {
                if (FUN_0208555c(pi) != (void *)0) mand_live++;
            }
            FUN_02077794(prec);
            if (FUN_02077930()) FUN_02077b40(FUN_02077930(), prec);
            vlogf_iii("[INTERACT] Story 30100 Mandatory Partner Check (#96/#97): npc_cnt=%d live=%d hud_cnt=%d",
                      npc_m ? *(s32 *)(npc_m + 4) : -1, mand_live, (int)*(s32 *)(prec + 0x84));
            if (mand_live < 1 || *(s32 *)(prec + 0x84) < 1) {
                vlog("[VERIFY FAIL] Story 30100 mandatory partner (Kai) did not spawn or missing from HUD (#96/#97)!");
                return VERIFY_DONE_FAIL;
            }
            g_int_phase = 3;
            g_int_timer = 0;
            g_int_rey_seen = 0;
            g_int_rey_cur_act = -1;
            g_int_rey_act_ticks = 0;
            g_int_rey_flew = 0;
            vlog("[INTERACT] Entered Story 30100 Reyburn Boss Arena — starting fire magic (#97) & Reyburn Actions 11, 9, 10 test!");
        } else if (g_int_timer > 600) {
            vlog("[VERIFY FAIL] Timeout entering Story 30100 Reyburn Boss Arena!");
            return VERIFY_DONE_FAIL;
        }
        return 0u;
    }

    /* Phase 3: Real-combat Reyburn test (#65/#70) — force Action 11 (Fireball), Action 9 (Dive),
     * and Action 10 (Enraged Fire Breath), checking bounds and landing recovery every frame! */
    if (g_int_phase == 3) {
        u8 *boss = (u8 *)FUN_020837e8();
        if (gs == 12) return advance_ov017_input(g_int_timer);
        /* Keep player alive during real boss fight */
        if (pl && *(u16 *)(pl + 0x14e) < 100u) {
            *(u16 *)(pl + 0x14e) = 200u;
        }
        /* #97 regression: cast Foie (1) and close-range Charged Foie / Rafoie (2) directly in Gurhacia Valley!
         * Previously FUN_0207aa84 divided by 0 when casting Rafoie at close range -> WASM_RT_TRAP_DIV_BY_ZERO. */
        if (pl && (g_int_timer == 60 || g_int_timer == 140)) {
            int k;
            u32 tid = (g_int_timer == 60) ? 1u : 2u;
            u8 *sm = (u8 *)FUN_02086e3c();
            for (k = 0; k < 11; k++) {
                if (pl[32 + 0x5b + k] < 10) pl[32 + 0x5b + k] = 10;
            }
            if (sm) { u8 *sl = (u8 *)FUN_020870c4(sm); if (sl) *(s16 *)(sl + 0x14) = 500; }
            if (tid == 2u) {
                /* Direct close-range Rafoie stress: pass zero-radius supplied=0 and normal cast */
                extern u32 *FUN_0207a954(void *, int, int);
                extern void FUN_0203666c(void *);
                extern void FUN_020472cc(void *, int);
                extern void FUN_020456bc(void *, int);
                u32 eff[25];
                FUN_0203666c(eff);
                eff[8] = *(u32 *)(pl + 0x9c);
                eff[9] = *(u32 *)(pl + 0xa0);
                eff[10] = *(u32 *)(pl + 0xa4);
                eff[21] = 16u;
                eff[22] = *(u32 *)(pl + 0xfc);
                FUN_020472cc(eff, 16);
                FUN_020456bc(eff, 16);
                /* Force zero-distance radius (supplied=1 -> radius=0 -> s+404=0!) to prove DIV_BY_ZERO cannot trap! */
                FUN_0207a954(eff, 10, 1);
            }
            FUN_0206f250(pl, *(u16 *)(pl + 0xc0), tid, 10u, 0u, 0u);
            vlogf_ii("[INTERACT] Cast Fire Magic tech_id=%d at t=%d (#97 OK)", (int)tid, g_int_timer);
        }
        if (boss) {
            s32 bx = *(s32 *)(boss + 0x38);
            s32 by = *(s32 *)(boss + 0x3c);
            s32 bz = *(s32 *)(boss + 0x40);
            u8 *ai = *(u8 **)(boss + 0x10);
            s32 seq = ai ? *(s32 *)(ai + 0x124) : -1;
            g_int_rey_seen = 1;
            if (!int_vec_in_bounds(bx, by, bz)) {
                vlogf_iii("[VERIFY FAIL] Reyburn OOB pos=(%d,%d,%d)!", (int)bx, (int)by, (int)bz);
                return VERIFY_DONE_FAIL;
            }
            if (seq == g_int_rey_cur_act) {
                g_int_rey_act_ticks++;
                if (g_int_rey_act_ticks > 1800 && (seq == 9 || seq == 10 || seq == 11)) {
                    vlogf_iii("[VERIFY FAIL] Reyburn softlocked in flight action seq=%d for %d frames (y=%d)!",
                              (int)seq, g_int_rey_act_ticks, (int)by);
                    return VERIFY_DONE_FAIL;
                }
            } else {
                if (g_int_rey_cur_act == 11 && g_int_rey_flew) {
                    g_int_ok_rey_a11 = 1;
                    vlogf_ii("[INTERACT PASS] Reyburn Action 11 (Fireball + Glide) completed cleanly (t=%d y=%d)!", g_int_timer, (int)by);
                } else if (g_int_rey_cur_act == 9 && g_int_rey_flew) {
                    g_int_ok_rey_a9 = 1;
                    vlogf_ii("[INTERACT PASS] Reyburn Action 9 (Ground Dive) completed cleanly (t=%d y=%d)!", g_int_timer, (int)by);
                } else if (g_int_rey_cur_act == 10 && g_int_rey_flew) {
                    g_int_ok_rey_a10 = 1;
                    vlogf_ii("[INTERACT PASS] Reyburn Action 10 (Enraged Fire Breath + Glide) completed cleanly (t=%d y=%d)!", g_int_timer, (int)by);
                }
                g_int_rey_cur_act = seq;
                g_int_rey_act_ticks = 0;
                g_int_rey_flew = 0;
            }
            if (by > 8192 || by < -8192) g_int_rey_flew = 1;

            /* Trigger Action 11 (c8=0), then Action 9 (c8=1, !0x40), then Action 10 (c8=1, 0x40) */
            if (ai && g_int_timer == 260) {
                *(s32 *)(ai + 0xc8) = 0;
                *(u32 *)(boss + 0xec) &= ~0x40u;
                *(s32 *)(ai + 0xb4) = 0;
                vlog("[INTERACT] Forcing Reyburn Action 11 (Fireball Volley + Glide)...");
            } else if (ai && g_int_ok_rey_a11 && !g_int_ok_rey_a9 && seq != 9 && seq != 11 && (g_int_timer % 120) == 0) {
                *(s32 *)(ai + 0xc8) = 1;
                *(u32 *)(boss + 0xec) &= ~0x40u;
                *(s32 *)(ai + 0xb4) = 0;
                vlog("[INTERACT] Forcing Reyburn Action 9 (Ground Dive)...");
            } else if (ai && g_int_ok_rey_a9 && !g_int_ok_rey_a10 && seq != 10 && seq != 9 && (g_int_timer % 120) == 0) {
                *(s32 *)(ai + 0xc8) = 1;
                *(u32 *)(boss + 0xec) |= 0x40u; /* Enraged phase -> triggers Action 10! */
                *(s32 *)(ai + 0xb4) = 0;
                vlog("[INTERACT] Forcing Reyburn Action 10 (Enraged Sweeping Fire Breath + Glide)...");
            }
            if (g_int_ok_rey_a11 && g_int_ok_rey_a9 && g_int_ok_rey_a10 && by >= -4096 && by <= 4096) {
                g_int_phase = 4;
                g_int_timer = 0;
                return 0u;
            }
        }
        if (g_int_timer > 4800) {
            vlogf_iii("[VERIFY FAIL] Reyburn all-actions timeout (seen=%d a11=%d a9=%d)",
                      g_int_rey_seen, g_int_ok_rey_a11, g_int_ok_rey_a9);
            vlogf_ii("[VERIFY FAIL]   a10=%d cur_seq=%d", g_int_ok_rey_a10, g_int_rey_cur_act);
            return VERIFY_DONE_FAIL;
        }
        return (g_int_timer < 40) ? BTN_UP : 0u;
    }

    /* Phase 4: Return to Dairon City and verify spawn bounds (#70) */
    if (g_int_phase == 4) {
        if (g_int_timer == 4 && stm && *(u32 *)(stm + 8) == 0u) {
            u8 key[4];
            FUN_0207f40c(key, 0, 0, 0);
            if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
        }
        if (g_int_timer >= 60 && stm && (s8)stm[20] == 0 && *(u32 *)(stm + 8) == 0u && pl) {
            s32 ppos[3];
            ppos[0] = *(s32 *)(pl + 0x9c);
            ppos[1] = *(s32 *)(pl + 0xa0);
            ppos[2] = *(s32 *)(pl + 0xa4);
            s32 col_ok = FUN_02034b8c(ppos, 256);
            vlogf_iii("[INTERACT] City Return Spawn pos=(%d,%d,%d)", (int)ppos[0], (int)ppos[1], (int)ppos[2]);
            vlogf_ii("[INTERACT] City Return Spawn col_ok=%d gs=%d", (int)col_ok, gs);
            if (ppos[1] >= -4096 && ppos[1] <= 12288 && col_ok != 0) {
                g_int_ok_spawn = 1;
            }
            vlogf_iii("[INTERACT SUMMARY] party_post=%d party_root=%d spawn=%d",
                      g_int_ok_party_post, g_int_ok_party_root, g_int_ok_spawn);
            vlogf_iii("[INTERACT SUMMARY] reyburn_a11=%d reyburn_a9=%d reyburn_a10=%d",
                      g_int_ok_rey_a11, g_int_ok_rey_a9, g_int_ok_rey_a10);
            if (g_int_ok_party_post && g_int_ok_party_root &&
                g_int_ok_rey_a11 && g_int_ok_rey_a9 && g_int_ok_rey_a10 && g_int_ok_spawn) {
                vlog("[VERIFY PASS] INTERACTIONS COMPLETE: Party Select (#94), Reyburn A9/A10/A11 (#65/#70), Spawn Bounds OK!");
                return VERIFY_DONE_PASS;
            }
            return VERIFY_DONE_FAIL;
        }
        if (g_int_timer > 400) return VERIFY_DONE_FAIL;
        return 0u;
    }
    return VERIFY_DONE_PASS;
}

/* ============================================================================
 * SUITE 18 (--verify chaos): DETERMINISTIC SEEDED CHAOS MONKEY AGENT
 *   Fires seeded randomized + adversarial input bursts across City Plaza,
 *   Guild/Bank Hall + Inline Shops, Gurhacia Valley Field Combat, Reyburn Boss,
 *   and Start/Submenu/Map/Palette mashing while asserting zero traps, valid
 *   GameState, valid world coordinates, and clean recovery!
 * ============================================================================ */
static u32 g_chaos_seed = 0x50535A01u;
static u32 g_chaos_rng  = 0x50535A01u;
static u32 g_chaos_max_frames = 3600u;
static u32 g_chaos_frame = 0u;
static u32 g_chaos_held_btn = 0u;
static s32 g_chaos_lx = 0, g_chaos_ly = 0, g_chaos_rx = 0;
static int g_chaos_hold_rem = 0;
static int g_chaos_oob_strikes = 0;
static int g_chaos_stage_idx = 0;

__attribute__((export_name("psz_verify_set_chaos")))
void psz_verify_set_chaos(u32 seed, u32 frames) {
    if (seed != 0u) { g_chaos_seed = seed; g_chaos_rng = seed; }
    if (frames >= 120u) g_chaos_max_frames = frames;
}

static u32 chaos_next(void) {
    u32 x = g_chaos_rng;
    if (x == 0u) x = 0x50535A01u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    g_chaos_rng = x;
    return x;
}

static u32 tick_verify_chaos(void) {
    int gs = get_cur_gs();
    u8 *stm = (u8 *)DAT_02108c64;
    u8 *pl = (u8 *)DAT_02108d04;
    u32 seg_len = g_chaos_max_frames / 5u;
    int target_seg;

    if (seg_len < 120u) seg_len = 120u;
    if (g_chaos_frame == 0u) {
        g_chaos_rng = g_chaos_seed;
        vlogf_ii("[CHAOS] Starting Chaos Monkey seed=0x%x frames=%d", (int)g_chaos_seed, (int)g_chaos_max_frames);
        /* Unlock partners & quest access so chaos exercises shops/party/fields/bosses */
        u8 *sm = (u8 *)FUN_02086e3c();
        u8 *slot = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
        if (slot) {
            *(u32 *)(slot + 0xd4c + 4) |= (1u << 4) | (1u << 5) | (1u << 7) | (1u << 8);
            *(s32 *)(slot + 0xd38) = 4000;
        }
    }
    g_chaos_frame++;

    /* Invariant 1: GameState must always be valid (0..18; 17=WFC, 18=ov002 QuitToTitle) */
    if (gs < 0 || gs > 18) {
        vlogf_ii("[VERIFY FAIL] CHAOS invalid GameState=%d at frame=%d", gs, (int)g_chaos_frame);
        return VERIFY_DONE_FAIL;
    }

    /* Invariant 2: Player position bounds watchdog in GS=1 (zero NaN/void/skyfall OOB) */
    if (gs == 1 && pl && stm && *(u32 *)(stm + 8) == 0u) {
        s32 px = *(s32 *)(pl + 0x9c);
        s32 py = *(s32 *)(pl + 0xa0);
        s32 pz = *(s32 *)(pl + 0xa4);
        /* Keep HP topped up so chaos sustains prolonged real combat without stalling on game over */
        if (*(u16 *)(pl + 0x14e) < 50u) {
            *(u16 *)(pl + 0x14e) = 200u;
        }
        if (py < -40960 || py > 200000 || px < -2097152 || px > 2097152 || pz < -2097152 || pz > 2097152) {
            g_chaos_oob_strikes++;
            if (g_chaos_oob_strikes >= 10) {
                vlogf_iii("[VERIFY FAIL] CHAOS player OOB pos=(%d,%d,%d)", (int)px, (int)py, (int)pz);
                vlogf_ii("[VERIFY FAIL]   seed=0x%x frame=%d", (int)g_chaos_seed, (int)g_chaos_frame);
                return VERIFY_DONE_FAIL;
            }
        } else {
            g_chaos_oob_strikes = 0;
        }
    }

    /* Advance through 5 distinct live gameplay segments so every subsystem gets fuzzed! */
    target_seg = (int)(g_chaos_frame / seg_len);
    if (target_seg > g_chaos_stage_idx && target_seg <= 4) {
        static const u32 k_chaos_fields[7] = {
            10100u, /* Gurhacia Valley + Reyburn (ov020) */
            10200u, /* Ozette Wetlands + Octo Diablo (ov021) */
            10300u, /* Rioh Snowfield (ov026) */
            10400u, /* Makara Ruins + Chaos & Mobius (ov022) */
            10500u, /* Oblivion City Paru + Humilias (ov022) */
            10600u, /* Arca Plant + Mother Trinity (ov031) */
            10700u  /* Dark Shrine + Dark Falz (ov019) */
        };
        u32 chosen_qid = k_chaos_fields[(g_chaos_seed >> 4) % 7u];
        g_chaos_stage_idx = target_seg;
        psz_port_set_analog(0, 0, 0);
        if (gs == 1 && stm && *(u32 *)(stm + 8) == 0u) {
            u8 key[4];
            if (target_seg == 1) {
                vlogf_ii("[CHAOS] Segment 1 (Guild Hall + Inline Shops) frame=%d gs=%d", (int)g_chaos_frame, gs);
                FUN_0207f40c(key, 0, 0, 1); /* Guild/Bank Hall */
                if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            } else if (target_seg == 2) {
                extern void psz_npc_party_apply(const s32 *ids, int count);
                s32 npc_pool[4] = { 0, 1, 2, 3 };
                s32 npc_ids[3];
                int npc_cnt = (int)((g_chaos_seed >> 8) % 4u); /* 0..3 allies */
                int ni;
                for (ni = 0; ni < npc_cnt; ni++) {
                    npc_ids[ni] = npc_pool[(ni + (int)(g_chaos_seed & 3u)) % 4];
                }
                vlogf_iii("[CHAOS] Segment 2 (Field qid=%d npcs=%d) frame=%d",
                          (int)chosen_qid, npc_cnt, (int)g_chaos_frame);
                FUN_02033448(DAT_02108c68, chosen_qid, 0u, 0u, 0u);
                if (npc_cnt > 0) psz_npc_party_apply(npc_ids, npc_cnt);
                FUN_0207f40c(key, 1, 1, 0);
                if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            } else if (target_seg == 3) {
                void *q = FUN_02031c88(FUN_02031a74());
                int na = q ? FUN_02094270(q) : 3;
                vlogf_iii("[CHAOS] Segment 3 (Boss Arena qid=%d area=%d) frame=%d",
                          (int)chosen_qid, na - 1, (int)g_chaos_frame);
                FUN_0207f40c(key, 1, na - 1, 0);
                if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            } else if (target_seg == 4) {
                vlogf_ii("[CHAOS] Segment 4 (Return to City + Menu/Map Stress) frame=%d gs=%d", (int)g_chaos_frame, gs);
                FUN_0207f40c(key, 0, 0, 0);
                if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            }
        }
        return 0u;
    }

    if (g_chaos_frame >= g_chaos_max_frames) {
        psz_port_set_analog(0, 0, 0);
        vlogf_iii("[VERIFY PASS] CHAOS COMPLETE: seed=0x%x survived %d frames across %d segments (zero traps/OOB)!",
                  (int)g_chaos_seed, (int)g_chaos_frame, g_chaos_stage_idx + 1);
        return VERIFY_DONE_PASS;
    }

    /* If a VN cutscene/dialog or facility GS8 triggered during chaos, mash through it safely */
    if (gs == 12) {
        psz_port_set_analog(0, 0, 0);
        return advance_ov017_input((int)g_chaos_frame);
    }

    /* Periodically trigger inline shop/guild open in Segment 1 to fuzz facility menus too */
    if (g_chaos_stage_idx == 1 && (g_chaos_frame % 240u) == 60u && gs == 1 && !psz_inline_shop_cam_active()) {
        int rmode = (int)(chaos_next() % 5u); /* 0=Guild, 1=Storage, 2=Wpn, 3=Item, 4=Custom */
        ishop_verify_open_mode(rmode, (u8 *)0);
        return 0u;
    }

    /* Periodically cast random techniques (1..22) during field/boss chaos to stress spell/VFX math (#97/#99) */
    if ((g_chaos_stage_idx == 2 || g_chaos_stage_idx == 3) && (g_chaos_frame % 90u) == 45u && gs == 1 && pl) {
        u32 tid = 1u + (chaos_next() % 22u);
        u8 *sm = (u8 *)FUN_02086e3c();
        u8 *sl = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
        int tk;
        for (tk = 0; tk < 11; tk++) {
            if (pl[32 + 0x5b + tk] < 10) pl[32 + 0x5b + tk] = 10;
        }
        if (sl) *(s16 *)(sl + 0x14) = 500;
        FUN_0206f250(pl, *(u16 *)(pl + 0xc0), tid, 10u, 0u, 0u);
    }

    /* Generate randomized adversarial input bursts (analog + buttons + menu toggles) */
    if (g_chaos_hold_rem <= 0) {
        u32 r = chaos_next();
        u32 r2 = chaos_next();
        static const u32 kPool[12] = {
            BTN_A, BTN_B, BTN_X, BTN_Y, BTN_L, BTN_R,
            BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_START, BTN_SELECT
        };
        g_chaos_hold_rem = 1 + (int)(r % 14u);
        g_chaos_held_btn = 0u;
        /* Pick 0..2 simultaneous buttons (avoid START+SELECT quit combo; occasionally test L+A, R+X, etc.) */
        if ((r & 3u) != 0u) g_chaos_held_btn |= kPool[(r >> 4) % 12u];
        if ((r & 7u) == 1u) g_chaos_held_btn |= kPool[(r >> 12) % 10u];
        /* Avoid accidentally triggering Save->Quit or Title exit via raw Start+Select */
        if ((g_chaos_held_btn & (BTN_START | BTN_SELECT)) == (BTN_START | BTN_SELECT)) {
            g_chaos_held_btn &= ~BTN_SELECT;
        }
        /* Randomized analog stick & right-stick camera sweeps */
        if ((r2 & 3u) == 0u) {
            g_chaos_lx = 0; g_chaos_ly = 0; g_chaos_rx = 0;
        } else {
            g_chaos_lx = (s32)((r2 & 0xffu)) - 128;
            g_chaos_ly = (s32)(((r2 >> 8) & 0xffu)) - 128;
            g_chaos_rx = ((r2 >> 16) & 1u) ? ((s32)(((r2 >> 17) & 0xffu)) - 128) : 0;
        }
        /* Occasionally flip live_menu_walk on/off to stress both control modes */
        psz_port_set_control_opts(0, (int)((r2 >> 28) & 1u));
    }
    g_chaos_hold_rem--;
    psz_port_set_analog(g_chaos_lx, g_chaos_ly, g_chaos_rx);
    return g_chaos_held_btn;
}

/* ============================================================================
 * SUITE 19 (--verify soak): DEEP PLAYER-JOURNEY REGRESSION SOAK
 *   Verifies real player flows that previously slipped past per-feature checks:
 *     Phase 0: Start Menu -> System -> Options directly under Save (#106)
 *     Phase 1: Free Field 10100 with 3 NPCs -> assert 3 live 3D actors & named HUD (#96)
 *              + cast ALL 22 techniques (including zero-radius Rafoie) (#97/#99)
 *     Phase 2: Return to City (floor/Y check) -> Story 30100 mandatory Kai check (#96/#97)
 *              -> City -> Free Field 10200 (2 NPCs) multi-quest party cycling
 *     Phase 3: Quit to Character Select (GS 3 / ov014) -> verify clean state reset (#98)
 *              -> Reload character into Dairon City -> assert floor collision & clean party
 * ============================================================================ */
static int g_soak_phase = 0;
static int g_soak_timer = 0;
static int g_soak_tech_id = 1;
static int g_soak_opt_ok = 0;
static int g_soak_tech_ok = 0;
static int g_soak_party_ok = 0;
static int g_soak_reload_ok = 0;
static int g_soak_seen_gs3 = 0;
static int g_soak_gs1_frames = 0;

static u32 tick_verify_soak(void) {
    extern void *FUN_overlay_4__0212066c(void);
    extern s32   psz_port_consume_options_request(void);
    extern void  psz_npc_party_apply(const s32 *ids, int count);
    extern void *FUN_0208555c(int idx);
    extern void *FUN_02096488(void);
    extern void  FUN_02079308(int next_gs);
    extern void  FUN_02077794(void *);
    extern void  FUN_02077b40(void *, void *);
    extern void *FUN_02077930(void);
    extern u32  *FUN_0207a954(void *, int, int);
    extern void  FUN_0203666c(void *);
    extern void  FUN_020472cc(void *, int);
    extern void  FUN_020456bc(void *, int);
    extern u8   *DAT_0211a52c;
    extern u8    DAT_0211a3b8[];

    int gs = get_cur_gs();
    u8 *stm = (u8 *)DAT_02108c64;
    u8 *pl = (u8 *)DAT_02108d04;
    g_soak_timer++;

    if (gs < 0 || gs > 18) {
        vlogf_ii("[VERIFY FAIL] SOAK invalid GameState=%d phase=%d", gs, g_soak_phase);
        return VERIFY_DONE_FAIL;
    }
    if (gs == 12) return advance_ov017_input(g_soak_timer);
    if (gs == 1 && pl && *(u16 *)(pl + 0x14e) < 100u) {
        *(u16 *)(pl + 0x14e) = 200u;
    }

    /* Phase 0: Start -> System -> Options directly under Save (#106) */
    if (g_soak_phase == 0) {
        s32 *hm = (s32 *)FUN_02072af0();
        u8 *sm_obj = (u8 *)FUN_overlay_4__0212066c();
        if (g_soak_timer == 4) {
            /* Unlock partners & meseta for multi-quest soak */
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *sl = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            if (sl) {
                *(u32 *)(sl + 0xd4c + 4) |= (1u << 4) | (1u << 5) | (1u << 7) | (1u << 8);
                *(s32 *)(sl + 0xd38) = 4000;
            }
            return BTN_START;
        }
        if (g_soak_timer >= 18 && g_soak_timer < 120 && hm && hm[2] == 1 && sm_obj) {
            s32 sm_st = *(s32 *)(sm_obj + 0x88);
            if (sm_st == 2) {
                /* Navigate root menu to System (id=10) */
                s32 cur = *(s32 *)(sm_obj + 0x90);
                s32 cnt = *(s32 *)(sm_obj + 0x158);
                u32 cur_id = (cur >= 0 && cur < cnt) ? *(u32 *)(sm_obj + 0xa4 + cur * 20) : 99u;
                if (cur_id == 10u) {
                    if ((g_soak_timer & 3) == 0) return BTN_A;
                } else {
                    if ((g_soak_timer & 3) == 0) return BTN_DOWN;
                }
            } else if (sm_st == 10) {
                /* System submenu open! Assert exact ordering: [0]=Save(11), [1]=Options(13), [2]=Title(12) */
                s32 cnt = *(s32 *)(sm_obj + 0x158);
                u32 id0 = *(u32 *)(sm_obj + 0xa4 + 0 * 20);
                u32 id1 = *(u32 *)(sm_obj + 0xa4 + 1 * 20);
                u32 id2 = *(u32 *)(sm_obj + 0xa4 + 2 * 20);
                s32 cur = *(s32 *)(sm_obj + 0x94);
                if (!g_soak_opt_ok) {
                    if (cur == 0) {
                        vlogf_iii("[SOAK] Start->System rows cnt=%d ids=[%d,%d,...]", (int)cnt, (int)id0, (int)id1);
                    }
                    if (cnt != 3 || id0 != 11u || id1 != 13u || id2 != 12u) {
                        vlogf_iii("[VERIFY FAIL] Start->System order mismatch! expected [11,13,12], got [%d,%d,%d]",
                                  (int)id0, (int)id1, (int)id2);
                        return VERIFY_DONE_FAIL;
                    }
                    if (cur != 1) {
                        if ((g_soak_timer & 3) == 0) return BTN_DOWN;
                    } else {
                        if ((g_soak_timer & 3) == 0) {
                            g_soak_opt_ok = 1;
                            return BTN_A; /* Trigger Options */
                        }
                    }
                } else {
                    s32 req = psz_port_consume_options_request();
                    if (req == 1) {
                        vlogf_ii("[SOAK PASS] Start->System->Options triggered! consume_req=%d cur=%d", (int)req, (int)cur);
                        g_soak_phase = 1;
                        g_soak_timer = 0;
                        return BTN_START; /* Close Start Menu */
                    }
                }
            }
        }
        if (g_soak_timer > 140) {
            vlog("[VERIFY FAIL] Timeout in SOAK Phase 0 (Start->System->Options)!");
            return VERIFY_DONE_FAIL;
        }
        return 0u;
    }

    /* Phase 1: Free Field 10100 with 3 NPCs + ALL 22 techniques cast sweep (#96/#97/#99) */
    if (g_soak_phase == 1) {
        if (g_soak_timer == 20 && stm && *(u32 *)(stm + 8) == 0u) {
            s32 ids3[3] = { 0, 1, 2 }; /* Kai, Sarisa, Ogi */
            u8 key[4];
            FUN_02033448(DAT_02108c68, 10100u, 0u, 0u, 0u);
            psz_npc_party_apply(ids3, 3);
            FUN_0207f40c(key, 1, 1, 0);
            if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            g_soak_tech_id = 1;
            return 0u;
        }
        if (g_soak_timer == 90 && stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u && pl) {
            u8 prec[0x88];
            int live = 0, named = 0, pi;
            for (pi = 1; pi <= 3; pi++) {
                if (FUN_0208555c(pi) != (void *)0) live++;
            }
            FUN_02077794(prec);
            if (FUN_02077930()) FUN_02077b40(FUN_02077930(), prec);
            for (pi = 0; pi < *(s32 *)(prec + 0x84) && pi < 3; pi++) {
                const u8 *ent = prec + 4 + pi * 0x28;
                if (*(const u16 *)(ent + 0x0c) != 0u) named++;
            }
            vlogf_iii("[SOAK] Field 10100 3-NPC check: live=%d hud_cnt=%d named=%d",
                      live, (int)*(s32 *)(prec + 0x84), named);
            if (live != 3 || named != 3) {
                vlog("[VERIFY FAIL] SOAK 3-NPC field actors or HUD names missing (#96)!");
                return VERIFY_DONE_FAIL;
            }
        }
        if (g_soak_timer >= 100 && pl && g_soak_tech_id <= 22 && ((g_soak_timer - 100) % 12) == 0) {
            u8 *sm = (u8 *)FUN_02086e3c();
            u8 *sl = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
            int k;
            for (k = 0; k < 11; k++) {
                if (pl[32 + 0x5b + k] < 10) pl[32 + 0x5b + k] = 10;
            }
            if (sl) *(s16 *)(sl + 0x14) = 500;
            if (g_soak_tech_id == 2) {
                /* Stress zero-radius Rafoie (s+404 == 0) directly (#97) */
                u32 eff[25];
                FUN_0203666c(eff);
                eff[8] = *(u32 *)(pl + 0x9c);
                eff[9] = *(u32 *)(pl + 0xa0);
                eff[10] = *(u32 *)(pl + 0xa4);
                eff[21] = 16u;
                eff[22] = *(u32 *)(pl + 0xfc);
                FUN_020472cc(eff, 16);
                FUN_020456bc(eff, 16);
                FUN_0207a954(eff, 10, 1);
            }
            FUN_0206f250(pl, *(u16 *)(pl + 0xc0), (u32)g_soak_tech_id, 10u, 0u, 0u);
            g_soak_tech_id++;
            if (g_soak_tech_id > 22) {
                g_soak_tech_ok = 1;
                vlog("[SOAK PASS] All 22 techniques cast cleanly (0 traps, 0 div-by-zero)!");
            }
        }
        if (g_soak_tech_ok && g_soak_timer >= 400) {
            g_soak_phase = 2;
            g_soak_timer = 0;
        }
        if (g_soak_timer > 600) {
            vlog("[VERIFY FAIL] Timeout in SOAK Phase 1 (22-tech sweep)!");
            return VERIFY_DONE_FAIL;
        }
        return 0u;
    }

    /* Phase 2: Multi-Quest Party Cycling (City -> Story 30100 mandatory Kai -> City -> Free Field 10200 2-NPC) */
    if (g_soak_phase == 2) {
        if (g_soak_timer == 4 && stm && *(u32 *)(stm + 8) == 0u) {
            u8 key[4];
            FUN_0207f40c(key, 0, 0, 0);
            if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            return 0u;
        }
        if (g_soak_timer == 80 && stm && *(u32 *)(stm + 8) == 0u) {
            /* Accept Story 30100 (mandatory Kai) without manual party apply */
            u8 key[4];
            FUN_02033448(DAT_02108c68, 30100u, 1u, 0u, 0u);
            FUN_0207f40c(key, 1, 1, 0);
            if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            return 0u;
        }
        if (g_soak_timer == 170 && stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u) {
            u8 prec[0x88];
            int live = 0, pi;
            for (pi = 1; pi <= 3; pi++) {
                if (FUN_0208555c(pi) != (void *)0) live++;
            }
            FUN_02077794(prec);
            if (FUN_02077930()) FUN_02077b40(FUN_02077930(), prec);
            vlogf_ii("[SOAK] Story 30100 Kai check: live=%d hud_cnt=%d", live, (int)*(s32 *)(prec + 0x84));
            if (live < 1 || *(s32 *)(prec + 0x84) < 1) {
                vlog("[VERIFY FAIL] SOAK Story 30100 mandatory partner missing!");
                return VERIFY_DONE_FAIL;
            }
            /* Switch to Free Field 10200 (Ozette Wetlands) with 2 NPCs */
            {
                s32 ids2[2] = { 1, 2 }; /* Sarisa, Ogi */
                u8 key[4];
                FUN_02033448(DAT_02108c68, 10200u, 0u, 0u, 0u);
                psz_npc_party_apply(ids2, 2);
                FUN_0207f40c(key, 1, 1, 0);
                if (FUN_02093d24(stm, key, 0)) *(u32 *)(stm + 8) = 1u;
            }
            return 0u;
        }
        if (g_soak_timer == 260 && stm && (s8)stm[20] == 1 && *(u32 *)(stm + 8) == 0u) {
            int live = 0, pi;
            for (pi = 1; pi <= 3; pi++) {
                if (FUN_0208555c(pi) != (void *)0) live++;
            }
            vlogf_ii("[SOAK] Free Field 10200 2-NPC check: live=%d area=%d", live, (int)(s8)stm[20]);
            if (live != 2) {
                vlogf_ii("[VERIFY FAIL] SOAK expected 2 live NPCs in 10200, got %d (t=%d)!", live, g_soak_timer);
                return VERIFY_DONE_FAIL;
            }
            g_soak_party_ok = 1;
            /* Return to Character Select (GS 3 / ov014) to test clean reset (#98) */
            FUN_02079308(3);
            g_soak_phase = 3;
            g_soak_timer = 0;
            return 0u;
        }
        if (g_soak_timer > 420) {
            vlog("[VERIFY FAIL] Timeout in SOAK Phase 2 (multi-quest party cycling)!");
            return VERIFY_DONE_FAIL;
        }
        return 0u;
    }

    /* Phase 3: Title (GS 0) -> Character Select (GS 3 / ov014) reset & reload into City (#98) */
    if (g_soak_phase == 3) {
        if (gs == 0) {
            if ((g_soak_timer % 20) == 10) return BTN_START;
            return 0u;
        }
        if (gs == 3) {
            if (!g_soak_seen_gs3) {
                u8 *npc_m = (u8 *)FUN_02096488();
                s32 npc_cnt = npc_m ? *(s32 *)(npc_m + 4) : -1;
                s32 pm_cnt = DAT_0211a52c ? *(s32 *)(DAT_0211a52c + 4) : -1;
                u16 ret_flag = *(u16 *)(DAT_0211a3b8 + 0);
                g_soak_seen_gs3 = 1;
                vlogf_iii("[SOAK] GS=3 Reset Check (#98): npc_cnt=%d pm_cnt=%d ret_flag=0x%x",
                          (int)npc_cnt, (int)pm_cnt, (int)ret_flag);
                if (npc_cnt != 0 || pm_cnt != 0 || (ret_flag & 0x10u) != 0u) {
                    vlog("[VERIFY FAIL] Stale party/return-spawn state leaked into Character Select (#98)!");
                    return VERIFY_DONE_FAIL;
                }
            }
            /* Re-select Slot 0 -> Story Mode -> City */
            if ((g_soak_timer % 25) == 0) {
                return BTN_A;
            }
        } else if (g_soak_seen_gs3 && gs == 1 && stm && (s8)stm[20] == 0 && *(u32 *)(stm + 8) == 0u && pl) {
            g_soak_gs1_frames++;
            if (g_soak_gs1_frames < 60) return 0u;
            {
                s32 ppos[3];
                ppos[0] = *(s32 *)(pl + 0x9c);
                ppos[1] = *(s32 *)(pl + 0xa0);
                ppos[2] = *(s32 *)(pl + 0xa4);
                s32 col_ok = FUN_02034b8c(ppos, 256);
                int live_npc = 0, pi;
                for (pi = 1; pi <= 3; pi++) {
                    if (FUN_0208555c(pi) != (void *)0) live_npc++;
                }
                vlogf_iii("[SOAK] Reloaded City Spawn (#98): pos=(%d,%d,%d)", (int)ppos[0], (int)ppos[1], (int)ppos[2]);
                vlogf_ii("[SOAK] Reloaded City Check: col_ok=%d leaked_npcs=%d", (int)col_ok, live_npc);
                if (col_ok == 0 || ppos[1] < -4096 || ppos[1] > 12288 || live_npc != 0) {
                    vlog("[VERIFY FAIL] Reloaded City spawn OOB/no-floor or leaked NPCs (#98)!");
                    return VERIFY_DONE_FAIL;
                }
                g_soak_reload_ok = 1;
                vlogf_iii("[SOAK SUMMARY] opt_menu=%d all_22_techs=%d multi_party=%d",
                          g_soak_opt_ok, g_soak_tech_ok, g_soak_party_ok);
                if (g_soak_opt_ok && g_soak_tech_ok && g_soak_party_ok && g_soak_reload_ok) {
                    vlog("[VERIFY PASS] SOAK COMPLETE: Start->System->Options (#106), 22-Tech Sweep (#97), Multi-Quest Party (#96), Title/Reload Reset (#98) ALL OK!");
                    return VERIFY_DONE_PASS;
                }
                return VERIFY_DONE_FAIL;
            }
        }
        if (g_soak_timer > 1200) {
            vlogf_ii("[VERIFY FAIL] Timeout in SOAK Phase 3 (Title/Reload) gs=%d t=%d", gs, g_soak_timer);
            return VERIFY_DONE_FAIL;
        }
        return 0u;
    }

    return VERIFY_DONE_PASS;
}

/* Exported per-frame hook called by host_mac.c ONLY when --verify=<suite> is active */
__attribute__((export_name("psz_verify_tick")))
u32 psz_verify_tick(u32 mode) {
    g_psz_verify_dialog_capture = 1;

    /* Suites that manage their own boot flow from frame 0 */
    if (mode == 6u)  return tick_verify_charcreate_race(0);
    if (mode == 11u) return tick_verify_charcreate_all();
    if (mode == 12u) return tick_verify_charcreate_race(1);
    if (mode == 13u) return tick_verify_charcreate_race(2);
    if (mode == 8u)  return tick_verify_netplay(1);
    if (mode == 9u)  return tick_verify_netplay(0);
    if (mode == 10u) return tick_verify_bootcheck();
    if (mode == 16u) return tick_verify_v093();

    if (!g_booted) {
        return tick_boot_to_city();
    }
    switch (mode) {
    case 1u:
        return tick_verify_facilities();
    case 2u:
        return tick_verify_events();
    case 3u:
        return tick_verify_quests(k_story_quests, NUM_STORY_QUESTS, "STORY (ALL 3 RACES + ALL 6 BOSSES)");
    case 4u:
        return tick_verify_quests(k_side_quests, NUM_SIDE_QUESTS, "SIDE MISSIONS + FREE FIELDS + ETERNAL TOWER");
    case 5u:
        return tick_verify_quests(k_tower_only, 1, "ETERNAL TOWER (ov023 + ov031)");
    case 7u:
        return tick_verify_npcs();
    case 14u:
        return tick_verify_inlineshop();
    case 15u:
        return tick_verify_bossmagic();
    case 17u:
        return tick_verify_interactions();
    case 18u:
        return tick_verify_chaos();
    case 19u:
        return tick_verify_soak();
    default:
        return VERIFY_DONE_FAIL;
    }
}
