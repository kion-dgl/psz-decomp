// FUN_overlay_22__021a006c - readable. matched: src/ov022/FUN_overlay_22__021a006c.c
/* Return 1 while a bolt projectile is within its lifetime, impact delay, and bounds. */
#define OV_SELF_021A006C
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_BoltProjIsAlive(int *p) {
    int square;
    p[19]++;
    if (p[19] >= 200) return 0;
    if (p[22] == 1 && p[21] >= 20) return 0;
    G10_Vec3Length(&square, p + 2);
    int ok = OV_BOOL_TEST(square > g_BossMech_ProjBoundsSq[0]);
    if (ok) return 0;
    return 1;
}

#ifdef __cplusplus
}
#endif
