// FUN_overlay_4__021263e0 - readable. matched: src/ov004/FUN_overlay_4__021263e0.c
/* Push the currently highlighted inventory item (or an empty item) to the info window. */
#define OV_SELF_021263E0
#include "psz_ov004.h"

typedef struct { unsigned char tag[4]; unsigned int v[3]; } FieldHud_ItemMenuSyncInfoPanel_Record;
typedef struct { int a, b; int pad[11]; int direct; int items[11]; int group; } FieldHud_ItemMenuSyncInfoPanel_Obj;

void FieldHud_ItemMenuSyncInfoPanel(FieldHud_ItemMenuSyncInfoPanel_Obj *self) {
    FieldHud_ItemMenuSyncInfoPanel_Record empty;
    int index, group;
    if (self->a == 10 || self->b == 10)
        ItemInfoSlot_CopyAndSetMeta(ItemInfoWin_GetInstance(), g_FieldHud_ItemDirectEntries + self->direct * 20, 0, -1);
    else {
        group = self->group;
        index = self->items[group];
        if (index >= 0) ItemInfoSlot_CopyAndSetMeta(ItemInfoWin_GetInstance(), g_FieldHud_ItemGroupEntries + group * 1600 + index * 20, 0, -1);
        else {
            BattleItemEntry_Clear(&empty);
            ItemInfoWin_SetItemDesc(ItemInfoWin_GetInstance(), &empty, 0, -1);
        }
    }
    ItemDescPanel_Render(ItemInfoWin_GetInstance(), 0);
}
