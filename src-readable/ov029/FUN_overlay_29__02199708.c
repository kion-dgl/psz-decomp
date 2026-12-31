// FUN_overlay_29__02199708 - readable. matched: src/ov029/FUN_overlay_29__02199708.c
/* Construct the Korse panic spin AI state. */
#define OV_SELF_02199708
#include "psz_ov029.h"

void *EnemyArca_KorsePanicStateCtor(unsigned int *state)
{
    EnemyArca_StateBaseCtor(state);
    state[0] = OV029_PTR_U32(g_EnemyArca_KorsePanicStateVt);
    return state;
}
