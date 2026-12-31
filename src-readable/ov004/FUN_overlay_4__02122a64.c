// FUN_overlay_4__02122a64 - readable. matched: src/ov004/FUN_overlay_4__02122a64.c
/* Draw the Mag menu tab sprites and highlight the active tab indicator. */
#define OV_SELF_02122A64
#include "psz_ov004.h"

void FieldHud_MagMenuDrawTabs(int *menu, int count)
{
    struct TabEntry { int x, y; unsigned short kind, pad; };
    struct TabTable { struct TabEntry entries[4]; } tab_entries = OV_PTR_AT(struct TabTable, g_FieldHud_MagMenuTabDescsB, 0);
    struct TabPosX { int x[4]; } tab_pos = OV_PTR_AT(struct TabPosX, g_FieldHud_MagMenuTabDescsA, 0);
    FieldHudDrawPos sprite;
    int idx;

    vec16_zero(&sprite);
    for (idx = 0; idx < count; idx++) {
        sprite.glyph = tab_entries.entries[idx].kind;
        sprite.x = tab_entries.entries[idx].x;
        sprite.y = tab_entries.entries[idx].y;
        SubHudSprite_Submit(&sprite, menu[29]);
    }
    sprite.glyph = 2;
    sprite.x = tab_pos.x[menu[23]];
    sprite.y = tab_entries.entries[menu[23]].y - 4096;
    SubHudSprite_Submit(&sprite, menu[29]);
}
