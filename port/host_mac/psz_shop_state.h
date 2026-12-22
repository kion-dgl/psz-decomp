/* Shared live City Shop / Facility UI state (GS == 8, ov012).
 * Fixed 4-byte-aligned layout shared across WASM32, macOS/Windows/Linux,
 * PS Vita, Android, and Web JavaScript (DataView).
 */
#ifndef PSZ_SHOP_STATE_H
#define PSZ_SHOP_STATE_H

#include <stdint.h>

#define PSZ_SHOP_MAX_ITEMS 48
#define PSZ_SHOP_MAX_TABS  4
#define PSZ_SHOP_MAX_ROOT  4
#define PSZ_SHOP_MAX_STATS 6

typedef struct {
    char    name[32];    /* +0  Decoded item name (UTF-8/ASCII) */
    int32_t price;       /* +32 Meseta or Photon Drops (>0 if priced) */
    int32_t qty;         /* +36 Stack quantity (>0 for stackable items, 0 otherwise) */
    uint8_t category;    /* +40 0=Weapon, 1=Armor, 2=Unit, 3=Consumable/Mag/Disk */
    uint8_t rarity;      /* +41 1..7 stars */
    uint8_t equipped;    /* +42 1 if equipped ([E]) */
    uint8_t affordable;  /* +43 1 if player can afford / actionable */
} PszShopItemRow;        /* 44 bytes */

typedef struct {
    char    label[12];   /* +0  Stat label (e.g. "ATP", "DFP", "Slots", "You Have") */
    char    value[20];   /* +12 Formatted value (e.g. "215 (+24)", "4", "x5") */
    int32_t delta;       /* +32 >0 upgrade (green), <0 downgrade (red), 0 neutral */
} PszShopStatRow;        /* 36 bytes */

typedef struct {
    int32_t active;            /* +0   1 when GS == 8 and shop data valid */
    int32_t fac_mode;          /* +4   0..9 (DAT_0211a3c0) */
    int32_t view_mode;         /* +8   0=fallback DS menu, 1=root menu, 2=item list + detail, 3=native transition (no DS flash) */
    int32_t currency_type;     /* +12  0=Meseta, 1=Photon Drops, 2=None */

    int32_t meseta;            /* +16  Live player Meseta */
    int32_t photon_drops;      /* +20  Live player Photon Drops count */
    int32_t bag_used;          /* +24  Live bag used */
    int32_t bag_cap;           /* +28  Live bag capacity (40) */

    int32_t root_count;        /* +32  2 or 3 when view_mode == 1 */
    int32_t root_cursor;       /* +36  0..root_count-1 */
    int32_t tab_count;         /* +40  1..4 when view_mode == 2 */
    int32_t active_tab;        /* +44  0..tab_count-1 */

    int32_t item_count;        /* +48  Total entries in active page (0..100) */
    int32_t sel;               /* +52  Selected item index in active page */
    int32_t top;               /* +56  DS scroll top */
    int32_t row_base;          /* +60  First item index stored in items[] */
    int32_t row_count;         /* +64  Valid entries in items[] (0..48) */
    int32_t list_has_focus;    /* +68  1 when item list has input focus */

    int32_t sel_price;         /* +72  Selected item price */
    int32_t sel_have_qty;      /* +76  How many of selected item player already owns */
    int32_t sel_category;      /* +80  0..3 */
    int32_t sel_rarity;        /* +84  1..7 stars */
    int32_t sel_can_act;       /* +88  1 if affordable/actionable */
    int32_t stat_count;        /* +92  0..6 */

    int32_t dialog_active;     /* +96  0=none, 1=OK/info, 2=Yes/No confirm */
    int32_t dialog_cursor;     /* +100 0=Yes, 1=No */

    char title[32];                           /* +104 */
    char action_label[20];                    /* +136 */
    char root_labels[PSZ_SHOP_MAX_ROOT][24];  /* +156 (96 bytes) */
    char tab_labels[PSZ_SHOP_MAX_TABS][16];   /* +252 (64 bytes) */

    char sel_name[36];                        /* +316 */
    char sel_subtitle[32];                    /* +352 */
    char sel_desc[112];                       /* +384 */
    char dialog_text[160];                    /* +496 */

    PszShopStatRow stats[PSZ_SHOP_MAX_STATS]; /* +656 (216 bytes) */
    PszShopItemRow items[PSZ_SHOP_MAX_ITEMS]; /* +872 (2112 bytes) */
    /* Optional desktop briefing, after the original 2984-byte prefix. */
    int32_t office;          /* 0 unavailable, 1 visit, 2 preview, 3 active, 4 report */
    char office_title[64];
    char office_brief[512];
} PszShopUiState;

#endif /* PSZ_SHOP_STATE_H */
