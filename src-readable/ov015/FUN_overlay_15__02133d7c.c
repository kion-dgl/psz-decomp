// FUN_overlay_15__02133d7c - readable. matched: src/ov015/FUN_overlay_15__02133d7c.c
/* Store the last WM error code unless the manager is already in error/fatal. */
#define OV_SELF_02133D7C
#include "psz_ov015_b.h"

void WifiPlayB_WmRecordError(unsigned int value) {
    unsigned int *p=*OV015B_U32PPTR((OV_U32(g_WifiPlayB_WmMgrCtx) + 4u));
    if(p[16]-9U>1U)p[21]=value;
}
