// FUN_overlay_17__021243d4 - readable. matched: src/ov017/FUN_overlay_17__021243d4.c
/* Script command SetSelect(o0, o1, o2, o3, o4, default_idx): present up to five dialogue choices. */
#define OV_SELF_021243D4
#include "psz_ov017.h"

void StoryCmd_SetSelect(void *vm)
{
    int option_ids[5];
    int opt_count = 0;
    int idx;
    int default_idx;

    for (idx = 0; idx < 5; idx++)
        option_ids[idx] = -1;
    default_idx = StoryScript_PopInt(vm);
    for (idx = 4; idx >= 0; idx--)
        option_ids[idx] = StoryScript_PopInt(vm);
    for (idx = 0; idx < 5; idx++) {
        if (option_ids[idx] != -1)
            opt_count++;
    }
    StoryEventMgr_ShowSelect(StoryEventMgr_GetInstance(), option_ids, opt_count, default_idx);
}
