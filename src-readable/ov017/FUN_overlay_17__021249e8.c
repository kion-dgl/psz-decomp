// FUN_overlay_17__021249e8 - readable. matched: src/ov017/FUN_overlay_17__021249e8.c
/* Script command EndFilter(): hide all active screen color filter overlays. */
#define OV_SELF_021249E8
#include "psz_ov017.h"

void StoryCmd_EndFilter(void)
{
    StoryEventMgr_EndFilter(StoryEventMgr_GetInstance());
}
