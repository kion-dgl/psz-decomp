// FUN_overlay_4__0212cffc - readable. matched: src/ov004/FUN_overlay_4__0212cffc.c
/* Update the NPC tactics confirmation Yes/No dialog and apply or cancel. */
#define OV_SELF_0212CFFC
#include "psz_ov004.h"

void FieldHud_OptionMenuUpdateConfirm(int *self)
{
    FieldHud_OptionMenuToggleConfirm(self);
    FieldHud_OptionMenuDrawConfirm(self);
    if (Pad_IsRepeatPressed(1)) {
        if (self[19]==0) {
            TextBoxCanvas_ClearSurface(self+1, 0);
            self[16]=0;
            StageAudio_PlayCue(0, 0, 0, 0, -1);
            self[17]=3;
        } else {
            self[17]=0;
            StageAudio_PlayCue(0, 1, 0, 0, -1);
        }
    }
}
