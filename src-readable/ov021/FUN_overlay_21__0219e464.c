// FUN_overlay_21__0219e464 - readable. matched: src/ov021/FUN_overlay_21__0219e464.c
/* Compute target direction and initialize the slide attack velocity and timer. */
#define OV_SELF_0219E464
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State14SlideAttackEnter(char *state)
{
    char *owner = OV_PTR_AT(char *, state, 4);
    char *ai = OV_PTR_AT(char *, state, 8);
    int idx;
    BossOctoVec3 target;

    OV_VPTR_AT(state, 0x10) = OV_VPTR_AT(owner, 0xec);
    for (idx = 0; idx < 4; idx++)
        OV021_S32_STRIDE(OV_PTR_AT(char *, state, 0x10), idx, 0xbc, 0x84) = 1;
    OV_U16_AT(state, 0x14) = 0;
    if (BossOctoDiablo_AiQueryTargetPos(ai, &target)) {
        BossOctoVec3 pos = OV021_VEC_AT(owner, 0x38);
        int tbl_idx = (OV_U16_AT(owner, 0x44) >> 4) * 2;
        long long first = (long long)g_BossOctoDiablo_SinCosTable[tbl_idx] * (target.z - pos.z);
        long long second = (long long)g_BossOctoDiablo_SinCosTable[tbl_idx + 1] * (target.x - pos.x);
        int side = OV_S32((first + BOSS_OCTO_FX_HALF) >> 12) - OV_S32((second + BOSS_OCTO_FX_HALF) >> 12);
        if (OV_BOOL_TEST(side > g_BossOctoDiablo_FxZero))
            OV_S32_AT(owner, 0xe8) = 0;
        else
            OV_S32_AT(owner, 0xe8) = 1;
        OV_S32_AT(state, 0xc) = 1;
    } else
        OV_S32_AT(state, 0xc) = 0;
    OV_S32_AT(state, 0x18) = 0;
}
#ifdef __cplusplus
}
#endif
