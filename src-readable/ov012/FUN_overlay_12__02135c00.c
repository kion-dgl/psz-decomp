// FUN_overlay_12__02135c00 - readable. matched: src/ov012/FUN_overlay_12__02135c00.c
/* Remove sold item quantity from inventory and add capped Meseta proceeds to the player. */
#define OV_SELF_02135C00
#include "psz_ov012_c.h"

int CityFacC_ShopSell_ExecuteSale(int *obj)
{
    char *cur_player = EquipBag_GetInstance();
    int cur_count = G8Item_GetMesetaValue(obj + 5);
    Sub *sub;
    if (!Inventory_SetSlotCountV3(cur_player + 16, obj[9], cur_count)) return 0;
    sub = &((Stats *)SaveMgr_GetActiveRecord(EquipBag_GetInstance()))->sub;
    sub->val += obj[10];
    StageAudio_PlayCue(5, 3, 0, 0, -1);
    return 1;
}
