// FUN_overlay_22__02199844 - readable. matched: src/ov022/FUN_overlay_22__02199844.c
/* On the host, pick the next Humilias attack or reposition after a sweep. */
#define OV_SELF_02199844
#include "psz_ov022.h"

void BossMech_CoreDecideAfterSweep(int *self) {
    signed char packet[8];
    int selected;
    void *player;
    if (BossMech_IsLocalHost() != 1) return;
    selected = -1;
    player = BossMech_FindActivePlayer((OV_PTR(signed char *, self))[333], 1);
    if (player && PlayerActor_HasActionSlot(player) == 1) selected = (OV_PTR(signed char *, self))[333];
    if (selected == -1) selected = BossMech_PickActionablePlayer();
    BossMech_CoreCmdInit(packet);
    if (selected != -1) {
        packet[0] = 9;
        packet[1] = selected;
    } else if (BossMech_FindNearestPlayer(self, 262144) != -1) {
        if (FieldRand_Mod(2) == 0) {
            packet[0] = 10;
            packet[1] = -1;
        } else {
            packet[0] = 11;
            packet[1] = -1;
        }
    } else {
        if (BossMech_CoreCheckPhaseEvent(self) == 1) return;
        selected = BossMech_FindLowestHpPlayer();
        packet[0] = 4;
        packet[1] = selected;
    }
    BossMech_ActorSendCoreCmd(OV_VPTR(self[1]), packet);
}
