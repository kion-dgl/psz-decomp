// FUN_overlay_4__02124140 - readable. matched: src/ov004/FUN_overlay_4__02124140.c
/* Render selected equip item details and return to the prior list state on cancel. */
#define OV_SELF_02124140
#include "psz_ov004.h"

void FieldHud_EquipMenuUpdateDetail(unsigned char *self)
{
    FieldHud_EquipMenuDrawDetailView(self);
    if (Pad_IsRepeatPressed(2048)||Pad_IsRepeatPressed(2)) {
        StageAudio_PlayCue(0, 1, 0, 0, -1);
        OV_S32_AT(self, 204)=1;
        OV_S32_AT(self, 208)=OV_S32_AT(self, 212);
    }
}
