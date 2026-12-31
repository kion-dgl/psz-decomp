// FUN_overlay_17__02120ed8 - readable. matched: src/ov017/FUN_overlay_17__02120ed8.c
/* Enable screen quake and store the requested quake intensity on StoryEventMgr. */
#define OV_SELF_02120ED8
#include "psz_ov017.h"

void StoryEventMgr_StartQuake(unsigned int *mgr, unsigned int quake_power)
{
    mgr[11] = 1;
    mgr[12] = quake_power;
}
