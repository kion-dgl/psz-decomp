// FUN_overlay_18__0211e830 - readable. matched: src/ov018/FUN_overlay_18__0211e830.c
/* Sync draft profile values, render the customization panel, and play voice previews. */
#define OV_SELF_0211E830
#include "psz_ov018.h"

int WirelessMenu_CustomizeUpdate(int *panel)
{
    WirelessMenu_CustomizeApplyProfile(panel, &g_WirelessMenu_DraftProfile);
    WirelessMenu_CustomizeRender(panel, &g_WirelessMenu_DraftProfile);
    if (panel[18] == 4 && Pad_IsRepeatPressed(2048)) {
        unsigned int *voice_slot = WirelessMenu_OptionListGet(panel + 18, 4);
        int cue_id = WirelessMenu_ProfileLookupVoiceCue(&g_WirelessMenu_DraftProfile, *voice_slot);
        WirelessMenu_CustomizePlayVoice(panel, cue_id);
    }
    return 1;
}
