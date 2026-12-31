// FUN_overlay_29__0219b840 - readable. matched: src/ov029/FUN_overlay_29__0219b840.c
/* Deleting destructor for the Arkzein missile salvo AI state. */
#define OV_SELF_0219B840
#include "psz_ov029.h"

char *EnemyArca_ArkzeinMissileDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
