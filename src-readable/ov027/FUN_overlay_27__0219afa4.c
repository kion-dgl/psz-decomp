// FUN_overlay_27__0219afa4 - readable. matched: src/ov027/FUN_overlay_27__0219afa4.c
/* Deleting destructor for the Bat swoop-attack AI state. */
#define OV_SELF_0219AFA4
#include "psz_ov027.h"

char *EnemyMakara_BatSwoopDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
