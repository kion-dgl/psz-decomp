// FUN_overlay_21__021983f4 - readable. matched: src/ov021/FUN_overlay_21__021983f4.c
/* Spawn and configure ink projectile trails according to quest difficulty and firing mode. */
#define OV_SELF_021983F4
#define OV_CUSTOM_02091CC0
#define OV_SRET_REF_02091CC0
#include "psz_ov021.h"
#pragma block_assign on
#pragma always_inline on

struct BossOctoInkTrailRec {
    BossOctoVec3 hit_pos;
    BossOctoVec3 eff_pos;
    BossOctoVec3 vel;
    int hit_id;
    int eff_id;
    int timer;
    int active;
};

struct BossOctoSpawnEffect {
    unsigned char pad00[0x50];
    BossOctoVec3 scale;
    BossOctoVec3 pos;
    unsigned char pad68[2];
    unsigned short yaw;
    unsigned char pad6c[0x78];
    unsigned int flags;
};

struct BossOctoSpawnOwner {
    unsigned char pad00[0x88];
    unsigned int roll_value;
};

struct BossOctoSpawnActor {
    unsigned char pad00[0x10];
    BossOctoSpawnOwner *owner;
    unsigned char pad14[0x24];
    BossOctoVec3 pos;
    unsigned short yaw;
    unsigned char pad46[0x92];
    int main_state;
    int fan_state;
    int attack_type;
    int weight_row;
    unsigned char pad_e8[0x2c];
    int special_flag;
    unsigned char pad_118[0x2c];
    BossOctoVec3 hit_pos;
    BossOctoVec3 dir;
    BossOctoVec3 eff_pos;
    unsigned short spin_angle;
    unsigned short pad_16a;
    int move_speed;
    int travel_dist;
    BossOctoInkTrailRec trails[5];
    int main_hit_id;
    int main_eff_id;
};

static inline void BossOcto_SetVec3(BossOctoVec3 &dst, int vx, int vy, int vz) { dst.x = vx; dst.y = vy; dst.z = vz; }
static inline int BossOcto_FxSin(unsigned short ang) { return g_BossOctoDiablo_SinCosTable[(ang >> 4) * 2]; }
static inline int BossOcto_FxCos(unsigned short ang) { return g_BossOctoDiablo_SinCosTable[(ang >> 4) * 2 + 1]; }
static inline void BossOcto_AddVecEq(BossOctoVec3 &dst, const BossOctoVec3 &rhs) { G10_Vec3AddInPlace(&dst, &rhs); }

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_SpawnInkTrails(BossOctoSpawnActor *actor, int mode)
{
    if (mode == 0 && actor->main_state == 0) {
        unsigned int sum = 0;
        int idx = 0;
        unsigned int roll_val = actor->owner->roll_value;
        for (; idx < 3; idx++) {
            unsigned int weight = OV021_WEIGHT_AT(g_BossOctoDiablo_StaticParam_0219fff4, actor->weight_row, idx);
            if (weight) {
                sum += weight;
                if (roll_val < sum) {
                    actor->attack_type = idx;
                    break;
                }
            }
        }

        BossOctoVec3 origin = actor->pos;
        unsigned short angle = actor->yaw;
        BossOctoVec3 forward;
        int tbl_idx = (OV_S32(angle) >> 4) << 1;
        forward.x = g_BossOctoDiablo_SinCosTable[tbl_idx];
        forward.y = 0;
        forward.z = g_BossOctoDiablo_SinCosTable[tbl_idx + 1];

        actor->hit_pos = origin;
        if (actor->attack_type == 2)
            BossOcto_AddVecEq(actor->hit_pos, CurveVec3_ScaleFx32(forward, g_BossOctoDiablo_FxParam_021a1200));
        else
            BossOcto_AddVecEq(actor->hit_pos, CurveVec3_ScaleFx32(forward, g_BossOctoDiablo_FxParam_021a1204));

        actor->eff_pos = origin;
        actor->eff_pos.y = g_BossOctoDiablo_FxTable_021a11c0[19];
        actor->dir = forward;

        int cue_id = 0;
        if (actor->special_flag) {
            actor->main_hit_id = EffectPool_AllocSlot(actor, 14, 0, 0);
            actor->main_eff_id = FieldPropMgr_SpawnActor(actor, 7, 0, 0);
            BossOcto_AddVecEq(actor->hit_pos, CurveVec3_ScaleFx32(forward, g_BossOctoDiablo_FxParam_021a11d4));
            ColliderPool_SetSlotPos(actor, actor->main_hit_id, &actor->hit_pos);
            ColliderPool_SetSlotYaw(actor, actor->main_hit_id, angle);
            {
                short screen[2];
                SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &origin, 1);
                StageAudio_PlayCue(26, 4, screen[0], screen[1], 4);
            }
            BossOctoSpawnEffect *effect = OV_PTR(BossOctoSpawnEffect *, HandleTable_ResolveObject(actor, actor->main_eff_id));
            if (effect) {
                effect->pos = actor->eff_pos;
                effect->yaw = angle;
                EffectNode_RefreshTransform(effect);
                effect->scale = g_BossOctoDiablo_VecParam_021a123c;
            }
            actor->attack_type = 0;
            actor->main_state = 5;
        } else {
            switch (actor->attack_type) {
            case 0:
                actor->main_hit_id = EffectPool_AllocSlot(actor, 5, 0, 0);
                actor->main_eff_id = FieldPropMgr_SpawnActor(actor, 0, 0, 0);
                actor->move_speed = g_BossOctoDiablo_FxTable_021a11c0[22];
                cue_id = 12;
                break;
            case 1:
                actor->main_hit_id = EffectPool_AllocSlot(actor, 6, 0, 0);
                actor->main_eff_id = FieldPropMgr_SpawnActor(actor, 8, 0, 0);
                actor->move_speed = g_BossOctoDiablo_FxTable_021a11c0[21];
                cue_id = 12;
                break;
            case 2:
                actor->main_hit_id = EffectPool_AllocSlot(actor, 7, 0, 0);
                actor->main_eff_id = FieldPropMgr_SpawnActor(actor, 1, 0, 0);
                actor->move_speed = g_BossOctoDiablo_FxTable_021a11c0[20];
                cue_id = 8;
                break;
            }
            ColliderPool_SetSlotPos(actor, actor->main_hit_id, &actor->hit_pos);
            {
                short screen[2];
                SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &origin, 1);
                StageAudio_PlayCue(26, cue_id, screen[0], screen[1], 4);
            }
            actor->spin_angle = 0;
            BossOctoSpawnEffect *effect = OV_PTR(BossOctoSpawnEffect *, HandleTable_ResolveObject(actor, actor->main_eff_id));
            if (effect) {
                effect->pos = actor->eff_pos;
                effect->yaw = angle;
                EffectNode_RefreshTransform(effect);
                effect->flags |= 2;
                int diff_kind = StageQuest_GetDifficulty(actor);
                if (actor->attack_type == 1 && diff_kind == 2) {
                    ColliderPool_SetSlotModeZero(actor, actor->main_hit_id, g_BossOctoDiablo_FxTable_021a11c0[8]);
                    effect->scale = g_BossOctoDiablo_VecParam_021a1230;
                }
            }
            actor->travel_dist = g_BossOctoDiablo_FxZero;
            actor->main_state = 1;
        }
    }

    if (mode == 1 && actor->fan_state == 0) {
        BossOctoVec3 point = actor->pos;
        int any_spawned = 0;
        unsigned short yaw = actor->yaw;
        for (int idx = 0; idx < 5; idx++) {
            unsigned short angle = OV_U16(yaw + BOSS_OCTO_INK_FAN_BASE);
            angle = OV_U16(angle + OV_U16(idx * BOSS_OCTO_INK_FAN_STEP));
            angle = OV_U16(angle + StageActor_RandRange(actor, BOSS_OCTO_INK_FAN_JITTER));
            BossOctoVec3 forward;
            BossOcto_SetVec3(forward, BossOcto_FxSin(angle), 0, BossOcto_FxCos(angle));
            BossOcto_AddVecEq(point, CurveVec3_ScaleFx32(forward, g_BossOctoDiablo_FxParam_021a11d8));
            actor->trails[idx].hit_pos = point;
            point.y = g_BossOctoDiablo_FxTable_021a11c0[9];
            actor->trails[idx].eff_pos = point;
            actor->trails[idx].vel = CurveVec3_ScaleFx32(forward, g_BossOctoDiablo_InkSpeedTableSym[0]);
            actor->trails[idx].hit_id = EffectPool_AllocSlot(actor, 12, 0, 0);
            actor->trails[idx].eff_id = FieldPropMgr_SpawnActor(actor, 6, 0, 0);
            if (actor->trails[idx].hit_id != -1 && actor->trails[idx].eff_id != -1) {
                ColliderPool_SetSlotPos(actor, actor->trails[idx].hit_id, &actor->trails[idx].hit_pos);
                BossOctoSpawnEffect *effect = OV_PTR(BossOctoSpawnEffect *, HandleTable_ResolveObject(actor, actor->trails[idx].eff_id));
                if (effect) {
                    effect->pos = actor->trails[idx].eff_pos;
                    effect->yaw = angle;
                    EffectNode_RefreshTransform(effect);
                    BossOctoVec3 size = effect->scale;
                    G8Vec3_ScaleByFx(&size, &g_BossOctoDiablo_FxParam_021a11dc);
                    effect->scale = size;
                    effect->flags |= 2;
                }
                actor->trails[idx].timer = 0;
                actor->trails[idx].active = 1;
                any_spawned = 1;
            } else {
                if (actor->trails[idx].eff_id != -1)
                    FieldHandleTable_ReleaseEntry(actor, actor->trails[idx].eff_id);
                if (actor->trails[idx].hit_id != -1)
                    ColliderPool_ReleaseSlot(actor, actor->trails[idx].hit_id);
                BossOctoDiablo_InkTrailReset(&actor->trails[idx]);
            }
        }
        if (any_spawned)
            actor->fan_state = 1;
    }
}
#ifdef __cplusplus
}
#endif
