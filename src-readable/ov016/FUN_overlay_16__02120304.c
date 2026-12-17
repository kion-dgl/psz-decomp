// FUN_overlay_16__02120304 - readable. matched: src/ov016/FUN_overlay_16__02120304.c
/* Release a buffer allocated by MoviePlayer_AllocAligned. */
#define OV_SELF_02120304
#include "psz_ov016.h"

void MoviePlayer_FreeAligned(void *ptr)
{
    psz_delete_array(ptr);
}
