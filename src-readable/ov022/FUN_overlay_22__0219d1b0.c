// FUN_overlay_22__0219d1b0 - readable. matched: src/ov022/FUN_overlay_22__0219d1b0.c
/* Choose a random living player from Chaos's recently tracked candidate slots. */
#define OV_SELF_0219D1B0
#include "psz_ov022.h"

int BossMech_ChaosPickTrackedPlayer(BossMechChaosTracked *self) {
    int selected = -1;
    int count = 0;
    int i = 0;
    int candidates[4];
    do {
        if (self->slots[i].flag && BossMech_FindActivePlayer(i, 1)) {
            candidates[count] = i;
            count++;
        }
        i++;
    } while (i < 4);
    if (count)
        selected = candidates[FieldRand_Mod(count)];
    if (selected == -1 && self->val_c0 >= 8)
        selected = BossMech_PickRandomPlayer();
    if (selected != -1) {
        BossMechChaosCmd4 cmd;
        BossMech_ChaosCmdInit(&cmd);
        cmd.cmd[0] = 13;
        cmd.cmd[1] = (unsigned char)selected;
        BossMech_ActorSendChaosCmd(self->obj, &cmd);
        return 1;
    }
    return 0;
}
