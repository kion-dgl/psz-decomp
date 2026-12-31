// FUN_overlay_29__0219ae88 - readable. matched: src/ov029/FUN_overlay_29__0219ae88.c
/* Construct the Arkzein spawn AI state. */
#define OV_SELF_0219AE88
#include "psz_ov029.h"

void *EnemyArca_ArkzeinSpawnStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinSpawnStateVt);
    return state;
}
