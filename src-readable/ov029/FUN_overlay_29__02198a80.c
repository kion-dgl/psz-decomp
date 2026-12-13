// FUN_overlay_29__02198a80 - readable. matched: src/ov029/FUN_overlay_29__02198a80.c
/* Copy Finjer joint 2 world transform and scale onto the active boost trail effect. */
#define OV_SELF_02198A80
#include "psz_ov029.h"

void EnemyArca_FinjerSyncBoostFx(EnemyArcaFinjerActor *actor)
{
    EnemyArcaJointFrame frame;
    EnemyArcaEffectObj *fx_obj = OV_PTR(EnemyArcaEffectObj *, HandleTable_ResolveObject(actor, actor->boost_fx_handle));
    void *model_slot;

    if (fx_obj) {
        model_slot = G9Actor_GetModelSlot(actor, 0);
        if (model_slot && G10_ModelGetJointTransform(model_slot, 2, &frame.matrix43, &frame.matrix33)) {
            FbMem_ZeroBytes(&frame.position, 12u);
            NITRO_V4_MtxMultVec43(&frame.position, &frame.matrix43, &frame.position);
            vec3_copy(&frame.copy, &frame.position);
            fx_obj->pos = frame.copy;
            fx_obj->rot_mtx = frame.matrix33;
            fx_obj->scale = actor->scale;
        }
    }
}
