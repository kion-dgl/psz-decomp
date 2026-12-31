// FUN_overlay_29__02199d0c - readable. matched: src/ov029/FUN_overlay_29__02199d0c.c
/* Deleting destructor for the Korse aim AI state. */
#define OV_SELF_02199D0C
#include "psz_ov029.h"

char *EnemyArca_KorseAimDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
