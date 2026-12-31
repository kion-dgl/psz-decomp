// FUN_overlay_30__0219a414 - readable. matched: src/ov030/FUN_overlay_30__0219a414.c
/* Deleting destructor for the Phobos spawn AI state. */
#define OV_SELF_0219A414
#include "psz_ov030.h"

char *EnemyShrine_PhobosSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
