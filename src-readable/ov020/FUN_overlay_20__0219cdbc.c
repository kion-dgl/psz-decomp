// FUN_overlay_20__0219cdbc - readable. matched: src/ov020/FUN_overlay_20__0219cdbc.c
/* Decelerate into ground touchdown, play landing animations, and complete the state. */
#define OV_SELF_0219CDBC
#include "psz_ov020.h"

void BossReyburn_LandingUpdateTouchdown(int *self) {
    char *owner = OV_CPTR(self[1]);
    BossReyburnVec3 record, position;
    int delta, velocity, negative, limit;
    delta = G8EnemyActor_GetSpeed(owner);
    self[4] = OV_U32(self[4]) + OV_U32(OV020_VOL_S32_AT(g_BossReyburn_LandingParams, 0));
    if OV020_ENUM_RAW(self[4] > OV020_VOL_S32_AT(g_BossReyburn_LandingParams, 1)) self[4] = OV020_VOL_S32_AT(g_BossReyburn_LandingParams, 1);
    record = *OV020_PTR_VEC3(BossReyburn_FlightGetVelocityPtr(owner));
    negative = 0u - OV_U32(self[4]);
    Fx32_MulToDst(&velocity, &negative, &delta);
    record.y = velocity;
    BossReyburn_FlightSetVelocity(owner, &record);
    position = *(BossReyburnVec3 *)(owner + 56);
    limit = (int)((0u - OV_U32(record.y)) * 40u);
    if (self[5] == 0 && OV020_ENUM_RAW(position.y < limit)) {
        StageEvent_StartTrack(owner, 0, 8, 4096, 10);
        self[5] = 1;
    }
    if OV020_ENUM_RAW(position.y <= g_BossReyburn_ZeroFx) position.y = g_BossReyburn_ZeroFx;
    *(BossReyburnVec3 *)(owner + 56) = position;
    if (StageEvent_IsTrackEmpty(owner, 0)) {
        BossReyburn_FlightResetState(owner);
        OV_U32_AT(owner, 236) &= ~16u;
        StageEvent_StartTrack(owner, 0, 4, 4096, 10);
        StageStateMachine_QueueDefault(OV_VPTR(self[2]));
    }
}
