// FUN_overlay_29__0219a1a8 - readable. matched: src/ov029/FUN_overlay_29__0219a1a8.c
/* Deleting destructor for the Korse shoot AI state. */
#define OV_SELF_0219A1A8
#include "psz_ov029.h"

char *EnemyArca_KorseShootDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
