// FUN_overlay_12__02120278 - readable. matched: src/ov012/FUN_overlay_12__02120278.c
/* Handle horizontal or paged cursor movement across quest list items. */
#define OV_SELF_02120278
#include "psz_ov012_a.h"

void CityFacA_QuestListHandlePageInput(int *self) {
    signed char count;
    int i, old;
    if (self[1] <= 1) return;
    count = 0;
    for (i = 0; i < self[1]; i++)
        if (OV012A_DEREF_U16(OV_CPTR(self) + (unsigned)i * 288 + 712) == 2) count++;
    if (count >= self[1]) return;
    if (!CityFacA_QuestListCountSelectable(self)) return;
    old = self[3];
    if (Pad_IsHeld(128)) {
        self[3] += 1;
        for (;;) {
            if (self[3] > self[1] - 1) { self[3] = 0; continue; }
            if (OV012A_DEREF_S32(OV_CPTR(self) + (unsigned)self[3] * 288 + 992)) break;
            self[3] += 1;
        }
        if (old != self[3]) StageAudio_PlayCue(0, 2, 0, 0, -1);
    }
}
