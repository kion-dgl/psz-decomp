// FUN_overlay_27__0219bd0c - readable. matched: src/ov027/FUN_overlay_27__0219bd0c.c
/* Deleting destructor for the Tiger prowl AI state. */
#define OV_SELF_0219BD0C
#include "psz_ov027.h"

char *EnemyMakara_TigerProwlDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
