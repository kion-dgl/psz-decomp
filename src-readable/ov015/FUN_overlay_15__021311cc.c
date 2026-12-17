// FUN_overlay_15__021311cc - readable. matched: src/ov015/FUN_overlay_15__021311cc.c
/* Set the scrollbar disabled flag and return the widget pointer. */
#define OV_SELF_021311CC
#include "psz_ov015_b.h"

void *WifiPlayB_DisableScrollBar(void) {
    unsigned char *object=g_WifiPlayB_ScrollBar;
    object[30]=1;
    return object;
}
