// FUN_overlay_21__0219d2c4 - readable. matched: src/ov021/FUN_overlay_21__0219d2c4.c
/* Run base tentacle state cleanup and free Tentacle State 09 (Submerge). */
#define OV_SELF_0219D2C4
#include "psz_ov021.h"

char *BossOctoDiablo_TentState09SubmergeDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
