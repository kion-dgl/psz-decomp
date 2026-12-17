// FUN_overlay_31__0219bad4 - readable. matched: src/ov031/FUN_overlay_31__0219bad4.c
/* Copy a 3D vector by value and return the destination pointer. */
#define OV_SELF_0219BAD4
#include "psz_ov031.h"

BossMotherUVec3 *BossMother_Vec3CopyRet(BossMotherUVec3 *dst, const BossMotherUVec3 *src)
{
    *dst = *src;
    return dst;
}
