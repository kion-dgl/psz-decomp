// FUN_overlay_17__021211ac - readable. matched: src/ov017/FUN_overlay_17__021211ac.c
/* Load the requested SE bank/heap slot and play a one-shot sound cue for a story event. */
#define OV_SELF_021211AC
#include "psz_ov017.h"

void StoryEventMgr_PlaySe(int *mgr, int bank_slot, int track_param, int cue_mode, int cue_id)
{
    if (bank_slot == -1)
        SoundMgr_PopMainHeapLevel(mgr[17]);
    else
        SoundMgr_PopSubHeapLevel(0, bank_slot);
    AudioMgr_SetTrackParam(track_param, bank_slot);
    StageAudio_PlayCue(cue_id, cue_mode, 0, 0, bank_slot);
}
