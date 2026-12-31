// FUN_overlay_29__0219b278 - readable. matched: src/ov029/FUN_overlay_29__0219b278.c
/* Test whether Arkzein should initiate a charge rush at close range. */
#define OV_SELF_0219B278
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_ArkzeinAiCanCharge(EnemyArcaArkzeinAi *ai, const int *dist_sq)
{
    if (OV029_CPP_BOOL_NZ(*dist_sq > g_EnemyArca_ArkzeinAiParams[3]))
        return 0;
    if (StageActor_RandRange(ai->actor, 3u) == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
