// FUN_overlay_29__0219b58c - readable. matched: src/ov029/FUN_overlay_29__0219b58c.c
/* Deleting destructor for the Arkzein rear attack AI state. */
#define OV_SELF_0219B58C
#include "psz_ov029.h"

char *EnemyArca_ArkzeinRearAttackDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
