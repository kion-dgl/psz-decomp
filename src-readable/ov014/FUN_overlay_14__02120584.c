// FUN_overlay_14__02120584 - readable. matched: src/ov014/FUN_overlay_14__02120584.c
/* Spawn the 3D preview actor for slot_idx if absent, apply class models, and position it. */
#define OV_SELF_02120584
#include "psz_ov014.h"

void MainMenu_PreviewSpawnActor(MainMenuPreview *preview, int slot_idx, unsigned char *save_record)
{
    if (slot_idx >= 0 && slot_idx < 3 && !preview->actors[slot_idx]) {
        preview->actors[slot_idx] = QuestActorFx_Spawn(save_record, slot_idx, 1);
        MainMenu_PreviewSetClassModels(preview, slot_idx, save_record[36]);
        FieldNpcObj_SelectModelVariant(preview->actors[slot_idx], 0);
        MainMenu_PreviewPositionActor(preview, slot_idx);
    }
}
