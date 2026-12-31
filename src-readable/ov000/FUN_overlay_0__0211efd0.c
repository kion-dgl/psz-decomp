// FUN_overlay_0__0211efd0 - readable. matched: src/ov000/FUN_overlay_0__0211efd0.c
/* Copy a title timer descriptor, sample a bounded LCG delay offset, and arm the timer. */
#include "psz_ov_boot.h"

void TitleSeq_InitTimer(unsigned int *timer_words, const void *descriptor, unsigned long long start_tick, unsigned long long *rng_state)
{
    unsigned int bound;
    unsigned int delay;

    OvBoot_MemCopy(timer_words, descriptor, 16);
    bound = timer_words[3];
    rng_state[0] = rng_state[1] * rng_state[0] + rng_state[2];
    if (bound == 0)
        delay = OV_UINT(rng_state[0] >> 32);
    else
        delay = OV_UINT(((rng_state[0] >> 32) * bound) >> 32);
    start_tick += delay;
    *OV_PTR(unsigned long long *, timer_words + 4) = start_tick;
    timer_words[6] = 0;
    timer_words[7] = 1;
}
