// FUN_overlay_30__02198174 - readable. matched: src/ov030/FUN_overlay_30__02198174.c
/* Deleting destructor for the Eulid death AI state. */
#define OV_SELF_02198174
#include "psz_ov030.h"

char *EnemyShrine_EulidDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
