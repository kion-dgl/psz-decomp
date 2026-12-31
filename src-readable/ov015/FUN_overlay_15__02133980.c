// FUN_overlay_15__02133980 - readable. matched: src/ov015/FUN_overlay_15__02133980.c
/* Set MB state to aborting and invoke MBi_EndWirelessLocked. */
#define OV_SELF_02133980
#include "psz_ov015_b.h"

void WifiPlayB_MbAbortSession(void) { WifiPlayB_MbSetState(6); MBi_EndWirelessLocked(); }
