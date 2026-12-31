// FUN_overlay_21__0219b154 - readable. matched: src/ov021/FUN_overlay_21__0219b154.c
/* Compute curved tentacle joint positions and update its model part transform and collider. */
#define OV_SELF_0219B154
#define OV_CUSTOM_021991C8
#define OV_FX_C_021991C8
#include "psz_ov021.h"

void BossOctoDiablo_TentacleUpdateCurve(char *tentacle)
{
    unsigned short base_ang = OV_U16_AT(OV_PTR_AT(char *, tentacle, 4), 0x108);
    unsigned short ang = OV_U16(OV_U16_AT(tentacle, 0x4c) + base_ang);
    int tbl_idx = (OV_S32(ang) >> 4) << 1;
    BossOctoVec3 dir, pos1, base;
    BossOctoVec3 off1, pos2, off2;
    BossOctoFxC zero;
    char *owner;

    dir.x = g_BossOctoDiablo_SinCosTable[tbl_idx];
    dir.y = 0;
    dir.z = g_BossOctoDiablo_SinCosTable[tbl_idx + 1];

    base = OV021_VEC_AT(OV_PTR_AT(char *, tentacle, 4), 0xfc);
    CurveVec3_ScaleFx32(&off1, &dir, OV_OFF_T(const int, tentacle, 0x44));
    G10_Vec3Add(&pos1, &base, &off1);
    OV021_VEC_AT(tentacle, 0x60) = pos1;

    CurveVec3_ScaleFx32(&off2, &dir, &g_BossOctoDiablo_FxParam_021a1328);
    G10_Vec3Add(&pos2, OV_OFF_T(const BossOctoVec3, tentacle, 0x60), &off2);
    OV021_VEC_AT(tentacle, 0x6c) = pos2;
    OV_S32_AT(tentacle, 0x64) = OV_S32_AT(tentacle, 0x48);

    ang += OV_U16_AT(tentacle, 0x50);
    owner = OV_PTR_AT(char *, tentacle, 4);
    if (OV_S32_AT(owner, 0xd4) == 1)
        ang -= BOSS_OCTO_ANGLE_HALF;

    ModelPartList_SetPartTransform(owner, OV_S32_AT(tentacle, 0x28), OV_OFF_T(BossOctoVec3, tentacle, 0x60), 0, ang, 0);

    if (OV_S32_AT(tentacle, 0x10) == 1)
        BossOctoDiablo_UpdateJointCollider(OV_VPTR_AT(tentacle, 4), OV_S32_AT(tentacle, 0x2c), OV_S32_AT(tentacle, 0x28),
            OV_S32_AT(tentacle, 0x34), OV_S32_AT(tentacle, 0x38), OV021_FX_AT(tentacle, 0x40), OV021_FX_ZERO_C);

    zero = OV021_FX_ZERO_C;
    BossOctoDiablo_UpdateJointCollider(OV_VPTR_AT(tentacle, 4), OV_S32_AT(tentacle, 0x30), OV_S32_AT(tentacle, 0x28),
        OV_S32_AT(tentacle, 0x38), OV_S32_AT(tentacle, 0x3c), zero, zero);
}
