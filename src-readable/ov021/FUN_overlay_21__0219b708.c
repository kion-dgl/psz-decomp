// FUN_overlay_21__0219b708 - readable. matched: src/ov021/FUN_overlay_21__0219b708.c
/* Run base tentacle state cleanup and free Tentacle State 00 (Idle). */
#define OV_SELF_0219B708
#include "psz_ov021.h"

char *BossOctoDiablo_TentState00IdleDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
