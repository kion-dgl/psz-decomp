// FUN_overlay_12__02132130 - readable. matched: src/ov012/FUN_overlay_12__02132130.c
/* Draw an item's category icon plus equippable, learned, or special-status indicator badges. */
#define OV_SELF_02132130
#include "psz_ov012_c.h"

void CityFacC_ShopItem_DrawIconAndBadges(int *item, int selected, int *position)
{
    Key key = *(Key *)item;
    Draw draw;
    int bank, graphic, requirements, allowed, learned;
    Key *kp = &key;
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    bank = 0;
    graphic = CityFacC_ShopItem_GetIconIndex(item, &bank);
    if (graphic != -1) {
        draw.graphic = graphic;
        draw.x = position[0] + 45056;
        draw.y = position[1];
        SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(bank));
    }
    draw.x = position[0];
    draw.y = position[1];
    if (selected) {
        draw.graphic = 54;
        SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(1));
    } else {
        requirements = CityFacC_ShopItem_CheckEquipReq(kp);
        allowed = CityFacC_ShopInfoWin_CanEquipItem(item);
        learned = CityFacC_ShopItem_IsTechLearned(kp, (item[1] & 0x3fc000) >> 14);
        if (!requirements || (!allowed && !learned)) {
            draw.graphic = 55;
            SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(1));
        }
    }
}
