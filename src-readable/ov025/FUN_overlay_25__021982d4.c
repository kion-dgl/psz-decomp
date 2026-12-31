// FUN_overlay_25__021982d4 - readable. matched: src/ov025/FUN_overlay_25__021982d4.c
/* Deleting destructor for the Roc hover AI state. */
#define OV_SELF_021982D4
#include "psz_ov025.h"

char *EnemyOzette_RocHoverDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
