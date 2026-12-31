// FUN_overlay_29__021991d0 - readable. matched: src/ov029/FUN_overlay_29__021991d0.c
/* Deleting destructor for the Finjer spawn AI state. */
#define OV_SELF_021991D0
#include "psz_ov029.h"

char *EnemyArca_FinjerSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
