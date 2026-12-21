// FUN_overlay_25__02197fb4 - readable. matched: src/ov025/FUN_overlay_25__02197fb4.c
/* Deleting destructor for the Roc flinch AI state. */
#define OV_SELF_02197FB4
#include "psz_ov025.h"

char *EnemyOzette_RocFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
