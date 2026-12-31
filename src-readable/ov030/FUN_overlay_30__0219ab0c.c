// FUN_overlay_30__0219ab0c - readable. matched: src/ov030/FUN_overlay_30__0219ab0c.c
/* Deleting destructor for the Phobos approach AI state. */
#define OV_SELF_0219AB0C
#include "psz_ov030.h"

char *EnemyShrine_PhobosApproachDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
