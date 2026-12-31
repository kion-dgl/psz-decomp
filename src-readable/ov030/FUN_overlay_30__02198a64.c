// FUN_overlay_30__02198a64 - readable. matched: src/ov030/FUN_overlay_30__02198a64.c
/* Deleting destructor for the Eulad flinch AI state. */
#define OV_SELF_02198A64
#include "psz_ov030.h"

char *EnemyShrine_EuladFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
