// FUN_overlay_16__0211f554 - readable. matched: src/ov016/FUN_overlay_16__0211f554.c
/* ARM interwork thunk forwarding stream allocation to the aligned allocator. */
#define OV_SELF_0211F554
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

void *MovieStream_Alloc(unsigned int size)
{
    return MoviePlayer_AllocAligned(size);
}
