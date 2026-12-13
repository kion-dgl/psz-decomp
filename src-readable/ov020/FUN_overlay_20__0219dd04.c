// FUN_overlay_20__0219dd04 - readable. matched: src/ov020/FUN_overlay_20__0219dd04.c
/* Roll a random walk duration and start the ground walk animation. */
#define OV_SELF_0219DD04
#include "psz_ov020.h"

void BossReyburn_WalkStalkEnter(unsigned int *state_words)
{
    int walk_dur;
    void *owner_actor = OV_VPTR(state_words[1]);
    SaveUtil_RandInRange(&walk_dur, &g_BossReyburn_WalkMinDurFx, &g_BossReyburn_WalkMaxDurFx);
    state_words[3] = walk_dur;
    StageEvent_StartTrack(owner_actor, 0, 5, 4096, 10);
}
