// FUN_overlay_4__02120084 - readable. matched: src/ov004/FUN_overlay_4__02120084.c
/* Look up an action palette consumable in the player's bag and return its count. */
#define OV_SELF_02120084
#include "psz_ov004.h"

unsigned int FieldHud_PaletteCountBagItem(void *self, int id) {
    unsigned int value = FieldHud_PaletteMapActionItemKey(self, id);
    unsigned int check;
    FieldHudKey4 key, temporary;
    int slot;
    temporary.b[0] = (unsigned char)value;
    value >>= 8;
    temporary.b[1] = (unsigned char)value;
    value >>= 8;
    temporary.b[2] = (unsigned char)value;
    value >>= 8;
    temporary.b[3] = (unsigned char)value;
    key = temporary;
    check = ((unsigned int)key.b[0] << 24) | ((unsigned int)key.b[1] << 16) | ((unsigned int)key.b[2] << 8) | key.b[3];
    if (OV004_ENUM_EQ(check == 0xffffffffU) == 0 && G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
        slot = ItemBag_FindByKey(EquipBag_GetInstance() + 16, &key);
        if (slot > -1) return G8Item_GetMesetaValue(ItemBag_GetSlot(EquipBag_GetInstance() + 16, slot));
    }
    return 0;
}
