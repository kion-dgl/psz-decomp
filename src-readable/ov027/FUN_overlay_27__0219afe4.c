// FUN_overlay_27__0219afe4 - readable. matched: src/ov027/FUN_overlay_27__0219afe4.c
/* Deleting destructor for the Bat flinch AI state. */
#define OV_SELF_0219AFE4
#include "psz_ov027.h"

char *EnemyMakara_BatFlinchDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
