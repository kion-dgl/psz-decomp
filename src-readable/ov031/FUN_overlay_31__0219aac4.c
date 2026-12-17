// FUN_overlay_31__0219aac4 - readable. matched: src/ov031/FUN_overlay_31__0219aac4.c
/* Deleting destructor for the Mother Core intro AI state. */
#define OV_SELF_0219AAC4
#include "psz_ov031.h"

char *BossMother_CoreIntroDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
