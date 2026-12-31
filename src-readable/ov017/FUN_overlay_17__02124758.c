// FUN_overlay_17__02124758 - readable. matched: src/ov017/FUN_overlay_17__02124758.c
/* Script command SetCharacterNoFade(chara, pos, face): show a portrait immediately without fade-in. */
#define OV_SELF_02124758
#include "psz_ov017.h"

void StoryCmd_SetCharacterNoFade(void *vm)
{
    int pos_slot = StoryScript_PopInt(vm);
    int face_id = StoryScript_PopInt(vm);
    int chara_id = StoryScript_PopInt(vm);
    int shown_id = StoryEventMgr_SetCharacter(StoryEventMgr_GetInstance(), chara_id, pos_slot, face_id, 0);

    StoryScript_PushInt(vm, shown_id);
}
