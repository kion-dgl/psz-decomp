// FUN_overlay_17__02120d48 - readable. matched: src/ov017/FUN_overlay_17__02120d48.c
/* Forward a dialogue message request to StoryDialog and pause the script VM unless non-blocking. */
#define OV_SELF_02120D48
#include "psz_ov017.h"

void StoryEventMgr_ShowMessage(void **mgr, unsigned int speaker_id, unsigned int msg_id, unsigned int msg_flags)
{
    if (mgr[3])
        StoryDialog_SetMessage(mgr[3], speaker_id, msg_id, msg_flags);
    if (!(msg_flags & 8) && mgr[0])
        StoryScript_AdjustPauseLock(mgr[0], 1);
}
