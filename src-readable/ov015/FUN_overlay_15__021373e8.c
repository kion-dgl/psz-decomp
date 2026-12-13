// FUN_overlay_15__021373e8 - readable. matched: src/ov015/FUN_overlay_15__021373e8.c
/* Pop a task node, set callback/data/priority/flag, and insert sorted by priority. */
#define OV_SELF_021373E8
#include "psz_ov015_b.h"

WifiPlayB_021373E8_Task *WifiPlayB_SpawnTaskEx(unsigned group, WifiPlayB_021373E8_Callback callback, unsigned data, unsigned priority, unsigned char flag) {
    WifiPlayB_021373E8_Task *task = WifiPlayB_RingQueuePop(g_WifiPlayB_TaskGroups[group].pool);
    WifiPlayB_021373E8_Task *cursor;
    unsigned mask;
    task->callback = callback;
    task->data = data;
    task->priority = OV_U8(priority);
    task->flag = flag;
    mask = OS_DisableIrqMask(1);
    cursor = g_WifiPlayB_TaskGroups[group].head;
    for (;;) {
        if (priority < cursor->priority) {
            WifiPlayB_ListInsertBefore(cursor, task);
            break;
        }
        cursor = cursor->next;
    }
    OS_EnableIrqMask(mask);
    return task;
}
