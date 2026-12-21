// FUN_overlay_18__0211ef90 - readable. matched: src/ov018/FUN_overlay_18__0211ef90.c
/* Pop the previous voice heap level and preload all eight voice entries for the class. */
#define OV_SELF_0211EF90
#include "psz_ov018.h"

void WirelessMenu_ProfilePreloadVoices(int *profile_words)
{
    unsigned int slot_idx;
    SoundMgr_PopMainHeapLevel(profile_words[12]);
    for (slot_idx = 0; slot_idx < 8; slot_idx++) {
        void *hud_ctx = SubHud_GetGlobalContext();
        UiMenuTable_GetEntry(hud_ctx, WirelessMenu_ProfileLookupVoiceId(profile_words, slot_idx));
    }
}
