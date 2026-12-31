// FUN_overlay_12__0212d598 - readable. matched: src/ov012/FUN_overlay_12__0212d598.c
/* Render a numeric badge with its icon frame and percent symbol. */
#define OV_SELF_0212D598
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawCounterBadge(int glyph, int number, int mode){
    unsigned y=0x26000;
    int handle;
    Point position;
    Draw draw;
    if(mode)y+=0xc0000;
    handle=CityFac_GfxBank_GetHandle(1);
    position=*OV_PTR(Point *, (OV_U32(g_CityFacB_PercentBadgeCoords) + 40u));
    position.y=y;
    HudNumber_DrawCounter(G8TextHud_GetInstance(),&position,2,3,number,handle,-1,8,0);
    vec16_zero(&draw);G10_IconApplyDefaults(&draw);
    draw.x=0xf0000;draw.y=y;draw.glyph=2;
    SubHudSprite_Submit(&draw,handle);
    draw.x=0x9d000;draw.y=0x24000;
    if(mode)draw.y+=0xc0000;
    draw.glyph=glyph;
    SubHudSprite_Submit(&draw,CityFac_GfxBank_GetHandle(4));
}
