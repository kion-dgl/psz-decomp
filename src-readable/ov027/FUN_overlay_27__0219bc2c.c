// FUN_overlay_27__0219bc2c - readable. matched: src/ov027/FUN_overlay_27__0219bc2c.c
/* Deleting destructor for the Tiger spawn AI state. */
#define OV_SELF_0219BC2C
#include "psz_ov027.h"

char *EnemyMakara_TigerSpawnDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
