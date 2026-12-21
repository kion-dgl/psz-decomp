// FUN_overlay_24__0219b56c - readable. matched: src/ov024/FUN_overlay_24__0219b56c.c
/* Delete the Hyena strafe AI state object. */
#define OV_SELF_0219B56C
#include "psz_ov024.h"

void *EnemyGurhacia_HyenaStrafeState_DeletingDtor(void *state)
{
    psz_delete(state);
    return state;
}
