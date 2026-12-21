// FUN_overlay_21__0219e7cc - readable. matched: src/ov021/FUN_overlay_21__0219e7cc.c
/* Execute the spinning vortex attack, updating pull distance, hit flags, and aura effects. */
#define OV_SELF_0219E7CC
#define OV_CUSTOM_021A17DC
#define OV_CUSTOM_FX_ZERO_VOL
#include "psz_ov021.h"

struct BossOctoVortexPart {
    unsigned char pad0[0x2c];
    int part_id0;
    int part_id1;
    unsigned char pad1[0x10];
    BossOctoVolFx radius;
    unsigned char pad2[0x74];
    inline void SetRadius(BossOctoVolFx val) { radius = val; }
    inline BossOctoVolFx GetRadius() const { return radius; }
};

struct BossOctoVortexActor {
    unsigned char pad0[0xfc];
    BossOctoVec3 pos;
    unsigned short yaw;
};

struct BossOctoVortexEffect {
    unsigned char pad0[0x5c];
    BossOctoVec3 pos;
    unsigned short pad68;
    unsigned short yaw;
    unsigned char pad6c[0x78];
    int flags;
};

struct BossOctoVortexOwner {
    unsigned char pad0[0x80];
    int next_state;
};

struct BossOctoVortexState {
    int vtable;
    BossOctoVortexActor *actor;
    BossOctoVortexOwner *owner;
    int phase;
    BossOctoVortexPart *parts;
    int eff_id;
    int hit_id;
    unsigned short spin_vel;
    unsigned short pad_1e;
    unsigned int frame;
    BossOctoVolFx dist;
};

#ifdef __cplusplus
extern "C" {
#endif
void BossOctoDiablo_State16VortexSpinUpdate(BossOctoVortexState *state)
{
    BossOctoVortexActor *actor = state->actor;
    switch (state->phase) {
    case 0:
        if (state->dist > g_BossOctoDiablo_FxTable_021a17dc[0]) {
            int idx;
            for (idx = 0; idx < 4; idx++) {
                G9EnemyPart_SetHitFlag(actor, state->parts[idx].part_id0, 0);
                G9EnemyPart_SetHitFlag(actor, state->parts[idx].part_id1, 0);
            }
            state->phase = 1;
        } else {
            int idx;
            for (idx = 0; idx < 4; idx++)
                state->parts[idx].SetRadius(state->parts[idx].radius - g_BossOctoDiablo_FxTable_021a17dc[1]);
            state->dist.v[0] += g_BossOctoDiablo_FxTable_021a17dc[1].v[0];
        }
        break;
    case 1: {
        BossOctoVec3 pos = actor->pos;
        unsigned int frame = state->frame;
        if (frame < 30)
            state->spin_vel += 80;
        else if (frame == 30) {
            unsigned short yaw = actor->yaw;
            state->hit_id = EffectPool_AllocSlot(actor, 11, 0, 0);
            ColliderPool_SetSlotPos(actor, state->hit_id, &pos);
            state->eff_id = FieldPropMgr_SpawnActor(actor, 3, 0, 0);
            BossOctoVortexEffect *eff = OV_PTR(BossOctoVortexEffect *, HandleTable_ResolveObject(actor, state->eff_id));
            if (eff) {
                eff->pos = pos;
                eff->yaw = yaw;
                EffectNode_RefreshTransform(eff);
                eff->flags |= 2;
            }
        } else if (frame > 30 && frame < 90) {
            short screen[2];
            SubHud_CalcSpatialAudio(screen, SubHud_GetGlobalContext(), &pos, 0);
            AudioMgr_PlayStreamSlot(26, 1, 0, screen[1], 4);
        } else if (frame == 90) {
            if (state->eff_id != -1) {
                FieldHandleTable_ReleaseEntry(actor, state->eff_id);
                state->eff_id = -1;
            }
            if (state->hit_id != -1) {
                ColliderPool_ReleaseSlot(actor, state->hit_id);
                state->hit_id = -1;
            }
        } else if (frame > 90 && frame < 120)
            state->spin_vel -= 80;
        else if (frame == 120) {
            int idx;
            for (idx = 0; idx < 4; idx++) {
                G9EnemyPart_SetHitFlag(actor, state->parts[idx].part_id0, 1);
                G9EnemyPart_SetHitFlag(actor, state->parts[idx].part_id1, 1);
            }
            state->phase = 2;
        }
        actor->yaw = OV_U16(state->spin_vel + actor->yaw);
        state->frame++;
        break;
    }
    case 2:
        if (state->dist < g_BossOctoDiablo_FxZero) {
            BossOctoVortexOwner *owner = state->owner;
            owner->next_state = 1;
            StageStateMachine_QueueDefault(owner);
        } else {
            int idx;
            for (idx = 0; idx < 4; idx++)
                state->parts[idx].SetRadius(state->parts[idx].radius + g_BossOctoDiablo_FxTable_021a17dc[1]);
            state->dist.v[0] -= g_BossOctoDiablo_FxTable_021a17dc[1].v[0];
        }
        break;
    }
}
#ifdef __cplusplus
}
#endif
