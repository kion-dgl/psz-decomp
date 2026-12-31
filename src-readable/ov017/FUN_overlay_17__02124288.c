// FUN_overlay_17__02124288 - readable. matched: src/ov017/FUN_overlay_17__02124288.c
/* Script command Rnd(bound): advance the 64-bit LCG RNG and push a bounded random integer. */
#define OV_SELF_02124288
#include "psz_ov017.h"

void StoryCmd_Rnd(void *vm)
{
    unsigned int upper_bound = StoryScript_PopInt(vm);
    unsigned int rnd_out;
    unsigned long long next_state = g_StoryEvent_RngState[1] * g_StoryEvent_RngState[0] + g_StoryEvent_RngState[2];

    g_StoryEvent_RngState[0] = next_state;
    if (upper_bound == 0)
        rnd_out = OV_U32(next_state >> 32);
    else
        rnd_out = OV_U32(((next_state >> 32) * upper_bound) >> 32);
    StoryScript_PushInt(vm, rnd_out);
}
