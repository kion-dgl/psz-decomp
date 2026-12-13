// FUN_overlay_14__02120608 - readable. matched: src/ov014/FUN_overlay_14__02120608.c
/* Assign primary and secondary model slots for a preview character actor by class index. */
#define OV_SELF_02120608
#include "psz_ov014.h"

void MainMenu_PreviewSetClassModels(MainMenuPreview *preview, int slot_idx, int class_idx)
{
    if (class_idx >= 0 && class_idx < 14 && slot_idx >= 0 && slot_idx < 3 && preview->actors[slot_idx]) {
        int pair_base = class_idx * 2;
        QuestActorFx_SetSlotModel(preview->actors[slot_idx], 0, ShopStateArray_Get(g_MainMenu_ClassModelTable, pair_base));
        QuestActorFx_SetSlotModel(preview->actors[slot_idx], 1, ShopStateArray_Get(g_MainMenu_ClassModelTable, pair_base + 1));
    }
}
