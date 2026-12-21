// FUN_overlay_29__0219b7f8 - readable. matched: src/ov029/FUN_overlay_29__0219b7f8.c
/* Deleting destructor for the Arkzein charge AI state. */
#define OV_SELF_0219B7F8
#include "psz_ov029.h"

char *EnemyArca_ArkzeinChargeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
