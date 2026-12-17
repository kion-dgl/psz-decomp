// FUN_overlay_27__0219aea4 - readable. matched: src/ov027/FUN_overlay_27__0219aea4.c
/* Deleting destructor for the Bat spawn AI state. */
#define OV_SELF_0219AEA4
#include "psz_ov027.h"

char *EnemyMakara_BatSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
