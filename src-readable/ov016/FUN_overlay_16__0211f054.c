// FUN_overlay_16__0211f054 - readable. matched: src/ov016/FUN_overlay_16__0211f054.c
/* Read the total frame count field (offset 0x0c) from a Mobiclip decoder. */
#define OV_SELF_0211F054
#include "psz_ov016.h"

int MovieDecoder_GetFrameCountField(int *decoder_words)
{
    return decoder_words[3];
}
