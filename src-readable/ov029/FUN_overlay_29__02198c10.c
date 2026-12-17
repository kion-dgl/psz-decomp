// FUN_overlay_29__02198c10 - readable. matched: src/ov029/FUN_overlay_29__02198c10.c
/* Fire a Finjer elemental ranged shot from joint 1 with species-selected variant. */
#define OV_SELF_02198C10
#include "psz_ov029.h"

void EnemyArca_FinjerFireShot(EnemyArcaFinjerActor *actor)
{
    EnemyArcaJointFrame frame;
    void *model_slot = G9Actor_GetModelSlot(actor, 0);
    int variant;
    int species_id;

    if (model_slot && G10_ModelGetJointTransform(model_slot, 1, &frame.matrix43, &frame.matrix33)) {
        frame.position = g_EnemyArca_FinjerShotOffset;
        NITRO_V4_MtxMultVec43(&frame.position, &frame.matrix43, &frame.position);
        vec3_copy(&frame.copy, &frame.position);
        variant = 2;
        species_id = **actor->species_info;
        if (species_id == ENEMY_ARCA_SPECIES_FINJER_G)
            variant = 4;
        else if (species_id == ENEMY_ARCA_SPECIES_FINJER_B)
            variant = 3;
        Enemy_SpawnRangedAttack(actor, &frame.copy, OV_U16(actor->yaw + ENEMY_ARCA_ANGLE_THREE_QUARTER), 1u, 5u, variant);
    }
}
