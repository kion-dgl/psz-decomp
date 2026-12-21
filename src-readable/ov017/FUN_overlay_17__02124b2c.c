// FUN_overlay_17__02124b2c - readable. matched: src/ov017/FUN_overlay_17__02124b2c.c
/* Script command PlaySe(bank, track, mode, cue): play a one-shot sound effect cue. */
#define OV_SELF_02124B2C
#include "psz_ov017.h"

void StoryCmd_PlaySe(void *vm)
{
    int cue_id = StoryScript_PopInt(vm);
    int cue_mode = StoryScript_PopInt(vm);
    int track_param = StoryScript_PopInt(vm);
    int bank_slot = StoryScript_PopInt(vm);

    StoryEventMgr_PlaySe(StoryEventMgr_GetInstance(), bank_slot, track_param, cue_mode, cue_id);
}
