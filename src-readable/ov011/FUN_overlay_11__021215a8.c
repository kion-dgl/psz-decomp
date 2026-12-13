// FUN_overlay_11__021215a8 - readable. matched: src/ov011/FUN_overlay_11__021215a8.c
/* Per-frame update for the customization panel: sync draft appearance, render UI, and handle Y voice preview. */
#define OV_SELF_021215A8
#include "psz_ov011.h"

int CharCreate_CustomizeUpdate(CharCreateCustomizePanel *panel)
{
    CharCreate_CustomizeApplyToDraft(panel, &g_CharCreate_Draft);
    CharCreate_CustomizeRender(panel, &g_CharCreate_Draft);
    if (panel->rows.selected == 4u && Pad_IsRepeatPressed(2048)) {
        CharCreateSpinner *voice_row = CharCreate_RowListGetRow(&panel->rows, 4);
        int sound_cue = CharCreate_DraftLookupVoiceCue(&g_CharCreate_Draft, OV_S32(voice_row->value));
        CharCreate_CustomizePlayVoicePreview(panel, sound_cue);
    }
    return 1;
}
