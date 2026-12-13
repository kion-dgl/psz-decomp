// FUN_overlay_4__02122fb4 - readable. matched: src/ov004/FUN_overlay_4__02122fb4.c
/* Tick the Mag tab-switch animation timer and draw left/right tab arrows. */
#define OV_SELF_02122FB4
#include "psz_ov004.h"

void FieldHud_MagMenuTickArrows(int *self)
{
    FieldHudDraw draw;
    self[25]--;
    if (self[26]!=2&&self[25]<0) {
        self[25]=0;
        self[26]=2;
    }
    vec16_zero(&draw);
    draw.h[0]=83;
    draw.xy[1]=0xeb000;
    if (self[26]==1)draw.xy[0]=0x4000;
    else draw.xy[0]=0x8000;
    SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
    draw.h[0]=82;
    if (self[26]==0)draw.xy[0]=0x9a000;
    else draw.xy[0]=0x96000;
    SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
}
