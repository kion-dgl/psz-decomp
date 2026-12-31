// FUN_overlay_29__0219b498 - readable. matched: src/ov029/FUN_overlay_29__0219b498.c
/* Deleting destructor for the Arkzein spawn AI state. */
#define OV_SELF_0219B498
#include "psz_ov029.h"

char *EnemyArca_ArkzeinSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
