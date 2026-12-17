// FUN_overlay_17__02124838 - readable. matched: src/ov017/FUN_overlay_17__02124838.c
/* Script command SetCharacterFace(chara, face): change a character portrait's facial expression. */
#define OV_SELF_02124838
#include "psz_ov017.h"

void StoryCmd_SetCharacterFace(void *vm)
{
    unsigned int face_id = StoryScript_PopInt(vm);
    unsigned int chara_id = StoryScript_PopInt(vm);

    StoryEventMgr_SetCharacterFace(StoryEventMgr_GetInstance(), chara_id, face_id);
}
