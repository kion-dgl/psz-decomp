// FUN_overlay_4__02124990 - readable. matched: src/ov004/FUN_overlay_4__02124990.c
/* Draw the equip menu proportional scrollbar thumb and track for the active pane. */
#define OV_SELF_02124990
#include "psz_ov004.h"

void FieldHud_EquipMenuDrawScrollbar(int *self, int mode)
{
    FieldHudDraw draw;
    int visible=g_FieldHud_EquipScrollThumbPos[mode], count=self[61], excess=count-visible, base=g_FieldHud_EquipScrollTrackPos[mode], step=(0x135000-base)/excess;
    if (count>visible) {
        vec16_zero(&draw);
        draw.h[0]=78;
        draw.xy[0]=0x9e000;
        draw.xy[1]=(unsigned int)base+(unsigned int)step*self[58];
        if (self[58]>=excess)draw.xy[1]=0x135000;
        SubHudSprite_Submit(&draw, G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank()));
        draw.h[0]=g_FieldHud_EquipScrollGlyphs[mode];
        draw.xy[1]=base-4096;
        SubHudSprite_Submit(&draw, self[0]);
    }
}
