// FUN_overlay_21__0219b6d8 - readable. matched: src/ov021/FUN_overlay_21__0219b6d8.c
/* Free a base tentacle state instance and return its original pointer. */
#define OV_SELF_0219B6D8
#include "psz_ov021.h"

char *BossOctoDiablo_TentStateBaseDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
