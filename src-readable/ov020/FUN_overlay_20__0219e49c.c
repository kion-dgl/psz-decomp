// FUN_overlay_20__0219e49c - readable. matched: src/ov020/FUN_overlay_20__0219e49c.c
/* Rotate Reyburn in place toward the target actor until within angular tolerance. */
#define OV_SELF_0219E49C
#include "psz_ov020.h"

void BossReyburn_TurnToTargetUpdate(unsigned char *self)
{
    BossReyburnVec3 target_pos, diff;
    unsigned char *actor = *OV_PTR(unsigned char **, (self + 4));
    void *owner = *OV_PTR(void **, (self + 8));
    unsigned short target_angle, step, cur_angle, gap;
    int dt = G8EnemyActor_GetSpeed(actor);
    int dir, idx, done;

    if (OV020_IS_NONZERO(G10_ActorGetWorldPos(*OV_PTR(unsigned int *, (self + 24)), &target_pos))) {
        const BossReyburnVec3 *op = (const BossReyburnVec3 *)(actor + 56);
        int x, y, z;
        cur_angle = *OV_PTR(unsigned short *, (actor + 68));
        z = target_pos.z - op->z;
        y = target_pos.y - op->y;
        x = target_pos.x - op->x;
        diff.x = x;
        diff.y = y;
        diff.z = z;
        diff.y = 0;

        if (OV020_IS_NONZERO(diff.x) || OV020_IS_NONZERO(diff.y) || OV020_IS_NONZERO(diff.z))
            StageVec3_NormalizeHw(&diff, &diff);

        target_angle = FX_AcosIdx(diff.z);
        if (diff.x < 0)
            target_angle = (unsigned short)(0x10000 - target_angle);

        dir = 1;
        gap = (unsigned short)(target_angle - cur_angle);
        if (gap >= 0x8000) {
            gap = (unsigned short)(0x10000 - gap);
            dir = 0;
        }

        step = (unsigned short)(((long long)*OV_PTR(unsigned short *, (self + 12)) * dt + 2048) >> 12);
        idx = (((*OV_PTR(int *, (self + 20)) >> 12) << 15) / (*OV_PTR(int *, (self + 16)) >> 12)) >> 4;
        step = (unsigned short)(((long long)step * g_BossReyburn_SinCosTable[idx * 2] + 2048) >> 12);

        if (step > gap) {
            cur_angle = target_angle;
            StageStateMachine_QueueDefault(owner);
        } else if (OV020_IS_NONZERO(dir))
            cur_angle = (unsigned short)(cur_angle + step);
        else
            cur_angle = (unsigned short)(cur_angle - step);

        *OV_PTR(unsigned short *, (actor + 68)) = cur_angle;
    }

    *OV_PTR(int *, (self + 20)) += dt;
    done = !(*OV_PTR(int *, (self + 20)) < *OV_PTR(int *, (self + 16)));
    if (OV020_IS_NONZERO(done))
        StageStateMachine_QueueDefault(owner);
}
