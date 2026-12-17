// FUN_overlay_4__0212ae48 - readable. matched: src/ov004/FUN_overlay_4__0212ae48.c
/* Draw the quit confirmation cursor at the selected Yes or No row. */
#define OV_SELF_0212AE48
#include "psz_ov004.h"

void FieldHud_QuitMenuDrawCursor(int *menu)
{
    FieldHudDrawPos sprite;

    sprite.glyph = 0;
    sprite.attr1 = 0;
    sprite.attr2 = 0;
    sprite.glyph = 0;
    sprite.x = 196608;
    sprite.y = (menu[1] * 13 + 310) << 12;
    SubHudSprite_Submit(&sprite, menu[2]);
}
