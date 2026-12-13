// FUN_overlay_21__0219dc6c - readable. matched: src/ov021/FUN_overlay_21__0219dc6c.c
/* Run the multi-stage ink barrage attack, player target queries, and camera shakes. */
#define OV_SELF_0219DC6C
#define OV_ARM_0205C8CC
#include "psz_ov021.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State06InkBarrageUpdate(char *state)
{
    BossOctoVec3 target1, target2, target3, position3, forward3;
    BossOctoTargetQuery query;
    BossOctoVec3 actor_pos, delta, target45, forward6, position6a, scaled6b, position6c, move6c, scaled10;
    char *owner = OV_PTR_AT(char *, state, 4);
    BossOctoVec3 pos_sw2, fwd_sw2, vel_sw2, scaled3, move6a, scaled6c, scaled_sw2, move6b, move10;
    short screen3[2], screen6a[2], screen6c[2];
    char *context = OV_PTR_AT(char *, state, 8);
    char *effect, *actor, *manager, *tracks;
    BossOctoShakeCam *camera;
    unsigned short angle;
    int idx, ready, player_id;

    switch (OV_U32_AT(state, 12)) {
    case 0:
        tracks = OV_PTR_AT(char *, owner, 236);
        for (idx = 0; idx < 4; idx++)
            OV_S32_AT(tracks + 188 * idx, 24) = 3;
        OV_S32_AT(state, 12) = 1;
        OV_S32_AT(state, 28) = 0;
        break;
    case 1:
        if (OV_U32_AT(state, 28) > 30) {
            if (BossOctoDiablo_AiQueryTargetPos(context, &target1))
                ready = BossOctoDiablo_TurnTowardTarget(owner, &target1, 512, 0);
            else
                ready = 1;
            if (ready) {
                StageEvent_StartTrack(owner, 0, 12, 4096, 0);
                OV_S32_AT(state, 12) = 2;
            }
        }
        break;
    case 2:
        if (BossOctoDiablo_AiQueryTargetPos(context, &target2))
            BossOctoDiablo_TurnTowardTarget(owner, &target2, 128, 0);
        break;
    case 3:
        if (BossOctoDiablo_AiQueryTargetPos(context, &target3)) {
            BossOctoDiablo_TurnTowardTarget(owner, &target3, 128, 0);
            position3 = OV021_VEC_AT(owner, 252);
            angle = OV_U16_AT(owner, 264);
            OV021_SET_FWD_VEC(forward3, angle);
            CurveVec3_ScaleFx32(&scaled3, &forward3, &g_BossOctoDiablo_FxParam_021a16f4);
            G10_Vec3AddInPlace(&position3, &scaled3);
            position3.y = g_BossOctoDiablo_FxTable_021a16ec[3];
            effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 32)));
            if (effect) {
                OV021_VEC_AT(effect, 92) = position3;
                OV_U16_AT(effect, 106) = angle;
                EffectNode_RefreshTransform(effect);
            }
            actor = g_BossOctoDiablo_FieldPropMgr;
            player_id = OV_S32_AT(actor, 252);
            query.target_id = -1;
            query.min_range = 0;
            query.max_range = 0;
            query.origin = g_BossOctoDiablo_ZeroVec;
            query.yaw = 0;
            query.half_angle = 0;
            query.flags = 0;
            query.origin = position3;
            query.yaw = angle;
            query.half_angle = 8192;
            query.flags |= 4;
            query.min_range = 102400;
            query.flags |= 1;
            query.max_range = 1638400;
            query.flags |= 2;
            query.target_id = player_id;
            if (TargetQuery_TestRangeCone(&query) && G10_ActorGetWorldPos(player_id, &actor_pos)) {
                vec3_set(&delta,
                    OV_S32(OV_U32(position3.x) - OV_U32(actor_pos.x)),
                    OV_S32(OV_U32(position3.y) - OV_U32(actor_pos.y)),
                    OV_S32(OV_U32(position3.z) - OV_U32(actor_pos.z)));
                delta.y = 0;
                if (delta.x || delta.y || delta.z)
                    StageVec3_NormalizeHw(&delta, &delta);
                CurveSpline_ScaleVec3InPlace(&delta, &g_BossOctoDiablo_InkBarrageScaleSym);
                OV_PTR(BossOctoPullActor *, actor)->v42(&delta);
            }
            SubHud_CalcSpatialAudio(screen3, SubHud_GetGlobalContext(), &position3, 0);
            AudioMgr_PlayStreamSlot(26, 11, 0, screen3[1], 4);
        }
        break;
    case 4:
    case 5:
        if (BossOctoDiablo_AiQueryTargetPos(context, &target45))
            BossOctoDiablo_TurnTowardTarget(owner, &target45, 48, 0);
        break;
    case 6:
        if (OV_U32_AT(state, 28) == 20) {
            angle = OV_U16_AT(owner, 68);
            OV021_SET_FWD_VEC(forward6, angle);
            move6a = forward6;
            Math_RotateVecY(&move6a, 32768);
            OV021_VEC_AT(state, 16) = move6a;
            position6a = OV021_VEC_AT(owner, 252);
            SubHud_CalcSpatialAudio(screen6a, SubHud_GetGlobalContext(), &position6a, 0);
            AudioMgr_PlayStreamSlot(26, 4, 0, screen6a[1], 4);
        }
        if (OV_U32_AT(state, 28) >= 20 && OV_U32_AT(state, 28) < 35) {
            CurveVec3_ScaleFx32(&scaled6b, OV_OFF_PTR(state, 16), &g_BossOctoDiablo_FxParam_021a1704);
            G10_Vec3Add(&move6b, OV_OFF_PTR(owner, 56), &scaled6b);
            G8EnemyActor_SetPos(owner, &move6b);
        }
        if (OV_U32_AT(state, 28) == 35) {
            StageEvent_StartTrack(owner, 0, 18, 4096, 0);
            OV_S32_AT(state, 12) = 7;
            position6c = OV021_VEC_AT(owner, 252);
            SubHud_CalcSpatialAudio(screen6c, SubHud_GetGlobalContext(), &position6c, 1);
            StageAudio_PlayCue(26, 14, screen6c[0], screen6c[1], 4);
            OV_S32_AT(state, 36) = FieldPropMgr_SpawnActor(owner, 14, 0, 0);
            if (OV_S32_AT(state, 36) != g_BossOctoDiablo_InvalidHandleId) {
                CurveVec3_ScaleFx32(&scaled6c, OV_OFF_PTR(state, 16), &g_BossOctoDiablo_FxParam_021a16f0);
                G10_Vec3Add(&move6c, &position6c, &scaled6c);
                effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 36)));
                if (effect) {
                    OV021_VEC_AT(effect, 92) = move6c;
                    OV_U32_AT(effect, 228) |= 16384;
                }
            }
            manager = g_BossOctoDiablo_CameraMgr;
            if (manager) {
                camera = OV_PTR_AT(BossOctoShakeCam *, manager, 92);
                if (camera)
                    camera->c18(12288, 10);
            }
        }
        break;
    case 10:
        if (OV_U32_AT(state, 28) > 25) {
            OV_S32_AT(context, 128) = 1;
            StageStateMachine_QueueDefault(context);
        } else {
            CurveVec3_ScaleFx32(&scaled10, OV_OFF_PTR(state, 16), &g_BossOctoDiablo_FxParam_021a1700);
            G10_Vec3Add(&move10, OV_OFF_PTR(owner, 56), &scaled10);
            G8EnemyActor_SetPos(owner, &move10);
        }
        break;
    }

    if (StageEvent_IsTrackEmpty(owner, 0)) {
        switch (OV_U32_AT(state, 12)) {
        case 2:
            StageEvent_StartTrack(owner, 0, 13, 4096, 0);
            BossOctoDiablo_SetCoreHitFlags(owner, 1);
            OV_S32_AT(state, 32) = FieldPropMgr_SpawnActor(owner, 2, 0, 0);
            pos_sw2 = OV021_VEC_AT(owner, 56);
            angle = OV_U16_AT(owner, 68);
            OV021_SET_FWD_VEC(fwd_sw2, angle);
            CurveVec3_ScaleFx32(&scaled_sw2, &fwd_sw2, &g_BossOctoDiablo_FxParam_021a16f4);
            G10_Vec3AddInPlace(&pos_sw2, &scaled_sw2);
            pos_sw2.y = g_BossOctoDiablo_FxTable_021a16ec[3];
            effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 32)));
            if (effect) {
                OV021_VEC_AT(effect, 92) = pos_sw2;
                OV_U16_AT(effect, 106) = angle;
                EffectNode_RefreshTransform(effect);
                OV_U32_AT(effect, 228) |= 2;
                vel_sw2 = OV021_VEC_AT(effect, 80);
                CurveSpline_ScaleVec3InPlace(&vel_sw2, &g_BossOctoDiablo_FxParam_021a16fc);
                OV021_VEC_AT(effect, 80) = vel_sw2;
            }
            OV_S32_AT(state, 12) = 3;
            break;
        case 4:
            StageEvent_StartTrack(owner, 0, 16, 4096, 0);
            OV_S32_AT(state, 12) = 5;
            break;
        case 6:
            StageEvent_StartTrack(owner, 0, 18, 4096, 0);
            OV_S32_AT(state, 12) = 7;
            break;
        case 7:
            StageEvent_StartTrack(owner, 0, 2, 4096, 0);
            OV_S32_AT(state, 12) = 8;
            break;
        case 9:
            StageEvent_StartTrack(owner, 0, 1, 4096, 0);
            BossOctoDiablo_SetCoreHitFlags(owner, 0);
            Math_RotateVecY(OV_OFF_PTR(state, 16), 32768);
            OV_S32_AT(state, 12) = 10;
            break;
        }
        OV_S32_AT(state, 28) = 0;
    } else if (OV_S32_AT(state, 12) == 3 && OV_U32_AT(state, 28) > 90) {
        StageEvent_StartTrack(owner, 0, 15, 4096, 0);
        OV_S32_AT(state, 12) = 4;
        FieldHandleTable_ReleaseEntry(owner, OV_S32_AT(state, 32));
        OV_S32_AT(state, 32) = -1;
        OV_S32_AT(state, 28) = 0;
    } else if (OV_S32_AT(state, 12) == 5 && OV_U32_AT(state, 28) > 15) {
        StageEvent_StartTrack(owner, 0, 17, 4096, 0);
        OV_S32_AT(state, 12) = 6;
        OV_S32_AT(state, 28) = 0;
    } else if (OV_S32_AT(state, 12) == 8 && OV_U32_AT(state, 28) > 180) {
        StageEvent_StartTrack(owner, 0, 4, 4096, 0);
        OV_S32_AT(state, 12) = 9;
        OV_S32_AT(state, 28) = 0;
    }
    OV_U32_AT(state, 28)++;
}
#ifdef __cplusplus
}
#endif
