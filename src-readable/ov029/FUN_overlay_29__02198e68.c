// FUN_overlay_29__02198e68 - readable. matched: src/ov029/FUN_overlay_29__02198e68.c
/* Construct the Finjer spawn AI state. */
#define OV_SELF_02198E68
#include "psz_ov029.h"

void *EnemyArca_FinjerSpawnStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_FinjerSpawnStateVt);
    return state;
}
