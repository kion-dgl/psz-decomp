// FUN_overlay_17__021247e8 - readable. matched: src/ov017/FUN_overlay_17__021247e8.c
/* Script command DeleteCharacterNoFade(chara): immediately remove a character portrait without fade. */
#define OV_SELF_021247E8
#include "psz_ov017.h"

void StoryCmd_DeleteCharacterNoFade(void *vm)
{
    unsigned int chara_id = StoryScript_PopInt(vm);
    void *mgr = StoryEventMgr_GetInstance();

    StoryEventMgr_DeleteCharacter(mgr, chara_id, 0);
}
