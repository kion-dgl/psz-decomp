// FUN_overlay_17__02124b84 - readable. matched: src/ov017/FUN_overlay_17__02124b84.c
/* Script command PlayLoopSe(bank, track, mode, cue): start a looping sound effect stream. */
#define OV_SELF_02124B84
#include "psz_ov017.h"

void StoryCmd_PlayLoopSe(void *vm)
{
    int cue_id = StoryScript_PopInt(vm);
    int cue_mode = StoryScript_PopInt(vm);
    int track_param = StoryScript_PopInt(vm);
    int bank_slot = StoryScript_PopInt(vm);

    StoryEventMgr_PlayLoopSe(StoryEventMgr_GetInstance(), bank_slot, track_param, cue_mode, cue_id);
}
