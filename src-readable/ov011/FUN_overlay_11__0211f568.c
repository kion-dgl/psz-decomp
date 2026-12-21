// FUN_overlay_11__0211f568 - readable. matched: src/ov011/FUN_overlay_11__0211f568.c
/* Jump the soft keyboard cursor directly to the confirm button on the action bar. */
#define OV_SELF_0211F568
#include "psz_ov011.h"

void CharCreate_KbJumpToConfirm(CharCreateKb *kb)
{
    kb->active_zone = 1;
    CharCreate_KbCursorSetCol(CharCreate_KbGetActiveCursor(kb), 1);
    CharCreate_KbCursorSetRow(CharCreate_KbGetActiveCursor(kb), 0);
}
