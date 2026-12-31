// FUN_overlay_11__02122ec0 - readable. matched: src/ov011/FUN_overlay_11__02122ec0.c
/* Equip the preview actor with the default dual weapon display models for the chosen class ID. */
#define OV_SELF_02122EC0
#include "psz_ov011.h"

void CharCreate_PreviewSetClassWeapons(void **preview, int class_id)
{
    if (class_id >= 0 && class_id < CHARCREATE_CLASS_COUNT && preview[5]) {
        QuestActorFx_SetSlotModel(preview[5], 0, ShopStateArray_Get(g_CharCreate_ClassModelTable, 2 * class_id));
        QuestActorFx_SetSlotModel(preview[5], 1, ShopStateArray_Get(g_CharCreate_ClassModelTable, 2 * class_id + 1));
    }
}
