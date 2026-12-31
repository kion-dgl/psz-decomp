// FUN_overlay_12__0212c570 - readable. matched: src/ov012/FUN_overlay_12__0212c570.c
/* Invoke the selected confirm/cancel callback and close the dialog. */
#define OV_SELF_0212C570
#include "psz_ov012_b.h"

int CityFacB_ConfirmDlg_OnConfirm(Obj *self) {
    if (g_CityFacB_ConfirmDlgAcceptTable[self->idx].a) {
        if (self->mode == 1) { /* note: braces guard nested if-else */
            if (self->cb1) self->cb1();
        } else
            if (self->cb0) self->cb0();
        CityFac_Task_MarkDone(self);
        return 1;
    }
    StageAudio_PlayCue(0, 5, 0, 0, -1);
    return 0;
}
