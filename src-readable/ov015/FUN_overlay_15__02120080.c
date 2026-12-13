// FUN_overlay_15__02120080 - readable. matched: src/ov015/FUN_overlay_15__02120080.c
/* Build, scramble, and broadcast an AOSS hello discovery packet. */
#define OV_SELF_02120080
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_2
#define OV015A_V_WIFIPLAYA_AOSSSCRAMBLEBUFFER_2
#define OV015A_V_WIFIPLAYA_STRLEN_1
#include "psz_ov015_a.h"

int WifiPlayA_AossSendHelloRequest(int unused, const char *src, int sock) {
    unsigned char key[8];
    void *buf = g_WifiPlayA_AossContext[5];

    WifiPlayA_MemSet(buf, 0, 0x5dc);
    WifiPlayA_MemCpy(key, src + 16, 8);
    WifiPlayA_AossScrambleBuffer(key, 8, OV_PTR(const void *, g_WifiPlayA_AossScrambleKey), WifiPlayA_StrLen(OV_PTR(const void *, g_WifiPlayA_AossScrambleKey)));
    WifiPlayA_AossBuildFrame(buf, 0x3000, 0, 0, 0, 0x11, key);
    WifiPlayA_AossSendUdpPacket(buf, 0x18, 0, sock);
    return 0;
}
