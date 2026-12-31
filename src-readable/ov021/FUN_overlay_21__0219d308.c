// FUN_overlay_21__0219d308 - readable. matched: src/ov021/FUN_overlay_21__0219d308.c
/* Advance submerge animation stages and hide the tentacle upon completion. */
#define OV_SELF_0219D308
#include "psz_ov021.h"

void BossOctoDiablo_TentState09SubmergeUpdate(int *p) {
    int *c = OV_PTR(int *, p[1]);
    int *s = OV_PTR(int *, p[2]);
    if (p[3] == 1 && s[7] == 6) {
        StageEvent_StartTrack(c, p[4], 37, 4096, 10);
        p[3] = 2;
    }
    if (StageEvent_IsTrackEmpty(c, p[4])) {
        switch (p[3]) {
        case 0:
            if (c[58] == 0) StageEvent_StartTrack(c, p[4], 36, 4096, 0);
            else StageEvent_StartTrack(c, p[4], 35, 4096, 0);
            s[7] = 5;
            p[3] = 1;
            break;
        case 2:
            ModelPartList_SetPartVisible(c, p[4], 0);
            s[7] = 0;
            s[6] = -1;
            break;
        }
    }
}
