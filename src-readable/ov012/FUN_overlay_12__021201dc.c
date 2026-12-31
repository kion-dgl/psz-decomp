// FUN_overlay_12__021201dc - readable. matched: src/ov012/FUN_overlay_12__021201dc.c
/* Move cursor selection vertically with D-pad input and wrap across rows. */
#define OV_SELF_021201DC
#include "psz_ov012_a.h"

void CityFacA_QuestListHandleRowInput(int *self) {
    signed char count;
    int i, n = self[1], old;
    if (n <= 1)
        return;
    count = 0;
    for (i = 0; i < n; i++) {
        if (OV012A_DEREF_U16(OV_CPTR(self) + (unsigned)i * 288 + 712) == 2)
            count++;
    }
    if (count >= n)
        return;
    if (!CityFacA_QuestListCountSelectable(self))
        return;
    old = self[3];
    if (Pad_IsHeld(64)) {
        self[3] += -1;
        for (;;) {
            if (self[3] < 0) {
                self[3] = self[1] - 1;
                continue;
            }
            if (OV012A_DEREF_S32(OV_CPTR(self) + (unsigned)self[3] * 288 + 992))
                break;
            self[3] += -1;
        }
        if (old != self[3])
            StageAudio_PlayCue(0, 2, 0, 0, -1);
    }
}
