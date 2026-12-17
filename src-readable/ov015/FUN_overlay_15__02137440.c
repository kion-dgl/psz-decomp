// FUN_overlay_15__02137440 - readable. matched: src/ov015/FUN_overlay_15__02137440.c
/* Enqueue a task pointer onto the group's deferred removal ring queue. */
#define OV_SELF_02137440
#include "psz_ov015_b.h"

void WifiPlayB_QueueTaskRemoval(unsigned int index, unsigned int value) {
    char *p=g_WifiPlayB_TaskGroups;
    WifiPlayB_RingQueuePush(*OV015B_VPPTR((p+(index<<6)+4)), value);
}
