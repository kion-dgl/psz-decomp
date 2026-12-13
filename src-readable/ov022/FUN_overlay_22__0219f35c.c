// FUN_overlay_22__0219f35c - readable. matched: src/ov022/FUN_overlay_22__0219f35c.c
/* Send a floor-grid element trap packet (opcode 4) and echo locally on host. */
#define OV_SELF_0219F35C
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ActorSendGridTrap(int *self, signed char *src) {
    BossMechPacket16 pkt;
    BossMech_NetPacketInitHdr(&pkt);
    pkt.d[0] = 0;
    pkt.d[1] = 0;
    pkt.d[2] = 0;
    pkt.d[3] = 0;
    BossMech_NetPacketSetMeta(&pkt, 4, 16);
    pkt.b = self[3];
    pkt.d[0] = src[0];
    pkt.d[1] = src[1];
    pkt.d[2] = src[2];
    pkt.d[3] = src[3];
    NetSession_SendPacket(&pkt);
    if (((GameConfig_GetMode(g_GameLinkConfig) == 1 && GameConfig_IsLocalPlayerContext(g_GameLinkConfig) == 1) ? 1 : 0) == 1)
        BossMech_ActorRecvGridTrap(self, &pkt);
}

#ifdef __cplusplus
}
#endif
