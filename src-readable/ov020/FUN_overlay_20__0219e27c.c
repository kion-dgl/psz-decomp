// FUN_overlay_20__0219e27c - readable. matched: src/ov020/FUN_overlay_20__0219e27c.c
/* Fire airborne fireball volleys from the head joint and spawn barrage effects. */
#define OV_SELF_0219E27C
#include "psz_ov020.h"

void BossReyburn_AerialBarrageUpdate(BossReyburnBarrageState *self) {
    unsigned char *actor = self->actor;
    void *owner = self->owner;

    switch (self->phase) {
    case 0: {
        int b = OV_BOOL_TEST(*OV_PTR(unsigned int *, (actor + 236)) & 2);
        if (OV020_IS_NONZERO(b)) {
            BossReyburnMtx43Vec mtx;
            BossReyburnVec3 pos;
            BossReyburnVec3 dir;
            int spd;
            unsigned char *obj;

            G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 0xb, &mtx, 0);
            pos.x = mtx.t.x;
            pos.y = mtx.t.y;
            pos.z = mtx.t.z;
            dir.x = g_BossReyburn_ZeroVec3.x - pos.x;
            dir.y = g_BossReyburn_ZeroVec3.y - pos.y;
            dir.z = g_BossReyburn_ZeroVec3.z - pos.z;
            if (OV020_IS_NONZERO(dir.x) || OV020_IS_NONZERO(dir.y) || OV020_IS_NONZERO(dir.z))
                StageVec3_NormalizeHw(&dir, &dir);
            if ((g_BossReyburn_BarrageInitGuard & 1) == 0) {
                g_BossReyburn_BarrageSpeedFx = 0x1400;
                g_BossReyburn_BarrageInitGuard |= 1;
            }
            spd = g_BossReyburn_BarrageSpeedFx;
            dir.x = OV020_FX_MUL_ROUND(dir.x, spd);
            dir.y = OV020_FX_MUL_ROUND(dir.y, spd);
            dir.z = OV020_FX_MUL_ROUND(dir.z, spd);
            BossReyburn_FireballSpawnDirected(actor, &pos, &dir, self->shot_timer);
            obj = HandleTable_ResolveObject(actor, FieldPropMgr_SpawnActor(actor, 5, 0, 0));
            if (OV020_IS_NONZERO(obj)) {
                *(BossReyburnVec3 *)(obj + 92) = pos;
                *OV_PTR(unsigned int *, (obj + 228)) |= 0x10000;
            }
            self->phase = 1;
        }
        break;
    }
    case 1:
        if (self->shot_idx == 0 && BossReyburn_FireballPoolHasActive(actor) == 0) {
            BossReyburn_MeteorCtrlLaunch(actor, G8NetMode_GetLocalSlot(g_BossReyburn_GameConfig));
            self->shot_idx = 1;
        }
        if (OV020_IS_NONZERO(StageEvent_IsTrackEmpty(actor, 0)))
            StageEvent_StartTrack(actor, 0, 0x12, 0x1000, 10);
        if (StageEventCtrl_GetTrackId(actor, 0) == 0x12 && OV020_IS_NONZERO(self->shot_idx)) {
            self->burst_limit++;
            if (self->burst_limit > 10)
                StageStateMachine_QueueDefault(owner);
        }
        break;
    }
}
