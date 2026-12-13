// FUN_overlay_4__0211feac - readable. matched: src/ov004/FUN_overlay_4__0211feac.c
/* Animate and draw the active action palette slot highlight sprite. */
#define OV_SELF_0211FEAC
#include "psz_ov004.h"

void FieldHud_PaletteDrawSlotAnim(unsigned int *self, int pos, int limit)
{
    FieldHudU16x4 frames;
    FieldHudDraw draw;
    if (FieldHud_PaletteIsResReady(self)==1&&FieldHud_PaletteGetSlotState(self)) {
        frames=g_FieldHud_PaletteAnimGlyphs;
        if (self[6]>=4) {
            self[6]=1;
            self[5]=0;
        }
        vec16_zero(&draw);
        draw.h[0]=frames.h[self[6]];
        G8Minimap_CopyBasePos(draw.xy, g_FieldHud_PaletteSlotCoords[pos]);
        SubHudSprite_Submit(&draw, self[1]);
        self[5]++;
        if ((int)self[5]>limit)self[6]++;
    }
}
