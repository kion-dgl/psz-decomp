// FUN_overlay_17__02124818 - readable. matched: src/ov017/FUN_overlay_17__02124818.c
/* Script command SetCharacterPos(chara, pos): move a character portrait to the specified slot. */
#define OV_SELF_02124818
#include "psz_ov017.h"

void StoryCmd_SetCharacterPos(void *vm)
{
    unsigned int pos_slot = StoryScript_PopInt(vm);
    unsigned int chara_id = StoryScript_PopInt(vm);

    StoryEventMgr_SetCharacterPos(StoryEventMgr_GetInstance(), chara_id, pos_slot);
}
