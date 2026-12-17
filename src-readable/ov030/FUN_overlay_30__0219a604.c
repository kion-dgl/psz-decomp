// FUN_overlay_30__0219a604 - readable. matched: src/ov030/FUN_overlay_30__0219a604.c
/* Deleting destructor for the Phobos blade-throw AI state. */
#define OV_SELF_0219A604
#include "psz_ov030.h"

char *EnemyShrine_PhobosThrowDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
