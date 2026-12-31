// FUN_overlay_15__021200ec - readable. matched: src/ov015/FUN_overlay_15__021200ec.c
/* Write the AOSS protocol header, session ID, and padded length. */
#define OV_SELF_021200EC
#define OV015A_V_G_WIFIPLAYA_AOSSPACKETMETA_1
#include "psz_ov015_a.h"

short WifiPlayA_AossWritePacketHeader(char *pkt) {
    unsigned int val;
    short len;
    short padded;
    short total = 0;

    pkt[0] = g_WifiPlayA_AossPacketMeta[0x1d];
    pkt[1] = 1;
    len = (short)g_WifiPlayA_AossContext[10];
    WifiPlayA_MemCpy(pkt + 6, OV_PTR(const void *, g_WifiPlayA_AossContext[9]), len);
    OV_U16_AT(pkt, 2) = WifiPlayA_Htons((unsigned short)len);
    padded = (((short)(len + 6) + 1) / 2) * 2;
    OV_U16_AT(pkt, 4) = WifiPlayA_Htons((unsigned short)padded);
    total += padded;
    pkt[padded] = 0x60;
    (pkt + padded)[1] = 0;
    *OV_PTR(unsigned short *, (pkt + padded + 4)) = WifiPlayA_Htons(0);
    val = WifiPlayA_Htonl(0xe);
    WifiPlayA_MemCpy(pkt + padded + 6, &val, 4);
    *OV_PTR(unsigned short *, (pkt + padded + 2)) = WifiPlayA_Htons(4);
    total += 10;
    return total;
}
