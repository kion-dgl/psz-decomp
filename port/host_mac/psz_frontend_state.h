/* Shared read-only Frontend UI state snapshot for Phantasy Star Zero Single-Screen mode.
 *
 * Populated inside the game module (port/shim/gamestate_entries.c) directly from live
 * ov000 (Title), ov014 (Select File / Mode Select), ov011 (Create Character), and
 * SaveManager RAM, and read by all host frontends (macOS/Windows/Linux SDL2, Web HTML5,
 * Android, and PS Vita) so the custom psz-godot-style single-screen UI stays 100% synced
 * with the authoritative decompiled game engine.
 *
 * Fixed 32-bit little-endian layout (no pointers) for zero-copy C & WebAssembly DataView access.
 */
#ifndef PSZ_FRONTEND_STATE_H
#define PSZ_FRONTEND_STATE_H

#ifdef PSZ_PORT_HOST_API_H
typedef s32 psz_i32_t;
typedef u32 psz_u32_t;
#else
#include <stdint.h>
typedef int32_t psz_i32_t;
typedef uint32_t psz_u32_t;
#endif

typedef struct {
    psz_i32_t occupied;      /* 1 if slot has a saved character */
    psz_i32_t class_id;      /* 0..13 (HUmar..RAcaseal) */
    psz_i32_t level;         /* 1..100 */
    psz_i32_t playtime_sec;  /* raw playtime word from save record (slot + 104, in minutes) */
    psz_i32_t meseta;        /* meseta (populated for active slot / preview) */
    char      name[16];      /* UTF-8/ASCII NUL-terminated character name */
} PszFrontendSlot;           /* 36 bytes */

typedef struct {
    psz_i32_t hp;            /* Live current HP */
    psz_i32_t max_hp;        /* Live max HP */
    psz_i32_t flags;         /* 0=active in room, non-zero=KO/away/other room */
    psz_i32_t status;        /* Active status icon id (0 if none) */
    char      name[16];      /* Decoded ASCII/UTF-8 party member name */
} PszPartyMember;            /* 32 bytes */

typedef struct {
    psz_i32_t gs;            /* Live GameState: 0=Title, 1=City/Field, 3=ov014, 9=ov011, 12=Event, 14=Logos */
    psz_i32_t page_id;       /* ov014: 0=SelectFile, 1=DeleteConfirm, 2=SelectMode; ov011: 0=Race/Class, 1=Customize, 2=Name, 3=Confirm */
    psz_i32_t cursor;        /* Primary list cursor (ov014 row 0..4, ov011 Page 0 sel, Page 1 row 0..6, Page 3 choice) */
    psz_i32_t sub_cursor;    /* ov011 Page 0: in_cls (0=Race, 1=Human, 2=CAST, 3=Newman); ov014 Page 1: substate */
    psz_i32_t item_count;    /* Number of selectable items in current list */
    psz_i32_t active_slot;   /* SaveManager active character slot 0..2 (-1 if none) */
    psz_i32_t dressing_room; /* 1 if ov011 is in Dressing Room edit mode */
    psz_i32_t can_input;     /* 1 if current menu page is settled and accepting input */
    /* Live ov011 Character Creation / Dressing Room appearance (GS == 9) */
    psz_i32_t cc_class_id;   /* 0..13 (settings[36]; 10..13 = CAST) */
    psz_i32_t cc_head;       /* 0..3  (settings[37], 4 options) */
    psz_i32_t cc_hair_col;   /* 0..2  (settings[38], 3 options) */
    psz_i32_t cc_skin;       /* 0..2  (settings[39], 3 options) */
    psz_i32_t cc_costume;    /* 0..4  (settings[40], 5 options) */
    psz_i32_t cc_voice;      /* 0..8  (0..7 = Voice 1..8, 8 = None) */
    psz_i32_t cc_mag_col;    /* 0..4  (settings[44], 5 options) */
    psz_i32_t frame_tick;    /* Monotonic frame counter for blinking prompts */
    char      cc_name[16];   /* Live character name from ov011 */
    PszFrontendSlot slots[3]; /* 3 * 36 = 108 bytes */
    /* Live Gameplay HUD state (GS == 1: Story & Multi-Mode) — offsets 188..219 */
    psz_i32_t hud_id;        /* FUN_02072af0()[2]: 0=Field/City HUD, 1=Start Menu, 2..18=Submenus (-1=none) */
    psz_i32_t play_lv;       /* Live player level */
    psz_i32_t play_hp;       /* Live current HP */
    psz_i32_t play_max_hp;   /* Live max HP */
    psz_i32_t play_pp;       /* Live current PP */
    psz_i32_t play_max_pp;   /* Live max PP */
    psz_i32_t play_pb;       /* Live Photon Blast gauge (0..100) */
    psz_i32_t play_meseta;   /* Live Meseta */
    /* Live RPG Stats (offsets 220..247) */
    psz_i32_t play_exp;
    psz_i32_t play_next_exp;
    psz_i32_t play_atp;
    psz_i32_t play_dfp;
    psz_i32_t play_mst;
    psz_i32_t play_evp;
    psz_i32_t play_ata;
    /* Live Action Palette (offsets 248..287) */
    psz_i32_t pal_page;      /* 0=Page 1 (normal), 1=Page 2 (R held) */
    psz_i32_t pal_slots[6];  /* Action IDs: [0..2]=Page 1 (Y/B/A), [3..5]=Page 2 (R+Y/B/A) */
    psz_i32_t pal_states[3]; /* Active page slot states (1=idle, 2=trigger, 3/4=charging) */
    /* Live HUD[1] Start Menu snapshot (offsets 288..375) */
    psz_i32_t sm_state;      /* 2=Main Start Menu, 5=Quest Submenu, 9=System Submenu */
    psz_i32_t sm_cursor;     /* Main menu cursor 0..sm_count-1 */
    psz_i32_t sm_sub_cursor; /* Submenu cursor 0..1 */
    psz_i32_t sm_count;      /* Visible menu entry count (0..9) */
    psz_i32_t sm_ids[9];     /* Live StartMenuEntry.id values */
    psz_i32_t sm_enabled[9]; /* 1=enabled, 0=disabled */
    /* Live Field Target Info banner state (GS == 1 HUD[0]) — offsets 376..487 */
    psz_i32_t target_active; /* 1 when an enemy/object/item/NPC is currently targeted */
    psz_i32_t target_mode;   /* 0=none, 1=Enemy, 2=Field Object, 3=Dropped Item, 4=NPC/Interact */
    psz_i32_t target_attr;   /* Enemy: 0=Native,1=Beast,2=Machine,3=Dark (-1=none); Item: category 0..4 */
    psz_i32_t target_extra;  /* Item: Meseta amount or rarity/qty; Enemy: status_cnt | (s0<<8) | (s1<<16) */
    char      target_name[32]; /* Live enemy, dropped item, field object, or NPC prompt name */
    char      target_desc[64]; /* Live item description / Meseta note / enemy subtitle */
    /* Live Party Member HP Bars (Kai, Sarisa, Ogi, Reve, Co-op) — offsets 488..587 */
    psz_i32_t      party_count; /* 0..3 */
    PszPartyMember party[3];    /* 3 * 32 = 96 bytes */
    /* Extended Save Bank Page (0..4 = 5 pages x 3 slots = 15 character slots) — offset 588 */
    psz_i32_t      save_page;
    /* Live Message Pack / Info / Quest Stage Notice text (HUD[15] & HUD[16]) — offsets 592..847 (#83) */
    char           msg_text[256];
    /* Append-only extension. ov017 owns the text, active page and reveal timing.
     * Other hosts can continue to read the original 848-byte prefix. */
    psz_i32_t story_speaker;
    psz_i32_t story_position; /* -1 offscreen, 0 right, 1 left, 2 center */
    psz_i32_t story_visible;  /* number of bytes visible in msg_text */
    char      story_name[32];
    psz_i32_t story_between;  /* message window is closed */
    psz_u32_t story_cast;     /* bit per visible portrait */
    char story_choices[256]; /* GS 12: newline-separated labels, item_count/cursor select a row */
    psz_i32_t story_confirmed; /* ov017 accepted the highlighted reply */
    psz_i32_t story_head_x;    /* Live 3D projected NPC head X (aspect-free tan_y*1000 + 10000; 0=unset) */
    psz_i32_t story_head_y;    /* Live 3D projected NPC head Y (tan_y*1000; 0=center, +up) */
    /* Full 15-slot save directory snapshot for scrollable Select File (append-only) */
    psz_i32_t all_slots_valid;
    PszFrontendSlot all_slots[15];
    /* Live 4-button Action Palette & Party Ally Levels (append-only) */
    psz_i32_t party_lv[3];     /* Live party member / NPC level (1..100, 0 if unknown) */
    psz_i32_t party_slot[3];   /* Live party actor slot id (0..3, -1 if none) */
    psz_i32_t pal_live_id[3];  /* Active page live action ID (0=East/A, 1=South/B, 2=West/Y; includes ctx/charged) */
    psz_i32_t pal_live_bank[3];/* Active page ROM icon bank (0=obs_btlap2a, 1=obs_btlap2b, -1=none) */
    psz_i32_t pal_live_spr[3]; /* Active page ROM icon sprite index (0..30) */
    psz_i32_t pal_live_qty[3]; /* Active page item/trap stack count (-1 if not an item) */
} PszFrontendUiState;

/* Class ID 0..13 metadata (exact NTR-C24E retail ROM ordering) */
static const char *const k_psz_class_names[14] = {
    "HUmar", "HUmarl", "RAmar", "RAmarl", "FOmar", "FOmarl",
    "HUnewm", "HUnewearl", "FOnewm", "FOnewearl",
    "HUcast", "HUcaseal", "RAcast", "RAcaseal"
};

static const char *const k_psz_class_race[14] = {
    "Human", "Human", "Human", "Human", "Human", "Human",
    "Newman", "Newman", "Newman", "Newman",
    "CAST", "CAST", "CAST", "CAST"
};

static const char *const k_psz_class_arch[14] = {
    "Male Hunter", "Female Hunter", "Male Ranger", "Female Ranger", "Male Force", "Female Force",
    "Male Hunter", "Female Hunter", "Male Force", "Female Force",
    "Male Hunter", "Female Hunter", "Male Ranger", "Female Ranger"
};

/* ov011 Page 0 race selection order (0=Human, 1=CAST, 2=Newman) */
static const char *const k_psz_race_names[3] = {
    "Human", "CAST", "Newman"
};

static const char *const k_psz_race_desc[3] = {
    "Well-balanced pioneers adaptable to Hunter, Ranger, or Force.",
    "Artificial life forms with HP auto-recovery and tactical traps.",
    "Lunar specialists with PP auto-recovery and high Technique power."
};

static const char *const k_psz_race_perk[3] = {
    "6 Classes  |  Material Cap: 100  |  Balanced Stats & Techniques",
    "4 Classes  |  Material Cap: 80   |  HP Regen & Traps, No Techs",
    "4 Classes  |  Material Cap: 80   |  PP Regen & High EVP / MST"
};

static const int k_psz_race_class_cnt[3] = { 6, 4, 4 };
static const int k_psz_race_classes[3][6] = {
    { 0, 1, 2, 3, 4, 5 },       /* Human */
    { 10, 11, 12, 13, -1, -1 }, /* CAST */
    { 6, 7, 8, 9, -1, -1 }      /* Newman */
};

static inline const char *psz_class_name_safe(int cid) {
    return (cid >= 0 && cid < 14) ? k_psz_class_names[cid] : "Hunter";
}

static inline const char *psz_class_race_safe(int cid) {
    return (cid >= 0 && cid < 14) ? k_psz_class_race[cid] : "Human";
}

static inline const char *psz_class_arch_safe(int cid) {
    return (cid >= 0 && cid < 14) ? k_psz_class_arch[cid] : "Hunter";
}

/* Single-Screen Controlled Scene Modes (shared across Desktop SDL2, Web HTML5, Android, Vita) */
enum {
    PSZ_SCENE_NORMAL     = 0, /* Standard widescreen 3D + centered 2D + anti-magenta wing clamp */
    PSZ_SCENE_SPLASH     = 1, /* GS14 SEGA/Sonic Team/CRIWARE: pure white edge-to-edge splash backdrop */
    PSZ_SCENE_TITLE      = 2, /* GS0 Title: psz-godot celestial cosmos, nebulae, crescent moon + 3D clouds */
    PSZ_SCENE_STUDIO_3D  = 3, /* GS3/GS9 3D showcase: psz-godot icy-blue scanline studio + right-shifted 3D char */
    PSZ_SCENE_STUDIO_ART = 4, /* GS9 p0 Race/Class: psz-godot icy-blue studio + right-framed race art */
    PSZ_SCENE_VN            = 5, /* GS12 Story Events / VN Cutscenes: widescreen letterbox + full-bleed VN bg */
    PSZ_SCENE_FACILITY      = 6, /* GS8 City Shops & Storage: 3-zone Shop layout (Clerk + Menu + Desc/Stats) */
    PSZ_SCENE_QUEST_COUNTER = 7  /* GS8 Mode 0 Guild Quest Counter: 2-column (Intact Area/Quest Card left, Menu right) */
};

static inline int psz_is_ds_magenta_key(psz_u32_t argb) {
    psz_u32_t r = (argb >> 16) & 0xffu;
    psz_u32_t g = (argb >> 8) & 0xffu;
    psz_u32_t b = argb & 0xffu;
    return (r >= 210u && g <= 40u && b >= 180u);
}

static inline int psz_select_single_scene_mode(int single_mode, int single_swapped,
                                               int gs, int page_id) {
    if (!single_mode || single_swapped) return PSZ_SCENE_NORMAL;
    if (gs == 14) return PSZ_SCENE_SPLASH;
    if (gs == 0)  return PSZ_SCENE_TITLE;
    if (gs == 8)  return (page_id == 0) ? PSZ_SCENE_QUEST_COUNTER : PSZ_SCENE_FACILITY;
    if (gs == 12) return PSZ_SCENE_VN;
    if (gs == 10) return PSZ_SCENE_STUDIO_3D;
    if (gs == 4 || gs == 5 || gs == 6) return PSZ_SCENE_STUDIO_3D;
    if (gs == 3 && (page_id == 0 || page_id == 1 || page_id == 2)) return PSZ_SCENE_STUDIO_3D;
    if (gs == 9) {
        if (page_id == 0 || page_id == 2) return PSZ_SCENE_STUDIO_ART;
        if (page_id == 1 || page_id == 3) return PSZ_SCENE_STUDIO_3D;
    }
    return PSZ_SCENE_NORMAL;
}

static inline float psz_scene_3d_shift_x(int scene_mode, int gs) {
    if (scene_mode != PSZ_SCENE_STUDIO_3D) return 0.0f;
    /* GS3 (Select File/Mode) already frames the character right-of-center in DS camera space;
     * a modest +0.06 shift centers the Hunter cleanly in the right half without pushing off-screen. */
    return (gs == 3) ? 0.06f : 0.15f;
}

/* Procedural backdrop pixel (ARGB8888) adapted directly from psz-godot:
 *  - starry=1 (TitleScreen.tsx): #05051a cosmos + additive purple/blue/pink nebulae
 *             + backlit rocky crescent moon with luminous blue halo + multi-color starfield
 *  - starry=0 (MenuDesign.tsx / PSZ_SLATS_PALETTE): #cce0f0 -> #a8cce8 -> #c8dcea
 *             icy-blue studio gradient + 4px scanlines + stepped gold PSZ top accent bar */
static inline psz_u32_t psz_studio_bg_pixel(int hx, int hy, int w, int h, int starry) {
    int t = (h > 1) ? ((hy * 255) / (h - 1)) : 0;
    int r, g, b;
    if (starry) {
        /* Deep cosmos base (#05051a -> subtle horizon blue glow) */
        r = 5 + (t * 10) / 255;
        g = 5 + (t * 18) / 255;
        b = 26 + (t * 42) / 255;
        if (t > 192) {
            int ht = t - 192;
            r += (ht * 22) / 63;
            g += (ht * 38) / 63;
            b += (ht * 58) / 63;
        }
        /* Normalized coords in 0..256 space */
        int nx = (w > 0) ? ((hx * 256) / w) : 128;
        int ny = (h > 0) ? ((hy * 256) / h) : 128;

        /* Soft additive nebulae (TitleScreen.tsx NEBULA_COLORS: #5566ff, #aa55ff, #4488dd, #ff88cc) */
        {
            static const int neb[4][6] = {
                {  56,  72, 58, 22, 26, 64 }, /* #5566ff left-upper */
                { 198,  84, 62, 42, 20, 62 }, /* #aa55ff right-upper */
                {  92, 168, 54, 18, 34, 56 }, /* #4488dd lower-left */
                { 176, 152, 48, 48, 24, 40 }, /* #ff88cc lower-right */
            };
            for (int i = 0; i < 4; i++) {
                int dx = nx - neb[i][0];
                int dy = ny - neb[i][1];
                int rad = neb[i][2];
                int d2 = dx * dx + dy * dy;
                int r2 = rad * rad;
                if (d2 < r2) {
                    int wgt = ((r2 - d2) * (r2 - d2)) / (r2 * (r2 >> 4 > 0 ? (r2 >> 4) : 1));
                    if (wgt > 16) wgt = 16;
                    r += (neb[i][3] * wgt) >> 4;
                    g += (neb[i][4] * wgt) >> 4;
                    b += (neb[i][5] * wgt) >> 4;
                }
            }
        }

        /* Backlit crescent Moon + luminous blue halo (TitleScreen.tsx: center-top, rim-lit below/right) */
        {
            int mx = (w * 50) / 100;
            int my = (h * 42) / 100;
            int mrad = (h * 19) / 100;
            if (mrad < 16) mrad = 16;
            int dx = hx - mx;
            int dy = hy - my;
            int d2 = dx * dx + dy * dy;
            int mr2 = mrad * mrad;
            int hrad = (mrad * 26) / 10;
            int hr2 = hrad * hrad;
            /* Luminous radial blue halo (#b4d2ff -> #5a8cdc) behind moon */
            if (d2 < hr2) {
                int inv = hr2 - d2;
                int hw = (inv / (hr2 / 128 + 1));
                int hq = (hw * hw) >> 7;
                r += (hq * 96) >> 7;
                g += (hq * 136) >> 7;
                b += (hq * 210) >> 7;
            }
            /* Rocky shadowed moon disc + bright under/side crescent rim */
            if (d2 < mr2) {
                /* Subtle rocky crater hash */
                int rx = (dx * 32) / mrad;
                int ry = (dy * 32) / mrad;
                int rock = (((rx * 13 + ry * 29) ^ (rx * 7 - ry * 17)) & 31) - 16;
                /* Dark purple-indigo shadowed face (#12102a -> #2a2254) */
                int mr = 18 + (rock >> 2);
                int mg = 16 + (rock >> 2);
                int mb = 44 + (rock >> 1);
                /* Rim-light crescent: strong near edge especially on bottom & sides (TitleScreen.tsx) */
                int edge = (d2 * 256) / mr2; /* 0 center .. 255 edge */
                if (edge > 120) {
                    int rf = edge - 120; /* 0..135 */
                    int under = (dy > -(mrad / 3)) ? (128 + (dy * 120) / mrad) : 48;
                    if (under < 32) under = 32;
                    if (under > 240) under = 240;
                    int rim = (rf * rf * under) >> 15;
                    if (rim > 220) rim = 220;
                    mr += (rim * 190) >> 8;
                    mg += (rim * 212) >> 8;
                    mb += (rim * 255) >> 8;
                }
                r = mr; g = mg; b = mb;
            } else {
                /* Multi-color deterministic starfield outside moon disc */
                psz_u32_t sh = (psz_u32_t)(hx * 374761393u + hy * 668265263u);
                sh = (sh ^ (sh >> 13)) * 1274126177u;
                sh ^= (sh >> 16);
                if ((sh & 0x3ffu) == 0u) {
                    int bri = 135 + (int)((sh >> 10) & 0x7fu);
                    int tint = (int)((sh >> 18) & 3u);
                    if (tint == 0) { r += bri; g += bri; b += bri; }
                    else if (tint == 1) { r += (bri * 3) >> 2; g += (bri * 7) >> 3; b += bri; }
                    else if (tint == 2) { r += bri; g += (bri * 15) >> 4; b += (bri * 3) >> 2; }
                    else { r += (bri * 7) >> 3; g += (bri * 3) >> 2; b += bri; }
                }
            }
        }
    } else {
        /* Authentic PSZ cyber-cyan digital studio backdrop (Mock 1: #54b6e0 -> #3290c6 -> #68c4ec) */
        if (t < 132) {
            int k = (t * 255) / 132;
            r = 88 - (k * 36) / 255;
            g = 184 - (k * 34) / 255;
            b = 226 - (k * 26) / 255;
        } else {
            int k = ((t - 132) * 255) / 123;
            r = 52 + (k * 52) / 255;
            g = 150 + (k * 48) / 255;
            b = 200 + (k * 36) / 255;
        }
        /* Subtle bright center-right vertical light pillar behind 3D character showcase */
        {
            int cx = (w * 72) / 100;
            int dx = hx - cx;
            int bw = (w * 28) / 100;
            if (bw < 32) bw = 32;
            if (dx > -bw && dx < bw) {
                int fall = bw - (dx < 0 ? -dx : dx);
                int boost = (fall * fall * 26) / (bw * bw);
                r += boost; g += (boost * 9) / 8; b += (boost * 6) / 5;
            }
        }
        /* Subtle horizontal PSZ cyber-grid / circuit trace accents */
        if ((hy == (h * 17) / 100) || (hy == (h * 52) / 100) || (hy == (h * 84) / 100)) {
            r += 24; g += 30; b += 32;
        }
        if ((hy & 3) == 0) { r -= 6; g -= 5; b -= 3; }

        /* Sleek stepped silver-blue PSZ top chrome header trim (Mock 1 — no orange stripe!) */
        int bar_h_l = (h * 34) / 1000;
        int bar_h_r = (h * 22) / 1000;
        int step_x  = (w * 42) / 100;
        int ramp_w  = (h * 24) / 1000;
        int bar_h   = (hx < step_x) ? bar_h_l : ((hx < step_x + ramp_w && ramp_w > 0) ? (bar_h_l - ((hx - step_x) * (bar_h_l - bar_h_r)) / ramp_w) : bar_h_r);
        if (hy < bar_h) {
            if (hy >= bar_h - 2) {
                r = 68; g = 96; b = 128;
            } else {
                int bt = (bar_h > 2) ? ((hy * 255) / (bar_h - 2)) : 0;
                r = 220 - (bt * 42) / 255;
                g = 234 - (bt * 34) / 255;
                b = 246 - (bt * 22) / 255;
            }
        }
    }
    if (r < 0) r = 0; else if (r > 255) r = 255;
    if (g < 0) g = 0; else if (g > 255) g = 255;
    if (b < 0) b = 0; else if (b > 255) b = 255;
    return 0xff000000u | ((psz_u32_t)r << 16) | ((psz_u32_t)g << 8) | (psz_u32_t)b;
}

/* Pixel-exact silhouette test for DS Engine B (256x192) live Field HUD[0] widgets:
 *  - Widget 1 (HP/PP/Lv/PB plate):  x=0..127,   y=2..59  (128x58)
 *  - Widget 2 (Action Palette + R): x=128..255, y=2..59  (128x58, with exact right V-notch)
 *  - Widget 3 (Minimap Radar):      x=128..225, y=96..191 (98x96, symmetric mirrored right bevel #90)
 * Strips the light blue hexagon wallpaper outside every 45-deg notched metallic bevel cleanly. */
static inline int psz_eng1_hud_pixel_inside(int x, int y) {
    if (y >= 2 && y <= 59) {
        int ly = y - 2; /* 0..57 */
        if (x < 128) {
            if (x < 1 || x > 126) return 0;
            if (x + ly < 9) return 0;
            if (ly < 8 && x > 78 + ly) return 0;
            if (x + (57 - ly) < 8) return 0;
            if ((127 - x) + (57 - ly) < 8) return 0;
            return 1;
        } else {
            int lx = x - 128; /* 0..127 */
            if (lx < 1) return 0;
            if (ly < 8 && lx < 49 - ly) return 0;
            if ((127 - lx) + ly < 9) return 0;
            if (ly >= 19 && ly <= 37) {
                int max_x = (ly <= 28) ? (127 - (ly - 18)) : (117 + (ly - 28));
                if (lx > max_x) return 0;
            }
            if (lx + (57 - ly) < 8) return 0;
            if ((127 - lx) + (57 - ly) < 8) return 0;
            return 1;
        }
    }
    if (y >= 97 && y <= 161 && x >= 0 && x <= 127) {
        /* Widget 4 (Target Enemy/Object/Item Info panel): x=0..127, y=97..161 (128x65) */
        int x_min = (y <= 105) ? (9 - (y - 97))
                  : (y <= 153) ? 1
                  : (1 + (y - 153));
        int x_max = (y <= 105) ? (118 + (y - 97))
                  : (y <= 145) ? 126
                  : (y <= 153) ? (126 - (y - 145))
                  : (85 - (y - 154));
        return (x >= x_min && x <= x_max);
    }
    if (y >= 96 && y <= 191 && x >= 128 && x <= 225) {
        int lx = x - 128; /* 0..97 */
        int ly = y - 96;  /* 0..95 */
        if (lx < 1 || lx > 96) return 0;
        if (ly < 1 || ly > 94) return 0;
        if (lx + ly < 10) return 0;
        if ((97 - lx) + ly < 10) return 0;
        if (lx + (95 - ly) < 10) return 0;
        if ((97 - lx) + (95 - ly) < 10) return 0;
        return 1;
    }
    return 0;
}

static inline void psz_extract_eng1_hud_widgets(const psz_u32_t *src256x192, psz_u32_t *dst256x192) {
    int x, y;
    for (y = 0; y < 192; y++) {
        psz_u32_t *drow = dst256x192 + y * 256;
        const psz_u32_t *srow = src256x192 + y * 256;
        if ((y >= 2 && y <= 59) || (y >= 96 && y <= 191)) {
            for (x = 0; x < 256; x++) {
                if (!psz_eng1_hud_pixel_inside(x, y)) {
                    drow[x] = 0u;
                } else if (y >= 96 && x >= 216 && x <= 225 && (x >= 218 || y <= 101 || y >= 186)) {
                    /* #90: Mirror the authentic retail 8px left metallic bevel + 45-deg notched
                     * corners (x=128..137) onto the minimap's right edge (x=216..225) so Single-Screen
                     * displays a crisp, symmetric frame without slicing the right border or bleeding
                     * into the adjacent DS Chat/Shortcut touch buttons. */
                    int src_x = 128 + (225 - x);
                    drow[x] = srow[src_x];
                } else {
                    drow[x] = srow[x];
                }
            }
        } else {
            for (x = 0; x < 256; x++) drow[x] = 0u;
        }
    }
}

/* Extract ONLY the crisp notched UI cards from DS Engine B (256x192) during Start Menu submenus
 * (GS 1 HUD[2..13, 17..18]: Items, Equip, Palette, Mags, Techniques, Quest, Save, Party, Event).
 * Strips:
 *   - y=0..35: redundant mini-HP badge + duplicate title ribbon
 *   - x=0..123, y=170..191: redundant DS '[START] Close [Y] Info' corner tab
 *   - outer light-blue hexagonal grid wallpaper (4-connected flood-fill stopping at dark card borders)
 *   - connected-component despeckle (<120 px islands) + 1px outer-spur trim (eliminates stray matrix dots!)
 * Leaves every notched PSZ card 100% opaque with transparent alpha everywhere around it! */
static inline void psz_extract_eng1_start_submenu(const psz_u32_t *src256x192,
                                                  psz_u32_t *dst256x192,
                                                  int is_rgba) {
    static unsigned char bg_mask[256 * 192];
    static unsigned char vis_mask[256 * 192];
    static unsigned short q[256 * 192];
    int qh = 0, qt = 0;
    int x, y, i;

    for (i = 0; i < 256 * 192; i++) bg_mask[i] = 0;
    /* Clear top header strip y=0..35 and full bottom-left DS '[START] Close [Y] Info' tab
     * (x<166 && y>=167 covers the entire footer tab + shadow below Item/Equip/Mag lists, #83). */
    for (y = 0; y < 36; y++) {
        for (x = 0; x < 256; x++) bg_mask[y * 256 + x] = 1;
    }
    for (y = 167; y < 192; y++) {
        for (x = 0; x < 166; x++) bg_mask[y * 256 + x] = 1;
    }

    /* Seed 4-connected flood-fill along outer perimeter of the content zone (y=36..191)
     * plus the top/right boundary of the cleared bottom-left tab so wallpaper behind it clears cleanly */
    for (x = 0; x < 256; x++) {
        int idx_t = 36 * 256 + x;
        if (!bg_mask[idx_t]) { bg_mask[idx_t] = 1; q[qt++] = (unsigned short)idx_t; }
        if (x >= 166) {
            int idx_b = 191 * 256 + x;
            if (!bg_mask[idx_b]) { bg_mask[idx_b] = 1; q[qt++] = (unsigned short)idx_b; }
        } else {
            int idx_bt = 166 * 256 + x;
            if (!bg_mask[idx_bt]) { bg_mask[idx_bt] = 1; q[qt++] = (unsigned short)idx_bt; }
        }
    }
    for (y = 37; y < 191; y++) {
        if (y < 167) {
            int idx_l = y * 256 + 0;
            if (!bg_mask[idx_l]) { bg_mask[idx_l] = 1; q[qt++] = (unsigned short)idx_l; }
        } else {
            int idx_tr = y * 256 + 166;
            if (!bg_mask[idx_tr]) { bg_mask[idx_tr] = 1; q[qt++] = (unsigned short)idx_tr; }
        }
        int idx_r = y * 256 + 255;
        if (!bg_mask[idx_r]) { bg_mask[idx_r] = 1; q[qt++] = (unsigned short)idx_r; }
    }

    while (qh < qt) {
        int idx = (int)q[qh++];
        int cx = idx & 255, cy = idx >> 8;
        psz_u32_t p = src256x192[idx];
        int r, g, b;
        if (is_rgba) {
            r = (int)(p & 0xffu);
            g = (int)((p >> 8) & 0xffu);
            b = (int)((p >> 16) & 0xffu);
        } else {
            r = (int)((p >> 16) & 0xffu);
            g = (int)((p >> 8) & 0xffu);
            b = (int)(p & 0xffu);
        }
        /* Dark card outline (82,82,98), 45-deg corners (131,139,156), and saturated blue card bevels
         * (B - R >= 48) stop the flood-fill; pale lavender-white hex wallpaper stays outside! */
        if ((r < 155 && g < 160 && b < 175) || (b - r >= 48)) {
            bg_mask[idx] = 0;
            continue;
        }
        static const int dx4[4] = { -1, 1, 0, 0 };
        static const int dy4[4] = { 0, 0, -1, 1 };
        int k;
        for (k = 0; k < 4; k++) {
            int nx = cx + dx4[k], ny = cy + dy4[k];
            if (nx < 0 || nx >= 256 || ny < 36 || ny >= 192) continue;
            int ni = ny * 256 + nx;
            if (bg_mask[ni]) continue;
            psz_u32_t np = src256x192[ni];
            int nr, ng, nb;
            if (is_rgba) {
                nr = (int)(np & 0xffu);
                ng = (int)((np >> 8) & 0xffu);
                nb = (int)((np >> 16) & 0xffu);
            } else {
                nr = (int)((np >> 16) & 0xffu);
                ng = (int)((np >> 8) & 0xffu);
                nb = (int)(np & 0xffu);
            }
            if ((nr < 155 && ng < 160 && nb < 175) || (nb - nr >= 48)) continue;
            bg_mask[ni] = 1;
            q[qt++] = (unsigned short)ni;
        }
    }

    /* Despeckle pass: remove isolated foreground islands < 120 px (trapped digital-matrix wallpaper dots) */
    for (i = 36 * 256; i < 256 * 192; i++) vis_mask[i] = 0;
    for (i = 36 * 256; i < 256 * 192; i++) {
        if (bg_mask[i] || vis_mask[i]) continue;
        int ch = 0, ct = 0;
        vis_mask[i] = 1;
        q[ct++] = (unsigned short)i;
        while (ch < ct) {
            int cur = (int)q[ch++];
            int cx = cur & 255, cy = cur >> 8;
            if (cx > 0 && !bg_mask[cur - 1] && !vis_mask[cur - 1]) {
                vis_mask[cur - 1] = 1; q[ct++] = (unsigned short)(cur - 1);
            }
            if (cx < 255 && !bg_mask[cur + 1] && !vis_mask[cur + 1]) {
                vis_mask[cur + 1] = 1; q[ct++] = (unsigned short)(cur + 1);
            }
            if (cy > 36 && !bg_mask[cur - 256] && !vis_mask[cur - 256]) {
                vis_mask[cur - 256] = 1; q[ct++] = (unsigned short)(cur - 256);
            }
            if (cy < 191 && !bg_mask[cur + 256] && !vis_mask[cur + 256]) {
                vis_mask[cur + 256] = 1; q[ct++] = (unsigned short)(cur + 256);
            }
        }
        if (ct < 220) {
            int j;
            for (j = 0; j < ct; j++) bg_mask[q[j]] = 1;
        }
    }

    /* Two passes of 1px outer-spur trim: drops 1-2px wallpaper dots that barely touch a card outline
     * without affecting straight edges (>=3 fg neighbors) or 45-degree notched corners (2 fg neighbors). */
    for (y = 0; y < 2; y++) {
        int trim_cnt = 0;
        for (i = 36 * 256; i < 256 * 192; i++) {
            if (bg_mask[i]) continue;
            int cx = i & 255, cy = i >> 8;
            int fg_n = 0;
            if (cx > 0   && !bg_mask[i - 1])   fg_n++;
            if (cx < 255 && !bg_mask[i + 1])   fg_n++;
            if (cy > 36  && !bg_mask[i - 256]) fg_n++;
            if (cy < 191 && !bg_mask[i + 256]) fg_n++;
            if (fg_n <= 1) q[trim_cnt++] = (unsigned short)i;
        }
        for (i = 0; i < trim_cnt; i++) bg_mask[q[i]] = 1;
    }

    for (i = 0; i < 256 * 192; i++) {
        dst256x192[i] = bg_mask[i] ? 0u : src256x192[i];
    }
}

#ifndef PSZ_PORT_HOST_API_H
#if !defined(__wasm__)
#include <time.h>
#endif
/* Feed authentic Nintendo DS hardware entropy registers read by OS_GetLowEntropyData (FUN_02068658)
 * -> SHA-1 seed (FUN_020c3e90) -> global RNG init (FUN_020c1450) & per-field map seed (FUN_02078158).
 * Keeps 0x027fffa8 (EXTKEYIN X/Y buttons) untouched.
 * Also populates real host local date/time at unused SysWork 0x027ffd40..0x027ffd47 for NitroSDK RTC (#77). */
static inline void psz_ds_update_entropy(uint8_t *ram, uint64_t wall_sec,
                                         uint64_t hi_res_us, uint32_t frame_cnt, int is_boot) {
    if (!ram) return;
    uint32_t lo32 = (uint32_t)(hi_res_us & 0xffffffffULL);
    uint32_t hi32 = (uint32_t)(hi_res_us >> 32);
    uint32_t mix  = lo32 ^ (hi32 * 2654435761u) ^ ((uint32_t)wall_sec * 2246822519u);

    /* 0x04000006 REG_VCOUNT (0..262) & 0x04000100 REG_TM0CNT_L (read directly by FUN_02067eac) */
    uint16_t vcnt = (uint16_t)((hi_res_us ^ ((uint64_t)frame_cnt * 73ULL)) % 263ULL);
    uint16_t tm0  = (uint16_t)((hi_res_us ^ (hi_res_us >> 16) ^ ((uint64_t)frame_cnt * 131ULL)) & 0xffffu);
    ram[0x04000006u] = (uint8_t)(vcnt & 0xffu);
    ram[0x04000007u] = (uint8_t)(vcnt >> 8);
    ram[0x04000100u] = (uint8_t)(tm0 & 0xffu);
    ram[0x04000101u] = (uint8_t)(tm0 >> 8);

    /* 0x027ffc3c OS VBlank counter: seed non-zero at boot, increment smoothly by 1 every VBlank */
    uint32_t vbc;
    if (is_boot) {
        vbc = mix | 1u;
        /* 0x027ffcf4..0x027ffcf9 DS Wi-Fi MAC address (6 bytes) */
        ram[0x027ffcf4u] = 0x00u;
        ram[0x027ffcf5u] = 0x1bu;
        ram[0x027ffcf6u] = (uint8_t)((mix >> 0) & 0xffu);
        ram[0x027ffcf7u] = (uint8_t)((mix >> 8) & 0xffu);
        ram[0x027ffcf8u] = (uint8_t)((mix >> 16) & 0xffu);
        ram[0x027ffcf9u] = (uint8_t)((mix >> 24) & 0xffu);
    } else {
        vbc = (uint32_t)ram[0x027ffc3cu] | ((uint32_t)ram[0x027ffc3du] << 8) |
              ((uint32_t)ram[0x027ffc3eu] << 16) | ((uint32_t)ram[0x027ffc3fu] << 24);
        vbc += 1u;
    }
    ram[0x027ffc3cu] = (uint8_t)(vbc & 0xffu);
    ram[0x027ffc3du] = (uint8_t)((vbc >> 8) & 0xffu);
    ram[0x027ffc3eu] = (uint8_t)((vbc >> 16) & 0xffu);
    ram[0x027ffc3fu] = (uint8_t)((vbc >> 24) & 0xffu);

    /* 0x027ffde8..0x027ffdef RTC raw entropy words & 0x027fff90..0x027fff95 ARM7 tick words */
    uint32_t w0 = (uint32_t)wall_sec;
    uint32_t w1 = lo32 ^ (frame_cnt * 0x9e3779b1u);
    uint32_t w2 = mix ^ (frame_cnt * 0x85ebca6bu);
    uint16_t w3 = (uint16_t)((w2 >> 16) ^ tm0);
    ram[0x027ffde8u] = (uint8_t)(w0 & 0xffu);       ram[0x027ffde9u] = (uint8_t)((w0 >> 8) & 0xffu);
    ram[0x027ffdeau] = (uint8_t)((w0 >> 16) & 0xffu); ram[0x027ffdebu] = (uint8_t)((w0 >> 24) & 0xffu);
    ram[0x027ffdecu] = (uint8_t)(w1 & 0xffu);       ram[0x027ffdedu] = (uint8_t)((w1 >> 8) & 0xffu);
    ram[0x027ffdeeu] = (uint8_t)((w1 >> 16) & 0xffu); ram[0x027ffdefu] = (uint8_t)((w1 >> 24) & 0xffu);
    ram[0x027fff90u] = (uint8_t)(w2 & 0xffu);       ram[0x027fff91u] = (uint8_t)((w2 >> 8) & 0xffu);
    ram[0x027fff92u] = (uint8_t)((w2 >> 16) & 0xffu); ram[0x027fff93u] = (uint8_t)((w2 >> 24) & 0xffu);
    ram[0x027fff94u] = (uint8_t)(w3 & 0xffu);       ram[0x027fff95u] = (uint8_t)(w3 >> 8);

    /* 0x027ffd40..0x027ffd47: Host local wall-clock date/time for RTC_GetDateTime / RTC_GetDate / RTC_GetTime (#77) */
    if (wall_sec > 946684800ULL) {
#if defined(__wasm__)
        /* Freestanding WASM has no <time.h>: compute UTC civil date/time directly from Unix epoch */
        uint64_t days = wall_sec / 86400ULL;
        uint32_t rem  = (uint32_t)(wall_sec % 86400ULL);
        uint32_t wday = (uint32_t)((days + 4ULL) % 7ULL);
        int64_t z     = (int64_t)days + 719468LL;
        int64_t era   = (z >= 0 ? z : z - 146096LL) / 146097LL;
        uint32_t doe  = (uint32_t)(z - era * 146097LL);
        uint32_t yoe  = (doe - doe / 1460u + doe / 36524u - doe / 146096u) / 365u;
        int64_t y     = (int64_t)yoe + era * 400LL;
        uint32_t doy  = doe - (365u * yoe + yoe / 4u - yoe / 100u);
        uint32_t mp   = (5u * doy + 2u) / 153u;
        uint32_t day  = doy - (153u * mp + 2u) / 5u + 1u;
        uint32_t mon  = (mp < 10u) ? (mp + 3u) : (mp - 9u);
        if (mon <= 2u) y += 1;
        int yr = (int)(y - 2000LL);
        if (yr < 0) yr = 0;
        if (yr > 99) yr = 99;
        ram[0x027ffd40u] = (uint8_t)yr;
        ram[0x027ffd41u] = (uint8_t)mon;
        ram[0x027ffd42u] = (uint8_t)day;
        ram[0x027ffd43u] = (uint8_t)(wday & 7u);
        ram[0x027ffd44u] = (uint8_t)(rem / 3600u);
        ram[0x027ffd45u] = (uint8_t)((rem % 3600u) / 60u);
        ram[0x027ffd46u] = (uint8_t)(rem % 60u);
        ram[0x027ffd47u] = 0x5Au;
#else
        time_t tt = (time_t)wall_sec;
        struct tm *ltm = NULL;
#ifdef _WIN32
        struct tm ltm_buf;
        if (localtime_s(&ltm_buf, &tt) == 0) ltm = &ltm_buf;
#elif defined(__vita__) || defined(__EMSCRIPTEN__)
        ltm = localtime(&tt);
#else
        struct tm ltm_buf;
        ltm = localtime_r(&tt, &ltm_buf);
#endif
        if (ltm) {
            int yr = ltm->tm_year - 100; /* years since 2000 */
            if (yr < 0) yr = 0;
            if (yr > 99) yr = 99;
            ram[0x027ffd40u] = (uint8_t)yr;
            ram[0x027ffd41u] = (uint8_t)(ltm->tm_mon + 1);
            ram[0x027ffd42u] = (uint8_t)ltm->tm_mday;
            ram[0x027ffd43u] = (uint8_t)(ltm->tm_wday & 7);
            ram[0x027ffd44u] = (uint8_t)ltm->tm_hour;
            ram[0x027ffd45u] = (uint8_t)ltm->tm_min;
            ram[0x027ffd46u] = (uint8_t)ltm->tm_sec;
            ram[0x027ffd47u] = 0x5Au; /* valid host localtime marker */
        }
#endif
    }
}
#endif

/* City Facility Titles (GS == 8 / ov012 DAT_0211a3c0 mode 0..9) matching psz-godot ShopScreen */
static inline const char *psz_facility_title(int mode) {
    switch (mode) {
        case 0: return "GUILD COUNTER";
        case 1: return "STORAGE";
        case 2: return "ITEM TRUNK";
        case 3: return "WEAPON SHOP";
        case 4: return "CUSTOM SHOP";
        case 5: return "TITLE COLLECTOR";
        case 6: return "PASSWORD MACHINE";
        case 7: return "ARMOR SHOP";
        case 8: return "ITEM SHOP";
        case 9: return "PHOTON COLLECTOR";
        default: return "CITY FACILITY";
    }
}

/* Shared psz-godot ShopScreen geometry helpers (normalized 960x544 layout):
 *   Left Panel (x=16..576, 560px):
 *     - Title ribbon: y=14..50  (drawn by crisp host UI chrome)
 *     - Menu body:    y=50..490 -> interactive 4:3 eng0 menu centered in (24..568, 56..484)
 *     - Hint pill:    y=496..530 (drawn by crisp host UI chrome)
 *   Right Column (x=586..944, 358px):
 *     - Top DETAILS white card: y=14..260 (358x246)
 *     - Bottom PORTRAIT 4:3 box: y=268..530 (358x262) -> live animated DS shopkeeper (eng1 BG3) */
static inline void psz_shop_menu_rect_in(int vp_x, int vp_y, int vp_w, int vp_h,
                                         int *out_x, int *out_y, int *out_w, int *out_h) {
    int bx0 = (vp_w * 24) / 960, bx1 = (vp_w * 568) / 960;
    int by0 = (vp_h * 56) / 544, by1 = (vp_h * 484) / 544;
    int bw = bx1 - bx0, bh = by1 - by0;
    int aw = bw, ah = (aw * 192) / 256;
    if (ah > bh) { ah = bh; aw = (ah * 256) / 192; }
    *out_x = vp_x + bx0 + (bw - aw) / 2;
    *out_y = vp_y + by0 + (bh - ah) / 2;
    *out_w = aw;
    *out_h = ah;
}

static inline psz_u32_t psz_pack_px(int r, int g, int b, int is_rgba) {
    if (is_rgba) return 0xff000000u | ((psz_u32_t)b << 16) | ((psz_u32_t)g << 8) | (psz_u32_t)r;
    return 0xff000000u | ((psz_u32_t)r << 16) | ((psz_u32_t)g << 8) | (psz_u32_t)b;
}

static inline int psz_is_magenta_fmt(psz_u32_t p, int is_rgba) {
    psz_u32_t r = is_rgba ? (p & 0xffu) : ((p >> 16) & 0xffu);
    psz_u32_t g = (p >> 8) & 0xffu;
    psz_u32_t b = is_rgba ? ((p >> 16) & 0xffu) : (p & 0xffu);
    return (r >= 210u && g <= 40u && b >= 180u);
}

static inline void psz_hd_fill(psz_u32_t *out_hd, int hd_w, int hd_h,
                               int x0, int y0, int x1, int y1, psz_u32_t col) {
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > hd_w) x1 = hd_w;
    if (y1 > hd_h) y1 = hd_h;
    for (int y = y0; y < y1; y++) {
        psz_u32_t *row = out_hd + y * hd_w;
        for (int x = x0; x < x1; x++) row[x] = col;
    }
}

static inline void psz_hd_blit_256(psz_u32_t *out_hd, int hd_w, int hd_h,
                                   const psz_u32_t *src256, int sx0, int sy0, int sw, int sh,
                                   int dx0, int dy0, int dw, int dh, int alpha_key, int is_rgba) {
    if (sw <= 0 || sh <= 0 || dw <= 0 || dh <= 0) return;
    for (int dy = 0; dy < dh; dy++) {
        int hy = dy0 + dy;
        if (hy < 0 || hy >= hd_h) continue;
        int sy = sy0 + (dy * sh) / dh;
        if (sy < 0 || sy >= 192) continue;
        psz_u32_t *dst = out_hd + hy * hd_w;
        const psz_u32_t *srow = src256 + sy * 256;
        for (int dx = 0; dx < dw; dx++) {
            int hx = dx0 + dx;
            if (hx < 0 || hx >= hd_w) continue;
            int sx = sx0 + (dx * sw) / dw;
            if (sx < 0 || sx >= 256) continue;
            psz_u32_t p = srow[sx];
            if (alpha_key && ((p >> 24) == 0u || psz_is_magenta_fmt(p, is_rgba))) continue;
            dst[hx] = p;
        }
    }
}

/* Shared psz-godot ShopScreen pixel compositor for Desktop (ARGB), Web (RGBA), and Android (RGBA).
 * Renders:
 *   1. Full-bleed icy-blue scanline studio (#a8cce8 + 4px #9ec4e2 scanlines)
 *   2. Left Panel container (x=16..576, y=50..490) + crisp 4:3 interactive eng0 menu
 *   3. Right-Top white DetailPanel card (x=586..944, y=14..260, 3px #2a3448 top edge) + live eng1 item/quest cards
 *   4. Right-Bottom 4:3 animated Shopkeeper Portrait (x=586..944, y=268..530, #2a3448 bezel) */
/* Full-bleed 3D In-Game Shop Scene backdrop (with right-aligned portrait fallback if no 3D frame captured yet):
 *   - When bg3d_hd != NULL (normal play walking up to a shop in 3D Dairon City), renders the crisp
 *     captured 3D Dairon City scene full-bleed with gentle framing so the 3D shopkeeper & player sit
 *     cleanly beside the translucent psz-godot ShopColumns glass panels (LIST far-left + DETAIL middle).
 *   - When native_ui != 0 (view_mode == 1, 2, or 3), leaves the 3D backdrop 100% pure (ZERO DS bitmap menu!).
 *   - When native_ui == 0 (fallback facilities like Guild Counter / Password Machine), floats the crisp
 *     DS menu inside a translucent icy-blue glass panel on the left over the 3D scene. */
static inline void psz_compose_shop_3d_hd(psz_u32_t *out_hd, int hd_w, int hd_h,
                                          const psz_u32_t *bg3d_hd, int bg3d_w, int bg3d_h,
                                          const psz_u32_t *portrait_bg3,
                                          const psz_u32_t *menu_e0,
                                          const psz_u32_t *detail_fg,
                                          int is_quest_counter, int native_ui, int is_rgba) {
    if (bg3d_hd && bg3d_w > 0 && bg3d_h > 0) {
        /* Full-bleed 3D Dairon City backdrop with gentle 1.10x framing shifted slightly left-crop
         * so the centered 3D shopkeeper & player appear cleanly on the open right side! */
        int crop_w = (bg3d_w * 90) / 100;
        int crop_h = (bg3d_h * 90) / 100;
        int crop_x0 = (bg3d_w * 1) / 100;
        int crop_y0 = (bg3d_h * 5) / 100;
        for (int hy = 0; hy < hd_h; hy++) {
            int sy = crop_y0 + (hy * crop_h) / hd_h;
            if (sy < 0) sy = 0;
            if (sy >= bg3d_h) sy = bg3d_h - 1;
            const psz_u32_t *srow = bg3d_hd + sy * bg3d_w;
            psz_u32_t *drow = out_hd + hy * hd_w;
            for (int hx = 0; hx < hd_w; hx++) {
                int sx = crop_x0 + (hx * crop_w) / hd_w;
                if (sx < 0) sx = 0;
                if (sx >= bg3d_w) sx = bg3d_w - 1;
                drow[hx] = srow[sx];
            }
        }
    } else {
        /* Fallback only if entered GS 8 directly without a prior 3D City frame */
        const int src_h = 176;
        int bg_w = (hd_h * 256) / src_h;
        if (bg_w < hd_w / 2) bg_w = hd_w / 2;
        int bg_x0 = hd_w - bg_w;
        for (int hy = 0; hy < hd_h; hy++) {
            int sy = (hy * src_h) / hd_h;
            if (sy < 0) sy = 0;
            if (sy >= src_h) sy = src_h - 1;
            const psz_u32_t *srow = portrait_bg3 + sy * 256;
            psz_u32_t *drow = out_hd + hy * hd_w;
            for (int hx = 0; hx < hd_w; hx++) {
                if (hx < bg_x0) {
                    int mx = (bg_x0 - hx);
                    int sx = (mx * 256) / bg_w;
                    if (sx >= 64) sx = 63;
                    drow[hx] = srow[sx];
                } else {
                    int sx = ((hx - bg_x0) * 256) / bg_w;
                    if (sx < 0) sx = 0;
                    if (sx > 255) sx = 255;
                    drow[hx] = srow[sx];
                }
            }
        }
    }

    /* Native psz-godot ShopColumns mode (view_mode == 1, 2, or 3 transition): leave 3D backdrop 100% pure! */
    if (native_ui) return;

    /* Fallback (view_mode == 0: Guild Counter, Password Machine, Title Collector):
     * Translucent icy-blue glass panel on left (2%..59% X) with crisp DS menu inside. */
    int lx0 = (hd_w * 16)  / 960, lx1 = (hd_w * 576) / 960;
    int ly0 = (hd_h * 50)  / 544, ly1 = (hd_h * 490) / 544;
    int sl_div = (hd_h >= 600) ? 2 : 1;
    psz_u32_t c_dark = psz_pack_px( 42,  52,  72, is_rgba);
    psz_u32_t c_bdr  = psz_pack_px(122, 160, 192, is_rgba);
    for (int y = ly0; y < ly1; y++) {
        int is_sl = (((y / sl_div) & 3) >= 2);
        int tr = is_sl ? 158 : 168, tg = is_sl ? 196 : 204, tb = is_sl ? 226 : 232;
        psz_u32_t *row = out_hd + y * hd_w;
        for (int x = lx0; x < lx1; x++) {
            psz_u32_t bp = row[x];
            int br = is_rgba ? (int)(bp & 0xffu) : (int)((bp >> 16) & 0xffu);
            int bg = (int)((bp >> 8) & 0xffu);
            int bb = is_rgba ? (int)((bp >> 16) & 0xffu) : (int)(bp & 0xffu);
            int nr = (tr * 204 + br * 52) >> 8;
            int ng = (tg * 204 + bg * 52) >> 8;
            int nb = (tb * 204 + bb * 52) >> 8;
            row[x] = psz_pack_px((psz_u32_t)nr, (psz_u32_t)ng, (psz_u32_t)nb, is_rgba);
        }
    }
    psz_hd_fill(out_hd, hd_w, hd_h, lx0, ly0, lx1, ly0 + 2, c_dark);
    psz_hd_fill(out_hd, hd_w, hd_h, lx0, ly1 - 2, lx1, ly1, c_bdr);
    psz_hd_fill(out_hd, hd_w, hd_h, lx0, ly0, lx0 + 1, ly1, c_bdr);
    psz_hd_fill(out_hd, hd_w, hd_h, lx1 - 1, ly0, lx1, ly1, c_bdr);

    if (menu_e0) {
        int mx, my, mw, mh;
        psz_shop_menu_rect_in(0, 0, hd_w, hd_h, &mx, &my, &mw, &mh);
        psz_hd_blit_256(out_hd, hd_w, hd_h, menu_e0, 0, 0, 256, 192, mx, my, mw, mh, 1, is_rgba);
    }

    /* Optional Guild Counter quest/member card floating cleanly at top-right if populated */
    if (is_quest_counter && detail_fg) {
        int minx = 256, maxx = -1, miny = 167, maxy = -1, cnt = 0;
        for (int y = 4; y <= 166; y++) {
            const psz_u32_t *srow = detail_fg + y * 256;
            for (int x = 4; x <= 251; x++) {
                psz_u32_t p = srow[x];
                if ((p >> 24) == 0u || psz_is_magenta_fmt(p, is_rgba)) continue;
                if (x < minx) minx = x;
                if (x > maxx) maxx = x;
                if (y < miny) miny = y;
                if (y > maxy) maxy = y;
                cnt++;
            }
        }
        int rx0 = (hd_w * 590) / 960, rx1 = (hd_w * 944) / 960;
        int dy0 = (hd_h * 18)  / 544, dy1 = (hd_h * 256) / 544;
        int in_w = rx1 - rx0 - 16, in_h = dy1 - dy0 - 16;
        if (cnt >= 120 && (maxx - minx) >= 24 && (maxy - miny) >= 20 && in_w > 16 && in_h > 16) {
            for (int y = dy0; y < dy1; y++) {
                psz_u32_t *row = out_hd + y * hd_w;
                for (int x = rx0; x < rx1; x++) {
                    psz_u32_t bp = row[x];
                    int br = is_rgba ? (int)(bp & 0xffu) : (int)((bp >> 16) & 0xffu);
                    int bg = (int)((bp >> 8) & 0xffu);
                    int bb = is_rgba ? (int)((bp >> 16) & 0xffu) : (int)(bp & 0xffu);
                    row[x] = psz_pack_px((psz_u32_t)((240 * 224 + br * 32) >> 8),
                                         (psz_u32_t)((246 * 224 + bg * 32) >> 8),
                                         (psz_u32_t)((252 * 224 + bb * 32) >> 8), is_rgba);
                }
            }
            psz_hd_fill(out_hd, hd_w, hd_h, rx0, dy0, rx1, dy0 + 3, c_dark);
            int sx0 = (minx > 2) ? (minx - 2) : 0, sy0 = (miny > 2) ? (miny - 2) : 0;
            int sx1 = (maxx + 2 < 256) ? (maxx + 2) : 255, sy1 = (maxy + 2 <= 166) ? (maxy + 2) : 166;
            int sw = sx1 - sx0 + 1, sh = sy1 - sy0 + 1;
            int aw = in_w, ah = (aw * sh) / sw;
            if (ah > in_h) { ah = in_h; aw = (ah * sw) / sh; }
            psz_hd_blit_256(out_hd, hd_w, hd_h, detail_fg, sx0, sy0, sw, sh,
                            rx0 + 8 + (in_w - aw) / 2, dy0 + 8 + (in_h - ah) / 2, aw, ah, 1, is_rgba);
        }
    }
}

static inline void psz_compose_shop_backdrop_hd(psz_u32_t *out_hd, int hd_w, int hd_h,
                                                const psz_u32_t *portrait_bg3,
                                                const psz_u32_t *menu_e0,
                                                const psz_u32_t *detail_fg,
                                                int is_quest_counter, int native_ui, int is_rgba) {
    psz_compose_shop_3d_hd(out_hd, hd_w, hd_h, (const psz_u32_t *)0, 0, 0,
                           portrait_bg3, menu_e0, detail_fg, is_quest_counter, native_ui, is_rgba);
}

static inline void psz_compose_godot_shop_hd(psz_u32_t *out_hd, int hd_w, int hd_h,
                                             const psz_u32_t *portrait_bg3,
                                             const psz_u32_t *menu_e0,
                                             const psz_u32_t *detail_fg,
                                             int is_quest_counter, int is_rgba) {
    psz_compose_shop_backdrop_hd(out_hd, hd_w, hd_h, portrait_bg3, menu_e0, detail_fg,
                                 is_quest_counter, 0, is_rgba);
}

#endif /* PSZ_FRONTEND_STATE_H */
