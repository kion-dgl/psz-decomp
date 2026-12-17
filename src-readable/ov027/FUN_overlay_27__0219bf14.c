// FUN_overlay_27__0219bf14 - readable. matched: src/ov027/FUN_overlay_27__0219bf14.c
/* Deleting destructor for the Tiger idle AI state. */
#define OV_SELF_0219BF14
#include "psz_ov027.h"

char *EnemyMakara_TigerIdleDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
