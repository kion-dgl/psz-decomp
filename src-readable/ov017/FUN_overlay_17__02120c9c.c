// FUN_overlay_17__02120c9c - readable. matched: src/ov017/FUN_overlay_17__02120c9c.c
/* Construct StoryEventMgr by clearing all subsystem pointers/flags and setting loop SE sentinels. */
#define OV_SELF_02120C9C
#include "psz_ov017.h"

void StoryEventMgr_Ctor(unsigned int *mgr)
{
    mgr[0] = 0;
    mgr[1] = 0;
    mgr[3] = 0;
    mgr[4] = 0;
    mgr[2] = 0;
    mgr[5] = 0;
    mgr[6] = 0;
    mgr[9] = 0;
    mgr[7] = 0;
    mgr[10] = 0;
    mgr[8] = 0;
    mgr[11] = 0;
    mgr[12] = 0;
    mgr[13] = 0;
    mgr[14] = 0;
    mgr[15] = 0;
    mgr[16] = 0;
    mgr[17] = 0;
    mgr[18] = 0;
    mgr[19] = ~0U;
    mgr[20] = ~0U;
    mgr[21] = ~0U;
}
