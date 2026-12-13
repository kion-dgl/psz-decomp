// FUN_overlay_16__0211fe24 - readable. matched: src/ov016/FUN_overlay_16__0211fe24.c
/* Copy the 768-byte YUV conversion LUT into fast data RAM if room remains, else return source. */
#define OV_SELF_0211FE24
#include "psz_ov016.h"

void *MovieFastMem_AcquireYuvLut(void)
{
    if (!g_MovieFastMem_Pool.yuv_lut) {
        if (g_MovieFastMem_Pool.data_avail >= OV16_YUV_LUT_SIZE) {
            g_MovieFastMem_Pool.yuv_lut = g_MovieFastMem_Pool.data_cur;
            MI_CpuCopyFast(g_MovieDecoder_YuvLutSrc, g_MovieFastMem_Pool.data_cur, OV16_YUV_LUT_SIZE);
            g_MovieFastMem_Pool.data_cur += OV16_YUV_LUT_SIZE;
            g_MovieFastMem_Pool.data_avail -= OV16_YUV_LUT_SIZE;
        } else {
            return g_MovieDecoder_YuvLutSrc;
        }
    }
    return g_MovieFastMem_Pool.yuv_lut;
}
