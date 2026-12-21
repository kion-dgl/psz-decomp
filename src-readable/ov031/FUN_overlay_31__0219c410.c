// FUN_overlay_31__0219c410 - readable. matched: src/ov031/FUN_overlay_31__0219c410.c
/* Initialize ground impact blast effect, register circular collider, and play blast SFX. */
#define OV_SELF_0219C410
#include "psz_ov031.h"

void BossMother_BlastFxSetup(char *fx, const void *request)
{
    int center[2];
    BossMotherVec3 mask;
    unsigned int payload[2];

    AuraFx_InitFromRequest(fx, request, 0);
    center[0] = OV_S32_AT(fx, 0x5c);
    center[1] = OV_S32_AT(fx, 0x64);
    ColCircle_Init(OV_OFF_PTR(fx, 0x104), center, BOSS_MOTHER_FX_ONE);
    Col2DQueryWork_Reset(OV_OFF_PTR(fx, 0x128));
    OV_U32_AT(fx, 0x134) = OV_U32_AT(fx, 0x104);
    OV_PTR_AT(BossMotherColBody8, fx, 0x138) = OV_PTR_AT(BossMotherColBody8, fx, 0x108);
    OV_S32_AT(fx, 0x130) = BOSS_MOTHER_FX_ONE;
    OV_S32_AT(fx, 0x15c) = BOSS_MOTHER_HANDLE_NONE;
    mask = g_BossMother_BlastColMask;
    FbMem_ZeroBytes(payload, 8);
    payload[1] = OV_U32_AT(fx, 0xe8);
    OV_U32_AT(fx, 0x15c) = Col2DMgr_RegisterObject(ColliderMgr_GetInstance(), OV_OFF_PTR(fx, 0x128), 1, &mask, payload);
    {
        void *col_mgr = ColliderMgr_GetInstance();
        Col2D_SetSlotGroup(col_mgr, OV_U32_AT(fx, 0x15c), 0);
    }
    {
        short pan_vol[2];
        SubHud_CalcSpatialAudio(pan_vol, SubHud_GetGlobalContext(), OV_OFF_T(BossMotherVec3, fx, 0x5c), 1);
        StageAudio_PlayCue(BOSS_MOTHER_SFX_BANK, 29, pan_vol[1], 4, BOSS_MOTHER_HANDLE_NONE);
    }
}
