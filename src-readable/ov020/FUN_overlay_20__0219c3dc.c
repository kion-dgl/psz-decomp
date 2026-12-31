// FUN_overlay_20__0219c3dc - readable. matched: src/ov020/FUN_overlay_20__0219c3dc.c
/* Initialize aerial flyby pass counters, flight speed, and opening flyby spline. */
#define OV_SELF_0219C3DC
#include "psz_ov020.h"

void BossReyburn_AerialFlybyEnter(int *state_words)
{
    int *owner_actor = OV_PTR(int *, state_words[1]);
    owner_actor[59] |= 16;
    state_words[16] = 5;
    *OV020_PTR_VEC3(state_words + 13) = *OV020_PTR_VEC3(owner_actor + 14);
    state_words[17] = 0;
    state_words[18] = 30;
    StageEvent_StartTrack(owner_actor, 0, 22, 4096, 0);
    state_words[5] = 3072;
    state_words[6] = 102;
    BossReyburn_FlightSetTargetSpeed(owner_actor, state_words[5]);
    BossReyburn_FlightSetAccel(owner_actor, state_words[6]);
    *OV020_PTR_VEC3(state_words + 7) = g_BossReyburn_ZeroVec3;
    state_words[10] = g_BossReyburn_ZeroFx;
    state_words[11] = g_BossReyburn_FlybyParams[2];
    state_words[12] = g_BossReyburn_FlybyParams[1];
    state_words[3] = g_BossReyburn_InvalidHandleA;
    state_words[4] = g_BossReyburn_InvalidHandleB;
    BossReyburn_AerialFlybyBuildEntry(state_words);
}
