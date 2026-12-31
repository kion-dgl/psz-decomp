// FUN_overlay_17__02124790 - readable. matched: src/ov017/FUN_overlay_17__02124790.c
/* Script command SetCharacterNoWait(chara, pos, face): fade in a portrait without pausing the script. */
#define OV_SELF_02124790
#include "psz_ov017.h"

void StoryCmd_SetCharacterNoWait(void *vm)
{
    int pos_slot = StoryScript_PopInt(vm);
    int face_id = StoryScript_PopInt(vm);
    int chara_id = StoryScript_PopInt(vm);
    int shown_id = StoryEventMgr_SetCharacter(StoryEventMgr_GetInstance(), chara_id, pos_slot, face_id, 2);

    StoryScript_PushInt(vm, shown_id);
}
