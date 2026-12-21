// FUN_overlay_20__02198e78 - readable. matched: src/ov020/FUN_overlay_20__02198e78.c
/* Replace the flight controller's active spline curve from an array of 3D waypoints. */
#define OV_SELF_02198E78
#include "psz_ov020.h"

void BossReyburn_FlightSetSplinePath(char *actor_bytes, const BossReyburnVec3 *points, int count)
{
    void *spline_obj = OV_VPTR_AT(OV_VPTR_AT(actor_bytes, 212), 4);
    if (spline_obj) {
        if (spline_obj)
            OV020_VCALL_SLOT1(spline_obj);
        OV_VPTR_AT(OV_VPTR_AT(actor_bytes, 212), 4) = 0;
    }
    spline_obj = psz_new(96);
    if (spline_obj)
        spline_obj = AreaLight_InitBase(spline_obj, 1, count, 16, 0, 0);
    OV_VPTR_AT(OV_VPTR_AT(actor_bytes, 212), 4) = spline_obj;
    CurveMeshBuf_CopyVertices(OV_VPTR_AT(OV_VPTR_AT(actor_bytes, 212), 4), points, count);
    SplinePath_ComputeStepScale(OV_VPTR_AT(OV_VPTR_AT(actor_bytes, 212), 4));
    OV020_VEC3_AT(OV_VPTR_AT(actor_bytes, 212), 52) = OV020_VEC3_AT(actor_bytes, 56);
    OV020_VEC3_AT(OV_VPTR_AT(actor_bytes, 212), 64) = g_BossReyburn_ZeroVec3;
}
