// FUN_overlay_22__02198dc8 - readable. matched: src/ov022/FUN_overlay_22__02198dc8.c
/* Choose and broadcast a follow-up Humilias attack state against the tracked target. */
#define OV_SELF_02198DC8
#include "psz_ov022.h"

int BossMech_CoreSelectFollowup(void *self)
{
    signed char packet[8];
    if (BossMech_FindActivePlayer(OV_S8_AT(self, 0x14d), 1)) {
        BossMech_CoreCmdInit(packet);
        packet[1] = OV_S8_AT(self, 0x14d);
        switch (g_DifficultyState[13]) {
        case 0:
            switch (OV_S8_AT(self, 0x138)) {
            case 0: packet[0] = 8; packet[4] = FieldRand_Mod(2); break;
            case 1: packet[0] = 7; packet[4] = FieldRand_Mod(2); break;
            default: packet[0] = 8; packet[4] = FieldRand_Mod(2); packet[5] = 7; packet[6] = 0; break;
            }
            break;
        case 1:
            switch (OV_S8_AT(self, 0x138)) {
            case 0: packet[0] = 7; packet[4] = FieldRand_Mod(3) + 1; break;
            case 1: packet[0] = 7; packet[4] = FieldRand_Mod(2) + 1; packet[5] = 8; packet[6] = FieldRand_Mod(2) + 1; break;
            default: packet[0] = 7; packet[4] = FieldRand_Mod(4) + 1; packet[5] = 8; packet[6] = FieldRand_Mod(4) + 1; break;
            }
            break;
        case 2:
        default:
            packet[0] = FieldRand_Mod(2) == 0 ? 7 : 8;
            switch (OV_S8_AT(self, 0x138)) {
            case 0: packet[4] = FieldRand_Mod(4) + 1; break;
            case 1: packet[4] = FieldRand_Mod(1) + 1; packet[5] = packet[0] != 7 ? 7 : 8; packet[6] = FieldRand_Mod(1) + 1; break;
            default: packet[4] = FieldRand_Mod(4) + 1; packet[5] = packet[0] != 7 ? 7 : 8; packet[6] = FieldRand_Mod(4) + 1; break;
            }
            break;
        }
        BossMech_ActorSendCoreCmd(OV_VPTR_AT(self, 4), packet);
        return 1;
    }
    return 0;
}
