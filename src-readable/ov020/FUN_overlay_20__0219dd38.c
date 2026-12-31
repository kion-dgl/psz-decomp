// FUN_overlay_20__0219dd38 - readable. matched: src/ov020/FUN_overlay_20__0219dd38.c
/* Steer and walk toward the target player while checking floor validity. */
#define OV_SELF_0219DD38
#include "psz_ov020.h"

void BossReyburn_WalkStalkUpdate(BossReyburnWalkState *self) {
    BossReyburnActorPos *actor = self->actor;
    BossReyburnVec3 target;
    if (!G10_ActorGetWorldPos(*OV_PTR(int *, (self->host + 192)), &target)) return;
    {
        BossReyburnVec3 *actorpos = &actor->pos;
        int delta = G8EnemyActor_GetSpeed(actor);
        unsigned short yaw = actor->yaw;
        BossReyburnVec3 direction;
        unsigned short desired, turn, difference, threshold;
        int positive;
        BossReyburnVec3 probe;
        BossReyburnVec3 velocity;
        BossReyburnVec3 position;
        int speed;
        int index;

        vec3_set(&direction, target.x - actor->pos.x, target.y - actorpos->y, target.z - actorpos->z);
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
        turn = (unsigned short)(((long long)delta * 91 + 2048) >> 12);
        if (!(g_BossReyburn_WalkInitGuard & 1)) {
            g_BossReyburn_WalkParams[4] = 0x7800;
            g_BossReyburn_WalkInitGuard |= 1;
        }
        index = (yaw >> 4) * 2;
        probe.x = g_BossReyburn_SinCosTable[index];
        probe.y = 0;
        probe.z = g_BossReyburn_SinCosTable[index + 1];
        CurveSpline_ScaleVec3InPlace(&probe, &g_BossReyburn_WalkProbeDistFx);
        probe.x += actorpos->x;
        probe.y += actorpos->y;
        probe.z += actorpos->z;
        if (!G10_FloorCheckValid(&probe, 0x100))
            turn = (unsigned short)(turn * 3);
        threshold = (unsigned short)(((long long)delta * 0x38e + 2048) >> 12);
        if (difference < threshold)
            turn = (unsigned short)((int)((unsigned)turn * difference) / 0x38e);
        if (positive)
            yaw += turn;
        else
            yaw -= turn;
        actor->yaw = yaw;
        index = (yaw >> 4) * 2;
        velocity.x = g_BossReyburn_SinCosTable[index];
        velocity.y = 0;
        velocity.z = g_BossReyburn_SinCosTable[index + 1];
        Fx32_MulToDst(&speed, &g_BossReyburn_WalkProbeDistFx - 4, &delta);
        CurveSpline_ScaleVec3InPlace(&velocity, &speed);
        {
            BossReyburnVec3 *p = &actor->pos;
            vec3_set(&position, actor->pos.x + velocity.x, p->y + velocity.y, p->z + velocity.z);
        }
        G8EnemyActor_SetPos(actor, &position);
    }
}
