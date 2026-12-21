// FUN_overlay_21__0219e25c - readable. matched: src/ov021/FUN_overlay_21__0219e25c.c
/* Release active tentacle prop handles upon exiting Ink Barrage. */
#define OV_SELF_0219E25C
#include "psz_ov021.h"

struct BossOctoBarrageTentacle {
    int pad0[6];
    int state_mode;
    int cmd_mode;
    int pad1;
    int wait_flag;
    int pad2[37];
};

void BossOctoDiablo_State06InkBarrageExit(int *state)
{
    int *owner = OV_PTR(int *, state[1]);
    struct BossOctoBarrageTentacle *tentacles = OV_PTR(struct BossOctoBarrageTentacle *, owner[59]);
    int idx;

    OV021_VEC_AT(owner, 56) = OV021_VEC_AT(owner, 252);
    if (state[8] != -1) {
        FieldHandleTable_ReleaseEntry(owner, state[8]);
        state[8] = -1;
    }
    if (state[9] != -1) {
        FieldHandleTable_ReleaseEntry(owner, state[8]);
        state[9] = -1;
    }
    for (idx = 0; idx < 4; idx++) {
        tentacles[idx].state_mode = 1;
        tentacles[idx].cmd_mode = 0;
        tentacles[idx].wait_flag = 0;
    }
}
