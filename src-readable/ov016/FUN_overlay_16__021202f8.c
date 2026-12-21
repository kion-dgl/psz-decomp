// FUN_overlay_16__021202f8 - readable. matched: src/ov016/FUN_overlay_16__021202f8.c
/* Allocate a 16-byte-aligned buffer via the engine array allocator. */
#define OV_SELF_021202F8
#include "psz_ov016.h"

void *MoviePlayer_AllocAligned(unsigned int size)
{
    return psz_alloc_array_aligned(size, 16);
}
