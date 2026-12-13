// FUN_overlay_15__021338ac - readable. matched: src/ov015/FUN_overlay_15__021338ac.c
/* Return 1 if at least one child is connected and all pass MB_CommIsBootable. */
#define OV_SELF_021338AC
#include "psz_ov015_b.h"

int WifiPlayB_MbAreAllChildrenBootable(void) {
    unsigned short i;
    if(!(*g_WifiPlayB_MbParentCtx)[1])return 0;
    for(i=1; i<16; i++)if((*g_WifiPlayB_MbParentCtx)[1]&(1u<<i))if(!MB_CommIsBootable(i))return 0;
    return 1;
}
