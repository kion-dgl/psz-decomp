// FUN_overlay_15__02133b9c - readable. matched: src/ov015/FUN_overlay_15__02133b9c.c
/* Write the multiboot parent state halfword and return it. */
#define OV_SELF_02133B9C
#include "psz_ov015_b.h"

unsigned int WifiPlayB_MbSetState(unsigned int value) {
    *g_WifiPlayB_MbParentCtx=value;
    return value;
}
