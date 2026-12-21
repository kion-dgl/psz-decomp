// FUN_overlay_21__0219c9c4 - readable. matched: src/ov021/FUN_overlay_21__0219c9c4.c
/* Aim and fire ink projectiles along the tentacle joint transform during the shot state. */
#define OV_SELF_0219C9C4
#define OV_CUSTOM_02091CC0
#define OV_SRET_VAL_02091CC0
#define OV_CUSTOM_02036848
#define OV_REF_02036848
#include "psz_ov021.h"

struct BossOctoColPair { int first, second; };
struct BossOctoColProp3 { int vals[3]; };
struct BossOctoColDesc52 { int align; unsigned char bytes[48]; };
struct BossOctoColShape36 { int align; unsigned char bytes[32]; };

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_TentState07InkShotUpdate(void *state)
{
    void *owner = OV_VPTR_AT(state, 4);
    void *controller = OV_VPTR_AT(state, 8);

    switch (OV_S32_AT(state, 0xc)) {
    case 0:
        if (OV_U32_AT(state, 0x18) < 30) {
            unsigned short delta = 91;
            if (OV_S32_AT(state, 0x14) == 0)
                delta = 0xffa5;
            OV_U16_AT(controller, 0x4c) += delta;
        } else {
            StageEvent_StartTrack(owner, OV_S32_AT(state, 0x10), g_BossOctoDiablo_FxTable_021a007c[OV_S32_AT(state, 0x14)], 4096, 0);
            OV_S32_AT(state, 0xc) = 1;
            OV_S32_AT(state, 0x18) = 0;
        }
        break;
    case 1:
        if (OV_U32_AT(state, 0x18) == 20) {
            BossOctoColDesc52 desc;
            BossOctoColProp3 props;
            BossOctoColPair key;
            Col2DQueryWork_Reset(&desc);
            Col2D_OnNullNotify(&desc, 8);
            FbMem_ZeroBytes(&props, 12);
            props.vals[0] = 1;
            props.vals[1] = 1;
            FbMem_ZeroBytes(&key, 8);
            key.second = OV_S32_AT(owner, 0xc);
            OV_S32_AT(state, 0x1c) = Col2DMgr_RegisterObject(ColliderMgr_GetInstance(), &desc, 1, &props, &key);
            Col2D_SetSlotGroup(ColliderMgr_GetInstance(), OV_S32_AT(state, 0x1c), 2);
        }
        if (OV_U32_AT(state, 0x18) == 30) {
            BossOctoMtx43 mtx;
            BossOctoMtx33 basis;
            BossOctoVec3 local_pos, world_pos;
            short screen[2];
            G10_ModelGetJointTransform(G9Actor_GetModelSlot(owner, OV_S32_AT(controller, 0x28)), 10, &mtx, &basis);
            FbMem_ZeroBytes(&local_pos, 12);
            NITRO_V4_MtxMultVec43(&local_pos, &mtx, &local_pos);
            vec3_copy(&world_pos, &local_pos);
            SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &world_pos, 0);
            StageAudio_PlayCue(26, 9, screen[0], screen[1], 4);
        }
        if (OV_U32_AT(state, 0x18) >= 20 && OV_S32_AT(state, 0x20) == -1) {
            void *collision = ColTable_GetSlotTag(ColliderMgr_GetInstance(), OV_S32_AT(state, 0x1c));
            int captured = 0;
            if (collision) {
                char *hit = OV_CPTR(collision) + 8;
                if (OV_S32_AT(hit, 0x34) & 1) {
                    int player_id = OV_S32_AT(hit, 0x40);
                    void *player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, player_id));
                    if (player && player_id == G10_LocalPlayerGetId() && !BattlePartyActor_IsDead(player) && !Actor_IsIncapacitated(player)) {
                        int col_handle;
                        G8Actor_BeginWarp(player);
                        PartyActor_NotifyLeave(player_id, 1);
                        OV021_CALL_VT_SLOT(g_BossOctoDiablo_FieldPropMgr, 45);
                        col_handle = OV_S32_AT(state, 0x1c);
                        if (col_handle != -1) {
                            ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
                            OV_S32_AT(state, 0x1c) = -1;
                        }
                        OV_S32_AT(state, 0x20) = player_id;
                        OV_S32_AT(state, 0x24) = OV_S32_AT(hit, 0x30);
                        captured = 1;
                        OV_S32_AT(owner, 0x110) = 1;
                    }
                }
            }
            if (!captured) {
                BossOctoMtx43 mtx;
                BossOctoMtx33 basis;
                BossOctoVec3 local_pos, world_pos;
                G10_ModelGetJointTransform(G9Actor_GetModelSlot(owner, OV_S32_AT(controller, 0x28)), 10, &mtx, &basis);
                FbMem_ZeroBytes(&local_pos, 12);
                NITRO_V4_MtxMultVec43(&local_pos, &mtx, &local_pos);
                vec3_copy(&world_pos, &local_pos);
                BossOctoVec3 axis = OV021_VEC_FROM_ARR(g_BossOctoDiablo_StaticParam_021a0070);
                BossOctoVec3 direction;
                BossOctoColShape36 shape;
                int pt[2];
                FbMtx33_MultVec(&axis, &basis, &axis);
                axis.y = 0;
                vec3_copy(&direction, &axis);
                G8Vec3_NormalizeInPlace(&direction);
                Math_RotateVecY(&direction, OV021_U16_TABLE_AT(g_BossOctoDiablo_StaticParam_021a0054, OV_S32_AT(state, 0x14)));
                G10_Vec3AddInPlace(&world_pos, CurveVec3_ScaleFx32(&direction, &g_BossOctoDiablo_FxTable_021a1510[0]));
                pt[0] = world_pos.x;
                pt[1] = world_pos.z;
                ColCircle_Init(&shape, pt, 8192);
                ColTable_SetShapeGeom(ColliderMgr_GetInstance(), OV_S32_AT(state, 0x1c), 0, &shape);
            }
        }
        break;
    case 2:
        if (OV_U32_AT(state, 0x18) % 30 == 15 && OV_S32_AT(state, 0x20) != -1) {
            void *player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(state, 0x20)));
            if (player && !BattlePartyActor_IsDead(player))
                PlayerEvent_Send(OV_S32_AT(owner, 0xc), 9, OV_S32_AT(state, 0x20), OV_S32_AT(state, 0x24), 0);
        }
        break;
    case 4:
        if (BossOctoDiablo_TentacleStepYawToCenter(controller))
            OV_S32_AT(controller, 0x18) = 2;
        break;
    }

    if (OV_S32_AT(state, 0x20) != -1) {
        void *model = G9Actor_GetModelSlot(owner, OV_S32_AT(controller, 0x28));
        if (model) {
            BossOctoMtx43 mtx;
            BossOctoMtx33 basis;
            BossOctoVec3 local_pos, world_pos;
            G10_ModelGetJointTransform(model, 10, &mtx, &basis);
            FbMem_ZeroBytes(&local_pos, 12);
            NITRO_V4_MtxMultVec43(&local_pos, &mtx, &local_pos);
            vec3_copy(&world_pos, &local_pos);
            BossOctoVec3 axis = OV021_VEC_FROM_ARR(g_BossOctoDiablo_StaticParam_021a0058);
            BossOctoVec3 direction;
            void *player;
            FbMtx33_MultVec(&axis, &basis, &axis);
            axis.y = 0;
            vec3_copy(&direction, &axis);
            G8Vec3_NormalizeInPlace(&direction);
            Math_RotateVecY(&direction, OV021_U16_TABLE_AT(g_BossOctoDiablo_StaticParam_021a0054, OV_S32_AT(state, 0x14)));
            player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(state, 0x20)));
            if (player) {
                BossOctoVec3 player_pos = OV021_VEC_AT(player, 0x9c);
                world_pos.y = player_pos.y;
                G10_Vec3AddInPlace(&world_pos, CurveVec3_ScaleFx32(&direction, &g_BossOctoDiablo_FxTable_021a1510[0]));
                PlayerActor_TeleportVec(g_BossOctoDiablo_FieldPropMgr, &world_pos);
            }
        }
    }

    if (StageEvent_IsTrackEmpty(owner, OV_S32_AT(state, 0x10))) {
        switch (OV_S32_AT(state, 0xc)) {
        case 1: {
            int col_handle;
            StageEvent_StartTrack(owner, OV_S32_AT(state, 0x10), g_BossOctoDiablo_FxTable_021a0084[OV_S32_AT(state, 0x14)], 4096, 0);
            col_handle = OV_S32_AT(state, 0x1c);
            if (col_handle != -1) {
                ColliderMgr_ReleaseHandle(ColliderMgr_GetInstance(), col_handle);
                OV_S32_AT(state, 0x1c) = -1;
            }
            if (OV_S32_AT(state, 0x20) != -1) {
                void *model = G9Actor_GetModelSlot(owner, OV_S32_AT(controller, 0x28));
                if (model) {
                    BossOctoMtx43 mtx;
                    BossOctoMtx33 basis;
                    BossOctoVec3 local_pos, world_pos;
                    G10_ModelGetJointTransform(model, 10, &mtx, &basis);
                    FbMem_ZeroBytes(&local_pos, 12);
                    NITRO_V4_MtxMultVec43(&local_pos, &mtx, &local_pos);
                    vec3_copy(&world_pos, &local_pos);
                    BossOctoVec3 axis = OV021_VEC_FROM_ARR(g_BossOctoDiablo_StaticParam_021a0064);
                    BossOctoVec3 direction;
                    void *player;
                    FbMtx33_MultVec(&axis, &basis, &axis);
                    axis.y = 0;
                    vec3_copy(&direction, &axis);
                    G8Vec3_NormalizeInPlace(&direction);
                    Math_RotateVecY(&direction, OV021_U16_TABLE_AT(g_BossOctoDiablo_StaticParam_021a0054, OV_S32_AT(state, 0x14)));
                    player = ActorReg_GetPlayer(FieldActorMgr_FindSlot(g_BossOctoDiablo_FieldActorMgr, OV_S32_AT(state, 0x20)));
                    if (player) {
                        BossOctoVec3 player_pos = OV021_VEC_AT(player, 0x9c);
                        world_pos.y = player_pos.y;
                        G10_Vec3AddInPlace(&world_pos, CurveVec3_ScaleFx32(&direction, &g_BossOctoDiablo_FxTable_021a1510[0]));
                        PlayerActor_TeleportAndSync(g_BossOctoDiablo_FieldPropMgr, &world_pos);
                    }
                }
            }
            OV_S32_AT(controller, 0x1c) = 4;
            OV_S32_AT(state, 0xc) = 2;
            break;
        }
        case 3:
            StageEvent_StartTrack(owner, OV_S32_AT(state, 0x10), 44, 4096, 0);
            OV_S32_AT(state, 0xc) = 4;
            break;
        }
        OV_S32_AT(state, 0x18) = 0;
    } else if (OV_S32_AT(state, 0xc) == 2 && OV_U32_AT(state, 0x18) > 90) {
        StageEvent_StartTrack(owner, OV_S32_AT(state, 0x10), g_BossOctoDiablo_FxTable_021a008c[OV_S32_AT(state, 0x14)], 4096, 0);
        OV_S32_AT(state, 0xc) = 3;
        if (OV_S32_AT(state, 0x20) == G10_LocalPlayerGetId()) {
            OV021_CALL_VT_SLOT(g_BossOctoDiablo_FieldPropMgr, 46);
            OV_S32_AT(state, 0x20) = -1;
        }
        OV_S32_AT(state, 0x18) = 0;
    }
    OV_U32_AT(state, 0x18)++;
}
#ifdef __cplusplus
}
#endif
