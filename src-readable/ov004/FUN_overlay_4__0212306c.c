// FUN_overlay_4__0212306c - readable. matched: src/ov004/FUN_overlay_4__0212306c.c
/* Scan the player's bag for Mag items and populate the Mag selection list. */
#define OV_SELF_0212306C
#include "psz_ov004.h"

typedef union { unsigned int w[4]; unsigned char b[16]; } FieldHud_MagMenuBuildMagList_Item;

void FieldHud_MagMenuBuildMagList(int *self)
{
    FieldHud_MagMenuBuildMagList_Item item;
    FieldHudMagRow24 saved;
    FieldHudKey4 a, b;
    int i, count, gap, k, j;
    unsigned int left, right;
    if (!G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) return;
    self[8] = 0;
    for (i = 0; i < 80; i++) {
        item = *(FieldHud_MagMenuBuildMagList_Item *)G8ActionMgr_LookupEntry(OV_CPTR(EquipBag_GetInstance()) + 16, i);
        if (item.b[0] == 0 && item.b[1] == 17) {
            BattleItemEntry_Copy(&g_FieldHud_MagMenuRows[self[8]], &item);
            g_FieldHud_MagMenuRows[self[8]].slot = i;
            if (i == EquipBag_FindMagSlot(EquipBag_GetInstance()))
                g_FieldHud_MagMenuRows[self[8]].selected = 1;
            else
                g_FieldHud_MagMenuRows[self[8]].selected = 0;
            self[8]++;
        }
    }
    count = self[8];
    gap = 1;
    while (gap < count / 3) gap = 3 * gap + 1;
    while (gap > 0) {
        for (k = gap; k < count; k++) {
            for (j = k - gap; j >= 0; j -= gap) {
                a = g_FieldHud_MagMenuRows[j].u.key;
                left = G8ItemKey_Hash(a.b);
                b = g_FieldHud_MagMenuRows[j + gap].u.key;
                right = G8ItemKey_Hash(b.b);
                if (left > right || (left == right && g_FieldHud_MagMenuRows[j].slot > g_FieldHud_MagMenuRows[j + gap].slot)) {
                    saved = g_FieldHud_MagMenuRows[j];
                    FieldHud_MagMenuCopyRow(&g_FieldHud_MagMenuRows[j], &g_FieldHud_MagMenuRows[j + gap]);
                    FieldHud_MagMenuCopyRow(&g_FieldHud_MagMenuRows[j + gap], &saved);
                } else
                    break;
            }
        }
        gap /= 3;
    }
    self[7] = self[6];
    self[6] = 1;
}
