// FUN_overlay_17__021247c8 - readable. matched: src/ov017/FUN_overlay_17__021247c8.c
/* Script command DeleteCharacter(chara): fade out a character portrait and wait 10 frames. */
#define OV_SELF_021247C8
#include "psz_ov017.h"

void StoryCmd_DeleteCharacter(void *vm)
{
    unsigned int chara_id = StoryScript_PopInt(vm);

    StoryEventMgr_DeleteCharacter(StoryEventMgr_GetInstance(), chara_id, 2);
    StoryScript_SetWaitFrames(vm, 10);
}
