// FUN_overlay_4__0211fe28 - readable. matched: src/ov004/FUN_overlay_4__0211fe28.c
/* Run the two-frame action palette bank-switch transition animation. */
#define OV_SELF_0211FE28
#include "psz_ov004.h"

int FieldHud_PaletteAnimTransition(unsigned int *self, int pos)
{
    unsigned short frames[2];
    FieldHudDraw draw;
    if (self[7]==1) {
        frames[0]=g_FieldHud_PaletteTransGlyphs[2];
        frames[1]=g_FieldHud_PaletteTransGlyphs[3];
        if (self[6]>=2) {
            self[7]=-1;
            self[6]=0;
            self[5]=0;
            return 0;
        }
        if (FieldHud_PaletteIsResReady(self)==1) {
            vec16_zero(&draw);
            draw.h[0]=frames[self[6]];
            G8Minimap_CopyBasePos(draw.xy, g_FieldHud_PaletteSlotCoords[pos]);
            SubHudSprite_Submit(&draw, self[1]);
        }
        self[5]++;
        if ((int)self[5]>=2) {
            self[5]=0;
            self[6]++;
        }
        return 1;
    }
    return 0;
}
