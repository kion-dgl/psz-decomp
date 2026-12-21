// FUN_overlay_27__0219bde8 - readable. matched: src/ov027/FUN_overlay_27__0219bde8.c
/* Deleting destructor for the Tiger lunge-attack AI state. */
#define OV_SELF_0219BDE8
#include "psz_ov027.h"

char *EnemyMakara_TigerLungeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
