// FUN_overlay_15__02133bb4 - readable. matched: src/ov015/FUN_overlay_15__02133bb4.c
/* Populate the 6 child-mask pointer table entries and return mask at index. */
#define OV_SELF_02133BB4
#include "psz_ov015_b.h"

unsigned int WifiPlayB_MbGetChildMask(unsigned int index) {
    char *p = g_WifiPlayB_MbParentCtx;
    g_WifiPlayB_MbChildMaskPtrs[0] = OV_U16PTR((p + 2));
    g_WifiPlayB_MbChildMaskPtrs[1] = OV_U16PTR((p + 4));
    g_WifiPlayB_MbChildMaskPtrs[2] = OV_U16PTR((p + 6));
    g_WifiPlayB_MbChildMaskPtrs[3] = OV_U16PTR((p + 8));
    g_WifiPlayB_MbChildMaskPtrs[4] = OV_U16PTR((p + 10));
    g_WifiPlayB_MbChildMaskPtrs[5] = OV_U16PTR((p + 12));
    return *g_WifiPlayB_MbChildMaskPtrsAlias[index];
}
