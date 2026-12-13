// FUN_overlay_14__02120654 - readable. matched: src/ov014/FUN_overlay_14__02120654.c
/* Redraw pending preview info and commit staged slot transitions by spawning/toggling actors. */
#define OV_SELF_02120654
#include "psz_ov014.h"

void MainMenu_PreviewUpdate(MainMenuPreview *preview)
{
    unsigned char unpacked_save[0x64];
    int next_slot;

    if (preview->info_dirty) {
        MainMenu_PreviewDrawInfo(preview, &preview->staged_record);
        MainMenu_CharRecClear(&preview->staged_record);
        preview->info_dirty = 0;
    }

    next_slot = preview->staged_slot;
    if (next_slot != preview->current_slot) {
        int is_empty;
        preview->current_slot = next_slot;
        is_empty = !preview->staged_record.has_character;
        if (is_empty == 0) {
            int slot_idx;
            PSZ_Str16_Init(unpacked_save);
            PSZ_Str16_Init(unpacked_save + 16);
            MainMenu_CharRecUnpackToSave(&preview->staged_record, unpacked_save);
            MainMenu_PreviewSpawnActor(preview, preview->current_slot, unpacked_save);
            for (slot_idx = 0; slot_idx < 3; slot_idx++)
                MainMenu_PreviewSetActorVis(preview, slot_idx, slot_idx == preview->current_slot ? 1 : 0);
            preview->info_dirty = 1;
        } else {
            int slot_idx;
            for (slot_idx = 0; slot_idx < 3; slot_idx++)
                MainMenu_PreviewSetActorVis(preview, slot_idx, 0);
            preview->info_dirty = 1;
        }
    }
}
