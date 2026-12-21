// FUN_overlay_15__02131414 - readable. matched: src/ov015/FUN_overlay_15__02131414.c
/* Return touched scrollbar region (1=thumb, 2=up, 3=down, 4=track, 0=none). */
#define OV_SELF_02131414
#include "psz_ov015_b.h"

int WifiPlayB_HitTestScrollBar(void) {
    unsigned short rect[4];
    int i;
    WifiPlayB_GetScrollRegionRect(1, rect);
    if(WifiPlayB_IsTouchRepInRect(rect))return 1;
    for(i=2; i<=3; i++) {
        WifiPlayB_GetScrollRegionRect(i, rect);
        if(WifiPlayB_IsTouchRepInRect(rect))return i;
    }
    WifiPlayB_GetScrollRegionRect(4, rect);
    if(WifiPlayB_IsTouchTrigInRect(rect))return 4;
    return 0;
}
