// FUN_overlay_17__02120e94 - readable. matched: src/ov017/FUN_overlay_17__02120e94.c
/* Reposition a character portrait via the portrait manager if present. */
#define OV_SELF_02120E94
#include "psz_ov017.h"

void StoryEventMgr_SetCharacterPos(unsigned int *mgr, int chara_id, int pos_slot)
{
    void *portrait_mgr = OV_VPTR(mgr[4]);

    if (portrait_mgr)
        StoryPortrait_SetPosition(portrait_mgr, chara_id, pos_slot);
}
