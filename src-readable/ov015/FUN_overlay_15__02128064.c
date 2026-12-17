// FUN_overlay_15__02128064 - readable. matched: src/ov015/FUN_overlay_15__02128064.c
/* Forward an abort request to the underlying WFC test driver. */
#define OV_SELF_02128064
#include "psz_ov015_a.h"

void WifiPlayA_ConnTestAbort(void *arg_obj) { WifiPlayB_ConnTestCancel(arg_obj); }
