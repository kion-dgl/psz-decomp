// FUN_overlay_29__02198ec8 - readable. matched: src/ov029/FUN_overlay_29__02198ec8.c
/* Construct the Finjer charge AI state. */
#define OV_SELF_02198EC8
#include "psz_ov029.h"

void *EnemyArca_FinjerChargeStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerChargeStateVt);
    return state;
}
