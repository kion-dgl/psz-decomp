// FUN_overlay_19__0219c7e0 - readable. matched: src/ov019/FUN_overlay_19__0219c7e0.c
/* Enter the mega-beam state: configure grounded vs aerial variant, start opening animation, and set guard mode. */
#define OV_SELF_0219C7E0
#include "psz_ov019.h"

void BossDarkFalz_MegaBeamStateEnter(int *state)
{
    int *ai_ctrl = OV_PTR(int *, state[2]);
    int *actor = OV_PTR(int *, state[1]);

    state[4] = !ai_ctrl[36];
    if (OV_S8_AT(ai_ctrl, 100) == 5) {
        state[3] = 0;
        StageEvent_StartTrack(actor, 0, 2, DF_FX_ONE, 0);
    } else {
        state[3] = 4;
        StageEvent_StartTrack(actor, 0, 12, DF_FX_ONE, 0);
    }
    if (state[4] == 1)
        actor[101] = 1;
}
