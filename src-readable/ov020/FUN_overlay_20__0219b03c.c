// FUN_overlay_20__0219b03c - readable. matched: src/ov020/FUN_overlay_20__0219b03c.c
/* Start the high-altitude climb-out animation and seed upward flight velocity. */
#define OV_SELF_0219B03C
#include "psz_ov020.h"

void BossReyburn_TakeoffBeginClimbOut(int *state_words)
{
    void *owner_actor = OV_VPTR(state_words[1]);
    *OV020_PTR_VEC3(state_words + 6) = *OV020_PTR_VEC3(BossReyburn_FlightGetVelocityPtr(owner_actor));
    state_words[9] = g_BossReyburn_ZeroFx;
    OV_S16_AT(state_words, 40) = 0;
    OV_S16_AT(state_words, 42) = 0;
    StageEvent_StartTrack(owner_actor, 0, 20, 4096, 10);
    BossReyburn_FlightSetAutoPitch(owner_actor, 0);
    BossReyburn_SetAirborneFlag(owner_actor, 0);
}
