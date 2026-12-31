// FUN_overlay_30__021980e4 - readable. matched: src/ov030/FUN_overlay_30__021980e4.c
/* Deleting destructor for the Eulid flinch AI state. */
#define OV_SELF_021980E4
#include "psz_ov030.h"

char *EnemyShrine_EulidFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
