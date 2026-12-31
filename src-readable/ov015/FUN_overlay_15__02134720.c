// FUN_overlay_15__02134720 - readable. matched: src/ov015/FUN_overlay_15__02134720.c
/* Return the received data-sharing payload pointer for the given AID. */
#define OV_SELF_02134720
#include "psz_ov015_b.h"

int WifiPlayB_WmGetSharedDataPtr(unsigned index) {
    char *self=*OV015B_CPPPTR((OV_U32(g_WifiPlayB_WmMgrCtx) + 4u));
    return WM_GetSharedDataAddress(self+5088, self+7168, index);
}
