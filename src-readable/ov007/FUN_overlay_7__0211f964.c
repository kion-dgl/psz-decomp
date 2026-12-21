// FUN_overlay_7__0211f964 - readable. matched: src/ov007/FUN_overlay_7__0211f964.c
/* Render action menu sprites for the active page, publish cursor, and run pending state changes. */
#define OV_SELF_0211F964
#include "psz_ov007.h"

int ResultScreen_ActionMenuUpdate(int *menu)
{
    ResultScreenSpriteDesc sprite;
    int selected_row;
    int next_state;

    NNS_G2dPushMtx();
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.pos[0] = 0;
    sprite.pos[1] = 0x5000;
    sprite.attr[0] = 2;
    SubHudSprite_Submit(&sprite, menu[36]);
    if (menu[39] == 0) {
        selected_row = menu[1];
        ResultScreen_ActionMenuDrawButtons(menu, selected_row, ResultScreen_ActionMenuCountOptions(menu));
    } else {
        ResultScreen_ActionMenuDrawButtons(menu, -1, 1);
        ResultScreen_ActionMenuDrawDialog(menu, menu[1]);
    }
    NNS_G2dPopMtx();
    ResultScreen_SetActionCursor(menu[1]);
    next_state = menu[41];
    if (next_state != menu[39]) {
        switch (next_state) {
        case 0:
            ResultScreen_ActionMenuShowRoot(menu);
            break;
        case 2:
            ResultScreen_ActionMenuShowConfirmB(menu);
            break;
        case 1:
            ResultScreen_ActionMenuShowConfirmA(menu);
            break;
        }
    }
    return 0;
}
