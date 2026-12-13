// FUN_overlay_4__0212427c - readable. matched: src/ov004/FUN_overlay_4__0212427c.c
/* Draw the equip slot selection highlight at the selected viewport row. */
#define OV_SELF_0212427C
#include "psz_ov004.h"

void FieldHud_EquipMenuDrawSlotCursor(int *p, int *index)
{
    FieldHudDrawPos d;
    int delta=*index-p[58];
    vec16_zero(&d);
    d.glyph=0;
    G8Minimap_CopyBasePos(&d.x, OV_VPTR(g_FieldHud_EquipCursorOrigin));
    d.y+=(13*delta)<<12;
    SubHudSprite_Submit(&d, p[0]);
}
