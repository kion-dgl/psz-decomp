// FUN_overlay_25__02198354 - readable. matched: src/ov025/FUN_overlay_25__02198354.c
/* Query the Roc root model joint transform and output its vertical translation word. */
#define OV_SELF_02198354
#include "psz_ov025.h"

void EnemyOzette_RocReadJointY(void *actor, unsigned int unused_slot, unsigned int *out_y)
{
    unsigned int transform[12];
    unsigned int rotation[9];
    void *model = G9Actor_GetModelSlot(actor, 0);
    if (model && G10_ModelGetJointTransform(model, 0, transform, rotation))
        *out_y = transform[10];
}
