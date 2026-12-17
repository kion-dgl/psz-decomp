// FUN_overlay_16__0211fd38 - readable. matched: src/ov016/FUN_overlay_16__0211fd38.c
/* Copy the 26012-byte Mobiclip video decoder routine into fast code RAM if room remains, else return source. */
#define OV_SELF_0211FD38
#include "psz_ov016.h"

void *MovieFastMem_AcquireDecoderCode(void)
{
    if (g_MovieFastMem_Pool.code_buf == 0) {
        if (g_MovieFastMem_Pool.code_avail >= OV16_FAST_CODE_SIZE) {
            g_MovieFastMem_Pool.code_buf = g_MovieFastMem_Pool.code_cur;
            MI_CpuCopyFast(g_MovieDecoder_CodeSrc, g_MovieFastMem_Pool.code_cur, OV16_FAST_CODE_SIZE);
            g_MovieFastMem_Pool.code_cur += OV16_FAST_CODE_SIZE;
            g_MovieFastMem_Pool.code_avail -= OV16_FAST_CODE_SIZE;
        } else {
            return g_MovieDecoder_CodeSrc;
        }
    }
    return g_MovieFastMem_Pool.code_buf;
}
