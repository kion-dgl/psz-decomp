// FUN_overlay_17__02120d88 - readable. matched: src/ov017/FUN_overlay_17__02120d88.c
/* Display a multi-option dialogue choice list and increment the script VM pause lock. */
#define OV_SELF_02120D88
#include "psz_ov017.h"

void StoryEventMgr_ShowSelect(void **mgr, const void *option_ids, unsigned int option_count, unsigned int default_idx)
{
    if (mgr[3])
        StoryDialog_SetSelect(mgr[3], option_ids, option_count, default_idx);
    if (mgr[0])
        StoryScript_AdjustPauseLock(mgr[0], 1);
}
