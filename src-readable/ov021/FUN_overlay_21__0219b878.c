// FUN_overlay_21__0219b878 - readable. matched: src/ov021/FUN_overlay_21__0219b878.c
/* Track nearby players and decide when to trigger a tentacle attack state. */
#define OV_SELF_0219B878
#include "psz_ov021.h"


void BossOctoDiablo_TentState02TrackUpdate(void *self)
{
    void *owner = OV_VPTR_AT(self, 8), *actor;
    switch (OV_S32_AT(self, 0x14)) {
    case 0:
        actor = OV_VPTR_AT(self, 4);
        if (OV_S16_AT(actor, 0x18) / 5 < OV_S32_AT(owner, 0x78) && OV_S32_AT(owner, 0x84) == 0) { OV_S32_AT(owner, 0x18) = 12; break; }
        if (OV_S32_AT(owner, 0x1c) == 1) { OV_S32_AT(owner, 0x24) = 1; OV_S32_AT(self, 0x14) = 2; break; }
        if (OV_S32_AT(self, 0x18) == 0) {
            if (OV_U32_AT(self, 0xc) >= OV_U32_AT(self, 0x10)) {
                BossOctoDiablo_TentacleSelectTarget(owner);
                if (OV_S32_AT(owner, 0x7c) != -1) { OV_S32_AT(owner, 0x18) = 6; break; }
                if (OV_U32_AT(self, 0xc) < 90) break;
                if (OV_U16_AT(owner, 0x4c) != OV_U16_AT(owner, 0x4e)) OV_S32_AT(self, 0x14) = 1;
                OV_S32_AT(self, 0xc) = 0;
            }
        } else if (OV_S32_AT(self, 0x18) == 1) {
            if (OV_U32_AT(self, 0xc) >= OV_U32_AT(self, 0x10)) {
                BossOctoVec3 origin = OV021_VEC_AT(actor, 0xfc);
                int yaw = OV_U16_AT(actor, 0x108) + BOSS_OCTO_ANGLE_HALF;
                BossOctoTargetQuery query;
                int target_id;
                BossOctoVec3 targetpos;
                query.target_id = -1;
                query.min_range = 0;
                query.max_range = 0;
                query.origin = g_BossOctoDiablo_ZeroVec;
                query.yaw = 0;
                query.half_angle = 0;
                query.flags = 0;
                query.origin = origin;
                query.yaw = OV_U16(yaw);
                query.half_angle = 0x1000;
                query.flags |= 4;
                query.min_range = 0;
                query.flags |= 1;
                query.max_range = 0x190000;
                query.flags |= 2;
                target_id = PartyMgr_FindNearestMember(&OV021_VEC_AT(actor, 0x38));
                targetpos = g_BossOctoDiablo_ZeroVec;
                if (!G10_ActorGetWorldPos(target_id, &targetpos)) break;
                query.target_id = target_id;
                if (TargetQuery_TestRangeCone(&query)) { OV_S32_AT(owner, 0x18) = 7; break; }
                BossOctoDiablo_TentacleSelectTarget(owner);
                if (OV_S32_AT(owner, 0x7c) != -1) { OV_S32_AT(owner, 0x18) = 8; break; }
                OV_U32_AT(self, 0xc) >>= 1;
            }
        }
        break;
    case 1:
        if (BossOctoDiablo_TentacleStepYawToCenter(owner)) { OV_U16_AT(owner, 0x52) = 0; OV_S32_AT(self, 0x14) = 0; OV_S32_AT(self, 0xc) = 0; }
        break;
    case 2:
        if (OV_S32_AT(owner, 0x24) == 0) { OV_S32_AT(self, 0x14) = 0; OV_S32_AT(self, 0xc) = 0; }
        break;
    }
    ++OV_S32_AT(self, 0xc);
}
