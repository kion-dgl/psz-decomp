// FUN_overlay_11__02121e4c - readable. matched: src/ov011/FUN_overlay_11__02121e4c.c
/* Write the highlighted race or class cursor value into the draft character record and sync gender/class. */
#define OV_SELF_02121E4C
#include "psz_ov011.h"

void CharCreate_RaceClassApplyToDraft(CharCreateRaceClassPanel *panel, CharCreateDraft *draft)
{
    unsigned int class_val = OV_U32(panel->cursor_idx);
    if (!panel->stage_step) {
        draft->race_class[0] = OV_S8(OV_PTR(unsigned int *, g_CharCreate_RaceClassConfig[1])[class_val]);
        class_val = 255;
    } else
        class_val += g_CharCreate_RaceClassBase[draft->race_class[0]];
    draft->appearance[0] = OV_U8(class_val);
    CharCreate_DraftSyncGenderAndClass(draft);
}
