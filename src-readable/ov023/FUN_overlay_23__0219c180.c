// FUN_overlay_23__0219c180 - readable. matched: src/ov023/FUN_overlay_23__0219c180.c
/* Step Mother movement pattern timers and pick follow-up maneuvers. */
#define OV_SELF_0219C180
#include "psz_ov023.h"

void EnemyTower_MotherPatStepMove(void *ai_host)
{
    void *actor_obj = OV_VPTR_AT(ai_host, 4);
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);
    void *move_ctx = OV023_PTR_ADD(ai_host, 140);

    if (OV023_IS_ENUM_TRUE(OV_S32_AT(move_ctx, 60) > g_EnemyTower_ZeroFx))
        OV_S32_AT(move_ctx, 60) -= step_dt;
    if (OV023_IS_ENUM_TRUE(OV_S8_AT(move_ctx, 26) & 1)) {
        switch (OV_S32_AT(move_ctx, 0)) {
        case 0:
            if (OV023_IS_ENUM_TRUE(OV_S32_AT(ai_host, 236) == -1)) {
                EnemyTower_MotherInitActionPair(OV023_PTR_ADD(ai_host, 236), 2);
                OV_S32_AT(move_ctx, 56) = OV_S32_AT(move_ctx, 16);
                OV_S32_AT(move_ctx, 64) = 0;
                OV_S32_AT(move_ctx, 0) = 1;
            }
            break;
        case 1:
            OV_S32_AT(move_ctx, 56) -= step_dt;
            if (OV023_IS_ENUM_TRUE(OV_S32_AT(move_ctx, 56) <= g_EnemyTower_ZeroFx)) {
                if (**OV_PTR(signed char **, OV_VPTR_AT(actor_obj, 20)) == 0x39)
                    EnemyTower_MotherInitActionPair(OV023_PTR_ADD(ai_host, 236), 10);
                else
                    EnemyTower_MotherInitActionPair(OV023_PTR_ADD(ai_host, 236), 9);
                OV_S32_AT(move_ctx, 0) = 2;
            } else if (OV_S32_AT(move_ctx, 64) > OV_S32_AT(move_ctx, 68)) {
                EnemyTower_MotherInitActionPair(OV023_PTR_ADD(ai_host, 236), 1);
                OV_S32_AT(move_ctx, 16) /= 2;
                OV_S32_AT(move_ctx, 0) = 2;
            }
            break;
        case 2:
            if (OV023_IS_ENUM_TRUE(OV_S32_AT(ai_host, 236) == -1)) {
                EnemyTower_MotherInitActionPair(OV023_PTR_ADD(ai_host, 236), 2);
                OV_S32_AT(move_ctx, 56) = OV_S32_AT(move_ctx, 16);
                OV_S32_AT(move_ctx, 0) = 4;
            }
            break;
        case 3:
            break;
        case 4:
            OV_S32_AT(move_ctx, 56) -= step_dt;
            if (OV023_IS_ENUM_TRUE(OV_S32_AT(move_ctx, 56) <= g_EnemyTower_ZeroFx)
                || OV023_IS_ENUM_TRUE(OV_S8_AT(move_ctx, 50) & 1))
                EnemyTower_MotherResetMoveCmd(OV023_PTR_ADD(move_ctx, 4));
            break;
        }
    } else if (OV023_IS_ENUM_TRUE(OV_S8_AT(move_ctx, 50) & 1)) {
        OV_S32_AT(move_ctx, 4) = OV_S32_AT(move_ctx, 28);
        OV_S32_AT(move_ctx, 8) = OV_S32_AT(move_ctx, 32);
        OV_S32_AT(move_ctx, 12) = OV_S32_AT(move_ctx, 36);
        OV_S32_AT(move_ctx, 16) = OV_S32_AT(move_ctx, 40);
        OV_S32_AT(move_ctx, 20) = OV_S32_AT(move_ctx, 44);
        OV_S8_AT(move_ctx, 24) = OV_S8_AT(move_ctx, 48);
        OV_S8_AT(move_ctx, 25) = OV_S8_AT(move_ctx, 49);
        OV_S8_AT(move_ctx, 26) = OV_S8_AT(move_ctx, 50);
        OV_S8_AT(move_ctx, 27) = OV_S8_AT(move_ctx, 51);
        EnemyTower_MotherResetMoveCmd(OV023_PTR_ADD(move_ctx, 28));
        OV_S32_AT(move_ctx, 0) = 0;
        OV_S32_AT(move_ctx, 52) = 0;
        EnemyTower_MotherInitActionPair(OV023_PTR_ADD(ai_host, 236), 8);
    } else if (EnemyTower_MotherIsLocalHost(ai_host)
        && OV_S32_AT(move_ctx, 52) == 0
        && OV023_IS_ENUM_TRUE(OV_S32_AT(move_ctx, 60) <= g_EnemyTower_ZeroFx)) {
        EnemyTower_MotherPickNextMove(ai_host);
        OV_S32_AT(move_ctx, 52) = 1;
    }
    EnemyTower_MotherFindWarpPoint(ai_host);
}
