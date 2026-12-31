// FUN_overlay_15__0211f84c - readable. matched: src/ov015/FUN_overlay_15__0211f84c.c
/* Decrypt and verify the checksum of an incoming AOSS packet. */
#define OV_SELF_0211F84C
#define OV015A_V_WIFIPLAYA_STRLEN_1
#include "psz_ov015_a.h"

int WifiPlayA_AossDecryptPacket(unsigned char *packet) {
    unsigned char token[8];
    unsigned char *payload = packet + 24;
    void *buffer;
    int status_code, length;
    WifiPlayA_MemCpy(token, packet + 16, 8);
    if (WifiPlayA_AossScrambleBuffer(token, 8, g_WifiPlayA_AossScrambleKey, WifiPlayA_StrLen(g_WifiPlayA_AossScrambleKey)) == -1) {
        WifiPlayA_AossSetStatus(2);
        return -100;
    }
    status_code = WifiPlayA_AossVerifyPeerToken(WifiPlayA_Ntohs(OV_U16_AT(packet, 6)), token);
    if (status_code) return status_code;
    if (WifiPlayA_Ntohs(OV_U16_AT(packet, 6)) == 0x1000)
        WifiPlayA_MemCpy(g_WifiPlayA_AossPeerMac, token, 8);
    if (!(WifiPlayA_Ntohs(OV_U16_AT(packet, 12)) & 15)) return 0;
    length = WifiPlayA_Ntohs(*OV_PTR(unsigned short *, payload));
    buffer = WifiPlayA_AossAlloc(length);
    if (!buffer) {
        WifiPlayA_AossSetStatus(2);
        return 100;
    }
    if (WifiPlayA_AossRc4DecryptVerify(payload + 4, buffer, length, packet[14], payload + 2, g_WifiPlayA_AossPeerMac, 8) < 0) {
        WifiPlayA_AossFree(buffer);
        if (WifiPlayA_AossGetStatus() == 2) return 100;
        return 200;
    }
    WifiPlayA_MemCpy(payload, buffer, length);
    OV_U16_AT(packet, 10) = WifiPlayA_Htons((unsigned short)length);
    WifiPlayA_AossFree(buffer);
    return 0;
}
