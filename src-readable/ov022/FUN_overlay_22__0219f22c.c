// FUN_overlay_22__0219f22c - readable. matched: src/ov022/FUN_overlay_22__0219f22c.c
/* Send an 8-byte Humilias core state command packet (opcode 2) and echo locally. */
#define OV_SELF_0219F22C
#include "psz_ov022.h"

void BossMech_ActorSendCoreCmd(const int *self, const signed char *value) {
    BossMechPacket20 m;
    int local;
    BossMech_NetPacketInitHdr(&m);
    m.value[0] = 0; m.value[1] = -1; m.value[2] = 0; m.value[3] = 0;
    m.value[4] = 0; m.value[5] = 0; m.value[6] = 0; m.value[7] = 0;
    BossMech_NetPacketSetMeta(&m, 2, 20);
    m.sender = self[3];
    m.value[0] = value[0]; m.value[1] = value[1]; m.value[2] = value[2]; m.value[3] = value[3];
    m.value[4] = value[4]; m.value[5] = value[5]; m.value[6] = value[6]; m.value[7] = value[7];
    NetSession_SendPacket(&m);
    local = (GameConfig_GetMode(g_GameLinkConfig) == 1 && GameConfig_IsLocalPlayerContext(g_GameLinkConfig) == 1) ? BOSSMECH_E1 : BOSSMECH_E0;
    if (local == 1) BossMech_ActorRecvCoreCmd(OV_VPTR(self), &m);
}
