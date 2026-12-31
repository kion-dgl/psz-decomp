// FUN_overlay_17__02124504 - readable. matched: src/ov017/FUN_overlay_17__02124504.c
/* Script command GoToEnding(ending_id): request transition to ending state 13 and wait 100 frames. */
#define OV_SELF_02124504
#include "psz_ov017.h"

void StoryCmd_GoToEnding(void *vm)
{
    unsigned int ending_id = StoryScript_PopInt(vm);

    QuestTransition_MarkReady();
    QuestTransition_SetNextQuest(ending_id);
    GameStateManager_RequestTransition(GameStateManager_GetInstance(), 13, 0);
    StoryScript_SetWaitFrames(vm, 100);
}
