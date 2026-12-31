// FUN_overlay_12__02133fc0 - readable. matched: src/ov012/FUN_overlay_12__02133fc0.c
/* Draw the background border sprite for the shop item info window when ready. */
#define OV_SELF_02133FC0
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_DrawFrameSprite(void)
{
    D sprite;
    if(CityFacC_ShopInfoWin_IsReady()) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x=208896;
        sprite.y=1490944;
        sprite.a=3;
        SubHudSprite_Submit(&sprite,(g_CityFacC_ShopInfoWinInst)[17]);
    }
}
