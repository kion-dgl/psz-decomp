// FUN_overlay_29__021992f0 - readable. matched: src/ov029/FUN_overlay_29__021992f0.c
/* Deleting destructor for the Korse death AI state. */
#define OV_SELF_021992F0
#include "psz_ov029.h"

char *EnemyArca_KorseDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
