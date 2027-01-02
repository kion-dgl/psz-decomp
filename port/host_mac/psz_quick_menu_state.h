#ifndef PSZ_QUICK_MENU_STATE_H
#define PSZ_QUICK_MENU_STATE_H

#include <stdint.h>

#define PSZ_QUICK_MAX_WEAPONS 48

typedef struct PszQuickWeaponEntry {
    int32_t  bag_slot;      /* 0..79 bag slot index, or -1 */
    int32_t  equipped;      /* 1 = currently equipped weapon (sorted last; selecting unequips) */
    uint8_t  icon_bank;     /* 0 = normal menu_icons (0..8), 1 = fortified red (0..3), 255 = none */
    uint8_t  icon_spr;      /* sprite index inside bank */
    uint8_t  grind;         /* +0..+99 grind level */
    uint8_t  rarity;        /* star rarity 1..7 */
    char     name[40];      /* clean localized weapon name */
} PszQuickWeaponEntry;

typedef struct PszQuickWeaponState {
    int32_t  count;         /* number of equippable weapons in entries[0..count-1] */
    int32_t  equipped_slot; /* currently equipped weapon bag slot, or -1 if barehanded */
    int32_t  can_open;      /* 1 if player is alive in free-roam */
    char     equipped_name[40];
    PszQuickWeaponEntry entries[PSZ_QUICK_MAX_WEAPONS];
} PszQuickWeaponState;

#endif /* PSZ_QUICK_MENU_STATE_H */
