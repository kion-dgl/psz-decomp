// FUN_overlay_27__0219b3c4 - readable. matched: src/ov027/FUN_overlay_27__0219b3c4.c
/* Deleting destructor for the Mole spin-guard AI state. */
#define OV_SELF_0219B3C4
#include "psz_ov027.h"

char *EnemyMakara_MoleGuardDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
