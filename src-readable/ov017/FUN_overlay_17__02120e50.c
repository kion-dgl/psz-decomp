// FUN_overlay_17__02120e50 - readable. matched: src/ov017/FUN_overlay_17__02120e50.c
/* Show a character portrait via the portrait manager and return the character ID. */
#define OV_SELF_02120E50
#include "psz_ov017.h"

#ifdef __cplusplus
extern "C" {
#endif

int StoryEventMgr_SetCharacter(
    void **mgr,
    int chara_id,
    unsigned int pos_slot,
    unsigned int face_id,
    unsigned int show_flags)
{
    if (!mgr[4])
        return chara_id;
    StoryPortrait_ShowCharacter(mgr[4], chara_id, pos_slot, face_id, OV_BOOL_TEST(show_flags & 2));
    return chara_id;
}

#ifdef __cplusplus
}
#endif
