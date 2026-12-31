// FUN_overlay_29__021996e0 - readable. matched: src/ov029/FUN_overlay_29__021996e0.c
/* Construct the Korse flinch AI state. */
#define OV_SELF_021996E0
#include "psz_ov029.h"

void *EnemyArca_KorseFlinchStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorseFlinchStateVt);
    return state;
}
