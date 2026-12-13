// FUN_overlay_11__02122fc8 - readable. matched: src/ov011/FUN_overlay_11__02122fc8.c
/* Derive the draft character's gender parity and class group from its class ID and race. */
#define OV_SELF_02122FC8
#include "psz_ov011.h"

void CharCreate_DraftSyncGenderAndClass(CharCreateDraft *draft)
{
    int class_id = draft->appearance[0];
    if (class_id >= 0 && class_id < CHARCREATE_CLASS_COUNT) {
        draft->race_class[1] = OV_S8(class_id & 1);
        draft->race_class[2] = OV_S8(FieldHud_GetAdjustedTierHalf(class_id, draft->race_class[0]));
    }
}
