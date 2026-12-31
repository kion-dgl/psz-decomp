// FUN_overlay_14__0211f158 - readable. matched: src/ov014/FUN_overlay_14__0211f158.c
/* Toggle between keyboard pages, sync layout sprite, and animate the tab arrow bounce. */
#define OV_SELF_0211F158
#include "psz_ov014.h"

int MainMenu_KbSwitchPage(MainMenuKb *kb, int forward)
{
    int prev_layout;
    int next_layout;

    if (kb->input_mode == 3u)
        return 0;
    prev_layout = MainMenu_KbGetLayoutId(kb);
    kb->active_page = OV_S32(OV_U32(kb->active_page) + 1u) % 2;
    next_layout = MainMenu_KbGetLayoutId(kb);
    MainMenu_KbSwapPageSprite(kb, prev_layout, next_layout);
    if (MainMenu_KbGetSelectedKeyCode(kb) == MAINMENU_KB_KEY_NONE)
        MainMenu_KbMoveCursor(kb, 0);
    kb->page_arrow_anim = forward ? 2 : -2;
    kb->pending_action = 0;
    return 1;
}
