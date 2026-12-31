// FUN_overlay_27__0219beb8 - readable. matched: src/ov027/FUN_overlay_27__0219beb8.c
/* Deleting destructor for the Tiger death AI state. */
#define OV_SELF_0219BEB8
#include "psz_ov027.h"

char *EnemyMakara_TigerDeathDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
