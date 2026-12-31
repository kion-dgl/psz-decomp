// FUN_overlay_29__02199c28 - readable. matched: src/ov029/FUN_overlay_29__02199c28.c
/* Deleting destructor for the Korse spawn AI state. */
#define OV_SELF_02199C28
#include "psz_ov029.h"

char *EnemyArca_KorseSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
