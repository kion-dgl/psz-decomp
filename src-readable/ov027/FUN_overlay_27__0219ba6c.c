// FUN_overlay_27__0219ba6c - readable. matched: src/ov027/FUN_overlay_27__0219ba6c.c
/* Return 1 if squared target distance is within the Tiger strafe threshold. */
#define OV_SELF_0219BA6C
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyMakara_TigerAiInStrafeRange(void *unused_ai, const int *dist_sq)
{
    if (OV_BOOL_TEST(*dist_sq <= g_EnemyMakara_TigerAggroDistSq[0]))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
