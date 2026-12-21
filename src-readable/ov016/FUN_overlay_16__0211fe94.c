// FUN_overlay_16__0211fe94 - readable. matched: src/ov016/FUN_overlay_16__0211fe94.c
/* Copy the 384-byte deblocking filter LUT into fast data RAM if room remains, else return source. */
#define OV_SELF_0211FE94
#include "psz_ov016.h"

void *MovieFastMem_AcquireFilterLut(void)
{
    if (!g_MovieFastMem_Pool.filter_lut) {
        if (g_MovieFastMem_Pool.data_avail >= OV16_FILTER_LUT_SIZE) {
            g_MovieFastMem_Pool.filter_lut = g_MovieFastMem_Pool.data_cur;
            MI_CpuCopyFast(g_MovieDecoder_FilterLutSrc, g_MovieFastMem_Pool.data_cur, OV16_FILTER_LUT_SIZE);
            g_MovieFastMem_Pool.data_cur += OV16_FILTER_LUT_SIZE;
            g_MovieFastMem_Pool.data_avail -= OV16_FILTER_LUT_SIZE;
        } else {
            return g_MovieDecoder_FilterLutSrc;
        }
    }
    return g_MovieFastMem_Pool.filter_lut;
}
