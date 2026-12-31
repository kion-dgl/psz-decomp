// FUN_overlay_19__0219c420 - readable. matched: src/ov019/FUN_overlay_19__0219c420.c
/* Enter Dark Falz's aerial swoop state: start animation 3, record base height, and clamp the turn-table variant index. */
#define OV_SELF_0219C420
#include "psz_ov019.h"

void BossDarkFalz_AerialSwoopEnter(int *state)
{
    int *actor = OV_PTR(int *, state[1]);
    signed char *ai_ctrl = OV_PTR(signed char *, state[2]);

    StageEvent_StartTrack(actor, 0, 3, DF_FX_ONE, 0);
    state[3] = actor[15];
    state[4] = *(g_BossDarkFalz_SwoopTuning + 5);
    state[5] = *g_BossDarkFalz_ZeroFxData;
    OV_S16_AT(state, 24) = 0;
    state[7] = 0;
    state[8] = ai_ctrl[102];
    if (state[8] < 0 || state[8] >= 5)
        state[8] = 0;
}
