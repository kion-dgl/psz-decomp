// FUN_overlay_29__021996b8 - readable. matched: src/ov029/FUN_overlay_29__021996b8.c
/* Construct the Korse spawn AI state. */
#define OV_SELF_021996B8
#include "psz_ov029.h"

void *EnemyArca_KorseSpawnStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorseSpawnStateVt);
    return state;
}
