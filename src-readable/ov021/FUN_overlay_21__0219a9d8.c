// FUN_overlay_21__0219a9d8 - readable. matched: src/ov021/FUN_overlay_21__0219a9d8.c
/* Return whether any active living player falls inside the boss attack cone query. */
#define OV_SELF_0219A9D8
#include "psz_ov021.h"


int BossOctoDiablo_AiHasLivingPlayerInCone(char *self) {
    char *owner = OV_PTR_AT(char *, self, 4); int found = 0; BossOctoVec3 origin = OV021_VEC_AT(owner, 0x38); unsigned short angle = OV_U16_AT(owner, 0x108); int best = -1; BossOctoTargetQuery query; int i; unsigned short bestValue;
    query.target_id = -1;
    query.min_range = 0;
    query.max_range = 0;
    query.origin = g_BossOctoDiablo_ZeroVec;
    query.yaw = 0;
    query.half_angle = 0;
    query.flags = 0;
    query.origin = origin;
    query.yaw = angle;
    query.half_angle = 16384;
    query.flags |= 4;
    query.flags |= 1;
    query.max_range = 3686400;
    query.min_range = 0;
    query.flags |= 2;
    bestValue = 0;
    for (i = 0; i <= 3; i++) {
        char *player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, i));
        if (player && !BattlePartyActor_IsDead(player) && PlayerActor_IsActive(player)) {
            query.target_id = i;
            if (TargetQuery_TestRangeCone(&query)) {
                unsigned short value = OV_U16_AT(player, 0x14e);
                if (best == -1 || value < bestValue) {
                    bestValue = value;
                    best = i;
                    found = 1;
                }
            }
        }
    }
    OV_S32_AT(self, 0x8c) = best;
    return found;
}
