// FUN_overlay_24__02199dd4 - readable. matched: src/ov024/FUN_overlay_24__02199dd4.c
/* Exit Lion roar state: sync actor yaw from root joint transform and restore stand anim. */
#define OV_SELF_02199DD4
#include "psz_ov024.h"

void EnemyGurhacia_LionRoarState_Exit(EnemyGurhaciaStateBase *state)
{
    EnemyGurhaciaMtx43 mtx43;
    EnemyGurhaciaMtx33 mtx33;
    EnemyGurhaciaVec3 fwd;
    EnemyGurhaciaLionActor *actor = OV_PTR(EnemyGurhaciaLionActor *, state->actor);
    unsigned short yaw;

    if (G10_ModelGetJointTransform(G9Actor_GetModelSlot(actor, 0), 0, &mtx43, &mtx33)) {
        fwd = g_EnemyGurhacia_LionUnitForwardVec;
        FbMtx33_MultVec(&fwd, &mtx33, &fwd);
        fwd.y = 0;
        StageVec3_NormalizeHw(&fwd, &fwd);
        yaw = FX_AcosIdx(fwd.z);
        if (fwd.x < 0)
            yaw = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - yaw);
        actor->yaw = yaw;
    }
    StageEvent_StartTrack(actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
}
