// FUN_overlay_15__021310b0 - readable. matched: src/ov015/FUN_overlay_15__021310b0.c
/* Schedule a 512-byte full BG palette transfer into main BG palette RAM. */
#define OV_SELF_021310B0
#include "psz_ov015_b.h"

void WifiPlayB_QueueFullPalTransfer(void *source) {
    (OV015B_VPPTR(OV015B_SYM_U32_0(g_WifiPlayB_PalMgr)))[1]=source;
    WifiPlayB_SpawnTask(1, OV015B_SYM_VPTR0(g_WifiPlayB_PalFullCopyThumbAddr), 0, 120);
}
