// FUN_overlay_15__02137374 - readable. matched: src/ov015/FUN_overlay_15__02137374.c
/* Execute all active tasks in a scheduler group then reap queued removals. */
#define OV_SELF_02137374
#include "psz_ov015_b.h"

void WifiPlayB_RunTaskGroup(unsigned group) {
    WifiPlayB_02137374_Task *task;
    int i;
    if (!g_WifiPlayB_TaskGroups[group].enabled)
        return;
    task = g_WifiPlayB_TaskGroups[group].first;
    while (task != &g_WifiPlayB_TaskGroups[group].sentinel) {
        task->callback(task, task->data);
        task = task->next;
    }
    for (i = 0; i < g_WifiPlayB_TaskGroups[group].count; i++) {
        task = WifiPlayB_RingQueuePop(g_WifiPlayB_TaskGroups[group].unk04);
        if (!task)
            return;
        WifiPlayB_FreeTaskNode(group, task);
    }
}
