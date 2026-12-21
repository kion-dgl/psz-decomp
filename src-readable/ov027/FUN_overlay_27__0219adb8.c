// FUN_overlay_27__0219adb8 - readable. matched: src/ov027/FUN_overlay_27__0219adb8.c
/* Check whether the Bat can start a swoop attack based on squared target distance. */
#define OV_SELF_0219ADB8
#include "psz_ov027.h"

int EnemyMakara_BatAiCanSwoop(EnemyMakaraBatAi *ai, const EnemyMakaraVec3 *delta)
{
    int was_swooping = ai->just_swooped;
    long long z2, x2, y2;
    int dz, dx, dy, dist_sq;
    ai->just_swooped = 0;
    if (was_swooping == 1)
        return 0;
    z2 = OV_S64(delta->z) * delta->z;
    x2 = OV_S64(delta->x) * delta->x;
    y2 = OV_S64(delta->y) * delta->y;
    dz = OV027_FX_ROUND_SHIFT(z2);
    dx = OV027_FX_ROUND_SHIFT(x2);
    dy = OV027_FX_ROUND_SHIFT(y2);
    dist_sq = dz + (dx + dy);
    if (OV027_ENUM_BOOL(dist_sq > g_EnemyMakara_BatSwoopDistSq))
        return 0;
    ai->just_swooped = 1;
    return 1;
}
