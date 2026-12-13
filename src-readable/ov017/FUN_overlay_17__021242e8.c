// FUN_overlay_17__021242e8 - readable. matched: src/ov017/FUN_overlay_17__021242e8.c
/* Script command CallEvent(event_id): schedule a transition to story event state 12 and wait 100 frames. */
#define OV_SELF_021242E8
#include "psz_ov017.h"

void StoryCmd_CallEvent(void *vm)
{
    unsigned int event_id = StoryScript_PopInt(vm);

    QuestTransition_MarkReady();
    QuestTransition_SetDestSlotA(event_id);
    GameStateManager_RequestTransition(GameStateManager_GetInstance(), 12, 0);
    StoryScript_SetWaitFrames(vm, 100);
}
