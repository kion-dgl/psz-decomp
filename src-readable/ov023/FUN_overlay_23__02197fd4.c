// FUN_overlay_23__02197fd4 - readable. matched: src/ov023/FUN_overlay_23__02197fd4.c
/* Dispatch Rappy hit-drop reward events and footstep/damage cues. */
#define OV_SELF_02197FD4
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyDispatchReward(char *actor_obj, const signed char *pkt_data, const int *sender_id)
{
    unsigned char *local_player;
    int hit_kind, hit_action, local_slot;

    if (!OV_S32_AT(actor_obj, 212))
        return;
    local_player = g_EnemyTower_LocalPlayerPtr;
    if (!local_player)
        return;
    if (local_player[122] < 100) {
        int reward_val = OV_S16(OV_S32_AT(actor_obj, 216));
        OV_PTR(EnemyTowerRewardPlayer *, local_player)->reward(reward_val);
        G9Enemy_ShowDamageNumber(actor_obj, reward_val, 8, 0);
    } else
        G9Enemy_ShowDamageNumber(actor_obj, 0, 6, 0);
    OV_S32_AT(actor_obj, 216) = OV_S32_AT(actor_obj, 216) / 2;
    hit_kind = pkt_data[19];
    hit_action = pkt_data[20];
    local_slot = G8NetMode_GetLocalSlot(g_EnemyTower_GameConfig);
    Actor_SpawnFootstepEffect(actor_obj, 0, hit_kind, hit_action, *sender_id == local_slot);
}

#ifdef __cplusplus
}
#endif
