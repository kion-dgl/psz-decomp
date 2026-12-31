// FUN_overlay_11__0211f0b4 - readable. matched: src/ov011/FUN_overlay_11__0211f0b4.c
/* Return the soft keyboard close status (0 = open, 1 = confirmed, 2 = canceled). */
#define OV_SELF_0211F0B4
#include "psz_ov011.h"

unsigned int CharCreate_KbGetCloseStatus(CharCreateKb *kb)
{
    return kb->close_status;
}
