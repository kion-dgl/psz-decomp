// FUN_overlay_11__02121a24 - readable. matched: src/ov011/FUN_overlay_11__02121a24.c
/* Allocate 7 customization rows and populate each spinner from the draft character appearance record. */
#define OV_SELF_02121A24
#include "psz_ov011.h"

void CharCreate_CustomizeLoadFromDraft(CharCreateCustomizePanel *panel, const CharCreateDraft *draft)
{
    unsigned int voice_slot;
    CharCreateSpinner *ok_row;
    unsigned char saved_voice_id;

    CharCreate_RowListAlloc(&panel->rows, 7, 0);
    CharCreate_SpinnerInit(CharCreate_RowListGetRow(&panel->rows, 0), 3, draft->appearance[1]);
    CharCreate_SpinnerInit(CharCreate_RowListGetRow(&panel->rows, 1), 2, draft->appearance[2]);
    CharCreate_SpinnerInit(CharCreate_RowListGetRow(&panel->rows, 2), 4, draft->appearance[4]);
    CharCreate_SpinnerInit(CharCreate_RowListGetRow(&panel->rows, 3), 2, draft->appearance[3]);
    saved_voice_id = draft->appearance[5];
    voice_slot = 0;
    if (saved_voice_id != 254u) {
        for (; voice_slot < CHARCREATE_VOICE_COUNT; voice_slot++) {
            if (draft->appearance[5] == CharCreate_DraftLookupVoiceId(draft, OV_S32(voice_slot)))
                break;
        }
    }
    CharCreate_SpinnerInit(CharCreate_RowListGetRow(&panel->rows, 4), 8, voice_slot);
    CharCreate_SpinnerInit(CharCreate_RowListGetRow(&panel->rows, 5), 4, draft->mag_and_pad[0]);
    ok_row = CharCreate_RowListGetRow(&panel->rows, 6);
    ok_row->value = 0;
    ok_row->max_val = 0;
}
