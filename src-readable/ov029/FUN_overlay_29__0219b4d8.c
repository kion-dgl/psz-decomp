// FUN_overlay_29__0219b4d8 - readable. matched: src/ov029/FUN_overlay_29__0219b4d8.c
/* Deleting destructor for the Arkzein flinch AI state. */
#define OV_SELF_0219B4D8
#include "psz_ov029.h"

char *EnemyArca_ArkzeinFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
