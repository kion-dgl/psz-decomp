// FUN_overlay_12__02133580 - readable. matched: src/ov012/FUN_overlay_12__02133580.c
/* Draw the animated up/down digit adjustment arrows above and below the active digit. */
#define OV_SELF_02133580
#include "psz_ov012_c.h"

void CityFacC_QtyPopup_DrawArrows(int *obj)
{
    Marker_02133580 sprite;
    int top, bottom, flags;
    if (obj[26]) {
        if (obj[26] != 1)
            return;
        top = 16;
        bottom = 17;
    } else {
        top = 17;
        bottom = 18;
    }
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    flags = g_CityFacC_QtyPopupInst[2];
    if (!(flags & 1)) {
        flags |= 1;
        g_CityFacC_QtyPopupInst[3] = g_CityFacC_QtyArrowPosTable[2] - 4;
        g_CityFacC_QtyPopupInst[2] = flags;
    }
    flags = g_CityFacC_QtyPopupInst[4];
    if (!(flags & 1)) {
        flags |= 1;
        g_CityFacC_QtyPopupInst[1] = g_CityFacC_QtyArrowPosTable[1] + 4;
        g_CityFacC_QtyPopupInst[4] = flags;
    }
    sprite.x = (obj[16] + g_CityFacC_QtyArrowPosTable[0] + obj[25] * 4 - obj[24] * 8) << 12;
    if (obj[28] > 0) {
        obj[28]--;
        sprite.y = (obj[17] + g_CityFacC_QtyPopupInst[3]) << 12;
    } else
        sprite.y = (obj[17] + g_CityFacC_QtyArrowPosTable[2] - obj[30] / 2) << 12;
    sprite.a = top;
    SubHudSprite_Submit(&sprite, obj[27]);
    if (obj[29] > 0) {
        obj[29]--;
        sprite.y = (obj[17] + g_CityFacC_QtyPopupInst[1]) << 12;
    } else {
        int sum = obj[17] + g_CityFacC_QtyArrowPosTable[1];
        sprite.y = (sum + obj[30] / 2) << 12;
    }
    sprite.a = bottom;
    SubHudSprite_Submit(&sprite, obj[27]);
}
