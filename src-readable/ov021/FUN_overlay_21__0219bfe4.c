// FUN_overlay_21__0219bfe4 - readable. matched: src/ov021/FUN_overlay_21__0219bfe4.c
/* Run base tentacle state cleanup and free Tentacle State 04 (Sweep). */
#define OV_SELF_0219BFE4
#include "psz_ov021.h"

char *BossOctoDiablo_TentState04SweepDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
