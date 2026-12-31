// FUN_overlay_15__02137458 - readable. matched: src/ov015/FUN_overlay_15__02137458.c
/* Forward immediate task teardown to the task free helper. */
#define OV_SELF_02137458
#include "psz_ov015_b.h"

void WifiPlayB_DestroyTaskImmediate(int bank, void *task) {
    WifiPlayB_FreeTaskNode(bank, task);
}
