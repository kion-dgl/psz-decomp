// FUN_overlay_30__02198508 - readable. matched: src/ov030/FUN_overlay_30__02198508.c
/* Query Eulid lock-on height from model joint 0 translation Y. */
#define OV_SELF_02198508
#include "psz_ov030.h"

void EnemyShrine_EulidGetLockHeight(EnemyShrineActor *actor, unsigned int slot_idx, unsigned int *out_height)
{
    EnemyShrineMtx43 transform;
    EnemyShrineMtx33 rotation;
    void *model = G9Actor_GetModelSlot(actor, 0);
    if (model && G10_ModelGetJointTransform(model, 0, &transform, &rotation))
        *out_height = OV_U32(transform.m[10]);
}
