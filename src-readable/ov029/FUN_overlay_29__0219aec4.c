// FUN_overlay_29__0219aec4 - readable. matched: src/ov029/FUN_overlay_29__0219aec4.c
/* Construct the Arkzein rear attack AI state. */
#define OV_SELF_0219AEC4
#include "psz_ov029.h"

void *EnemyArca_ArkzeinRearAttackStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinRearAttackVt);
    return state;
}
