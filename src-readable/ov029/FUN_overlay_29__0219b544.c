// FUN_overlay_29__0219b544 - readable. matched: src/ov029/FUN_overlay_29__0219b544.c
/* Deleting destructor for the Arkzein death AI state. */
#define OV_SELF_0219B544
#include "psz_ov029.h"

char *EnemyArca_ArkzeinDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
