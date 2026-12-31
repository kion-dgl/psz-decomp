// FUN_overlay_20__0219d1d4 - readable. matched: src/ov020/FUN_overlay_20__0219d1d4.c
/* Sweep Reyburn's breath arc across target yaw limits while advancing breath animations. */
#define OV_SELF_0219D1D4
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_SweepBreathUpdate(BossReyburnSweepBreathState *self) {
    BossReyburnActorPos *actor = self->actor;
    void *owner = self->owner;
    switch (self->phase) {
    case 0:
        if (self->q1 > 0) {
            self->timer = g_BossReyburn_ZeroFx;
            self->start = g_BossReyburn_SweepBreathParams[3];
            self->end = g_BossReyburn_SweepBreathParams[2];
            self->duration = self->end - self->start;
            self->elapsed = g_BossReyburn_ZeroFx;
            self->speed = 0;
            StageEvent_StartTrack(actor, 0, 16, 0x1000, 10);
            self->phase = 1;
            self->q1--;
        } else if (self->q2 > 0) {
            self->timer = g_BossReyburn_ZeroFx;
            self->start = g_BossReyburn_SweepBreathParams[1];
            self->end = g_BossReyburn_SweepBreathParams[0];
            self->duration = self->end - self->start;
            self->elapsed = g_BossReyburn_ZeroFx;
            self->speed = 364;
            StageEvent_StartTrack(actor, 0, 17, 0x1000, 10);
            StageEventCtrl_SetTrackParam(actor, 0, 0x1800);
            self->phase = 1;
            self->q2--;
        } else {
            StageEvent_StartTrack(actor, 0, 4, 0x1000, 0);
            StageStateMachine_QueueDefault(owner);
        }
        break;
    case 1:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            self->phase = 0;
            break;
        }
        {
            BossReyburnVec3 target;
            BossReyburnVec3 direction;
            unsigned short desired;
            unsigned short difference;
            unsigned short step;
            int delta = G8EnemyActor_GetSpeed(actor);
            if (((self->start <= self->timer) ? 1 : 0) && ((self->timer < self->end) ? 1 : 0)) {
                if (G10_ActorGetWorldPos(OV_S32(self->target_obj), &target)) {
                    BossReyburnVec3 *actorpos = &actor->pos;
                    unsigned short yaw = actor->yaw;
                    int positive, phase;
                    int dz = target.z - actorpos->z;
                    int dy = target.y - actorpos->y;
                    int dx = target.x - actor->pos.x;
                    direction.x = dx;
                    direction.y = dy;
                    direction.z = dz;
                    direction.y = 0;
                    if (direction.x || direction.y || direction.z)
                        StageVec3_NormalizeHw(&direction, &direction);
                    desired = FX_AcosIdx(direction.z);
                    if (direction.x < 0) desired = (unsigned short)(0x10000 - desired);
                    difference = (unsigned short)(desired - yaw);
                    positive = 1;
                    if (difference >= 0x8000) {
                        difference = (unsigned short)(0x10000 - difference);
                        positive = 0;
                    }
                    step = (unsigned short)(((long long)self->speed * delta + 2048) >> 12);
                    phase = ((self->elapsed >> 12) << 15) / (self->duration >> 12);
                    step = (unsigned short)(((long long)step * g_BossReyburn_SinCosTable[(phase >> 4) * 2] + 2048) >> 12);
                    if (step > difference)
                        yaw = desired;
                    else if (positive)
                        yaw += step;
                    else
                        yaw -= step;
                    actor->yaw = yaw;
                }
                self->elapsed += delta;
            }
            self->timer += delta;
        }
        break;
    }
}

#ifdef __cplusplus
}
#endif
