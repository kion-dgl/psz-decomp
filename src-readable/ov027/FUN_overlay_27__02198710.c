// FUN_overlay_27__02198710 - readable. matched: src/ov027/FUN_overlay_27__02198710.c
/* Deleting destructor for the Armadillo spawn AI state. */
#define OV_SELF_02198710
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
