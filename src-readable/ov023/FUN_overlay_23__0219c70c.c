// FUN_overlay_23__0219c70c - readable. matched: src/ov023/FUN_overlay_23__0219c70c.c
/* Update Mother glide-combo timers, retargeting, and state exit. */
#define OV_SELF_0219C70C
#include "psz_ov023.h"

void EnemyTower_MotherGlideTickTimer(char *state_obj)
{
    int frame_dt = G8EnemyActor_GetSpeed(OV_VPTR_AT(state_obj, 4));
    char *ai_host = OV023_CHAR_PTR_AT(state_obj, 8);
    int is_ready;

    if (EnemyTower_MotherHasPendingStance(ai_host))
        OV_S32_AT(state_obj, 44) = 1;

    if (OV_S32_AT(state_obj, 44)) {
        OV_S32_AT(state_obj, 64) = g_EnemyTower_ZeroFx;
        OV_S32_AT(state_obj, 88) = g_EnemyTower_ZeroFx;
        OV_S32_AT(state_obj, 36) -= frame_dt;
        is_ready = !(OV_S32_AT(state_obj, 36) >= g_EnemyTower_ZeroFx);
        if (OV023_IS_NZ(is_ready) && OV_S32_AT(state_obj, 48) == 0)
            StageStateMachine_QueueDefault(ai_host);
    } else {
        OV_S32_AT(state_obj, 24) += frame_dt;
        if (OV_S32_AT(state_obj, 76) == 0
            || OV023_IS_NZ(is_ready = !(OV_S32_AT(state_obj, 24) < OV_S32_AT(state_obj, 28)))) {
            int rand_dist;
            int rand_accel;

            G10_ActorGetWorldPos(OV_S32_AT(ai_host, 100), state_obj + 12);
            SaveUtil_RandInRange(&rand_dist, &g_EnemyTower_MotherGlideDistMax, &g_EnemyTower_MotherGlideDistMin);
            OV_S32_AT(state_obj, 52) = rand_dist;
            SaveUtil_RandInRange(&rand_accel, &g_EnemyTower_MotherGlideAccel1, &g_EnemyTower_MotherGlideAccel0);
            OV_S32_AT(state_obj, 64) = rand_accel;
            OV_S32_AT(state_obj, 76) = (FieldRand_Mod(2) == 0) ? 1 : 2;
            if (OV_U32(FieldRand_Mod(100)) < 75u) {
                int fast_spd;
                int fast_dur;
                SaveUtil_RandInRange(&fast_spd, &g_EnemyTower_MotherGlideSpeed3, &g_EnemyTower_MotherGlideSpeed2);
                OV_S32_AT(state_obj, 88) = fast_spd;
                SaveUtil_RandInRange(&fast_dur, &g_EnemyTower_MotherGlideTimer5, &g_EnemyTower_MotherGlideTimer4);
                OV_S32_AT(state_obj, 28) = fast_dur;
            } else {
                int slow_spd;
                int slow_dur;
                SaveUtil_RandInRange(&slow_spd, &g_EnemyTower_MotherGlideSpeed1, &g_EnemyTower_MotherGlideSpeed0);
                OV_S32_AT(state_obj, 88) = slow_spd;
                SaveUtil_RandInRange(&slow_dur, &g_EnemyTower_MotherGlideTimer3, &g_EnemyTower_MotherGlideTimer2);
                OV_S32_AT(state_obj, 28) = slow_dur;
            }
            OV_S32_AT(state_obj, 24) = g_EnemyTower_ZeroFx;
        }

        OV_S32_AT(state_obj, 32) -= frame_dt;
        is_ready = !(OV_S32_AT(state_obj, 32) > g_EnemyTower_ZeroFx);
        if (OV023_IS_NZ(is_ready)) {
            int next_cd;
            EnemyTower_MotherGlideStartSwing(state_obj);
            SaveUtil_RandInRange(&next_cd, &g_EnemyTower_MotherGlideTimer1, &g_EnemyTower_MotherGlideTimer0);
            OV_S32_AT(state_obj, 32) = next_cd;
        }
    }
}
