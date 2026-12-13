// FUN_overlay_22__021a0378 - readable. matched: src/ov022/FUN_overlay_22__021a0378.c
/* Tick Chaos, Mobius, and Core, and manage intro/combined/split phase transitions. */
#define OV_SELF_021A0378
#include "psz_ov022.h"

void BossMech_CtrlUpdate(int *self) {
    int *owner = (int *)self[1];
    if (owner) {
        BossMech_ChaosUpdate(OV_VPTR(self[14]));
        BossMech_MobiusUpdate(OV_VPTR(self[13]));
        BossMech_CoreUpdate(OV_VPTR(self[12]));
        if (self[2] == self[25]) {
            if (StageEvent_IsTrackEmpty(owner, 0) == 1) {
                EnemyPoolMgr_UnlockPartyActors(g_EnemyPoolMgr);
                FieldChatMgr_ForwardDefault(G10_AiMgrGetInstance(), owner[3]);
                switch (**OV_PTR(signed char **, owner[5])) {
                case 63:
                    StageStateMachine_QueueNext(self, self[28]);
                    break;
                case 65:
                    StageStateMachine_QueueNext(self, self[27]);
                    break;
                }
            }
        } else if (self[2] == self[27]) {
            if (self[18] == 1) {
                self[18] = 0;
                StageStateMachine_QueueNext(self, self[28]);
            }
        } else if (self[2] == self[28]) {
            if (((self[19] == 2 && self[20] == 2) ? BOSSMECH_E1 : BOSSMECH_E0) == 1) {
                StageStateMachine_QueueNext(self, self[27]);
                self[19] = 0;
                self[20] = 0;
            }
        }
    }
}
