// FUN_overlay_21__0219b820 - readable. matched: src/ov021/FUN_overlay_21__0219b820.c
/* Run base tentacle state cleanup and free Tentacle State 02 (Track). */
#define OV_SELF_0219B820
#include "psz_ov021.h"

char *BossOctoDiablo_TentState02TrackDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
