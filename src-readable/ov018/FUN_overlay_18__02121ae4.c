// FUN_overlay_18__02121ae4 - readable. matched: src/ov018/FUN_overlay_18__02121ae4.c
/* Toggle between the two soft keyboard character pages and trigger tab-arrow animation. */
#define OV_SELF_02121AE4
#include "psz_ov018.h"

int WirelessMenu_KbSwitchPage(int *kb_words, int nudge_right)
{
    unsigned int old_layout, new_layout;
    if (kb_words[0] == 3)
        return 0;
    old_layout = WirelessMenu_KbGetLayoutId(kb_words);
    kb_words[38] = (kb_words[38] + 1) % 2;
    new_layout = WirelessMenu_KbGetLayoutId(kb_words);
    WirelessMenu_KbSwapPageSprite(kb_words, old_layout, new_layout);
    if (WirelessMenu_KbGetSelectedKeyCode(kb_words) == WIRELESSMENU_KB_KEY_NONE)
        WirelessMenu_KbMoveCursor(kb_words, 0);
    OV_S16_AT(kb_words, 252) = nudge_right ? 2 : -2;
    kb_words[41] = 0;
    return 1;
}
