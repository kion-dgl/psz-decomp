// FUN_overlay_12__02125fd8 - readable. matched: src/ov012/FUN_overlay_12__02125fd8.c
/* Poll confirm and cancel buttons on a dialog box and return the chosen result. */
#define OV_SELF_02125FD8
#include "psz_ov012_a.h"

int CityFacA_DialogBoxPollConfirm(int *p) {
    int index;
    p[24] |= 4;
    if (Pad_IsRepeatPressed(1)) {
        StageAudio_PlayCue(0, 0, 0, 0, -1);
        index = p[22];
        if (index >= 0 && index < p[16]) return index;
        return -1;
    }
    return -1;
}
