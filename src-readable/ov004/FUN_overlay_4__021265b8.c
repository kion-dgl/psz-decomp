// FUN_overlay_4__021265b8 - readable. matched: src/ov004/FUN_overlay_4__021265b8.c
/* Draw inventory category header icons and group navigation arrows. */
#define OV_SELF_021265B8
#include "psz_ov004.h"

void FieldHud_ItemMenuDrawHeaderIcons(int *self)
{
    FieldHudDraw d;
    if (self[0]==10)
        G9UiIcon_DrawAt(21, 0x10000, 0xe8000, self[37]);
    else {
        vec16_zero(&d);
        G9UiTexMgr_GetGaugeCtx(G8PopupFont_GetBank());
        FieldHud_ItemMenuTickArrows(self);
        d.h[0]=7;
        d.xy[0]=0x15000;
        d.xy[1]=0xec000;
        SubHudSprite_Submit(&d, self[37]);
        d.h[0]=8;
        d.xy[0]=0x39000;
        SubHudSprite_Submit(&d, self[37]);
        d.h[0]=9;
        d.xy[0]=0x59000;
        SubHudSprite_Submit(&d, self[37]);
        d.h[0]=10;
        d.xy[0]=0x79000;
        SubHudSprite_Submit(&d, self[37]);
    }
    if (FieldHud_ItemMenuShowCategoryIcon(self))G9UiIcon_DrawAt(39, 0x49000, 0x16b000, G9UiTexMgr_GetIconCtx(G8PopupFont_GetBank()));
    if (self[0]==5)G9UiIcon_DrawAt(6, 0x4000, 0x108000, self[37]);
}
