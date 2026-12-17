// FUN_overlay_31__0219858c - readable. matched: src/ov031/FUN_overlay_31__0219858c.c
/* Update combo shockwave effect: spatial audio, tech hit, and timed collider window. */
#define OV031_ARM_CALL_ZEROBYTES
#define OV_SELF_0219858C
#include "psz_ov031.h"

int BossMother_ShockwaveFxUpdate(char *fx)
{
    int status = EffectBase_Update(fx), col_handle;
    short pan_vol[2];
    BossMotherVec3 mask;
    int payload[2];

    if (!status) {
        if (AuraFx_IsStateFinished(fx)) {
            SubHud_CalcSpatialAudio(pan_vol, SubHud_GetGlobalContext(), OV_OFF_T(BossMotherVec3, fx, 0x5c), 1);
            AudioMgr_PlayStreamSlot(BOSS_MOTHER_SFX_BANK, OV_S32_AT(fx, 0x108), pan_vol[0], pan_vol[1], 4);
            TechHit_SubmitParams(OV_S32_AT(fx, 0xe8), OV_S32_AT(fx, 0x164), OV_S32_AT(fx, 0x60), OV_S32_AT(fx, 0x104));
            if (OV_S32_AT(fx, 0x94) > 61440) {
                col_handle = OV_S32_AT(fx, 0x164);
                if (col_handle != BOSS_MOTHER_HANDLE_NONE) {
                    ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
                    OV_S32_AT(fx, 0x164) = BOSS_MOTHER_HANDLE_NONE;
                }
            } else if (OV_S32_AT(fx, 0x94) > 40960 && OV_S32_AT(fx, 0x164) == BOSS_MOTHER_HANDLE_NONE && OV_S32_AT(fx, 0x104) >= 0) {
                mask = g_BossMother_ShockwaveColMask;
                FbMem_ZeroBytes(payload, 8);
                payload[1] = OV_S32_AT(fx, 0xe8);
                OV_S32_AT(fx, 0x164) = Col2DMgr_RegisterObject(ColliderMgr_GetInstance(), OV_OFF_PTR(fx, 0x130), 1, &mask, payload);
                Col2D_SetSlotGroup(ColliderMgr_GetInstance(), OV_S32_AT(fx, 0x164), 0);
            }
        }
    }
    return status;
}
