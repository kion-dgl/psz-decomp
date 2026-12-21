// FUN_overlay_27__0219ba38 - readable. matched: src/ov027/FUN_overlay_27__0219ba38.c
/* Decide with 1-in-3 odds whether the Tiger should lunge when within aggro distance. */
#define OV_SELF_0219BA38
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyMakara_TigerAiShouldLunge(EnemyMakaraTigerAi *ai, const int *dist_sq)
{
    if (OV_BOOL_TEST(*dist_sq > g_EnemyMakara_TigerAggroDistSq[0]))
        return 0;
    if (StageActor_RandRange(ai->actor, 3) == 0)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
