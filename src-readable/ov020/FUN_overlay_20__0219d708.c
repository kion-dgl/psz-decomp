// FUN_overlay_20__0219d708 - readable. matched: src/ov020/FUN_overlay_20__0219d708.c
/* Charge toward the target while testing range cone and braking into melee finish. */
#define OV_SELF_0219D708
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_RushChargeUpdate(void *self)
{
    BossReyburnRangeQueryCpp query;
    BossReyburnVec3Union targetpos, direction;
    int strength, weighted, remaining;
    void *actor = OV_VPTR_AT(self, 4);

    switch (OV_S32_AT(self, 0xc)) {
    case 0: {
        unsigned short yaw = OV_U16_AT(actor, 0x44);
        unsigned short desired = OV_U16_AT(self, 0x10);
        int positive = 1;
        unsigned short difference = (unsigned short)(desired - yaw);
        int delta;
        unsigned short step;
        if (difference >= 0x8000) {
            difference = (unsigned short)(65536 - difference);
            positive = 0;
        }
        delta = G8EnemyActor_GetSpeed(actor);
        step = (unsigned short)(((long long)delta * 182 + 2048) >> 12);
        if (difference < step) {
            yaw = OV_U16_AT(self, 0x10);
            StageEvent_StartTrack(actor, 0, 13, 0x1000, 10);
            OV_S32_AT(self, 0xc) = 1;
        } else if (positive)
            yaw += step;
        else
            yaw -= step;
        OV_U16_AT(actor, 0x44) = yaw;
        break;
    }
    case 1: {
        int delta = G8EnemyActor_GetSpeed(actor);
        OV_S32_AT(self, 0x14) += delta;
        int done = OV_BOOL_TEST(OV_S32_AT(self, 0x14) > OV_S32_AT(self, 0x18));
        if (done) {
            StageStateMachine_QueueDefault(OV_VPTR_AT(self, 8));
            break;
        }
        const BossReyburnVec3Union *actorPos = (const BossReyburnVec3Union *)actor;
        actorPos = (const BossReyburnVec3Union *)(OV_CPTR(actor) + 56);
        unsigned short yaw = OV_U16_AT(actor, 0x44);
        BossReyburnRushTarget *target;
        for (int i = 0; i <= 3; i++) {
            target = OV_PTR(BossReyburnRushTarget *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossReyburn_FieldActorMgr, i)));
            if (!target) continue;
            int ok1 = OV_BOOL_TEST(target->v10() == 1);
            if (!ok1) {
                int ok3 = OV_BOOL_TEST(target->v10() == 3);
                if (!ok3) continue;
            }
            query.target_id = -1;
            query.min_dist_sq = 0;
            query.max_dist_sq = 0;
            query.pos = OV020_ZERO_VEC3_UNION;
            query.yaw = 0;
            query.half_angle = 0;
            query.flags = 0;
            query.pos = *actorPos;
            query.yaw = (unsigned short)yaw;
            query.half_angle = 0x1aaa;
            query.flags |= 4;
            query.min_dist_sq = OV020_FX_MUL_ROUND(g_BossReyburn_RushChargeParams[3], g_BossReyburn_RushChargeParams[3]);
            query.flags |= 1;
            query.max_dist_sq = OV020_FX_MUL_ROUND(g_BossReyburn_RushChargeParams[2], g_BossReyburn_RushChargeParams[2]);
            query.target_id = i;
            query.flags |= 2;
            if (!TargetQuery_TestRangeCone(&query)) continue;
            const BossReyburnVec3Union *tp = &target->pos;
            targetpos.x = tp->x;
            targetpos.y = tp->y;
            targetpos.z = tp->z;
            G10_Vec3Sub(&direction, &targetpos, actorPos);
            int distance = VecFx32_LengthV5(&direction);
            direction.y = 0;
            G8Vec3_NormalizeInPlace(&direction);
            remaining = g_BossReyburn_RushChargeParams[2] - distance;
            Fx32_MulToDst(&weighted, &g_BossReyburn_RushAccelScaleFx, &remaining);
            Fx32_DivPtr(&strength, &weighted, &g_BossReyburn_RushDecelRangeFx);
            int cap = OV_BOOL_TEST(strength > OV020_VOL_S32_AT(g_BossReyburn_RushChargeParams, 0));
            if (cap) strength = OV020_VOL_S32_AT(g_BossReyburn_RushChargeParams, 0);
            direction.x = OV020_FX_MUL_ROUND(direction.x, strength);
            direction.y = OV020_FX_MUL_ROUND(direction.y, strength);
            direction.z = OV020_FX_MUL_ROUND(direction.z, strength);
            target->ApplyChargeHit(&direction);
        }
        break;
    }
    }
}

#ifdef __cplusplus
}
#endif
