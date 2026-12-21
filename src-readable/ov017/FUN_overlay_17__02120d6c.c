// FUN_overlay_17__02120d6c - readable. matched: src/ov017/FUN_overlay_17__02120d6c.c
/* Clear the dialogue box message text and release one script VM pause lock. */
#define OV_SELF_02120D6C
#include "psz_ov017.h"

void StoryEventMgr_ClearMessage(unsigned int *mgr, int force_clear)
{
    if (mgr[3])
        StoryDialog_ClearMessage(OV_VPTR(mgr[3]), force_clear);
    if (mgr[0])
        StoryScript_AdjustPauseLock(OV_VPTR(mgr[0]), 0);
}
