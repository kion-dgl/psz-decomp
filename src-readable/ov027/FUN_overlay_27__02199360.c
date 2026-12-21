// FUN_overlay_27__02199360 - readable. matched: src/ov027/FUN_overlay_27__02199360.c
/* Deleting destructor for the Armadillo roll-charge AI state. */
#define OV_SELF_02199360
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloRollChargeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
