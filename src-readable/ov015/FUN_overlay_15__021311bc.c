// FUN_overlay_15__021311bc - readable. matched: src/ov015/FUN_overlay_15__021311bc.c
/* Clear the scrollbar disabled flag and return the widget pointer. */
#define OV_SELF_021311BC
#include "psz_ov015_b.h"

void *WifiPlayB_EnableScrollBar(void) {
    unsigned char *object=g_WifiPlayB_ScrollBar;
    object[30]=0;
    return object;
}
