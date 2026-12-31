// FUN_overlay_16__0211e91c - readable. matched: src/ov016/FUN_overlay_16__0211e91c.c
/* Destruct a Mobiclip decoder by releasing all owned streams/buffers and returning itself. */
#define OV_SELF_0211E91C
#include "psz_ov016.h"

void *MovieDecoder_Dtor(void *decoder)
{
    MovieDecoder_Cleanup(decoder);
    return decoder;
}
