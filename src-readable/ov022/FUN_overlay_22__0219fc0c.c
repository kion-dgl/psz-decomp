// FUN_overlay_22__0219fc0c - readable. matched: src/ov022/FUN_overlay_22__0219fc0c.c
/* Return 1 if an orb projectile's distance from arena center is within max radius. */
#define OV_SELF_0219FC0C
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

int BossMech_OrbProjInArenaBounds(char *p) {
    int magnitude;
    G10_Vec3Length(&magnitude, p + 8);
    int ok = OV_BOOL_TEST(magnitude <= g_BossMech_ProjBoundsSq[1]);
    if (ok)
        return 1;
    return 0;
}

#ifdef __cplusplus
}
#endif
