// FUN_overlay_28__0219b514 - readable. matched: src/ov028/FUN_overlay_28__0219b514.c
/* Return whether squared target distance lies inside Izmaela's close backstep range. */
#define OV_SELF_0219B514
#include "psz_ov028.h"

#ifdef __cplusplus
extern "C" {
#endif

int EnemyParu_IzmaelaAiIsInCloseRange(void *ai, const int *dist_sq_ptr)
{
    if (OV028_CPP_BOOL_NZ(*dist_sq_ptr <= g_EnemyParu_IzmaelaRanges[1]))
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
