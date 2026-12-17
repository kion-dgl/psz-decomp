// FUN_overlay_18__02122e44 - readable. matched: src/ov018/FUN_overlay_18__02122e44.c
/* Construct the 3D preview stage, load BG3, spawn the character actor, and create 5 Mag models. */
#define OV_SELF_02122E44
#define OV018_ARM_ZERO_BYTES
#include "psz_ov018.h"

#pragma opt_loop_invariants off

void *WirelessMenu_StageCtor(int *stage)
{
    unsigned char mag_idx;
    stage[0] = OV_INT(g_WirelessMenu_StageVtable);
    G2dBgLayer_Ctor(stage + 1);
    stage[5] = 0;
    FbMem_ZeroBytes(stage + 6, 20);
    stage[12] = 0;
    stage[13] = 0;
    WirelessMenu_StageLoadBg3(stage, 0);
    WirelessMenu_StageSpawnActor(stage, &g_WirelessMenu_DraftProfile);
    WirelessMenu_AppearanceCopyWithMag(stage + 2, &g_WirelessMenu_DraftProfile);
    for (mag_idx = 0; mag_idx < 5; mag_idx++) {
        unsigned char item_params[16];
        int *mag_fx;
        unsigned int byte_off = OV_U32(mag_idx) << 2;
        OV_S32_AT(OV_OFF_PTR(stage, byte_off), 24) = 0;
        G8Item_InitBaseParams(item_params, 0, mag_idx);
        byte_off = OV_U32(OV_CPTR(stage) + OV_INT(byte_off));
        mag_fx = AuraFxBase_Create(item_params, g_WirelessMenu_MagFxAssetTag);
        OV_S32_AT(OV_VPTR(byte_off), 24) = OV_INT(mag_fx);
        mag_fx[57] |= 1;
    }
    return stage;
}
