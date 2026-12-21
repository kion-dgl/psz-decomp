// FUN_overlay_15__021373d8 - readable. matched: src/ov015/FUN_overlay_15__021373d8.c
/* Allocate and insert a priority task with its auto-free data flag cleared. */
#define OV_SELF_021373D8
#include "psz_ov015_b.h"

void *WifiPlayB_SpawnTask(int queue, unsigned int callback, void *data, unsigned int priority) {
    return WifiPlayB_SpawnTaskEx(queue, callback, data, priority, 0);
}
