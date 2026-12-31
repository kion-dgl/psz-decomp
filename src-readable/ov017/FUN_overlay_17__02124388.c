// FUN_overlay_17__02124388 - readable. matched: src/ov017/FUN_overlay_17__02124388.c
/* Script command SetMessageNoSkip(speaker, msg_id, hide_name): show a non-blocking, unskippable message. */
#define OV_SELF_02124388
#include "psz_ov017.h"

void StoryCmd_SetMessageNoSkip(void *vm)
{
    int hide_name = StoryScript_PopInt(vm);
    int msg_id = StoryScript_PopInt(vm);
    int speaker_id = StoryScript_PopInt(vm);
    int msg_flags = 0;

    msg_flags |= !hide_name ? 0 : 16;
    StoryEventMgr_ShowMessage(StoryEventMgr_GetInstance(), speaker_id, msg_id, msg_flags | 8);
}
