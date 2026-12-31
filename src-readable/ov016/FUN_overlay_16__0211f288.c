// FUN_overlay_16__0211f288 - readable. matched: src/ov016/FUN_overlay_16__0211f288.c
/* Optionally apply post-decode deblocking, convert YUV planes to RGB555 output, and advance ring cursor. */
#define OV_SELF_0211F288
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

int MovieDecoder_BlitFrame(unsigned int *decoder, unsigned int vram_dst, unsigned int pixel_stride, int filter_mode)
{
    unsigned int filter_params[9];
    if (decoder[39] >= decoder[40])
        return 0;
    if (filter_mode) {
        if (!decoder[26]) {
            decoder[26] = OV_U32(MoviePlayer_AllocAligned(decoder[5] << 8));
            if (!decoder[26])
                return 0;
        }
        if (!decoder[27]) {
            decoder[27] = OV_U32(MoviePlayer_AllocAligned((decoder[5] >> 1) << 8));
            if (!decoder[27])
                return 0;
        }
        filter_params[0] = OV16_U32_SLOT(decoder[23], decoder[48]);
        filter_params[1] = OV16_U32_SLOT(decoder[24], decoder[48]);
        filter_params[2] = decoder[26];
        filter_params[3] = decoder[27];
        filter_params[4] = decoder[4];
        filter_params[5] = decoder[5];
        filter_params[6] = OV16_U32_SLOT(decoder[25], decoder[48]);
        filter_params[7] = OV_U32(MovieFastMem_AcquireFilterLut());
        if (filter_mode == 2)
            filter_params[8] = 0;
        else
            filter_params[8] = 1;
        MovieDecoder_ApplyDeblockFilter(filter_params);
        decoder[15] = decoder[26];
        decoder[16] = decoder[27];
    } else {
        decoder[15] = OV16_U32_SLOT(decoder[23], decoder[48]);
        decoder[16] = OV16_U32_SLOT(decoder[24], decoder[48]);
    }
    decoder[17] = vram_dst;
    decoder[18] = pixel_stride << 1;
    MovieDecoder_YuvToRgb555(decoder + 15);
    ++decoder[39];
    ++decoder[48];
    if (decoder[48] == decoder[41])
        decoder[48] = 0;
    return 1;
}
