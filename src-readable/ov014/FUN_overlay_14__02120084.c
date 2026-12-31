// FUN_overlay_14__02120084 - readable. matched: src/ov014/FUN_overlay_14__02120084.c
/* Construct the character preview stage, initialize BG layers and text canvas, and clear BG1 char VRAM. */
#define OV_SELF_02120084
#define OV014_ARM_ZERO_FILL_BG1
#include "psz_ov014.h"

void *MainMenu_PreviewCtor(MainMenuPreview *preview)
{
    int slot_idx;

    G2dBgLayer_Ctor(&preview->bg_layer_ctx);
    PaletteFade_Ctor(preview->text_canvas);
    FbMem_ZeroBytes(preview->actors, 12);
    preview->current_slot = -2;
    preview->staged_slot = -1;
    MainMenu_CharRecInitNames(&preview->staged_record);
    preview->info_dirty = 0;
    preview->delete_hint_mode = 0;
    for (slot_idx = 0; slot_idx < 3; slot_idx++)
        preview->actors[slot_idx] = 0;
    MainMenu_PreviewSetupTextLayer(preview);
    MainMenu_PreviewSetupBg3(preview);
    AT1_MI_CpuFillFast(0, G10_GxMainBg1CharPtr(), 64);
    TextBoxCanvas_ClearSurface(preview->text_canvas, 0);
    return preview;
}
