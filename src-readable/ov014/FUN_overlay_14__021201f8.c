// FUN_overlay_14__021201f8 - readable. matched: src/ov014/FUN_overlay_14__021201f8.c
/* Position a preview character actor based on its height field and orient it toward the camera. */
#define OV_SELF_021201F8
#include "psz_ov014.h"

void MainMenu_PreviewPositionActor(MainMenuPreview *preview, int slot_idx)
{
    if (slot_idx < 0 || slot_idx >= 3)
        return;
    if (preview->actors[slot_idx]) {
        int height_delta = 4096 - OV_S32_AT(preview->actors[slot_idx], 220);
        int pos_y = OV_S32((OV_S64(height_delta) * 1638 + 2048) >> 12) - 410;
        G10_ActorSetWorldPos(preview->actors[slot_idx], 3277, pos_y, 0);
        Participant_SetState(preview->actors[slot_idx], OV_U16(-AT1_FX_Atan2Idx(3277, 12288)));
    }
}
