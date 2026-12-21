// FUN_overlay_23__02198a2c - readable. matched: src/ov023/FUN_overlay_23__02198a2c.c
/* Dispatch Rappy roam sub-phases and check alert cone for players. */
#define OV_SELF_02198A2C
#include "psz_ov023.h"

void EnemyTower_RappyRoamUpdate(char *state_obj)
{
    switch (OV_S32_AT(state_obj, 12)) {
    case 0:
        EnemyTower_RappyRoamTickIdle(state_obj);
        break;
    case 1:
        EnemyTower_RappyRoamTickWalk(state_obj);
        break;
    case 2:
        EnemyTower_RappyRoamTickAlert(state_obj);
        break;
    }
    if (OV_S32_AT(state_obj, 12) != 2) {
        char *actor_obj = OV023_CHAR_PTR_AT(state_obj, 4);
        char *ai_host = OV023_CHAR_PTR_AT(state_obj, 8);
        if (OV023_IS_ENUM_TRUE(OV_S32_AT(state_obj, 20) <= g_EnemyTower_ZeroFx)) {
            unsigned short facing_yaw = OV_U16_AT(actor_obj, 68);
            EnemyTowerConeQuery cone_query;
            cone_query.id = -1;
            cone_query.minimum = 0;
            cone_query.maximum = 0;
            cone_query.position = g_EnemyTower_ZeroVec3;
            cone_query.angle = 0;
            cone_query.limit = 0;
            cone_query.flags = 0;
            cone_query.position = OV023_VEC3_AT(actor_obj, 56);
            cone_query.angle = facing_yaw;
            cone_query.limit = 4096;
            cone_query.flags |= 4;
            cone_query.maximum = 6400;
            cone_query.flags |= 2;
            cone_query.id = OV_S32_AT(ai_host, 52);
            if (TargetQuery_TestRangeCone(&cone_query))
                EnemyTower_RappyRoamStartAlert(state_obj);
        } else {
            int step_dt = G8EnemyActor_GetSpeed(actor_obj);
            OV_U32_AT(state_obj, 20) -= OV_U32(step_dt);
        }
    }
}
