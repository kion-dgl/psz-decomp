// FUN_overlay_20__0219a054 - readable. matched: src/ov020/FUN_overlay_20__0219a054.c
/* Re-evaluate the best target party member when invalid or target timer expires. */
#define OV_SELF_0219A054
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_AiUpdateTarget(int *ai_host)
{
    if (GameConfig_IsLocalPlayerContext(g_BossReyburn_GameConfig)) {
        if (!G8Party_GetSlotActor(ai_host[48]) || OV_BOOL_TEST(ai_host[46] <= g_BossReyburn_ZeroFx)) {
            void *owner_actor = OV_VPTR(ai_host[1]);
            int best_idx = EnemyAI_SelectBestTarget(owner_actor);
            if (best_idx != -1) {
                BossReyburn_SendTargetPacket(owner_actor, best_idx);
                ai_host[46] = OV020_AI_TIMER_CFG.target_refresh_fx;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
