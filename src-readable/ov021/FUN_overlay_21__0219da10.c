// FUN_overlay_21__0219da10 - readable. matched: src/ov021/FUN_overlay_21__0219da10.c
/* Free Boss AI State 01 (Phase Emerge) allocation and return self. */
#define OV_SELF_0219DA10
#include "psz_ov021.h"

char *BossOctoDiablo_State01PhaseEmergeDelDtor(char *state)
{
    psz_delete(state);
    return state;
}
