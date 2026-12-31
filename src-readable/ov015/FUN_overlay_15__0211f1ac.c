// FUN_overlay_15__0211f1ac - readable. matched: src/ov015/FUN_overlay_15__0211f1ac.c
/* Initialize the AOSS global context and seed session defaults. */
#define OV_SELF_0211F1AC
#include "psz_ov015_a.h"

void WifiPlayA_AossInitContext(unsigned char *p) {
    WifiPlayA_MemSet(g_WifiPlayA_AossPeerMac, 0, 8);
    g_WifiPlayA_AossContext[4] = 1;
    WifiPlayA_MemSet(g_WifiPlayA_AossPeerNonce, 0, 28);
    g_WifiPlayA_AossContext[9] = (int)(p + 6);
    g_WifiPlayA_AossContext[10] = OV_U16_AT(p, 4);
    g_WifiPlayA_AossContext[11] = *OV_PTR(unsigned short *, p) & 15;
    g_WifiPlayA_AossPacketMeta[29] = p[2];
    g_WifiPlayA_AossContext[12] = 0;
    g_WifiPlayA_AossContext[13] = (int)0xc0a80b01U;
    g_WifiPlayA_AossPacketMeta[28] = 0;
}
