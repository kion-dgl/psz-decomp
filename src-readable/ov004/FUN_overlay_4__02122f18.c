// FUN_overlay_4__02122f18 - readable. matched: src/ov004/FUN_overlay_4__02122f18.c
/* Draw Mag feed readiness, timer status, and mode cursor icons. */
#define OV_SELF_02122F18
#include "psz_ov004.h"

void FieldHud_MagMenuDrawHeaderIcons(int *self)
{
    FieldHudDraw draw;
    vec16_zero(&draw);
    if (MagFeed_CanFeedNow(self)==1) {
        draw.h[0]=11;
        draw.xy[0]=0xae000;
        draw.xy[1]=0xfc000;
        SubHudSprite_Submit(&draw, self[29]);
    } else {
        draw.h[0]=16;
        draw.xy[0]=0xae000;
        draw.xy[1]=0xfc000;
        SubHudSprite_Submit(&draw, self[29]);
    }
    if (self[5]==1) {
        draw.h[0]=13;
        draw.xy[0]=0xc5000;
    } else {
        draw.h[0]=12;
        draw.xy[0]=0xca000;
    }
    draw.xy[1]=0x109000;
    SubHudSprite_Submit(&draw, self[29]);
    draw.h[0]=4;
    draw.xy[0]=0xad000;
    draw.xy[1]=(14*(unsigned int)self[24]+250)<<12;
    SubHudSprite_Submit(&draw, self[29]);
}
