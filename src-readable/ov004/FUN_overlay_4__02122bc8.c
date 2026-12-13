// FUN_overlay_4__02122bc8 - readable. matched: src/ov004/FUN_overlay_4__02122bc8.c
/* Draw the Mag menu proportional scrollbar thumb and track when rows exceed five. */
#define OV_SELF_02122BC8
#include "psz_ov004.h"

void FieldHud_MagMenuDrawScrollbar(int *self, int first, int count)
{
    FieldHudDraw draw;
    int excess, step;
    if (count>5) {
        excess=count-5;
        step=0x34000/excess;
        vec16_zero(&draw);
        draw.h[0]=78;
        draw.xy[0]=0x9e000;
        if (excess==first)draw.xy[1]=0x12c000;
        else draw.xy[1]=(unsigned int)step*first+ 1015808;
        if (draw.xy[1]>0x12c000)draw.xy[1]=0x12c000;
        SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
        draw.h[0]=15;
        draw.xy[0]=0x9e000;
        draw.xy[1]=0xf8000;
        SubHudSprite_Submit(&draw, self[29]);
    }
}
