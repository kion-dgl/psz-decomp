// FUN_overlay_4__02126758 - readable. matched: src/ov004/FUN_overlay_4__02126758.c
/* Animate and draw the inventory scroll/tab directional indicators. */
#define OV_SELF_02126758
#include "psz_ov004.h"

void FieldHud_ItemMenuDrawPageArrows(int *self)
{
    int positions[2], which;
    FieldHudDraw d;
    self[38]--;
    if (self[39]!=4&&self[38]<0) {
        self[38]=0;
        self[39]=4;
    }
    positions[0]=g_FieldHud_ItemPageArrowCoords[13];
    positions[1]=g_FieldHud_ItemPageArrowCoords[14];
    which=self[31]==1;
    vec16_zero(&d);
    d.h[0]=18;
    d.xy[0]=positions[which];
    d.xy[1]=self[39]==2?0x115000:0x119000;
    SubHudSprite_Submit(&d, self[37]);
    d.h[0]=19;
    d.xy[1]=self[39]==3?0x132000:0x12e000;
    SubHudSprite_Submit(&d, self[37]);
    d.h[0]=23;
    d.xy[0]=positions[!which];
    d.xy[1]=0x124000;
    SubHudSprite_Submit(&d, self[37]);
}
