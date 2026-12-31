// FUN_overlay_30__02198d68 - readable. matched: src/ov030/FUN_overlay_30__02198d68.c
/* Pick a randomized Eulad strafe direction away from close targets or toward distant ones. */
#define OV_SELF_02198D68
#define OV030_ARM_MATH_PRAGMA
#include "psz_ov030.h"

void EnemyShrine_EuladStrafePickDir(EnemyShrineEuladStrafeState *state)
{
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    EnemyShrineVec3 actor_pos = state->actor->pos;
    EnemyShrineVec3 target_pos;

    if (EnemyShrine_EuladAiGetTargetPos(ai, &target_pos) == 1) {
        EnemyShrineVec3 delta_vec;
        unsigned short heading;
        int thresh_sq;
        long long dy, dx, dz;
        int dz2, dx2, dy2, is_close, sc_idx;
        EnemyShrineVec3 dir_vec;

        G10_Vec3Sub(&delta_vec, &target_pos, &actor_pos);
        heading = AT1_FX_Atan2Idx(delta_vec.x, delta_vec.z);
        Fx32_MulToDst(&thresh_sq, &g_EnemyShrine_EuladStrafeDistThresh, &g_EnemyShrine_EuladStrafeDistThresh);
        dy = delta_vec.y;
        dx = delta_vec.x;
        dz = delta_vec.z;
        dz2 = OV030_FX_SQ_I(dz);
        dx2 = OV030_FX_SQ_I(dx);
        dy2 = OV030_FX_SQ_I(dy);
        is_close = !(dz2 + (dx2 + dy2) >= thresh_sq);
        if (OV030_BOOL_NEZ(is_close))
            heading += FieldRand_Mod(0x8000) + ENEMY_SHRINE_ANGLE_QUARTER;
        else
            heading += FieldRand_Mod(0x4000) - 0x2000;
        sc_idx = (heading >> 4) * 2;
        dir_vec.x = g_EnemyShrine_SinCosTable[sc_idx];
        dir_vec.y = 0;
        dir_vec.z = g_EnemyShrine_SinCosTable[sc_idx + 1];
        state->move_dir = dir_vec;
    } else
        state->move_dir = g_EnemyShrine_ZeroVec;
}
