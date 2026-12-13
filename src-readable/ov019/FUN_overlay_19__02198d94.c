// FUN_overlay_19__02198d94 - readable. matched: src/ov019/FUN_overlay_19__02198d94.c
/* Step a Dark Falz meteor projectile under gravity, updating its trail effect or spawning ground explosion and hitbox. */
#define OV_SELF_02198D94
#define OV019_ARM_ATAN2
#include "psz_ov019.h"

void BossDarkFalz_MeteorUpdate(void *meteor, void *actor)
{
    int landed = OV_S32_AT(meteor, 0x10) <= 0;
    void *fx_node;
    BossDarkFalzVec3 blast_scale, step_vel;
    short audio_pan[2];
    int speed_scale;

    if (landed != 1) {
        OV_S32_AT(meteor, 0x40) += g_BossDarkFalz_TuningTable[8];
        speed_scale = G8EnemyActor_GetSpeed(actor);
        CurveVec3_ScaleFx32(&step_vel, OV_OFF_PTR(meteor, 0x3c), &speed_scale);
        G10_Vec3AddInPlace(OV_OFF_PTR(meteor, 0xc), &step_vel);
    }
    if (landed == 1) {
        if (OV_S32_AT(meteor, 0x30) != -1) {
            FieldHandleTable_ReleaseEntry(actor, OV_S32_AT(meteor, 0x30));
            OV_S32_AT(meteor, 0x30) = -1;
        }
    } else {
        if (OV_S32_AT(meteor, 0x30) == -1)
            OV_S32_AT(meteor, 0x30) = FieldPropMgr_SpawnActor(actor, 5, 1, 0);
        fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(meteor, 0x30));
        if (fx_node) {
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, meteor, 0xc);
            OV_U16_AT(fx_node, 0x6a) = AT1_FX_Atan2Idx(OV_S32_AT(meteor, 0x3c), OV_S32_AT(meteor, 0x44));
            EffectNode_RefreshTransform(fx_node);
            OV_U16_AT(fx_node, 0x68) = OV_U16(DF_YAW_FULL_TURN - AT1_FX_Atan2Idx(OV_S32_AT(meteor, 0x40), OV_S32_AT(meteor, 0x48)));
            EffectNode_RefreshTransform(fx_node);
        }
    }
    if (landed == 1) {
        if (OV_S32_AT(meteor, 0x34) == -1) {
            OV_S32_AT(meteor, 0x34) = FieldPropMgr_SpawnActor(actor, 10, 0, 0);
            SubHud_CalcSpatialAudio(audio_pan, SubHud_GetGlobalContext(), OV_OFF_PTR(meteor, 0xc), 1);
            StageAudio_PlayCue(2, 5, audio_pan[0], audio_pan[1], -1);
        }
        fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(meteor, 0x34));
        if (fx_node) {
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, meteor, 0xc);
            OV_S32_AT(fx_node, 0xe4) |= 0x8000;
            blast_scale.x = 0x2000;
            blast_scale.y = 0x2000;
            blast_scale.z = DF_FX_ONE;
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = blast_scale;
            OV_U16_AT(fx_node, 0x68) = 0xc000;
            EffectNode_RefreshTransform(fx_node);
        } else
            OV_S32_AT(meteor, 0x1c) = 1;
    }
    if (landed == 1 && OV_S32_AT(meteor, 0x38) == g_BossDarkFalz_InvalidCollider) {
        OV_S32_AT(meteor, 0x38) = EffectPool_AllocSlot(actor, 2, 0, 0);
        ColliderPool_SetSlotPos(actor, OV_S32_AT(meteor, 0x38), OV_OFF_PTR(meteor, 0xc));
    }
}
