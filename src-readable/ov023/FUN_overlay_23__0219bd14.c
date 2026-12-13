// FUN_overlay_23__0219bd14 - readable. matched: src/ov023/FUN_overlay_23__0219bd14.c
/* Map Mother species ID (57..60) to Blade, Shot, or Force stance. */
#define OV_SELF_0219BD14
#include "psz_ov023.h"

unsigned int EnemyTower_MotherResolveStance(int *ai_host)
{
    int species_id = ***OV_PTR(signed char ***, OV023_PTR_ADD(ai_host[1], 20));
    unsigned long long rng_step;

    switch (species_id) {
    case 58:
        return 0;
    case 59:
        return 1;
    case 60:
        return 2;
    case 57:
        rng_step = g_EnemyTower_RngState[1] * g_EnemyTower_RngState[0] + g_EnemyTower_RngState[2];
        g_EnemyTower_RngState[0] = rng_step;
        return OV_U32(((rng_step >> 32) * 3ull) >> 32);
    default:
        return 0;
    }
}
