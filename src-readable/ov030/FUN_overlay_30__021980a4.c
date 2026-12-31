// FUN_overlay_30__021980a4 - readable. matched: src/ov030/FUN_overlay_30__021980a4.c
/* Deleting destructor for the Eulid attack AI state. */
#define OV_SELF_021980A4
#include "psz_ov030.h"

char *EnemyShrine_EulidAttackDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
