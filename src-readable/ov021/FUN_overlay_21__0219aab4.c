// FUN_overlay_21__0219aab4 - readable. matched: src/ov021/FUN_overlay_21__0219aab4.c
/* Return the party slot index of the living player with the highest accumulated aggro. */
#define OV_SELF_0219AAB4
#include "psz_ov021.h"

int BossOctoDiablo_AiPickTopAggroPlayer(unsigned int *p) {
    int result = 0, i;
    unsigned int best = p[36];
    void *entity;
    for (i = 1; i < 4; i++) {
        if (p[36 + i] > best) {
            entity = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, i));
            if (entity && !BattlePartyActor_IsDead(entity)) {
                best = p[36 + i];
                result = i;
            }
        }
    }
    return result;
}
