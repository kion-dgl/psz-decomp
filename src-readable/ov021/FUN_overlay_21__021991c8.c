// FUN_overlay_21__021991c8 - readable. matched: src/ov021/FUN_overlay_21__021991c8.c
/* Compute a swept midpoint transform between two model joints and update its collider. */
#define OV_SELF_021991C8
#define OV_ARM_0205C9E4
#include "psz_ov021.h"

void BossOctoDiablo_UpdateJointCollider(void *a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    BossOctoMtx43 mtx43;
    BossOctoMtx33 mtx33;
    BossOctoVec3 v0, p0, v1, p1, dir, pos, tmp2, sum, s1, s2;
    void *obj;
    int len, b, cz, cx;

    obj = G9Actor_GetModelSlot(a0, a2);
    G10_ModelGetJointTransform(obj, a3, &mtx43, &mtx33);
    FbMem_ZeroBytes(&v0, 12);
    NITRO_V4_MtxMultVec43(&v0, &mtx43, &v0);
    vec3_copy(&p0, &v0);

    G10_ModelGetJointTransform(obj, a4, &mtx43, &mtx33);
    FbMem_ZeroBytes(&v1, 12);
    NITRO_V4_MtxMultVec43(&v1, &mtx43, &v1);
    vec3_copy(&p1, &v1);

    G10_Vec3Sub(&dir, &p0, &p1);
    len = VecFx32_LengthV5(&dir);
    len += a5;
    b = a6;
    G8Vec3_NormalizeInPlace(&dir);

    G10_Vec3Add(&sum, &p0, &p1);
    CurveVec3_ScaleFx32(&s1, &dir, &a5);
    G10_Vec3Add(&tmp2, &sum, &s1);
    CurveVec3_ScaleFx32(&s2, &dir, &a6);
    G10_Vec3Sub(&pos, &tmp2, &s2);

    cz = pos.z >> 1;
    cx = pos.x >> 1;
    ColliderList_SetSlotOverride(a0, a1, 0x3000, b + len, AT1_FX_Atan2Idx(dir.x, dir.z));
    ColliderList_SetSlotParams(a0, a1, cx, cz);
}
