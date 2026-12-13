// FUN_overlay_4__021266b8 - readable. matched: src/ov004/FUN_overlay_4__021266b8.c
/* Tick the inventory tab-switch timer and draw left/right tab indicator sprites. */
#define OV_SELF_021266B8
#include "psz_ov004.h"

void FieldHud_ItemMenuTickArrows(int *self)
{
    FieldHudDraw draw;
    self[38]--;
    if (self[39]!=4&&self[38]<0) {
        self[38]=0;
        self[39]=4;
    }
    vec16_zero(&draw);
    draw.h[0]=83;
    draw.xy[1]=0xeb000;
    if (self[39]==1)draw.xy[0]=0x4000;
    else draw.xy[0]=0x8000;
    SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
    draw.h[0]=82;
    if (self[39]==0)draw.xy[0]=0x9a000;
    else draw.xy[0]=0x96000;
    SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
}
