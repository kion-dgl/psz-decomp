// FUN_overlay_15__02135100 - readable. matched: src/ov015/FUN_overlay_15__02135100.c
/* Set transfer session state to complete (12) and return field offset. */
#define OV_SELF_02135100
#include "psz_ov015_b.h"

unsigned int WifiPlayB_SessionMarkTransferDone(void) {
    char *object=g_WifiPlayB_SessionCtx;
    object[0xa90]=12;
    return 0xa90;
}
