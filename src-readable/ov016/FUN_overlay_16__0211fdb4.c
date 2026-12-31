// FUN_overlay_16__0211fdb4 - readable. matched: src/ov016/FUN_overlay_16__0211fdb4.c
/* Copy the 0x2100-byte codec lookup table into fast data RAM if room remains, else return source. */
#define OV_SELF_0211FDB4
#include "psz_ov016.h"

void *MovieFastMem_AcquireCodecLut(void)
{
    if (!g_MovieFastMem_Pool.codec_lut) {
        if (g_MovieFastMem_Pool.data_avail >= OV16_CODEC_LUT_SIZE) {
            g_MovieFastMem_Pool.codec_lut = g_MovieFastMem_Pool.data_cur;
            MI_CpuCopyFast(g_MovieDecoder_CodecLutSrc, g_MovieFastMem_Pool.data_cur, OV16_CODEC_LUT_SIZE);
            g_MovieFastMem_Pool.data_cur += OV16_CODEC_LUT_SIZE;
            g_MovieFastMem_Pool.data_avail -= OV16_CODEC_LUT_SIZE;
        } else {
            return g_MovieDecoder_CodecLutSrc;
        }
    }
    return g_MovieFastMem_Pool.codec_lut;
}
