// FUN_overlay_22__0219f190 - readable. matched: src/ov022/FUN_overlay_22__0219f190.c
/* Send a Chaos state command packet (opcode 1) and echo locally on host. */
#define OV_SELF_0219F190
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ActorSendChaosCmd(const int *self, const signed char *value) {
    BossMechPacket16V m;
    BossMech_NetPacketInitHdr(&m);
    BossMech_NetCmd4InitU8(OV_VPTR(m.value));
    BossMech_NetPacketSetMeta(&m, 1, 16);
    m.sender = self[3];
    BossMech_NetCopyCmd4B(OV_VPTR(m.value), value);
    NetSession_SendPacket(&m);
    if ((((GameConfig_GetMode(OV_VPTR(g_GameLinkConfig)) == 1 && GameConfig_IsLocalPlayerContext(OV_VPTR(g_GameLinkConfig)) == 1) ? 1 : 0)) == 1)
        BossMech_ActorRecvChaosCmd(OV_VPTR(self), &m);
}

#ifdef __cplusplus
}
#endif
