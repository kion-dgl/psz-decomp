// FUN_overlay_17__0212434c - readable. matched: src/ov017/FUN_overlay_17__0212434c.c
/* Script command SetMessageNoDelete(speaker, msg_id, hide_name): show a message that persists after close. */
#define OV_SELF_0212434C
#include "psz_ov017.h"

void StoryCmd_SetMessageNoDelete(void *vm)
{
    int hide_name = StoryScript_PopInt(vm);
    int msg_id = StoryScript_PopInt(vm);
    int speaker_id = StoryScript_PopInt(vm);
    int msg_flags = 0;

    msg_flags |= !hide_name ? 0 : 16;
    StoryEventMgr_ShowMessage(StoryEventMgr_GetInstance(), speaker_id, msg_id, msg_flags | 4);
}
