// FUN_overlay_20__0219aad4 - readable. matched: src/ov020/FUN_overlay_20__0219aad4.c
/* Clear active flight spline, start airborne fall animation, and initialize fall velocity. */
#define OV_SELF_0219AAD4
#include "psz_ov020.h"

void BossReyburn_DeathBeginAirFall(int *state_words)
{
    void *owner_actor = OV_VPTR(state_words[1]);
    BossReyburn_FlightClearSplinePath(owner_actor);
    BossReyburn_FlightSetAutoYaw(owner_actor, 1);
    BossReyburn_FlightSetAutoPitch(owner_actor, 1);
    BossReyburn_SetAirborneFlag(owner_actor, 1);
    *OV020_PTR_VEC3(state_words + 5) = *OV020_PTR_VEC3(BossReyburn_FlightGetVelocityPtr(owner_actor));
    StageEvent_StartTrack(owner_actor, 0, 18, 4096, 0);
    state_words[4] = 0;
}
