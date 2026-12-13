// FUN_overlay_4__0212adf0 - readable. matched: src/ov004/FUN_overlay_4__0212adf0.c
/* Toggle the quit confirmation Yes/No selection on up/down input with SFX. */
#define OV_SELF_0212ADF0
#include "psz_ov004.h"

void FieldHud_QuitMenuMoveCursor(int *p)
{
    if (Pad_IsRepeatPressed(128)) {
        if (!p[1]) {
            StageAudio_PlayCue(0, 2, 0, 0, -1);
            p[1]=1;
        }
    } else if (Pad_IsRepeatPressed(64)) {
        if (p[1]) {
            StageAudio_PlayCue(0, 2, 0, 0, -1);
            p[1]=0;
        }
    }
}
