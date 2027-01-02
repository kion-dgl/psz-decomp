/* Shared live Single-Screen Submenu UI state (GS == 1, ov004 HUD[3/4/5/6/11/12]).
 * Fixed 4-byte-aligned layout shared between WASM32 game shim and native host.
 */
#ifndef PSZ_SUBMENU_STATE_H
#define PSZ_SUBMENU_STATE_H

#include <stdint.h>

#define PSZ_SUB_MAX_ROWS   48
#define PSZ_SUB_MAX_TABS   4
#define PSZ_SUB_MAX_STATS  6
#define PSZ_SUB_MAX_POPUP  4
#define PSZ_PAL_MAX_LIST   32

typedef struct {
    int16_t act_id;         /* Retail action ID (-1 = empty) */
    uint8_t icon_bank;      /* 0 = obs_btlap2a, 1 = obs_btlap2b, 255 = none */
    uint8_t icon_spr;       /* 0..30 sprite index inside icon_bank */
    uint8_t known;          /* 1 if actionable/learned, 0 if unlearned blank */
    uint8_t is_del;         /* 1 for Del. / Del. All (already has white octagon) */
    uint8_t pad[2];
} PszSubIconCell;           /* 8 bytes */

typedef struct {
    char    name[32];       /* Decoded item / slot / mag / technique name */
    char    right_tag[16];  /* Right-aligned badge: "x5", "[E]", "Lv 12", "+3", "Empty" */
    uint8_t category;       /* 0=Weapon, 1=Armor, 2=Unit, 3=Consumable/Mag/Misc */
    uint8_t equipped;       /* 1 if currently equipped */
    uint8_t dim;            /* 1 if non-actionable / empty / unlearned */
    uint8_t is_special;     /* 1 for Unequip / special action row */
    uint8_t icon_bank;      /* Original DS icon bank: 0=obs_btlcom(32..40), 1=obs_menucom(56..59), 255=none */
    uint8_t icon_spr;       /* Sprite index inside bank (0..8 for bank 0, 0..3 for bank 1) */
    uint8_t status_badge;   /* 0=none, 1=blue [E] equipped (obs_menulr 45), 2=red [X] unuseable (obs_menulr 46) */
    uint8_t pad;
} PszSubmenuRow;            /* 56 bytes */

typedef struct {
    char    label[16];      /* Stat label (e.g. "ATP", "Power", "Slots", "Feed") */
    char    value[24];      /* Formatted value (e.g. "93 (+12)", "Ready") */
    int32_t delta;          /* >0 upgrade (green), <0 downgrade (red), 0 neutral */
} PszSubmenuStat;           /* 44 bytes */

typedef struct {
    int32_t active;         /* 1 when native submenu data is valid */
    int32_t hud_id;         /* 3=Action Palette, 4=Items, 5=Equip, 6=Mags, 11=Techniques, 12=Save */
    int32_t sub_state;      /* Raw ov004 submenu state */

    int32_t tab_count;      /* 0 or 4 (Items / Mag Feed tabs) */
    int32_t active_tab;     /* 0..3 */
    int32_t bag_used;       /* Live bag count (Items footer) */
    int32_t bag_cap;        /* Live bag capacity (40) */

    int32_t item_count;     /* Total rows in active list */
    int32_t sel;            /* Selected index in active list (0..item_count-1) */
    int32_t row_base;       /* First index stored in rows[] */
    int32_t row_count;      /* Valid entries in rows[] (0..PSZ_SUB_MAX_ROWS) */

    int32_t detail_valid;           /* 1 if right detail card should render */
    int32_t detail_rarity;          /* 0..7 stars */
    int32_t stat_count;             /* 0..PSZ_SUB_MAX_STATS */
    uint32_t detail_class_mask;     /* Bit 0..6 = HH,NH,CH,HR,CR,HF,NF equippable (0 = N/A) */
    int32_t detail_player_cls_grp;  /* 0..6 active player's class group for highlight frame (-1 = none) */

    int32_t popup_mode;     /* 0=none, 1=action list, 2=drop qty, 3=save yes/no, 4=save status */
    int32_t popup_cursor;   /* Selected row in popup */
    int32_t popup_count;    /* Valid rows in popup_labels[] */
    int32_t popup_qty;      /* Drop quantity (popup_mode == 2) */
    int32_t popup_max_qty;  /* Max drop quantity */
    int32_t popup_step;     /* Step size (1 or 10) */

    char title[32];                             /* Section title ("Action Palette", "Items", "Techniques", ...) */
    char list_title[32];                        /* Left panel header ("Item Pack", "Current Equipment", ...) */
    char tab_labels[PSZ_SUB_MAX_TABS][16];      /* Tab names */

    char detail_name[36];                       /* Highlighted item/mag/action name */
    char detail_subtitle[36];                   /* Category / slot / rarity tag */
    char detail_desc[144];                      /* Clean description text */

    char popup_title[32];                       /* Popup header */
    char popup_msg[160];                        /* Save / modal prompt text */
    char popup_labels[PSZ_SUB_MAX_POPUP][24];   /* Action / Yes-No labels */
    int32_t popup_enabled[PSZ_SUB_MAX_POPUP];   /* 1 if actionable, 0 if dim */

    char save_meta_1[64];                       /* "Kion  |  HUmar  |  Lv 1" */
    char save_meta_2[64];                       /* "Last Save: 12/29/2026 20:43" */
    char save_meta_3[64];                       /* "Play Time: 0:02" */

    /* ---- HUD[3]: Action Palette Live State ---- */
    int32_t pal_in_list;                        /* 0 = focusing Set Actions (0..5), 1 = focusing Action List */
    int32_t pal_slot_cur;                       /* 0..5 active/editing slot in Set Actions */
    int32_t pal_list_cur;                       /* 0..pal_list_count-1 cursor in Action List */
    int32_t pal_list_scroll;                    /* Top visible row (0..rows-2) in 4-col Action List */
    int32_t pal_list_count;                     /* Total entries in Action List (19..27) */
    PszSubIconCell pal_detail_icon;             /* Highlighted action icon for right Detail Card */
    PszSubIconCell pal_equipped[6];             /* 6 Set Actions slots (0..2 = Set 1, 3..5 = Set 2) */
    PszSubIconCell pal_list[PSZ_PAL_MAX_LIST];  /* Full class Action List entries */

    /* ---- HUD[11]: Techniques Live State ---- */
    int32_t tech_mode;                          /* 0 = category intro (state 1), 1 = learned tech, 2 = unlearned tech */
    int32_t tech_level;                         /* Live technique level (1..15) when tech_mode == 1 */
    int32_t tech_pp_norm;                       /* Uncharged PP cost */
    int32_t tech_pp_chg;                        /* Charged PP cost */
    PszSubIconCell tech_icon_norm;              /* Uncharged technique original DS icon */
    PszSubIconCell tech_icon_chg;               /* Charged technique original DS icon */
    char tech_name_norm[32];                    /* Uncharged name (e.g. "Foie") */
    char tech_name_chg[32];                     /* Charged name (e.g. "Rafoie") */
    char tech_desc_norm[128];                   /* Uncharged description (or category help line 1 / unlearned msg) */
    char tech_desc_chg[128];                    /* Charged description (or category help line 2) */

    PszSubmenuStat stats[PSZ_SUB_MAX_STATS];
    PszSubmenuRow  rows[PSZ_SUB_MAX_ROWS];

    /* ---- Mag Colored Stat Progress Bars & Page 2 Info (append-only) ---- */
    int32_t mag_active;                         /* 1 when Detail Card is inspecting a Mag (Mags/Items/Equip) */
    int32_t mag_lv;                             /* Total Mag level (0..100) */
    int32_t mag_sync;                           /* Synchro gauge (0..100) */
    int32_t mag_hungry;                         /* 1 = Yes / Ready to feed, 0 = No / Full */
    int32_t mag_stat_lv[4];                     /* 0=Power, 1=Guard, 2=Hit, 3=Mind (0..100) */
    int32_t mag_stat_bar[4];                    /* Sub-level growth progress toward next level (0..10) */
    int32_t mag_stat_delta[4];                  /* Signed feed preview progress delta (non-zero in Feed Mag) */
    char    mag_pb_name[32];                    /* Photon Blast name (or "None") */
    char    mag_nature_name[32];                /* Mag Nature name (or "None") */
} PszSubmenuUiState;

#endif /* PSZ_SUBMENU_STATE_H */
