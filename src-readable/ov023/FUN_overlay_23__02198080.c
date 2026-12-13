// FUN_overlay_23__02198080 - readable. matched: src/ov023/FUN_overlay_23__02198080.c
/* Pack the Rappy target handle and alert-pool flag into a sync buffer. */
#define OV_SELF_02198080
#include "psz_ov023.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyWriteSync(unsigned int *p, unsigned int *out) {
    char *ov_col = g_EnemyTower_EnemyPoolMgr + 116;
    out[0] = (OV_PTR(unsigned int *, p[4]))[13];
    out[1] = OV_BOOL_TEST((ActionEntryPool_CountByKey(ov_col, 3) > 0));
}

#ifdef __cplusplus
}
#endif
