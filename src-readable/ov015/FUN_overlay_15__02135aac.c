// FUN_overlay_15__02135aac - readable. matched: src/ov015/FUN_overlay_15__02135aac.c
/* Expand 6-byte packed cell OAM records into 8-byte hardware OAM entries. */
#define OV_SELF_02135AAC
#include "psz_ov015_b.h"

void WifiPlayB_CopyCellToOam(int bank, int index, char *out) {
    char *base = g_WifiPlayB_CellBanks[bank];
    char *src = base + *OV_S32PTR((base + index * 8 + 4));
    int n = *OV_U16PTR((base + index * 8));
    int local[2];
    int i;
    AT1_MI_CpuFill32(0, local, 8);
    for (i = 0; i < n; i++, src += 6, out += 8) {
        AT1_MI_CpuCopy16(src, local, 6);
        AT1_MI_CpuCopy32(local, out, 8);
    }
}
