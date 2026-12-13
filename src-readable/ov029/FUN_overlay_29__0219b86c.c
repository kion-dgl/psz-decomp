// FUN_overlay_29__0219b86c - readable. matched: src/ov029/FUN_overlay_29__0219b86c.c
/* Deleting destructor for the Arkzein idle AI state. */
#define OV_SELF_0219B86C
#include "psz_ov029.h"

char *EnemyArca_ArkzeinIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
