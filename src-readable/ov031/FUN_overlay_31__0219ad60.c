// FUN_overlay_31__0219ad60 - readable. matched: src/ov031/FUN_overlay_31__0219ad60.c
/* Deleting destructor for the Mother Core summon AI state. */
#define OV_SELF_0219AD60
#include "psz_ov031.h"

char *BossMother_CoreSummonDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
