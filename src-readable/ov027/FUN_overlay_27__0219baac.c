// FUN_overlay_27__0219baac - readable. matched: src/ov027/FUN_overlay_27__0219baac.c
/* Enter the Tiger spawn state: step back along forward vector, play track 0, disable collider. */
#define OV_SELF_0219BAAC
#include "psz_ov027.h"

void EnemyMakara_TigerSpawnEnter(EnemyMakaraTigerSpawnState *state)
{
    void *actor = state->actor;
    EnemyMakaraVec3 fwd, back_offset, entry_vel;
    int scale;
    G8EnemyActor_GetForward(actor, &fwd);
    scale = g_EnemyMakara_TigerSpawnParams[0];
    fwd.x = OV027_FX_MUL_I(fwd.x, scale);
    fwd.y = OV027_FX_MUL_I(fwd.y, scale);
    fwd.z = OV027_FX_MUL_I(fwd.z, scale);
    back_offset = fwd;
    Math_RotateVecY(&back_offset, ENEMY_MAKARA_ANGLE_HALF);
    EnemyMakara_TigerMoveByDir(actor, &back_offset);
    if (fwd.x || fwd.y || fwd.z)
        StageVec3_NormalizeHw(&fwd, &fwd);
    scale = g_EnemyMakara_TigerSpawnParams[1];
    entry_vel.x = OV027_FX_MUL_I(fwd.x, scale);
    entry_vel.y = OV027_FX_MUL_I(fwd.y, scale);
    entry_vel.z = OV027_FX_MUL_I(fwd.z, scale);
    state->entry_vel = entry_vel;
    StageEvent_StartTrack(actor, 0, 0, ENEMY_MAKARA_FX_ONE, 0);
    ColliderList_SetSlotActive(actor, 0, 0);
}
