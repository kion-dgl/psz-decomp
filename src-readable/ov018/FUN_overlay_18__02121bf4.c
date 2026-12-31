// FUN_overlay_18__02121bf4 - readable. matched: src/ov018/FUN_overlay_18__02121bf4.c
/* Jump the soft keyboard cursor directly onto the confirm button in the bottom action bar. */
#define OV_SELF_02121BF4
#include "psz_ov018.h"

void WirelessMenu_KbJumpToConfirm(unsigned int *kb_words)
{
    kb_words[37] = 1;
    WirelessMenu_KbCursorSetCol(WirelessMenu_KbGetActiveCursor(kb_words), 1);
    WirelessMenu_KbCursorSetRow(WirelessMenu_KbGetActiveCursor(kb_words), 0);
}
