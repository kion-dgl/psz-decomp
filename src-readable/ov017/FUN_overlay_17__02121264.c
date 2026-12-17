// FUN_overlay_17__02121264 - readable. matched: src/ov017/FUN_overlay_17__02121264.c
/* Map a story effect direction selector (0=left, 1=right) to a horizontal pixel offset (+64/-64/0). */
#define OV_SELF_02121264
#include "psz_ov017.h"

int StoryEffect_GetDirOffsetX(int dir_mode)
{
    if (dir_mode == 0)
        return 64;
    if (dir_mode == 1)
        return -64;
    return 0;
}
