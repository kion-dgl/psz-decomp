// FUN_overlay_21__0219b748 - readable. matched: src/ov021/FUN_overlay_21__0219b748.c
/* Run base tentacle state cleanup and free Tentacle State 01 (Emerge). */
#define OV_SELF_0219B748
#include "psz_ov021.h"

char *BossOctoDiablo_TentState01EmergeDelDtor(char *state)
{
    BossOctoDiablo_TentStateBaseNoop(state);
    psz_delete(state);
    return state;
}
