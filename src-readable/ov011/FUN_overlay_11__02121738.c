// FUN_overlay_11__02121738 - readable. matched: src/ov011/FUN_overlay_11__02121738.c
/* Write the current customization spinner selections back into the draft character appearance record. */
#define OV_SELF_02121738
#include "psz_ov011.h"

void CharCreate_CustomizeApplyToDraft(CharCreateCustomizePanel *panel, CharCreateDraft *draft)
{
    CharCreate_DraftSyncGenderAndClass(draft);
    draft->appearance[1] = OV_U8(CharCreate_RowListGetRow(&panel->rows, 0)->value);
    draft->appearance[2] = OV_U8(CharCreate_RowListGetRow(&panel->rows, 1)->value);
    draft->appearance[4] = OV_U8(CharCreate_RowListGetRow(&panel->rows, 2)->value);
    draft->appearance[3] = OV_U8(CharCreate_RowListGetRow(&panel->rows, 3)->value);
    draft->appearance[6] = OV_U8(CharCreate_RowListGetRow(&panel->rows, 4)->value);
    draft->appearance[5] = OV_U8(CharCreate_DraftLookupVoiceId(draft, draft->appearance[6]));
    draft->mag_and_pad[0] = OV_U8(CharCreate_RowListGetRow(&panel->rows, 5)->value);
}
