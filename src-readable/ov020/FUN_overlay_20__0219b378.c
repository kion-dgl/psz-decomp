// FUN_overlay_20__0219b378 - readable. matched: src/ov020/FUN_overlay_20__0219b378.c
/* Advance swoop approach, trigger dive breath/shockwave effects and SFX, and switch to plunge. */
#define OV_SELF_0219B378
#include "psz_ov020.h"

void BossReyburn_SwoopDiveUpdateApproach(unsigned char *self)
{
    unsigned char *actor = *OV_PTR(unsigned char **, (self + 4));
    unsigned char *effect;
    int progress, angle, sine, handle;
    short screen[2];
    int scaled, difference;
    if (BossReyburn_FlightHasSplinePath(actor)) {
        progress = BossReyburn_FlightGetSplineProgress(actor);
        if (*OV_PTR(int *, (self + 16)) == 0 && OV020_ENUM_RAW(progress > 0x800)) {
            StageEvent_StartTrack(actor, 0, 20, 0x1000, 10);
            *OV_PTR(int *, (self + 16)) = 1;
            *OV_PTR(int *, (self + 56)) = EffectPool_AllocSlot(actor, 0, 0, 0);
        }
        difference = g_BossReyburn_DiveParams[13] - g_BossReyburn_DiveParams[14];
        Fx32_MulToDst(&scaled, &difference, &progress);
        BossReyburn_FlightSetTargetSpeed(actor, scaled + g_BossReyburn_DiveParams[14]);
        angle = (int)(((long long)progress * 0x8000 + 2048) >> 12);
        sine = g_BossReyburn_SinCosTable[(angle >> 4) * 2];
        BossReyburn_FlightSetPitchBias(actor, (unsigned short)(((long long)sine * 0x1000 + 2048) >> 12));
    } else {
        const BossReyburnVec3 *actor_pos;
        BossReyburn_FlightSetPitchBias(actor, 0);
        actor_pos = (const BossReyburnVec3 *)(actor + 56);
        handle = FieldPropMgr_SpawnActor(actor, 7, 0, 0);
        effect = OV_U8PTR(HandleTable_ResolveObject(actor, handle));
        if (effect) {
            *(BossReyburnVec3 *)(effect + 92) = *actor_pos;
            *OV_PTR(unsigned short *, (effect + 106)) = *OV_PTR(unsigned short *, (actor + 68));
            EffectNode_RefreshTransform(effect);
            if ((g_BossReyburn_DiveInitGuards[1] & 1) == 0) {
                g_BossReyburn_DiveParams[11] = 0x1400;
                g_BossReyburn_DiveInitGuards[1] |= 1;
            }
            if ((g_BossReyburn_DiveInitGuards[2] & 1) == 0) {
                g_BossReyburn_DiveParams[15] = g_BossReyburn_DiveParams[11];
                g_BossReyburn_DiveParams[16] = g_BossReyburn_DiveParams[11];
                g_BossReyburn_DiveParams[17] = g_BossReyburn_DiveParams[11];
                g_BossReyburn_DiveInitGuards[2] |= 1;
            }
            *(BossReyburnVec3 *)(effect + 80) = g_BossReyburn_DiveFxScaleVec;
        }
        SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), actor_pos, 1);
        StageAudio_PlayCue(25, 3, screen[0], screen[1], 4);
        BossReyburn_SwoopDiveCalcImpactTime(self);
        *OV_PTR(int *, (self + 12)) = 1;
    }
}
