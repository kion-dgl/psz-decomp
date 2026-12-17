// FUN_overlay_24__0219a040 - readable. matched: src/ov024/FUN_overlay_24__0219a040.c
/* Exit Lion fireball state: release collider handle and apply forward recoil slide. */
#define OV_SELF_0219A040
#include "psz_ov024.h"

void EnemyGurhacia_LionFireballState_Exit(EnemyGurhaciaTwoStepState *state)
{
    EnemyGurhaciaLionActor *actor = OV_PTR(EnemyGurhaciaLionActor *, state->actor);
    EnemyGurhaciaVec3 recoil;
    int scale;
    int tbl_idx;

    ColliderPool_ReleaseSlot(actor, state->aux);
    tbl_idx = OV024_SINCOS_IDX(actor->yaw);
    recoil.x = g_EnemyGurhacia_SinCosTable[tbl_idx];
    recoil.y = 0;
    recoil.z = g_EnemyGurhacia_SinCosTable[tbl_idx + 1];
    scale = 1024;
    CurveSpline_ScaleVec3InPlace(&recoil, &scale);
    EnemyGurhacia_LionActor_StartRecoil(actor, &recoil);
}
