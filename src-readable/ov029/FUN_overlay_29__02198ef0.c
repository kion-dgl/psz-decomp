// FUN_overlay_29__02198ef0 - readable. matched: src/ov029/FUN_overlay_29__02198ef0.c
/* Construct the Finjer orbit AI state. */
#define OV_SELF_02198EF0
#include "psz_ov029.h"

void *EnemyArca_FinjerOrbitStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerOrbitStateVt);
    return state;
}
