// FUN_overlay_21__0219bb84 - readable. matched: src/ov021/FUN_overlay_21__0219bb84.c
/* Execute the multi-stage tentacle slam windup, impact collider, and recovery. */
#define OV_SELF_0219BB84
#define OV_UINT_0219B65C
#define OV_UINT_0207278C
#include "psz_ov021.h"

void BossOctoDiablo_TentState03SlamUpdate(char *state)
{
    char *owner = OV_PTR_AT(char *, state, 4);
    char *tentacle = OV_PTR_AT(char *, state, 8);
    char *camera, *effect;
    BossOctoVec3 sum, base, delta;
    unsigned int angle;
    int sine, cosine, scale;

    switch (OV_U32_AT(state, 12)) {
    case 4:
        BossOctoDiablo_TentacleTrackTarget(tentacle);
        break;
    case 3:
        if (!OV_S32_AT(state, 68) && !OV_S32_AT(tentacle, 8))
            StageAudio_PlayCue(26, 2, 0, 0, 4);
        break;
    case 5:
        if (OV_S32_AT(state, 68) == 7 && !OV_S32_AT(tentacle, 8)) {
            camera = g_BossOctoDiablo_CameraMgr;
            if (camera) {
                camera = OV_PTR_AT(char *, camera, 92);
                if (camera)
                    OV021_VCALL2_VOID(camera, 18, 20480, 10);
            }
        }
        if (OV_S32_AT(state, 68) == 3 && !OV_S32_AT(state, 20)) {
            angle = BossOctoDiablo_TentacleGetWorldYaw(tentacle);
            cosine = g_BossOctoDiablo_SinCosTable[2 * (OV_S32(angle) >> 4) + 1];
            sine = g_BossOctoDiablo_SinCosTable[2 * (OV_S32(angle) >> 4)];
            if (!OV_S32_AT(tentacle, 8))
                StageAudio_PlayCue(26, 3, 0, 0, 4);
            scale = g_BossOctoDiablo_FxParam_021a141c;
            vec3_set(&delta, OV021_FX_MUL(sine, scale), 0, OV021_FX_MUL(cosine, scale));
            base = OV021_VEC_AT(tentacle, 96);
            sum.x = base.x + delta.x;
            sum.y = base.y + delta.y;
            sum.z = base.z + delta.z;
            OV021_VEC_AT(state, 44) = sum;
            OV_S32_AT(state, 36) = EffectPool_AllocSlot(owner, 1, 0, 0);
            ColliderPool_SetSlotPos(owner, OV_S32_AT(state, 36), OV_OFF_T(BossOctoVec3, state, 44));
            ColliderPool_SetSlotYaw(owner, OV_S32_AT(state, 36), angle);
        }
        break;
    case 6:
        if (!OV_S32_AT(tentacle, 8))
            AudioMgr_PlayStreamSlot(26, 20, 0, 0, 4);
        break;
    case 7:
        if (!OV_S32_AT(state, 68) && !OV_S32_AT(tentacle, 8))
            StageAudio_PlayCue(26, 5, 0, 0, 4);
        break;
    }

    if (StageEvent_IsTrackEmpty(owner, OV_S32_AT(state, 16))) {
        switch (OV_U32_AT(state, 12)) {
        case 0:
            StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 26, 4096, 0);
            OV_S32_AT(state, 12) = 1;
            break;
        case 3:
            StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 39, 4096, 0);
            OV_S32_AT(state, 12) = 4;
            break;
        case 5:
            if (!OV_S32_AT(state, 20)) {
                G9EnemyPart_SetHitFlag(owner, OV_S32_AT(tentacle, 44), 1);
                G9EnemyPart_SetHitFlag(owner, OV_S32_AT(tentacle, 48), 1);
                OV_S32_AT(state, 40) = FieldPropMgr_SpawnActor(owner, 14, 0, 0);
                if (OV_S32_AT(state, 40) != g_BossOctoDiablo_InvalidHandleId) {
                    effect = HandleTable_ResolveObject(owner, OV_S32_AT(state, 40));
                    if (effect) {
                        OV021_VEC_AT(effect, 92) = OV021_VEC_AT(state, 44);
                        OV_U32_AT(effect, 228) |= 16384;
                    }
                }
                if (OV_S32_AT(state, 36) != -1) {
                    ColliderPool_ReleaseSlot(owner, OV_S32_AT(state, 36));
                    OV_S32_AT(state, 36) = -1;
                }
            }
            if (OV_U32_AT(state, 20) > 30) {
                if (OV_S32_AT(state, 28) < OV_S32_AT(state, 24)) {
                    StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 38, 4096, 10);
                    OV_S32_AT(state, 12) = 3;
                    G9EnemyPart_SetHitFlag(owner, OV_S32_AT(tentacle, 44), 0);
                    G9EnemyPart_SetHitFlag(owner, OV_S32_AT(tentacle, 48), 0);
                    OV_S32_AT(state, 68) = 0;
                    OV_S32_AT(state, 20) = 0;
                    OV_S32_AT(state, 28)++;
                } else {
                    StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 41, 4096, 0);
                    OV_S32_AT(tentacle, 28) = 3;
                    OV_S32_AT(state, 12) = 6;
                }
            } else
                OV_U32_AT(state, 20)++;
            break;
        case 7:
            StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 27, 4096, 0);
            if (!OV_S32_AT(tentacle, 8))
                StageAudio_PlayCue(26, 6, 0, 0, 4);
            OV_S32_AT(state, 12) = 2;
            break;
        case 2:
            OV_S32_AT(tentacle, 24) = 2;
            break;
        }
        OV_S32_AT(state, 68) = 0;
    } else if (OV_S32_AT(state, 12) == 1 && OV_U32_AT(state, 68) > 60) {
        StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 38, 4096, 10);
        OV_S32_AT(state, 12) = 3;
        G9EnemyPart_SetHitFlag(owner, OV_S32_AT(tentacle, 44), 0);
        G9EnemyPart_SetHitFlag(owner, OV_S32_AT(tentacle, 48), 0);
        OV_S32_AT(state, 68) = 0;
    } else if (OV_S32_AT(state, 12) == 4 && OV_U32_AT(state, 68) > 60) {
        StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 40, 4096, 0);
        OV_S32_AT(state, 12) = 5;
        OV_S32_AT(state, 68) = 0;
    } else if (OV_S32_AT(state, 12) == 6 && OV_U32_AT(state, 68) > 60) {
        StageEvent_StartTrack(owner, OV_S32_AT(state, 16), 42, 4096, 10);
        OV_S32_AT(state, 12) = 7;
        OV_S32_AT(state, 68) = 0;
    } else
        OV_U32_AT(state, 68)++;
}
