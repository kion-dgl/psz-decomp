// FUN_overlay_15__02137460 - readable. matched: src/ov015/FUN_overlay_15__02137460.c
/* Optionally free task data, unlink task from list, and return node to pool. */
#define OV_SELF_02137460
#include "psz_ov015_b.h"

void WifiPlayB_FreeTaskNode(int bank, unsigned char *task) {
    if (task[17]) WifiPlayB_HeapFreeSlot(OV015B_VPPTR((task + 12)));
    WifiPlayB_ListUnlinkNode(task);
    WifiPlayB_RingQueuePush(g_WifiPlayB_TaskGroups[bank * 16], task);
}
