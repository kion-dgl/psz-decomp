// FUN_overlay_15__02133990 - readable. matched: src/ov015/FUN_overlay_15__02133990.c
/* End wireless when MB state is booting and all connected children booted. */
#define OV_SELF_02133990
#include "psz_ov015_b.h"

void WifiPlayB_MbFinishIfAllBooted(void) {
    unsigned short *p=g_WifiPlayB_MbParentCtx;
    if(p[0]==4 && p[1]==p[6])MBi_EndWirelessLocked();
}
