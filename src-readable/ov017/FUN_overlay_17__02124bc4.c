// FUN_overlay_17__02124bc4 - readable. matched: src/ov017/FUN_overlay_17__02124bc4.c
/* Script command PlayMovie(movie_id, next_quest): transition to FMV player state 7 and wait 100 frames. */
#define OV_SELF_02124BC4
#include "psz_ov017.h"

void StoryCmd_PlayMovie(void *vm)
{
    int next_quest = StoryScript_PopInt(vm);

    QuestTransition_SetDestSlotB(StoryScript_PopInt(vm));
    QuestTransition_SetNextQuest(next_quest);
    QuestTransition_MarkReady();
    GameStateManager_RequestTransition(GameStateManager_GetInstance(), 7, 0);
    StoryScript_SetWaitFrames(vm, 100);
}
