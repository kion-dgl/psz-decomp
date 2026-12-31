// FUN_overlay_21__0219cfd4 - readable. matched: src/ov021/FUN_overlay_21__0219cfd4.c
/* Advance the sweeping tentacle wave attack, spawning colliders along joint transforms. */
#define OV_SELF_0219CFD4
#define OV_INT_0219B65C
#define OV_ARM_0205C8CC
#define OV_ARM_0205C9E4
#include "psz_ov021.h"

void BossOctoDiablo_TentState08WaveUpdate(char *state)
{
    char *owner = OV_PTR_AT(char *, state, 4);
    char *controller = OV_PTR_AT(char *, state, 8);
    BossOctoVec3 target, cur, diff;
    BossOctoMtx43 mtx43;
    BossOctoMtx33 rot_mtx;
    BossOctoVec3 node_pos, eff_pos, fwd, dir_out, vel;
    short screen[2];

    switch (OV_S32_AT(state, 0xc)) {
    case 0: {
        unsigned int timer = OV_U32_AT(state, 0x38);
        if (timer < 0x2d) {
            unsigned short yaw, angle;
            BossOctoDiablo_TentacleQueryTargetPos(controller, &target);
            cur = OV021_VEC_AT(controller, 0x60);
            vec3_set(&diff, target.x - cur.x, target.y - cur.y, target.z - cur.z);
            if (diff.x || diff.y || diff.z)
                StageVec3_NormalizeHw(&diff, &diff);
            yaw = OV_U16(OV_U16_AT(controller, 0x4c) + BOSS_OCTO_ANGLE_HALF + OV_U16_AT(owner, 0x108));
            angle = OV_U16(AT1_FX_Atan2Idx(diff.x, diff.z) - yaw);
            BossOctoDiablo_TentacleStepYawToAngle(controller, angle);
        } else if (timer == 0x2d) {
            int tbl_idx, speed;
            if (OV_S32_AT(state, 0x18) != -1) {
                ColliderPool_ReleaseSlot(owner, OV_S32_AT(state, 0x18));
                OV_S32_AT(state, 0x18) = -1;
            }
            tbl_idx = (BossOctoDiablo_TentacleGetWorldYaw(controller) >> 4) << 1;
            OV021_VEC_AT(state, 0x20) = OV021_VEC_AT(controller, 0x60);
            speed = g_BossOctoDiablo_FxTable_021a1538[1];
            vec3_set(&vel, BossOcto_FxMulLL(g_BossOctoDiablo_SinCosTable[tbl_idx], speed), 0,
                     BossOcto_FxMulLL(g_BossOctoDiablo_SinCosTable[tbl_idx + 1], speed));
            OV021_VEC_AT(state, 0x2c) = vel;
            OV_S32_AT(state, 0x18) = EffectPool_AllocSlot(owner, 3, 0, 0);
            OV_S32_AT(state, 0x1c) = FieldPropMgr_SpawnActor(owner, 0xc, 0, 0);
        } else if (timer >= 0x2d && timer < 0x41) {
            char *eff;
            OV_S32_AT(state, 0x20) += OV_S32_AT(state, 0x2c);
            OV_S32_AT(state, 0x24) += OV_S32_AT(state, 0x30);
            OV_S32_AT(state, 0x28) += OV_S32_AT(state, 0x34);
            ColliderPool_SetSlotPos(owner, OV_S32_AT(state, 0x18), OV_OFF_PTR(state, 0x20));
            eff = HandleTable_ResolveObject(owner, OV_S32_AT(state, 0x1c));
            if (eff) {
                G10_ModelGetJointTransform(G9Actor_GetModelSlot(owner, OV_S32_AT(controller, 0x28)), 8, &mtx43, &rot_mtx);
                FbMem_ZeroBytes(&node_pos, 12);
                NITRO_V4_MtxMultVec43(&node_pos, &mtx43, &node_pos);
                vec3_copy(&eff_pos, &node_pos);
                fwd = OV021_VEC_FROM_ARR(g_BossOctoDiablo_FxTable_021a0094);
                FbMtx33_MultVec(&fwd, &rot_mtx, &fwd);
                fwd.y = 0;
                vec3_copy(&dir_out, &fwd);
                OV021_VEC_AT(eff, 0x5c) = eff_pos;
                OV_U16_AT(eff, 0x6a) = AT1_FX_Atan2Idx(dir_out.x, dir_out.z);
                EffectNode_RefreshTransform(eff);
            }
            SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), OV_OFF_PTR(state, 0x20), 0);
            AudioMgr_PlayStreamSlot(0x1a, 1, screen[0], screen[1], 4);
        } else if (timer == 0x41) {
            if (OV_S32_AT(state, 0x18) != -1) {
                ColliderPool_ReleaseSlot(owner, OV_S32_AT(state, 0x18));
                OV_S32_AT(state, 0x18) = -1;
            }
        }
        break;
    }
    case 1:
        if (BossOctoDiablo_TentacleStepYawToAngle(controller, 0)) {
            OV_S32_AT(controller, 0x1c) = 7;
            OV_S32_AT(controller, 0x18) = 2;
        }
        break;
    }

    if (StageEvent_IsTrackEmpty(owner, OV_S32_AT(state, 0x10))) {
        if (OV_S32_AT(state, 0x18) != -1) {
            ColliderPool_ReleaseSlot(owner, OV_S32_AT(state, 0x18));
            OV_S32_AT(state, 0x18) = -1;
        }
        OV_S32_AT(state, 0xc) = 1;
        StageEvent_StartTrack(owner, OV_S32_AT(state, 0x10), 0x2c, 0x1000, 0);
        OV_S32_AT(state, 0x38) = 0;
    }
    OV_S32_AT(state, 0x38) += 1;
}
