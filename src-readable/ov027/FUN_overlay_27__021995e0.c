// FUN_overlay_27__021995e0 - readable. matched: src/ov027/FUN_overlay_27__021995e0.c
/* Deleting destructor for the Armadillo idle AI state. */
#define OV_SELF_021995E0
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
