// FUN_overlay_11__02123058 - readable. matched: src/ov011/FUN_overlay_11__02123058.c
/* Pop the previous voice audio bank and preload all 8 voice clips for the chosen class. */
#define OV_SELF_02123058
#include "psz_ov011.h"

void CharCreate_DraftPreloadVoices(int *draft_words)
{
    unsigned int voice_idx;
    SoundMgr_PopMainHeapLevel(draft_words[12]);
    for (voice_idx = 0; voice_idx < CHARCREATE_VOICE_COUNT; voice_idx++) {
        void *hud_ctx = SubHud_GetGlobalContext();
        UiMenuTable_GetEntry(hud_ctx, CharCreate_DraftLookupVoiceId(draft_words, OV_S32(voice_idx)));
    }
}
