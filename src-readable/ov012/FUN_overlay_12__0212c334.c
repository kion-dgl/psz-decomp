// FUN_overlay_12__0212c334 - readable. matched: src/ov012/FUN_overlay_12__0212c334.c
/* Poll up/down repeat input to toggle Yes/No selection in the dialog. */
#define OV_SELF_0212C334
#include "psz_ov012_b.h"

void CityFacB_ConfirmDlg_Update(int *ctx) {
    const Row *table = g_CityFacB_ConfirmDlgStyleTable;
    if (ctx[9] && table[ctx[20]].b) {
        if (Pad_IsRepeatPressed(128)) {
            if (ctx[16] == 0) {
                StageAudio_PlayCue(0, 2, 0, 0, -1);
                ctx[16]++;
            }
        } else if (Pad_IsRepeatPressed(64)) {
            if (ctx[16]) {
                StageAudio_PlayCue(0, 2, 0, 0, -1);
                ctx[16] = 0;
            }
        }
    }
}
