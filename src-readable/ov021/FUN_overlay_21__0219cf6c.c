// FUN_overlay_21__0219cf6c - readable. matched: src/ov021/FUN_overlay_21__0219cf6c.c
/* Run base tentacle state cleanup and free Tentacle State 08 (Wave). */
#define OV_SELF_0219CF6C
#include "psz_ov021.h"

char *BossOctoDiablo_TentState08WaveDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
