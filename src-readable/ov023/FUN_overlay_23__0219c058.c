// FUN_overlay_23__0219c058 - readable. matched: src/ov023/FUN_overlay_23__0219c058.c
/* Reset a Mother range-cone target query structure to defaults. */
#define OV_SELF_0219C058
#define OV023_CUSTOM_ZERO_VEC3
#include "psz_ov023.h"

void EnemyTower_MotherInitConeQuery(unsigned int *query_buf)
{
    query_buf[0] = ENEMY_TOWER_HANDLE_NONE;
    query_buf[1] = 0;
    query_buf[2] = 0;
    *OV_PTR(EnemyTowerUVec3 *, query_buf + 3) = *OV_PTR(const EnemyTowerUVec3 *, OV_U32(g_EnemyTower_ZeroVec3));
    OV_PTR(unsigned short *, query_buf)[12] = 0;
    OV_PTR(unsigned short *, query_buf)[13] = 0;
    query_buf[7] = 0;
}
