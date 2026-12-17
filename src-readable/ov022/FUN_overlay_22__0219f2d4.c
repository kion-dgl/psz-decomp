// FUN_overlay_22__0219f2d4 - readable. matched: src/ov022/FUN_overlay_22__0219f2d4.c
/* Send a floor-grid wave command packet (opcode 3) and echo locally on host. */
#define OV_SELF_0219F2D4
#include "psz_ov022.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossMech_ActorSendGridWave(int *self, signed char *src) {
    BossMechPacket16 pkt;
    BossMech_NetPacketInitHdr(&pkt);
    pkt.d[0] = 0;
    pkt.d[1] = 0;
    pkt.d[2] = 0;
    pkt.d[3] = 0;
    BossMech_NetPacketSetMeta(&pkt, 3, 16);
    pkt.b = self[3];
    pkt.d[0] = src[0];
    pkt.d[1] = src[1];
    pkt.d[2] = src[2];
    pkt.d[3] = src[3];
    NetSession_SendPacket(&pkt);
    if (((GameConfig_GetMode(g_GameLinkConfig) == 1 && GameConfig_IsLocalPlayerContext(g_GameLinkConfig) == 1) ? 1 : 0) == 1)
        BossMech_ActorRecvGridWave(self, &pkt);
}

#ifdef __cplusplus
}
#endif
