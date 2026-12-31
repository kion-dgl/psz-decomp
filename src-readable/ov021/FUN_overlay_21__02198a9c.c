// FUN_overlay_21__02198a9c - readable. matched: src/ov021/FUN_overlay_21__02198a9c.c
/* Advance active ink trails, refresh their effect transforms, and clean up finished trails. */
#define OV_SELF_02198A9C
#include "psz_ov021.h"

struct BossOctoTrailSlot {
    BossOctoVec3 pos_hit;
    BossOctoVec3 pos_eff;
    BossOctoVec3 vel;
    int hit_handle;
    int eff_handle;
    unsigned int timer;
    int active;
};

struct BossOctoTrailEffect {
    char pad00[0x5c];
    BossOctoVec3 pos;
    unsigned short angle;
    char pad6a[0x7a];
    int flags;
};

struct BossOctoTrailActor {
    char pad00[0xd4];
    int phase;
    int state;
    int trail_active;
    int mode;
    int weight_row;
    char pad_e8[0x5c];
    BossOctoVec3 pos_a;
    BossOctoVec3 vel;
    BossOctoVec3 pos_b;
    unsigned short angle;
    unsigned short pad_16a;
    int speed;
    int dist;
    BossOctoTrailSlot trails[5];
    int hit_handle;
    int eff_handle;
};

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_UpdateInkTrails(BossOctoTrailActor *actor)
{
    BossOctoVec3 tmp1, tmp2, tmp3, tmp4, tmp5, tmp6;

    if (!actor->weight_row && actor->phase == 1)
        actor->weight_row = 1;

    if (actor->state) {
        if (actor->state == 1) {
        int changed = 0;
        int over_dist = !(actor->dist < g_BossOctoDiablo_FxTable_021a11c0[18]);
        if (over_dist) {
            ColliderPool_ReleaseSlot(actor, actor->hit_handle);
            actor->hit_handle = -1;
            BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->eff_handle));
            if (eff && actor->mode != 2) {
                eff->flags |= 0x20;
                AuraFx_Destroy(eff);
            }
            actor->state = 3;
            actor->dist = g_BossOctoDiablo_FxZero;
            changed = 1;
        } else if (ColliderPool_GetSlotState(actor, actor->hit_handle) > 0) {
            if (actor->mode == 2) {
                ColliderPool_ReleaseSlot(actor, actor->hit_handle);
                actor->hit_handle = -1;
                actor->state = 4;
                actor->dist = g_BossOctoDiablo_FxZero;
                CurveVec3_ScaleFx32(&tmp1, &actor->vel, &g_BossOctoDiablo_FxParam_021a11f8);
                actor->vel = tmp1;
                actor->vel.y = g_BossOctoDiablo_FxTable_021a11c0[13];
                changed = 1;
            } else if (actor->mode == 0) {
                FieldHandleTable_ReleaseEntry(actor, actor->eff_handle);
                actor->eff_handle = -1;
                ColliderPool_ReleaseSlot(actor, actor->hit_handle);
                actor->hit_handle = -1;
                actor->state = 2;
                actor->dist = g_BossOctoDiablo_FxZero;
                actor->eff_handle = FieldPropMgr_SpawnActor(actor, 5, 0, 0);
                BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->eff_handle));
                if (eff) {
                    CurveVec3_ScaleFx32(&tmp2, &actor->vel, &g_BossOctoDiablo_FxParam_021a11fc);
                    G10_Vec3AddInPlace(&actor->pos_b, &tmp2);
                    actor->pos_b.y = g_BossOctoDiablo_FxZero;
                    eff->pos = actor->pos_b;
                    eff->flags |= 0x4000;
                }
                changed = 1;
            }
        }
        if (!changed) {
            actor->dist += actor->speed;
            CurveVec3_ScaleFx32(&tmp3, &actor->vel, &actor->speed);
            G10_Vec3AddInPlace(&actor->pos_a, &tmp3);
            CurveVec3_ScaleFx32(&tmp4, &actor->vel, &actor->speed);
            G10_Vec3AddInPlace(&actor->pos_b, &tmp4);
            BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->eff_handle));
            if (eff) {
                eff->pos = actor->pos_b;
                if (actor->mode == 2) {
                    actor->angle += 0x2000;
                    eff->angle = actor->angle;
                    EffectNode_RefreshTransform(eff);
                }
                ColliderPool_SetSlotPos(actor, actor->hit_handle, &actor->pos_a);
            }
        }
    } else if (actor->state == 2) {
        if (HandleTable_IsEmpty(actor)) {
            FieldHandleTable_ReleaseEntry(actor, actor->eff_handle);
            actor->eff_handle = -1;
            actor->state = 0;
        }
    } else if (actor->state == 3) {
        if (actor->mode == 2) {
            CurveVec3_ScaleFx32(&tmp5, &actor->vel, &actor->speed);
            G10_Vec3AddInPlace(&actor->pos_b, &tmp5);
            Vec3U32_SubAssign(&actor->vel, &g_BossOctoDiablo_VecParam_021a1224);
            BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->eff_handle));
            if (eff) {
                eff->pos = actor->pos_b;
                actor->angle += 0x2000;
                eff->angle = actor->angle;
                EffectNode_RefreshTransform(eff);
                int below_floor = !(actor->pos_b.y >= g_BossOctoDiablo_FxTable_021a11c0[10]);
                if (below_floor) {
                    ColliderPool_ReleaseSlot(actor, actor->hit_handle);
                    actor->hit_handle = -1;
                    FieldHandleTable_ReleaseEntry(actor, actor->eff_handle);
                    actor->eff_handle = -1;
                    actor->state = 0;
                }
            }
        } else {
            BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->eff_handle));
            if (eff) {
                CurveVec3_ScaleFx32(&tmp6, &actor->vel, &actor->speed);
                G10_Vec3AddInPlace(&actor->pos_b, &tmp6);
                eff->pos = actor->pos_b;
            } else {
                FieldHandleTable_ReleaseEntry(actor, actor->eff_handle);
                actor->eff_handle = -1;
                actor->state = 0;
            }
        }
    } else if (actor->state == 4) {
        G10_Vec3AddInPlace(&actor->pos_b, &actor->vel);
        Vec3U32_SubAssign(&actor->vel, &g_BossOctoDiablo_VecParam_021a1224);
        actor->angle += 0x2000;
        BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->eff_handle));
        if (eff) {
            eff->pos = actor->pos_b;
            eff->angle = actor->angle;
            EffectNode_RefreshTransform(eff);
        }
        {
            int spawn_hit = !(actor->pos_b.y >= g_BossOctoDiablo_FxTable_021a11c0[11]);
            if (spawn_hit && actor->hit_handle == -1) {
                actor->pos_a = actor->pos_b;
                actor->pos_a.y = 0;
                actor->hit_handle = EffectPool_AllocSlot(actor, 7, 0, 0);
                ColliderPool_SetSlotPos(actor, actor->hit_handle, &actor->pos_a);
            }
        }
        {
            int below_floor = !(actor->pos_b.y >= g_BossOctoDiablo_FxTable_021a11c0[10]);
            if (below_floor) {
                ColliderPool_ReleaseSlot(actor, actor->hit_handle);
                actor->hit_handle = -1;
                FieldHandleTable_ReleaseEntry(actor, actor->eff_handle);
                actor->eff_handle = -1;
                actor->state = 0;
            }
        }
    } else if (actor->state == 5) {
        if (HandleTable_IsHandleExpired(actor, actor->eff_handle)) {
            ColliderPool_ReleaseSlot(actor, actor->hit_handle);
            actor->hit_handle = -1;
            FieldHandleTable_ReleaseEntry(actor, actor->eff_handle);
            actor->eff_handle = -1;
            actor->state = 0;
        }
    }
    }

    if (actor->trail_active) {
        int any_active = 0;
        for (int idx = 0; idx < 5; idx++) {
            if (actor->trails[idx].active) {
                G10_Vec3AddInPlace(&actor->trails[idx].pos_hit, &actor->trails[idx].vel);
                G10_Vec3AddInPlace(&actor->trails[idx].pos_eff, &actor->trails[idx].vel);
                BossOctoTrailEffect *eff = OV_PTR(BossOctoTrailEffect *, HandleTable_ResolveObject(actor, actor->trails[idx].eff_handle));
                if (eff)
                    eff->pos = actor->trails[idx].pos_eff;
                ColliderPool_SetSlotPos(actor, actor->trails[idx].hit_handle, &actor->trails[idx].pos_hit);
                actor->trails[idx].timer++;
                if (actor->trails[idx].timer >= 60 || ColliderPool_GetSlotState(actor, actor->hit_handle) > 0) {
                    FieldHandleTable_ReleaseEntry(actor, actor->trails[idx].eff_handle);
                    ColliderPool_ReleaseSlot(actor, actor->trails[idx].hit_handle);
                    BossOctoDiablo_InkTrailReset(&actor->trails[idx]);
                } else
                    any_active = 1;
            }
        }
        if (!any_active)
            actor->trail_active = 0;
    }
}
#ifdef __cplusplus
}
#endif
