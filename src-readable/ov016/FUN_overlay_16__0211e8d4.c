// FUN_overlay_16__0211e8d4 - readable. matched: src/ov016/FUN_overlay_16__0211e8d4.c
/* ARM interwork thunk forwarding Mobiclip decoder allocation to the aligned allocator. */
#define OV_SELF_0211E8D4
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

void *MovieDecoder_Alloc(unsigned int size)
{
    return MoviePlayer_AllocAligned(size);
}
