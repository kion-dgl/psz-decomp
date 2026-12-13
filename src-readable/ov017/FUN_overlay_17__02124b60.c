// FUN_overlay_17__02124b60 - readable. matched: src/ov017/FUN_overlay_17__02124b60.c
/* Script command PlayBGM(seq_id): load and play the specified BGM sequence. */
#define OV_SELF_02124B60
#include "psz_ov017.h"

void StoryCmd_PlayBGM(void *vm)
{
    unsigned int seq_id = StoryScript_PopInt(vm);
    void *mgr = StoryEventMgr_GetInstance();

    StoryEventMgr_PlayBgm(mgr, seq_id);
}
