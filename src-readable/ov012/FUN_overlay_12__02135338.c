// FUN_overlay_12__02135338 - readable. matched: src/ov012/FUN_overlay_12__02135338.c
/* Render the player's Meseta or Photon Drop total and inventory slot usage counter. */
#define OV_SELF_02135338
#include "psz_ov012_c.h"

void CityFacC_ShopUi_DrawCurrencyAndBag(void)
{
    int currency, used, capacity, handle;
    void *cur_renderer;
    Point point;
    Draw draw;
    unsigned cur_is_alt = (CityFacC_ShopStock_GetShopKind() == 4);
    if (cur_is_alt) {
        currency = CityFacC_ShopItem_GetPhotonDropCount();
        point = g_CityFacC_CurrencyPosTable[3];
        vec16_zero(&draw);
        G10_IconApplyDefaults(&draw);
        draw.glyph = 14;
        G8Minimap_CopyBasePos(&draw.x, &point);
        SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(5));
    } else currency = SaveMgr_GetActiveRecord(EquipBag_GetInstance())[13];
    cur_renderer = G8TextHud_GetInstance();
    handle = CityFacC_SpriteMgr_GetHandle(1);
    HudNumber_DrawCounter(cur_renderer, &g_CityFacC_BagUsedPos, 2, 8, currency, handle, -1, 8, 0);
    used = ItemBag_CountOccupied(EquipBag_GetInstance() + 16);
    capacity = *OV012C_S16PTR((EquipBag_GetInstance() + 24));
    cur_renderer = G8TextHud_GetInstance();
    handle = CityFacC_SpriteMgr_GetHandle(0);
    HudNumber_DrawCounter(cur_renderer, &g_CityFacC_BagCapPos, 0, 2, used, handle, 11, 8, 0);
    cur_renderer = G8TextHud_GetInstance();
    handle = CityFacC_SpriteMgr_GetHandle(0);
    HudNumber_DrawCounter(cur_renderer, &g_CityFacC_BagSlashPos, 0, 2, capacity, handle, 11, 8, 0);
}
