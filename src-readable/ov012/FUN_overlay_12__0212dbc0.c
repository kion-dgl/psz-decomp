// FUN_overlay_12__0212dbc0 - readable. matched: src/ov012/FUN_overlay_12__0212dbc0.c
/* Page through unlocked entries on confirm and close when all are shown. */
#define OV_SELF_0212DBC0
#include "psz_ov012_b.h"

int CityFacB_UnlockPopup_OnConfirm(struct S_0212dbc0 *self) {
    int timer;
    if (self->state != 1) return 0;
    timer = ++self->timer;
    if (timer * 5 >= self->limit[self->idx]) {
        if (!CityFacB_UnlockPopup_AdvanceCategory(self)) {
            self->state = 2;
            CityFac_Task_RequestClose(self, 1);
            return 1;
        }
        self->timer = 0;
    }
    StageAudio_PlayCue(6, 7, 0, 0, -1);
    self->f4c = 0;
    return 0;
}
