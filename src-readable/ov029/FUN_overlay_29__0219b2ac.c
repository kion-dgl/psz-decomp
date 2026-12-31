// FUN_overlay_29__0219b2ac - readable. matched: src/ov029/FUN_overlay_29__0219b2ac.c
/* Return whether the squared target distance is within Arkzein close combat range. */
#define OV_SELF_0219B2AC
#include "psz_ov029.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyArca_ArkzeinAiIsCloseRange(void *unused_ai, const int *dist_sq)
{
    if (OV029_CPP_BOOL_NZ(*dist_sq <= g_EnemyArca_ArkzeinAiParams[0]))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
