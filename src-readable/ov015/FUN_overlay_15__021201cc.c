// FUN_overlay_15__021201cc - readable. matched: src/ov015/FUN_overlay_15__021201cc.c
/* Assemble an AOSS UDP frame header and copy its payload bytes. */
#define OV_SELF_021201CC
#include "psz_ov015_a.h"

void WifiPlayA_AossBuildFrame(unsigned short *pkt, int a, int b, int c, signed char d, signed char e, const void *payload) {
    pkt[0] = WifiPlayA_Htons(1);
    pkt[1] = 0;
    pkt[2] = 0;
    pkt[3] = WifiPlayA_Htons((unsigned short)a);
    pkt[4] = 0;
    pkt[5] = WifiPlayA_Htons((unsigned short)b);
    pkt[6] = WifiPlayA_Htons((unsigned short)c);
    (OV_PTR(signed char *, pkt))[14] = d;
    (OV_PTR(signed char *, pkt))[15] = e;
    WifiPlayA_MemCpy(pkt + 8, payload, 8);
}
