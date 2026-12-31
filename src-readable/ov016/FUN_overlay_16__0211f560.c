// FUN_overlay_16__0211f560 - readable. matched: src/ov016/FUN_overlay_16__0211f560.c
/* ARM interwork thunk forwarding stream deallocation to the aligned deleter. */
#define OV_SELF_0211F560
#define OV16_ARM_CALLS_THUMB
#include "psz_ov016.h"

void MovieStream_Free(void *ptr)
{
    MoviePlayer_FreeAligned(ptr);
}
