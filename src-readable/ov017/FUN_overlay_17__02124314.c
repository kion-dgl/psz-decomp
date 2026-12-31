// FUN_overlay_17__02124314 - readable. matched: src/ov017/FUN_overlay_17__02124314.c
/* Script command SetMessage(speaker, msg_id, hide_name): show a blocking dialogue message. */
#define OV_SELF_02124314
#include "psz_ov017.h"

void StoryCmd_SetMessage(void *vm)
{
    int hide_name = StoryScript_PopInt(vm);
    int msg_id = StoryScript_PopInt(vm);
    int speaker_id = StoryScript_PopInt(vm);
    unsigned int msg_flags = 0;

    msg_flags |= !hide_name ? 0 : 16;
    StoryEventMgr_ShowMessage(StoryEventMgr_GetInstance(), speaker_id, msg_id, msg_flags);
}
