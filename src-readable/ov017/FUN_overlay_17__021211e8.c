// FUN_overlay_17__021211e8 - readable. matched: src/ov017/FUN_overlay_17__021211e8.c
/* Load and start playing a BGM sequence on resident sound slot 5. */
#define OV_SELF_021211E8
#include "psz_ov017.h"

void StoryEventMgr_PlayBgm(void *mgr, unsigned int seq_id)
{
    SoundMgr_PopSubHeapLevel(0, 5);
    SoundMgr_LoadSeq(seq_id, 5);
    SoundMgr_PlayBgm(seq_id, 5);
}
