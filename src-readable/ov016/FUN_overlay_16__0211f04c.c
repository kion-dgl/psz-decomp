// FUN_overlay_16__0211f04c - readable. matched: src/ov016/FUN_overlay_16__0211f04c.c
/* Read the fixed-point FPS field (offset 0x18) from a Mobiclip decoder. */
#define OV_SELF_0211F04C
#include "psz_ov016.h"

int MovieDecoder_GetFpsField(int *decoder_words)
{
    return decoder_words[6];
}
