// FUN_overlay_15__02132ae4 - readable. matched: src/ov015/FUN_overlay_15__02132ae4.c
/* Store the AP scan result notification callback pointer. */
#define OV_SELF_02132AE4
#include "psz_ov015_b.h"

unsigned int WifiPlayB_SetApScanCallback(unsigned int value) {
    char *object=g_WifiPlayB_ApScanCtx;
    *OV_U32PTR((object+ 4976))=value;
    return value;
}
