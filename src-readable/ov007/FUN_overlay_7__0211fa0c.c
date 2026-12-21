// FUN_overlay_7__0211fa0c - readable. matched: src/ov007/FUN_overlay_7__0211fa0c.c
/* Submit sprite descriptors for each visible root action button with highlight on the selected row. */
#define OV_SELF_0211FA0C
#include "psz_ov007.h"

void ResultScreen_ActionMenuDrawButtons(int *menu, int selected_row, int row_count)
{
    int row_idx;
    ResultScreenSpriteDesc sprite;

    for (row_idx = 0; row_idx < row_count; row_idx++) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.pos[0] = 0x4000;
        sprite.pos[1] = (row_idx * 16 + 28) << 12;
        sprite.attr[2] = 2;
        if (row_idx == selected_row)
            sprite.attr[0] = 1;
        else
            sprite.attr[0] = 0;
        SubHudSprite_Submit(&sprite, menu[35]);
    }
}
