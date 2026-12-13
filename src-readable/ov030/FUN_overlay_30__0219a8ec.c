// FUN_overlay_30__0219a8ec - readable. matched: src/ov030/FUN_overlay_30__0219a8ec.c
/* Deleting destructor for the Phobos dash AI state. */
#define OV_SELF_0219A8EC
#include "psz_ov030.h"

char *EnemyShrine_PhobosDashDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
