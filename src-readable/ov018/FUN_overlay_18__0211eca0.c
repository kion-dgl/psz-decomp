// FUN_overlay_18__0211eca0 - readable. matched: src/ov018/FUN_overlay_18__0211eca0.c
/* Populate all seven customization option ranges from the current draft profile. */
#define OV_SELF_0211ECA0
#include "psz_ov018.h"

void WirelessMenu_CustomizeSetupOptions(int *panel, WirelessMenuProfile *profile)
{
    unsigned int voice_idx;
    unsigned int *slot;
    unsigned char cur_voice;
    WirelessMenu_OptionListResize(panel + 18, 7, 0);
    slot = WirelessMenu_OptionListGet(panel + 18, 0);
    WirelessMenu_OptionRangeInit(slot, 3, profile->head_type);
    slot = WirelessMenu_OptionListGet(panel + 18, 1);
    WirelessMenu_OptionRangeInit(slot, 2, profile->hair_color);
    slot = WirelessMenu_OptionListGet(panel + 18, 2);
    WirelessMenu_OptionRangeInit(slot, 4, profile->costume_color);
    slot = WirelessMenu_OptionListGet(panel + 18, 3);
    WirelessMenu_OptionRangeInit(slot, 2, profile->skin_tone);
    cur_voice = profile->voice_id;
    voice_idx = 0;
    if (cur_voice != 254) {
        for (voice_idx = 0; voice_idx < 8; voice_idx++) {
            unsigned int table_voice = WirelessMenu_ProfileLookupVoiceId(profile, voice_idx);
            if (profile->voice_id == table_voice)
                break;
        }
    }
    slot = WirelessMenu_OptionListGet(panel + 18, 4);
    WirelessMenu_OptionRangeInit(slot, 8, voice_idx);
    slot = WirelessMenu_OptionListGet(panel + 18, 5);
    WirelessMenu_OptionRangeInit(slot, 4, 0);
    slot = WirelessMenu_OptionListGet(panel + 18, 6);
    slot[0] = 0;
    slot[1] = 0;
}
