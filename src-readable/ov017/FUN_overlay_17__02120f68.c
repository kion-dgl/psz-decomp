// FUN_overlay_17__02120f68 - readable. matched: src/ov017/FUN_overlay_17__02120f68.c
/* Start a save-slot write operation, pausing the script VM and marking save pending on success. */
#define OV_SELF_02120F68
#include "psz_ov017.h"

int StoryEventMgr_WriteSaveWork(unsigned int *mgr)
{
    int started = SaveMgr_StartSlotRead(EquipBag_GetInstance());

    if (started == 1) {
        if (mgr[0])
            StoryScript_AdjustPauseLock(OV_VPTR(mgr[0]), 1);
        mgr[15] = 1;
    }
    return started;
}
