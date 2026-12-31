// FUN_overlay_17__02120e78 - readable. matched: src/ov017/FUN_overlay_17__02120e78.c
/* Hide a character portrait via the portrait manager, passing fade bit 1 as a boolean. */
#define OV_SELF_02120E78
#include "psz_ov017.h"

void StoryEventMgr_DeleteCharacter(unsigned int *mgr, int chara_id, unsigned int hide_flags)
{
    void *portrait_mgr = OV_VPTR(mgr[4]);

    if (portrait_mgr)
        StoryPortrait_HideCharacter(portrait_mgr, chara_id, OV_BOOL_TEST(hide_flags & 2));
}
