// FUN_overlay_7__0211fa5c - readable. matched: src/ov007/FUN_overlay_7__0211fa5c.c
/* Submit the confirmation dialog cursor sprite when selected and the dialog background sprite. */
#define OV_SELF_0211FA5C
#include "psz_ov007.h"

void ResultScreen_ActionMenuDrawDialog(int *menu, int selected_row)
{
    ResultScreenSpriteDesc sprite;

    vec16_zero(&sprite);
    if (selected_row >= 0) {
        G10_IconApplyDefaults(&sprite);
        sprite.pos[0] = 0x15000;
        sprite.pos[1] = (selected_row * 10 + 104) << 12;
        sprite.attr[0] = 1;
        SubHudSprite_Submit(&sprite, menu[36]);
    }
    G10_IconApplyDefaults(&sprite);
    sprite.pos[0] = 0x14000;
    sprite.pos[1] = 0x30000;
    sprite.attr[0] = 0;
    SubHudSprite_Submit(&sprite, menu[36]);
}
