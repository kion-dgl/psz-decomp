// FUN_overlay_4__021244a4 - readable. matched: src/ov004/FUN_overlay_4__021244a4.c
/* Draw the equip candidate highlight with an optional extra row offset. */
#define OV_SELF_021244A4
#include "psz_ov004.h"

void FieldHud_EquipMenuDrawCandCursor(int *p, int *index, int enabled)
{
    if (enabled>0) {
        FieldHudDrawPos d;
        int delta=*index-p[58];
        vec16_zero(&d);
        G8Minimap_CopyBasePos(&d.x, OV_VPTR(g_FieldHud_EquipCursorOrigin));
        d.glyph=0;
        d.y+=(13*delta+21)<<12;
        SubHudSprite_Submit(&d, p[0]);
    }
}
