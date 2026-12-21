// FUN_overlay_4__0212d1f0 - readable. matched: src/ov004/FUN_overlay_4__0212d1f0.c
/* Toggle the NPC tactics confirmation Yes/No selection on directional input. */
#define OV_SELF_0212D1F0
#include "psz_ov004.h"

void FieldHud_OptionMenuToggleConfirm(int *p)
{
    if (Pad_IsRepeatPressed(128)) {
        if (!p[19]) {
            p[19]++;
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        }
    } else if (Pad_IsRepeatPressed(64)) {
        if (p[19]) {
            p[19]=0;
            StageAudio_PlayCue(0, 2, 0, 0, -1);
        }
    }
}
