// FUN_overlay_30__0219a478 - readable. matched: src/ov030/FUN_overlay_30__0219a478.c
/* Deleting destructor for the Phobos death AI state. */
#define OV_SELF_0219A478
#include "psz_ov030.h"

char *EnemyShrine_PhobosDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
