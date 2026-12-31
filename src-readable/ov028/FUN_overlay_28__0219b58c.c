// FUN_overlay_28__0219b58c - readable. matched: src/ov028/FUN_overlay_28__0219b58c.c
/* Return whether squared target distance lies inside Izmaela's mid attack range. */
#define OV_SELF_0219B58C
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyParu_IzmaelaAiIsInMidRange(void *ai, const int *dist_sq_ptr)
{
    if (OV028_CPP_BOOL_NZ(*dist_sq_ptr <= g_EnemyParu_IzmaelaRanges[0]))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
