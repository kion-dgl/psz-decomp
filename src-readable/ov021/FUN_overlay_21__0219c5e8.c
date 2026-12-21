// FUN_overlay_21__0219c5e8 - readable. matched: src/ov021/FUN_overlay_21__0219c5e8.c
/* Run base tentacle state cleanup and free Tentacle State 06 (Whip). */
#define OV_SELF_0219C5E8
#include "psz_ov021.h"

char *BossOctoDiablo_TentState06WhipDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
