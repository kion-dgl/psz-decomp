// FUN_overlay_19__02199070 - readable. matched: src/ov019/FUN_overlay_19__02199070.c
/* Advance a Dark Falz ground-pillar eruption through its telegraph ring, rising pillar effects, and two damage windows. */
#define OV_SELF_02199070
#include "psz_ov019.h"

void BossDarkFalz_GroundPillarUpdate(void *pillar, void *actor)
{
    void *fx_node;
    int ring_scale, invalid_id, step_fx;
    BossDarkFalzVec3 ring_vec, flash_vec;

    if (OV_S32_AT(pillar, 0x30) == -1)
        OV_S32_AT(pillar, 0x30) = FieldPropMgr_SpawnActor(actor, 6, 1, 0);
    if (OV_S32_AT(pillar, 0x20) >= 0x4c000) {
        ring_scale = (0x5c000 - OV_S32_AT(pillar, 0x20)) >> 4;
        if (ring_scale >= DF_FX_ONE)
            ring_scale = DF_FX_ONE;
    } else {
        ring_scale = OV_S32_AT(pillar, 0x20) >> 4;
        if (ring_scale >= DF_FX_ONE)
            ring_scale = DF_FX_ONE;
    }
    fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(pillar, 0x30));
    if (fx_node) {
        ring_vec.x = ring_scale;
        ring_vec.y = DF_FX_ONE;
        ring_vec.z = ring_scale;
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = ring_vec;
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, pillar, 0xc);
    }
    if (OV_S32_AT(pillar, 0x20) >= 0x10000) {
        if (OV_S32_AT(pillar, 0x34) == -1)
            OV_S32_AT(pillar, 0x34) = FieldPropMgr_SpawnActor(actor, 1, 0, 0);
        fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(pillar, 0x34));
        if (fx_node) {
            flash_vec.x = 0x200;
            flash_vec.y = 0x200;
            flash_vec.z = 0x200;
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = flash_vec;
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, pillar, 0xc);
            OV_S32_AT(fx_node, 0xe4) |= 0x4000;
        }
    }
    if (OV_S32_AT(pillar, 0x20) >= 0x10000) {
        if (OV_S32_AT(pillar, 0x38) == -1) {
            OV_S32_AT(pillar, 0x38) = FieldPropMgr_SpawnActor(actor, 7, 0, 0);
            if (OV_S32_AT(pillar, 0x44) == 1)
                StageAudio_PlayCueAtPos(actor, 29, 9, OV_OFF_PTR(pillar, 0xc), 1);
        }
        fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(pillar, 0x38));
        if (fx_node) {
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, pillar, 0xc);
            OV_S32_AT(fx_node, 0xe4) |= 0x4000;
        }
    }
    if (OV_S32_AT(pillar, 0x20) >= 0x29000) {
        invalid_id = g_BossDarkFalz_InvalidCollider;
        if (OV_S32_AT(pillar, 0x3c) != invalid_id) {
            ColliderPool_ReleaseSlot(actor, OV_S32_AT(pillar, 0x3c));
            OV_S32_AT(pillar, 0x3c) = invalid_id;
        }
    } else if (OV_S32_AT(pillar, 0x20) >= 0x15000 && OV_S32_AT(pillar, 0x3c) == g_BossDarkFalz_InvalidCollider) {
        OV_S32_AT(pillar, 0x3c) = EffectPool_AllocSlot(actor, 5, 0, 0);
        ColliderPool_SetSlotPos(actor, OV_S32_AT(pillar, 0x3c), OV_OFF_PTR(pillar, 0xc));
    }
    if (OV_S32_AT(pillar, 0x20) >= 0x48000) {
        invalid_id = g_BossDarkFalz_InvalidCollider;
        if (OV_S32_AT(pillar, 0x40) != invalid_id) {
            ColliderPool_ReleaseSlot(actor, OV_S32_AT(pillar, 0x40));
            OV_S32_AT(pillar, 0x40) = invalid_id;
        }
    } else if (OV_S32_AT(pillar, 0x20) >= 0x34000 && OV_S32_AT(pillar, 0x40) == g_BossDarkFalz_InvalidCollider) {
        OV_S32_AT(pillar, 0x40) = EffectPool_AllocSlot(actor, 6, 0, 0);
        ColliderPool_SetSlotPos(actor, OV_S32_AT(pillar, 0x40), OV_OFF_PTR(pillar, 0xc));
        if (OV_S32_AT(pillar, 0x44) == 1)
            StageAudio_PlayCueAtPos(actor, 29, 10, OV_OFF_PTR(pillar, 0xc), 1);
    }
    if (OV_S32_AT(pillar, 0x20) >= 0x5c000)
        OV_S32_AT(pillar, 0x1c) = 1;
    step_fx = G8EnemyActor_GetSpeed(actor);
    OV_S32_AT(pillar, 0x20) += step_fx;
}
