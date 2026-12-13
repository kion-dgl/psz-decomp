// FUN_overlay_30__0219a510 - readable. matched: src/ov030/FUN_overlay_30__0219a510.c
/* Deleting destructor for the Phobos close-bash AI state. */
#define OV_SELF_0219A510
#include "psz_ov030.h"

char *EnemyShrine_PhobosBashDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
