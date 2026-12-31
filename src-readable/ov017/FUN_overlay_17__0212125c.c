// FUN_overlay_17__0212125c - readable. matched: src/ov017/FUN_overlay_17__0212125c.c
/* Clear the looping sound effect active flag on StoryEventMgr. */
#define OV_SELF_0212125C
#include "psz_ov017.h"

void StoryEventMgr_StopLoopSe(int *mgr)
{
    mgr[18] = 0;
}
