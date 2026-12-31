// FUN_overlay_4__02125b5c - readable. matched: src/ov004/FUN_overlay_4__02125b5c.c
/* Scan all 80 bag slots and partition valid items into the four inventory groups. */
#define OV_SELF_02125B5C
#include "psz_ov004.h"

typedef struct {
    int mode;
    unsigned char pad_head[48];
    int direct_sel;
    int group_sel[4];
    unsigned char pad_sel[28];
    int cur_group;
    unsigned char pad_grp[28];
    short group_count[4];
    unsigned char pad_cnt[4];
    int direct_count;
    unsigned char pad_tail[40];
    unsigned int flags;
} FieldHudItemMenuLayout;

#ifdef __cplusplus
extern "C" {
#endif

int FieldHud_ItemMenuBuildGroups(FieldHudItemMenuLayout *menu)
{
    for (int grp = 0; grp < 4; grp++) {
        menu->group_count[grp] = 0;
        for (int idx = 0; idx < 80; idx++)
            FieldHud_ItemEntryClear(&g_FieldHud_ItemGroupEntries[grp][idx]);
    }

    if (!G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance()))
        return 0;

    for (int slot_idx = 0; slot_idx < 80; slot_idx++) {
        FieldHudItemUnion item = *OV_PTR(FieldHudItemUnion *, G8ActionMgr_LookupEntry(OV_U8PTR(EquipBag_GetInstance()) + 16, slot_idx));
        if (!EquipItem_IsEmpty(&item)) {
            int grp = ItemDesc_GetEquipGroup(ItemInfoWin_GetInstance(), &item);
            BattleItemEntry_Copy(&g_FieldHud_ItemGroupEntries[grp][menu->group_count[grp]], &item);
            g_FieldHud_ItemGroupEntries[grp][menu->group_count[grp]].bag_index = slot_idx;
            menu->group_count[grp]++;
        }
    }

    for (int grp = 0; grp < 4; grp++) {
        int count = menu->group_count[grp];
        int gap = 1;
        while (gap < count / 3)
            gap = gap * 3 + 1;
        while (gap > 0) {
            for (int outer = gap; outer < count; outer++) {
                for (int inner = outer - gap; inner >= 0; inner -= gap) {
                    FieldHudKey4 key_a = g_FieldHud_ItemGroupEntries[grp][inner].item.key;
                    FieldHudKey4 key_b = g_FieldHud_ItemGroupEntries[grp][inner + gap].item.key;
                    if (CombatItem_HasCategory(&key_a, 0) && CombatItem_HasSubCategory(&key_a, 17))
                        key_a.b[0] = 3;
                    if (CombatItem_HasCategory(&key_b, 0) && CombatItem_HasSubCategory(&key_b, 17))
                        key_b.b[0] = 3;
                    unsigned int hash_a = G8ItemKey_Hash(&key_a);
                    unsigned int hash_b = G8ItemKey_Hash(&key_b);
                    if (hash_a > hash_b || (hash_a == hash_b && g_FieldHud_ItemGroupEntries[grp][inner].bag_index > g_FieldHud_ItemGroupEntries[grp][inner + gap].bag_index)) {
                        FieldHudItemEntryCpp tmp = g_FieldHud_ItemGroupEntries[grp][inner];
                        g_FieldHud_ItemGroupEntries[grp][inner] = g_FieldHud_ItemGroupEntries[grp][inner + gap];
                        g_FieldHud_ItemGroupEntries[grp][inner + gap] = tmp;
                    } else
                        break;
                }
            }
            gap /= 3;
        }
    }

    menu->flags &= ~4u;
    if (menu->mode == 10) {
        if (menu->direct_count <= menu->direct_sel)
            menu->direct_sel = menu->direct_count - 1;
    } else {
        int grp = menu->cur_group;
        if (menu->group_count[grp] <= menu->group_sel[grp])
            menu->group_sel[grp] = menu->group_count[grp] - 1;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
