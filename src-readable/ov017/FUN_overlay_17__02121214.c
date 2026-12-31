// FUN_overlay_17__02121214 - readable. matched: src/ov017/FUN_overlay_17__02121214.c
/* Load the requested SE bank, record active loop SE state, and start a looping stream cue. */
#define OV_SELF_02121214
#include "psz_ov017.h"

void StoryEventMgr_PlayLoopSe(int *mgr, int bank_slot, int track_param, int cue_mode, int cue_id)
{
    if (bank_slot == -1)
        SoundMgr_PopMainHeapLevel(mgr[17]);
    else
        SoundMgr_PopSubHeapLevel(0, bank_slot);
    AudioMgr_SetTrackParam(track_param, bank_slot);
    mgr[18] = 1;
    mgr[19] = bank_slot;
    mgr[20] = cue_id;
    mgr[21] = cue_mode;
    AudioMgr_PlayStreamSlot(mgr[20], mgr[21], 0, 0, mgr[19]);
}
