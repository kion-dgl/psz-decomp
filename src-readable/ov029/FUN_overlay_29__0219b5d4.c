// FUN_overlay_29__0219b5d4 - readable. matched: src/ov029/FUN_overlay_29__0219b5d4.c
/* Deleting destructor for the Arkzein homing orb attack AI state. */
#define OV_SELF_0219B5D4
#include "psz_ov029.h"

char *EnemyArca_ArkzeinOrbShotDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
