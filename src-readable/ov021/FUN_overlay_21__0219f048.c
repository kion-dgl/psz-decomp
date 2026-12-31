// FUN_overlay_21__0219f048 - readable. matched: src/ov021/FUN_overlay_21__0219f048.c
/* Execute the Phase 2 dive-grab sequence, hitbox checks, and player capture logic. */
#define OV_SELF_0219F048
#define OV_ARM_02001540
#define OV_ARM_0205C8CC
#include "psz_ov021.h"

typedef struct BossOctoDiveCmd {
    unsigned char flags;
    unsigned char pad[3];
    int target;
} BossOctoDiveCmd;

typedef struct BossOctoDiveColBody {
    unsigned char pad[0x34];
    unsigned int flags;
    unsigned int pad2[2];
    int linked;
} BossOctoDiveColBody;

typedef struct BossOctoDiveColEntry {
    int pad[2];
    BossOctoDiveColBody body;
} BossOctoDiveColEntry;

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State07DiveGrabUpdate(char *state)
{
    char *owner = OV_PTR_AT(char *, state, 4);
    char *actor, *effect, *tracks;
    BossOctoDiveColEntry *entry;
    BossOctoVec3 origin, target, direction, origin2, forward, position;
    char *context = OV_PTR_AT(char *, state, 8);
    unsigned int descriptor[13], properties[3];
    BossOctoVec3 center3;
    unsigned int shape[9];
    BossOctoVec3 scaled, scaled2;
    BossOctoDiveCmd cmd;
    short screen[2];
    unsigned int key[2];
    int center2[2], linked, player_id, scale, idx;
    unsigned short angle;

    switch (OV_S32_AT(state, 12)) {
    case 0:
        tracks = OV_PTR_AT(char *, owner, 236);
        for (idx = 0; idx < 2; idx++)
            if (OV_S32_AT(tracks + 188 * idx, 20) != 12)
                OV_S32_AT(tracks + 188 * idx, 24) = 3;
        StageEvent_StartTrack(owner, 0, 12, 4096, 0);
        OV_S32_AT(state, 12) = 1;
        OV_S32_AT(state, 16) = 0;
        break;
    case 2:
        origin = OV021_VEC_AT(owner, 56);
        actor = g_BossOctoDiablo_FieldPropMgr;
        if (actor) {
            player_id = OV_S32_AT(actor, 252);
            if (G10_ActorGetWorldPos(player_id, &target) && !Actor_IsIncapacitated(actor)) {
                linked = -1;
                entry = OV_PTR(BossOctoDiveColEntry *, ColTable_GetSlotTag(ColliderMgr_GetInstance(), OV_S32_AT(state, 28)));
                if (entry) {
                    BossOctoDiveColBody *body = &entry->body;
                    if (body->flags & 1)
                        linked = body->linked;
                }
                vec3_set(&direction, origin.x - target.x, origin.y - target.y, origin.z - target.z);
                direction.y = 0;
                if (!OV_S32_AT(state, 20)) {
                    if (OV_U32_AT(state, 16) > 15 && linked == player_id && !BattlePartyActor_IsDead(actor)) {
                        Mem_FillZeroBytes(&cmd, 0, 8);
                        cmd.target = -1;
                        Mem_FillZeroBytes(&cmd, 0, 8);
                        cmd.target = -1;
                        cmd.flags = 1;
                        cmd.target = player_id;
                        BossOctoDiablo_AiDispatchPayload(context, &cmd);
                        OV_S32_AT(state, 20) = 1;
                    } else {
                        if (direction.x || direction.y || direction.z)
                            StageVec3_NormalizeHw(&direction, &direction);
                        scale = g_BossOctoDiablo_FxTable_021a1924[3];
                        direction.x = OV021_FX_MUL(direction.x, scale);
                        direction.y = OV021_FX_MUL(direction.y, scale);
                        direction.z = OV021_FX_MUL(direction.z, scale);
                        OV_PTR(BossOctoPullActor *, actor)->v42(&direction);
                    }
                }
            }
        }
        SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &origin, 1);
        AudioMgr_PlayStreamSlot(26, 11, screen[0], screen[1], 4);
        break;
    case 3:
        if (HandleTable_IsEmpty(owner))
            StageStateMachine_QueueDefault(context);
        break;
    }

    if (StageEvent_IsTrackEmpty(owner, 0)) {
        if (OV_S32_AT(state, 12) == 1) {
            StageEvent_StartTrack(owner, 0, 13, 4096, 0);
            BossOctoDiablo_SetCoreHitFlags(owner, 1);
            OV_S32_AT(state, 24) = FieldPropMgr_SpawnActor(owner, 2, 0, 0);
            origin2 = OV021_VEC_AT(owner, 56);
            angle = OV_U16_AT(owner, 68);
            OV021_SET_FWD_VEC(forward, angle);
            CurveVec3_ScaleFx32(&scaled, &forward, &g_BossOctoDiablo_FxParam_021a1928);
            G10_Vec3Add(&position, &origin2, &scaled);
            position.y = g_BossOctoDiablo_FxTable_021a1924[2];
            effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 24)));
            if (effect) {
                OV021_VEC_AT(effect, 92) = position;
                OV_U16_AT(effect, 106) = angle;
                EffectNode_RefreshTransform(effect);
                OV_U32_AT(effect, 228) |= 2;
            }
            Col2DQueryWork_Reset(descriptor);
            Col2D_OnNullNotify(descriptor, 8);
            FbMem_ZeroBytes(properties, 12);
            properties[0] = 1;
            properties[1] = 1;
            FbMem_ZeroBytes(key, 8);
            key[1] = OV_U32_AT(owner, 12);
            OV_S32_AT(state, 28) = Col2DMgr_RegisterObject(ColliderMgr_GetInstance(), descriptor, 1, properties, key);
            Col2D_SetSlotGroup(ColliderMgr_GetInstance(), OV_S32_AT(state, 28), 2);
            CurveVec3_ScaleFx32(&scaled2, &forward, &g_BossOctoDiablo_DiveGrabParamScalar);
            G10_Vec3Add(&center3, &origin2, &scaled2);
            center2[0] = center3.x;
            center2[1] = center3.z;
            Col2DObb_InitFromAngle(shape, center2, 77824, 4096, angle);
            ColTable_SetShapeGeom(ColliderMgr_GetInstance(), OV_S32_AT(state, 28), 0, shape);
            OV_S32_AT(state, 12) = 2;
        }
        OV_S32_AT(state, 16) = 0;
    } else if (OV_S32_AT(state, 12) == 2 && OV_U32_AT(state, 16) > 150) {
        OV_S32_AT(context, 128) = 7;
        OV_S32_AT(state, 12) = 3;
        effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 24)));
        if (effect)
            AuraFx_Destroy(effect);
        OV_S32_AT(state, 16) = 0;
    } else if (OV_S32_AT(state, 12) == 2 && OV_S8_AT(context, 268) == 1) {
        OV_S32_AT(context, 140) = OV_S32_AT(context, 272);
        OV_S32_AT(context, 128) = 8;
        OV_S32_AT(state, 12) = 3;
        effect = OV_PTR(char *, HandleTable_ResolveObject(owner, OV_S32_AT(state, 24)));
        if (effect)
            AuraFx_Destroy(effect);
        OV_S32_AT(state, 16) = 0;
    }
    OV_U32_AT(state, 16)++;
}
#ifdef __cplusplus
}
#endif
