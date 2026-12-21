// FUN_overlay_29__0219a038 - readable. matched: src/ov029/FUN_overlay_29__0219a038.c
/* Compute the world-space offset from a follower Korse to its Akorse formation slot. */
#define OV_SELF_0219A038
#include "psz_ov029.h"

int EnemyArca_KorseCalcFormationOffset(EnemyArcaStateBase *state, int slot_idx, EnemyArcaVec3 *out_offset)
{
    struct {
        int rank_mult;
        int spacing;
        EnemyArcaVec3 scaled;
        EnemyArcaVec3 combined;
        EnemyArcaVec3 leader_fwd;
        EnemyArcaVec3 leader_delta;
    } frame;
    void *actor = state->actor;
    int leader_id = g_EnemyArca_KorseLeaderId;

    if (!StageActor_GetDeltaToTarget(actor, leader_id, &frame.leader_delta))
        return 0;
    if (!PartyActor_GetForwardVector(actor, leader_id, &frame.leader_fwd))
        return 0;
    if (slot_idx < 0 || slot_idx >= 4)
        return 0;
    frame.rank_mult = (slot_idx / 2 + 1) << 12;
    Fx32_MulToDst(&frame.spacing, &g_EnemyArca_KorseFormationSpacing, &frame.rank_mult);
    Math_RotateVecY(&frame.leader_fwd, OV_U16(slot_idx % 2 == 0 ? 0x3000 : 0xd000));
    CurveVec3_ScaleFx32(&frame.scaled, &frame.leader_fwd, &frame.spacing);
    vec3_set(&frame.combined,
        frame.leader_delta.x + frame.scaled.x,
        frame.leader_delta.y + frame.scaled.y,
        frame.leader_delta.z + frame.scaled.z);
    *out_offset = frame.combined;
    return 1;
}
