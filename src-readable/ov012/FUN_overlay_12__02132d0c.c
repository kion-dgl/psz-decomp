// FUN_overlay_12__02132d0c - readable. matched: src/ov012/FUN_overlay_12__02132d0c.c
/* Draw the currently held inventory quantity badge for a stackable shop item. */
#define OV_SELF_02132D0C
#include "psz_ov012_c.h"

void CityFacC_ShopList_DrawHeldCount(int *self, const void *item)
{
    int handle, graphic, quantity, color;
    unsigned cur_ready;
    int cur_pos[2];
    Draw draw;
    if (!ItemSlot_HasQuantity(item)) return;
    cur_ready = (g_CityFacC_QtyPopupInst == 0);
    if (!cur_ready) return;
    switch (self[19]) {
    case 0: graphic = 3; handle = CityFacC_SpriteMgr_GetHandle(3); break;
    case 1: graphic = 9; handle = CityFacC_SpriteMgr_GetHandle(5); break;
    default: return;
    }
    if (handle == -1) return;
    quantity = CityFacC_ShopItem_GetInventoryQty(item);
    cur_pos[0] = g_CityFacC_ShopHeldQtyPosTable[20];
    cur_pos[1] = g_CityFacC_ShopHeldQtyPosTable[21];
    color = quantity >= ItemParam_GetMaxStackCount(item) ? 4 : 2;
    HudNumber_DrawCounter(G8TextHud_GetInstance(), cur_pos, (unsigned short)color, 2, quantity, CityFacC_SpriteMgr_GetHandle(1), -1, 8, 0);
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    draw.x = 0x2000;
    draw.y = 0x96000;
    draw.a = graphic;
    SubHudSprite_Submit(&draw, handle);
}
