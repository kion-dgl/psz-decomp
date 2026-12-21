// FUN_overlay_22__021983cc - readable. matched: src/ov022/FUN_overlay_22__021983cc.c
/* Trigger a retaliatory core counterattack state when host damage thresholds fire. */
#define OV_SELF_021983CC
#include "psz_ov022.h"

int BossMech_CoreOnDamageTrigger(int *self, int category, int value) {
    if (BossMech_IsLocalHost() == 1) {
        int ok = 0;
        switch (self[17]) {
        case 0:
        case 1:
        case 2:
        case 12:
            break;
        default:
            ok = 1;
            break;
        }
        if (ok == 1 && category == 3) {
            if ((value < 2703 && OV_S8_AT(self, 311) <= 0) ||
                (value < 1352 && OV_S8_AT(self, 311) <= 1)) {
                signed char message[8];
                BossMech_CoreCmdInit(message);
                message[0] = 12;
                message[1] = -1;
                BossMech_ActorSendCoreCmd(OV_VPTR(self[1]), message);
                return 1;
            }
        }
    }
    return 0;
}
