// FUN_overlay_17__02120ea4 - readable. matched: src/ov017/FUN_overlay_17__02120ea4.c
/* Change a character portrait's facial expression via the portrait manager if present. */
#define OV_SELF_02120EA4
#include "psz_ov017.h"

void StoryEventMgr_SetCharacterFace(unsigned int *mgr, int chara_id, int face_id)
{
    void *portrait_mgr = OV_VPTR(mgr[4]);

    if (portrait_mgr)
        StoryPortrait_SetFace(portrait_mgr, chara_id, face_id);
}
