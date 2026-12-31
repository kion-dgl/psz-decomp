// FUN_overlay_27__02199548 - readable. matched: src/ov027/FUN_overlay_27__02199548.c
/* Deleting destructor for the Armadillo wander AI state. */
#define OV_SELF_02199548
#include "psz_ov027.h"

char *EnemyMakara_ArmadilloWanderDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
