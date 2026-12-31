// FUN_overlay_30__02197fd0 - readable. matched: src/ov030/FUN_overlay_30__02197fd0.c
/* Deleting destructor for the Eulid spawn AI state. */
#define OV_SELF_02197FD0
#include "psz_ov030.h"

char *EnemyShrine_EulidSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
