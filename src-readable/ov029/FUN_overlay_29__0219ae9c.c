// FUN_overlay_29__0219ae9c - readable. matched: src/ov029/FUN_overlay_29__0219ae9c.c
/* Construct the Arkzein flinch AI state. */
#define OV_SELF_0219AE9C
#include "psz_ov029.h"

void *EnemyArca_ArkzeinFlinchStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinFlinchStateVt);
    return state;
}
