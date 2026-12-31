// FUN_overlay_15__021310cc - readable. matched: src/ov015/FUN_overlay_15__021310cc.c
/* Copy 512 bytes into main BG palette RAM and enqueue task removal. */
#define OV_SELF_021310CC
#include "psz_ov015_b.h"

void WifiPlayB_FullPalTransferTask(void *task) {
    AT1_MI_CpuCopy16(g_WifiPlayB_PalMgr[1], OV015B_MAIN_BG_PLTT_VPTR, 512);
    WifiPlayB_QueueTaskRemoval(1, task);
}
