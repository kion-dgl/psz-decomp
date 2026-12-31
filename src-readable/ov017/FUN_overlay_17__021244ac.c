// FUN_overlay_17__021244ac - readable. matched: src/ov017/FUN_overlay_17__021244ac.c
/* Script command GetQuestID(): push the currently active story quest identifier. */
#define OV_SELF_021244AC
#include "psz_ov017.h"

void StoryCmd_GetQuestID(void *vm)
{
    StoryScript_PushInt(vm, QuestStory_GetActiveQuestId());
}
