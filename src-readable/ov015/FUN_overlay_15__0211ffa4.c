// FUN_overlay_15__0211ffa4 - readable. matched: src/ov015/FUN_overlay_15__0211ffa4.c
/* Build, encrypt, and send an AOSS configuration acknowledgment packet. */
#define OV_SELF_0211FFA4
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_1
#define OV015A_V_G_WIFIPLAYA_AOSSSCRAMBLEKEY_1
#define OV015A_V_WIFIPLAYA_AOSSPROTECTPAYLOAD_1
#define OV015A_V_WIFIPLAYA_HTONL_1
#include "psz_ov015_a.h"

int WifiPlayA_AossSendConfigAck(void *unused, const unsigned char *input, int socket) {
    unsigned char token[8];
    struct { unsigned char family, pad; unsigned short port; unsigned int address; } payload;
    struct { signed char checksum; unsigned char pad; unsigned short flags; short length; } h;
    unsigned char *packet;
    h.checksum = 0;
    h.length = 0;
    h.flags = 0;
    packet = OV_PTR(unsigned char *, g_WifiPlayA_AossContext[5]);
    WifiPlayA_MemSet(&payload, 0, 8);
    WifiPlayA_MemSet(packet, 0, 1500);
    payload.family = 2;
    payload.pad = 0;
    payload.port = WifiPlayA_Htons(4);
    payload.address = g_WifiPlayA_AossContext[11];
    payload.address = WifiPlayA_Htonl(payload.address);
    h.length = 8;
    WifiPlayA_AossProtectPayload(g_WifiPlayA_AossContext[0], packet + 24, &payload, &h.length, &h.flags, &h.checksum);
    WifiPlayA_MemCpy(token, input + 8, 8);
    if (WifiPlayA_AossScrambleBuffer(token, 8, g_WifiPlayA_AossScrambleKey, 6)) {
        WifiPlayA_AossSetStatus(2);
        return -1;
    }
    WifiPlayA_AossBuildFrame(packet, 0x2000, h.length, (short)h.flags, h.checksum, 17, token);
    h.length += 24;
    WifiPlayA_AossSendUdpPacket(packet, h.length, 0, socket);
    return 0;
}
