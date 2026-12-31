// FUN_overlay_17__02120ec4 - readable. matched: src/ov017/FUN_overlay_17__02120ec4.c
/* Hide all screen color filter overlays via the dialog controller if present. */
#define OV_SELF_02120EC4
#include "psz_ov017.h"

void StoryEventMgr_EndFilter(int *mgr)
{
    if (mgr[3])
        StoryDialog_EndFilter(OV_VPTR(mgr[3]), -1);
}
