// FUN_overlay_15__0211fe60 - readable. matched: src/ov015/FUN_overlay_15__0211fe60.c
/* Build, encrypt, and send an AOSS key-exchange request packet. */
#define OV_SELF_0211FE60
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_1
#define OV015A_V_G_WIFIPLAYA_AOSSSCRAMBLEKEY_1
#include "psz_ov015_a.h"

int WifiPlayA_AossSendKeyRequest(void *unused, const void *key, int socket) {
    unsigned char *packet, *payload, *temporary, token[8];
    short length, flags;
    signed char checksum;
    checksum = 0;
    length = 0;
    flags = 0;
    packet = OV_PTR(unsigned char *, g_WifiPlayA_AossContext[5]);
    WifiPlayA_MemSet(packet, 0, 1500);
    temporary = OV_PTR(unsigned char *, WifiPlayA_AossAlloc(528));
    if (!temporary) { WifiPlayA_AossSetStatus(2); return -1; }
    WifiPlayA_MemSet(temporary, 0, 528);
    payload = packet + 24;
    WifiPlayA_MemCpy(g_WifiPlayA_AossPeerMac, key, 8);
    WifiPlayA_MemCpy(token, g_WifiPlayA_AossPeerMac, 8);
    length = WifiPlayA_AossWritePacketHeader(temporary + 4);
    if (length < 0) {
        WifiPlayA_AossSetStatus(3);
        if (temporary) WifiPlayA_AossFree(temporary);
        return -1;
    }
    temporary[0] = 0;
    OV_U16_AT(temporary, 2) = WifiPlayA_Htons((unsigned short)length);
    length += 4;
    WifiPlayA_AossProtectPayload(0, payload, temporary, &length, &flags, &checksum);
    flags |= 16;
    if (WifiPlayA_AossScrambleBuffer(token, 8, g_WifiPlayA_AossScrambleKey, 6)) {
        WifiPlayA_AossSetStatus(2);
        if (temporary) WifiPlayA_AossFree(temporary);
        return -1;
    }
    WifiPlayA_AossBuildFrame(packet, 0x1000, length, flags, checksum, 17, token);
    length += 24;
    WifiPlayA_AossSendUdpPacket(packet, length, 255, socket);
    if (temporary) WifiPlayA_AossFree(temporary);
    return 0;
}
