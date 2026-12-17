// FUN_overlay_30__02198af4 - readable. matched: src/ov030/FUN_overlay_30__02198af4.c
/* Deleting destructor for the Eulad death AI state. */
#define OV_SELF_02198AF4
#include "psz_ov030.h"

char *EnemyShrine_EuladDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
