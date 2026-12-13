// FUN_overlay_15__02134714 - readable. matched: src/ov015/FUN_overlay_15__02134714.c
/* Store the incoming child connection filter callback pointer. */
#define OV_SELF_02134714
#include "psz_ov015_b.h"

unsigned int WifiPlayB_WmSetConnectFilter(unsigned int value) {
    unsigned int *context=(OV015B_U32PPTR(g_WifiPlayB_WmMgrCtx))[1];
    context[19]=value;
    return value;
}
