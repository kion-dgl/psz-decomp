// FUN_overlay_30__0219a550 - readable. matched: src/ov030/FUN_overlay_30__0219a550.c
/* Deleting destructor for the Phobos slash AI state. */
#define OV_SELF_0219A550
#include "psz_ov030.h"

char *EnemyShrine_PhobosSlashDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
