// FUN_overlay_21__0219f4e4 - readable. matched: src/ov021/FUN_overlay_21__0219f4e4.c
/* Restore core hit flags and reset tentacle state/wait fields on exiting Grab Recover. */
#define OV_SELF_0219F4E4
#include "psz_ov021.h"

struct BossOctoRecoverRec {
    int pad0[6];
    int state_mode;
    int cmd_mode;
    int pad1;
    int wait_flag;
    int pad2[37];
};

struct BossOctoRecoverOwner {
    int pad[59];
    struct BossOctoRecoverRec *entries;
};

void BossOctoDiablo_State08GrabRecoverExit(struct BossOctoRecoverOwner **state)
{
    struct BossOctoRecoverOwner *owner = state[1];
    struct BossOctoRecoverRec *entries = owner->entries;
    int idx;

    BossOctoDiablo_SetCoreHitFlags(owner, 0);
    for (idx = 0; idx < 4; idx++) {
        if (idx < 2)
            entries[idx].state_mode = 1;
        entries[idx].cmd_mode = 0;
        entries[idx].wait_flag = 0;
    }
}
