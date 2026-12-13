// FUN_overlay_15__02120224 - readable. matched: src/ov015/FUN_overlay_15__02120224.c
/* Send an AOSS UDP datagram to the target or broadcast address. */
#define OV_SELF_02120224
#define OV015A_V_G_WIFIPLAYA_AOSSPACKETMETA_1
#include "psz_ov015_a.h"

void WifiPlayA_AossSendUdpPacket(void *buf, int len, int bcast, int sock) {
    struct WifiPlayA_SockAddrIn8_02120224 sin;

    WifiPlayA_MemSet(&sin, 0, 8);
    sin.family = 2;
    sin.port = WifiPlayA_Htons(0x5790);
    sin.addr = WifiPlayA_Htonl(g_WifiPlayA_AossContext[13]);
    if (bcast == 0xff || g_WifiPlayA_AossPacketMeta[0x1c] == 0)
        sin.addr = 0xffffffffu;
    WifiPlayA_SockSendTo(sock, buf, len, 0, &sin, 8);
}
