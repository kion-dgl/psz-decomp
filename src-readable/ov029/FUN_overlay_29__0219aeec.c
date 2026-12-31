// FUN_overlay_29__0219aeec - readable. matched: src/ov029/FUN_overlay_29__0219aeec.c
/* Construct the Arkzein charge rush AI state. */
#define OV_SELF_0219AEEC
#include "psz_ov029.h"

void *EnemyArca_ArkzeinChargeStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_ArkzeinChargeStateVt);
    return state;
}
