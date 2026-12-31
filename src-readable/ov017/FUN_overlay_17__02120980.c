// FUN_overlay_17__02120980 - readable. matched: src/ov017/FUN_overlay_17__02120980.c
/* Return a pointer to the static StoryEventMgr singleton instance. */
#define OV_SELF_02120980
#include "psz_ov017.h"

void *StoryEventMgr_GetInstance(void)
{
    return OV_VPTR(OV_U32(g_StoryEventMgr_Instance));
}
