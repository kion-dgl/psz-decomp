// FUN_overlay_15__02131090 - readable. matched: src/ov015/FUN_overlay_15__02131090.c
/* Copy one 32-byte palette slot into palette RAM and enqueue task removal. */
#define OV_SELF_02131090
#include "psz_ov015_b.h"

void WifiPlayB_PalSlotTransferTask(void *task, unsigned unused_data) {
    void **p=g_WifiPlayB_PalMgr;
    AT1_MI_CpuCopy16(p[1], p[2], 32);
    WifiPlayB_QueueTaskRemoval(1, task);
}
