// FUN_overlay_20__02198398 - readable. matched: src/ov020/FUN_overlay_20__02198398.c
/* Apply radial wind knockback impulses to nearby active party members while active. */
#define OV_SELF_02198398
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_UpdateWindPushback(unsigned char *actor) {
    if (StageEvent_TestTrackBit(actor, 0, 1)) {
        StageEvent_ClearTrackBit(actor, 0, 1);
        *OV_PTR(int *, (actor + 232)) = g_BossReyburn_ActorParams[3];
    }
    int active = OV_BOOL_TEST(*OV_PTR(int *, (actor + 232)) > g_BossReyburn_ZeroFx);
    if (active) {
        const BossReyburnVec3 *origin;
        BossReyburnPushTarget *target;
        int dt;
        dt = G8EnemyActor_GetSpeed(actor);
        origin = (const BossReyburnVec3 *)actor;
        origin = (const BossReyburnVec3 *)(actor + 56);
        for (int i = 0; i <= 3; i++) {
            int state = PartyMgr_GetMemberState(i);
            if (state == 1 || state == 3) {
                target = OV_PTR(BossReyburnPushTarget *, ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossReyburn_FieldActorMgr, i)));
                if (target) {
                    const BossReyburnVec3 *p = &target->pos;
                    BossReyburnVec3 pos;
                    BossReyburnVec3 diff;
                    pos.x = p->x;
                    pos.y = p->y;
                    pos.z = p->z;
                    G10_Vec3Sub(&diff, &pos, origin);
                    int distance = VecFx32_LengthV5(&diff);
                    int far = OV_BOOL_TEST(distance > g_BossReyburn_ActorParams[2]);
                    if (!far) {
                        int ratio;
                        Fx32_DivPtr(&ratio, &distance, &g_BossReyburn_WindMaxDistFx);
                        unsigned short index = (unsigned short)(((long long)ratio * 0x4000 + 2048) >> 12);
                        int scale = g_BossReyburn_SinCosTable[(index >> 4) * 2 + 1];
                        G8Vec3_NormalizeInPlace(&diff);
                        diff.x = (int)(((long long)diff.x * scale + 2048) >> 12);
                        diff.y = (int)(((long long)diff.y * scale + 2048) >> 12);
                        diff.z = (int)(((long long)diff.z * scale + 2048) >> 12);
                        target->ApplyPush(&diff);
                    }
                }
            }
        }
        *OV_PTR(int *, (actor + 232)) -= dt;
    }
}

#ifdef __cplusplus
}
#endif
