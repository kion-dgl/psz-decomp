// FUN_overlay_4__0212cad8 - readable. matched: src/ov004/FUN_overlay_4__0212cad8.c
/* Toggle the party confirmation Yes/No option on directional input with SFX. */
#define OV_SELF_0212CAD8
#include "psz_ov004.h"

void FieldHud_PartyMenuToggleConfirm(int *p)
{
    if (Pad_IsRepeatPressed(128)) {
        if (!p[5]) {
            StageAudio_PlayCue(0, 2, 0, 0, -1);
            p[5]=1;
        }
    } else if (Pad_IsRepeatPressed(64)) {
        if (p[5]) {
            StageAudio_PlayCue(0, 2, 0, 0, -1);
            p[5]=0;
        }
    }
}
