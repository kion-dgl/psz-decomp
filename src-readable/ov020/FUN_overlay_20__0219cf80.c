// FUN_overlay_20__0219cf80 - readable. matched: src/ov020/FUN_overlay_20__0219cf80.c
/* Emit aimed fireballs from the head joint across breath phases, then finish. */
#define OV_SELF_0219CF80
#include "psz_ov020.h"

void BossReyburn_FireBreathUpdate(char *self) {
    char *actor = *OV_PTR(char **, (self + 4));
    switch (*OV_PTR(int *, (self + 12))) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor, 0)) {
            StageEvent_StartTrack(actor, 0, 0xb, 0x1000, 0);
            *OV_PTR(int *, (self + 12)) = 1;
        }
        break;
    case 1:
        *OV_PTR(int *, (self + 16)) -= 1;
        if (*OV_PTR(int *, (self + 16)) < 0) {
            StageEvent_StartTrack(actor, 0, 0xc, 0x1000, 0);
            *OV_PTR(int *, (self + 12)) = 2;
        }
        break;
    case 2: {
        unsigned b = (*OV_PTR(ov_u32 *, (actor + 236)) & 2) != 0;
        if (b) {
            *OV_PTR(int *, (self + 24)) -= 1;
            if (*OV_PTR(int *, (self + 24)) < 0) {
                BossReyburnMtx43T mtx;
                BossReyburnVec3 pos;
                ov_u16 yaw = *OV_PTR(ov_u16 *, (actor + 68));
                int p24;
                char *fx;
                G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 0xb, &mtx, 0);
                vec3_set(&pos, mtx.tx, mtx.ty, mtx.tz);
                p24 = *OV_PTR(int *, (self + 36));
                if (*OV_PTR(int *, (self + 28))) {
                    BossReyburn_FireballSpawnAimed(actor, &pos, yaw, p24, 1);
                    *OV_PTR(int *, (self + 32)) = 4;
                } else {
                    BossReyburn_FireballSpawnAimed(actor, &pos, yaw, p24, 0);
                    BossReyburn_FireballSpawnAimed(actor, &pos, OV_U16((yaw + 3640)), p24, 0);
                    BossReyburn_FireballSpawnAimed(actor, &pos, OV_U16((yaw - 0xe38)), p24, 0);
                }
                fx = HandleTable_ResolveObject(actor, FieldPropMgr_SpawnActor(actor, 5, 0, 0));
                if (fx) {
                    *(BossReyburnVec3 *)(fx + 92) = pos;
                    *OV_PTR(ov_u32 *, (fx + 228)) |= 0x10000;
                }
                *OV_PTR(int *, (self + 20)) -= 1;
                if (*OV_PTR(int *, (self + 20)) <= 0)
                    *OV_PTR(int *, (self + 12)) = 3;
                else
                    *OV_PTR(int *, (self + 24)) = AT1_FX_Div(0x8000, G8EnemyActor_GetSpeed(actor)) >> 12;
            }
        }
        break;
    }
    case 3:
        if (StageEvent_IsTrackEmpty(actor, 0))
            StageStateMachine_QueueDefault(*OV_PTR(void **, (self + 8)));
        break;
    }
    if (*OV_PTR(int *, (self + 32)) > 0) {
        BossReyburnVec3 next;
        BossReyburnVec3 *cur;
        int idx;
        ov_s64 step;
        int s, c;
        idx = (*OV_PTR(ov_u16 *, (actor + 68)) >> 4) << 1;
        step = (*OV_PTR(int *, (self + 32)) * 0x266) / 4;
        cur = (BossReyburnVec3 *)(actor + 56);
        s = -g_BossReyburn_SinCosTable[idx];
        c = -g_BossReyburn_SinCosTable[idx + 1];
        vec3_set(&next, cur->x + (int)((OV_S64(s) * step + 2048) >> 12), cur->y, cur->z + (int)((OV_S64(c) * step + 2048) >> 12));
        G8EnemyActor_SetPos(actor, &next);
        *OV_PTR(int *, (self + 32)) -= 1;
    }
}
