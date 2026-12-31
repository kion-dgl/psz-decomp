// FUN_overlay_4__021290a0 - readable. matched: src/ov004/FUN_overlay_4__021290a0.c
/* Draw the save confirmation cursor at the Yes or No row. */
#define OV_SELF_021290A0
#include "psz_ov004.h"

void FieldHud_SaveMenuDrawCursor(int *menu)
{
    FieldHudDrawPos sprite;

    sprite.glyph = 0;
    sprite.attr1 = 0;
    sprite.attr2 = 0;
    sprite.glyph = 0;
    sprite.x = 53248;
    sprite.y = (menu[3] * 12 + 321) << 12;
    SubHudSprite_Submit(&sprite, menu[5]);
}
