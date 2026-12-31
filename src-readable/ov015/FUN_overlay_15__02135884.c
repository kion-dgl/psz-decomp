// FUN_overlay_15__02135884 - readable. matched: src/ov015/FUN_overlay_15__02135884.c
/* Return the number of OAM entries owned by a sprite node. */
#define OV_SELF_02135884
#include "psz_ov015_b.h"

int WifiPlayB_GetSpriteOamCount(unsigned char *p)
{
    return p[12];
}
