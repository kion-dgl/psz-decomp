// FUN_overlay_16__0211e8e0 - readable. matched: src/ov016/FUN_overlay_16__0211e8e0.c
/* ARM interwork thunk forwarding Mobiclip decoder deallocation to the aligned deleter. */
#define OV_SELF_0211E8E0
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

void MovieDecoder_Free(void *ptr)
{
    MoviePlayer_FreeAligned(ptr);
}
