// FUN_overlay_15__02134f7c - readable. matched: src/ov015/FUN_overlay_15__02134f7c.c
/* Clear packet buffers, register connect filter, and enter data-link state. */
#define OV_SELF_02134F7C
#include "psz_ov015_b.h"

void WifiPlayB_SessionBeginDataLink(void) {
    WifiPlayB_SessionClearPacketBufs();
    WifiPlayB_WmSetConnectFilter(OV015B_SYM_VPTR(g_WifiPlayB_SessionFilterThumbAddr));
    (g_WifiPlayB_SessionCtx)[2704]=8;
}
