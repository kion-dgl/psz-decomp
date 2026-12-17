// FUN_overlay_11__0211f458 - readable. matched: src/ov011/FUN_overlay_11__0211f458.c
/* Toggle between the two soft keyboard pages, updating page sprite and arrow animation. */
#define OV_SELF_0211F458
#include "psz_ov011.h"

int CharCreate_KbSwitchPage(CharCreateKb *kb, int forward_dir)
{
    int prev_layout;
    int next_layout;

    if (kb->input_mode == 3u)
        return 0;
    prev_layout = CharCreate_KbGetLayoutId(kb);
    kb->active_page = OV_S32(OV_U32(kb->active_page) + 1u) % 2;
    next_layout = CharCreate_KbGetLayoutId(kb);
    CharCreate_KbSwapPageSprite(kb, prev_layout, next_layout);
    if (CharCreate_KbGetSelectedKeyCode(kb) == CHARCREATE_KB_KEY_NONE)
        CharCreate_KbMoveCursor(kb, 0);
    kb->page_arrow_anim = forward_dir ? 2 : -2;
    kb->pending_action = 0;
    return 1;
}
