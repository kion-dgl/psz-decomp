// FUN_overlay_20__0219b4fc - readable. matched: src/ov020/FUN_overlay_20__0219b4fc.c
/* Compute remaining plunge time from altitude and current descent speed. */
#define OV_SELF_0219B4FC
#include "psz_ov020.h"

void BossReyburn_SwoopDiveCalcImpactTime(int *state_words)
{
    int *owner_actor = OV_PTR(int *, state_words[1]);
    int *host_words = OV_PTR(int *, state_words[2]);
    BossReyburnDiveFrame frame;
    frame.delta = G8EnemyActor_GetSpeed(owner_actor);
    frame.length = VecFx32_LengthV5(BossReyburn_FlightGetVelocityPtr(owner_actor));
    Fx32_DivPtr(&frame.scaled, &frame.length, &frame.delta);
    state_words[7] = state_words[6] = frame.scaled;
    state_words[8] = host_words[13];
    *OV020_PTR_VEC3(state_words + 11) = g_BossReyburn_ZeroVec3;
    state_words[10] = g_BossReyburn_ZeroFx;
    state_words[9] = OV020_FX_MUL_ROUND(OV_S16_AT(owner_actor, 24), 205);
    host_words[41] = 0;
    state_words[5] = 0;
}
