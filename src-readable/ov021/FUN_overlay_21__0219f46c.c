// FUN_overlay_21__0219f46c - readable. matched: src/ov021/FUN_overlay_21__0219f46c.c
/* Advance grab-miss recovery tracks and return to default AI state when done. */
#define OV_SELF_0219F46C
#include "psz_ov021.h"

void BossOctoDiablo_State08GrabRecoverUpdate(int *p) {
    void *c = OV_VPTR(p[1]);
    int *s = OV_PTR(int *, p[2]);
    if (StageEvent_IsTrackEmpty(c, 0)) {
        switch (p[3]) {
        case 0:
            StageEvent_StartTrack(c, 0, 3, 4096, 0);
            p[3] = 1;
            break;
        case 2:
            s[32] = 1;
            StageStateMachine_QueueDefault(s);
            break;
        }
        p[4] = 0;
    } else if (p[3] == 1 && OV_U32(p[4]) > 150) {
        StageEvent_StartTrack(c, 0, 4, 4096, 0);
        p[3] = 2;
        p[4] = 0;
    }
    p[4]++;
}
