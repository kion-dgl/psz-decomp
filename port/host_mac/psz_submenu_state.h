/* Shared live Single-Screen Submenu UI state (GS == 1, ov004 HUD[4/5/6/12]).
 * Fixed 4-byte-aligned layout shared between WASM32 game shim and native host.
 */
#ifndef PSZ_SUBMENU_STATE_H
#define PSZ_SUBMENU_STATE_H

#include <stdint.h>

#define PSZ_SUB_MAX_ROWS   48
#define PSZ_SUB_MAX_TABS   4
#define PSZ_SUB_MAX_STATS  6
#define PSZ_SUB_MAX_POPUP  4

typedef struct {
    char    name[32];       /* Decoded item / slot / mag name */
    char    right_tag[16];  /* Right-aligned badge: "x5", "[E]", "Lv 12", "+3", "Empty" */
    uint8_t category;       /* 0=Weapon, 1=Armor, 2=Unit, 3=Consumable/Mag/Misc */
    uint8_t equipped;       /* 1 if currently equipped */
    uint8_t dim;            /* 1 if non-actionable / empty */
    uint8_t is_special;     /* 1 for Unequip / special action row */
} PszSubmenuRow;            /* 52 bytes */

typedef struct {
    char    label[16];      /* Stat label (e.g. "ATP", "Power", "Slots", "Feed") */
    char    value[24];      /* Formatted value (e.g. "93 (+12)", "Ready") */
    int32_t delta;          /* >0 upgrade (green), <0 downgrade (red), 0 neutral */
} PszSubmenuStat;           /* 44 bytes */

typedef struct {
    int32_t active;         /* 1 when native submenu data is valid */
    int32_t hud_id;         /* 4=Items, 5=Equip, 6=Mags, 12=Save */
    int32_t sub_state;      /* Raw ov004 submenu state */

    int32_t tab_count;      /* 0 or 4 (Items / Mag Feed tabs) */
    int32_t active_tab;     /* 0..3 */
    int32_t bag_used;       /* Live bag count (Items footer) */
    int32_t bag_cap;        /* Live bag capacity (40) */

    int32_t item_count;     /* Total rows in active list */
    int32_t sel;            /* Selected index in active list (0..item_count-1) */
    int32_t row_base;       /* First index stored in rows[] */
    int32_t row_count;      /* Valid entries in rows[] (0..PSZ_SUB_MAX_ROWS) */

    int32_t detail_valid;   /* 1 if right detail card should render */
    int32_t detail_rarity;  /* 0..7 stars */
    int32_t stat_count;     /* 0..PSZ_SUB_MAX_STATS */

    int32_t popup_mode;     /* 0=none, 1=action list, 2=drop qty, 3=save yes/no, 4=save status */
    int32_t popup_cursor;   /* Selected row in popup */
    int32_t popup_count;    /* Valid rows in popup_labels[] */
    int32_t popup_qty;      /* Drop quantity (popup_mode == 2) */
    int32_t popup_max_qty;  /* Max drop quantity */
    int32_t popup_step;     /* Step size (1 or 10) */

    char title[32];                             /* Section title ("Items", "Equip", "Mags", "Save") */
    char list_title[32];                        /* Left panel header ("Item Pack", "Current Equipment", ...) */
    char tab_labels[PSZ_SUB_MAX_TABS][16];      /* Tab names */

    char detail_name[36];                       /* Highlighted item/mag name */
    char detail_subtitle[36];                   /* Category / slot / rarity tag */
    char detail_desc[144];                      /* Clean description text */

    char popup_title[32];                       /* Popup header */
    char popup_msg[160];                        /* Save / modal prompt text */
    char popup_labels[PSZ_SUB_MAX_POPUP][24];   /* Action / Yes-No labels */
    int32_t popup_enabled[PSZ_SUB_MAX_POPUP];   /* 1 if actionable, 0 if dim */

    char save_meta_1[64];                       /* "Kion  |  HUmar  |  Lv 1" */
    char save_meta_2[64];                       /* "Last Save: 12/29/2026 20:43" */
    char save_meta_3[64];                       /* "Play Time: 0:02" */

    PszSubmenuStat stats[PSZ_SUB_MAX_STATS];
    PszSubmenuRow  rows[PSZ_SUB_MAX_ROWS];
} PszSubmenuUiState;

#endif /* PSZ_SUBMENU_STATE_H */
