// FUN_overlay_11__02122f98 - readable. matched: src/ov011/FUN_overlay_11__02122f98.c
/* Reset a draft character's appearance, voice, and Mag color fields to default unset values. */
#define OV_SELF_02122F98
#include "psz_ov011.h"

void CharCreate_DraftResetAppearance(CharCreateDraft *draft)
{
    draft->appearance[0] = 255;
    draft->appearance[1] = 0;
    draft->appearance[2] = 0;
    draft->appearance[3] = 0;
    draft->appearance[4] = 0;
    draft->appearance[5] = 254;
    draft->mag_and_pad[0] = 0;
}
