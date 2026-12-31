// FUN_overlay_18__0211e9c0 - readable. matched: src/ov018/FUN_overlay_18__0211e9c0.c
/* Copy the six active customization list selections back into the draft profile. */
#define OV_SELF_0211E9C0
#include "psz_ov018.h"

void WirelessMenu_CustomizeApplyProfile(char *panel, WirelessMenuProfile *profile)
{
    WirelessMenu_ProfileSyncClass(profile);
    profile->head_type = *WirelessMenu_OptionListGet(panel + 72, 0);
    profile->hair_color = *WirelessMenu_OptionListGet(panel + 72, 1);
    profile->costume_color = *WirelessMenu_OptionListGet(panel + 72, 2);
    profile->skin_tone = *WirelessMenu_OptionListGet(panel + 72, 3);
    profile->voice_id = WirelessMenu_ProfileLookupVoiceId(profile, *WirelessMenu_OptionListGet(panel + 72, 4));
    profile->mag_color = *WirelessMenu_OptionListGet(panel + 72, 5);
}
