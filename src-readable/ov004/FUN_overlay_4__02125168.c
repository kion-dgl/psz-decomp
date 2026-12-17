// FUN_overlay_4__02125168 - readable. matched: src/ov004/FUN_overlay_4__02125168.c
/* Rebuild grouped inventory lists, select the first item, and enter the browse state. */
#define OV_SELF_02125168
#include "psz_ov004.h"

void FieldHud_ItemMenuPopulateAndEnter(unsigned char *self)
{
    int group;
    void *manager;
    if (FieldHud_ItemMenuBuildGroups(self)==1) {
        group=OV_S32_AT(self, 100);
        manager=ItemInfoWin_GetInstance();
        ItemInfoWin_SetItemDesc(manager, g_FieldHud_ItemGroupEntries+group*1600+OV_S32_AT(self+56, group*4)*20, 0, -1);
        OV_U32_AT(self, 188)&=~4u;
        FieldHud_ItemMenuSetState(self, 3);
    }
}
