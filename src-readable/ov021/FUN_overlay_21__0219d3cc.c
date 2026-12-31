// FUN_overlay_21__0219d3cc - readable. matched: src/ov021/FUN_overlay_21__0219d3cc.c
/* Run base tentacle state cleanup and free Tentacle State 10 (Flinch). */
#define OV_SELF_0219D3CC
#include "psz_ov021.h"

char *BossOctoDiablo_TentState10FlinchDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
