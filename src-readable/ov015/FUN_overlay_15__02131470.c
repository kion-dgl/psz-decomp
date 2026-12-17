// FUN_overlay_15__02131470 - readable. matched: src/ov015/FUN_overlay_15__02131470.c
/* Return held scrollbar arrow region (2=up, 3=down) or 0 if neither. */
#define OV_SELF_02131470
#include "psz_ov015_b.h"

int WifiPlayB_HitTestScrollArrows(void) {
    unsigned short rectangle[4];
    int i;
    for(i=2; i<=3; i++) {
        WifiPlayB_GetScrollRegionRect(i, rectangle);
        if(WifiPlayB_IsTouchHeldInRect(rectangle))return i;
    }
    return 0;
}
