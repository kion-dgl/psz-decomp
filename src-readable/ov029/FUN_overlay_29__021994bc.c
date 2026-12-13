// FUN_overlay_29__021994bc - readable. matched: src/ov029/FUN_overlay_29__021994bc.c
/* Fire Korse ranged shot from joint 3 along its rotated forward vector. */
#define OV_SELF_021994BC
#include "psz_ov029.h"

void EnemyArca_KorseFireShot(EnemyArcaKorseActor *actor)
{
    struct {
        EnemyArcaVec3 dir_copy;
        EnemyArcaVec3 dir_local;
        EnemyArcaVec3 pos_copy;
        EnemyArcaVec3 pos_local;
        EnemyArcaMtx33 matrix33;
        EnemyArcaMtx43 matrix43;
    } frame;
    void *model_slot = G9Actor_GetModelSlot(actor, 0);

    if (model_slot && G10_ModelGetJointTransform(model_slot, 3, &frame.matrix43, &frame.matrix33)) {
        FbMem_ZeroBytes(&frame.pos_local, 12u);
        NITRO_V4_MtxMultVec43(&frame.pos_local, &frame.matrix43, &frame.pos_local);
        vec3_copy(&frame.pos_copy, &frame.pos_local);
        frame.dir_local = g_EnemyArca_KorseShotForward;
        FbMtx33_MultVec(&frame.dir_local, &frame.matrix33, &frame.dir_local);
        vec3_copy(&frame.dir_copy, &frame.dir_local);
        Enemy_SpawnRangedAttack(actor, &frame.pos_copy, AT1_FX_Atan2Idx(frame.dir_copy.x, frame.dir_copy.z), 0u, 4u, 8);
    }
}
