// FUN_overlay_15__02120624 - readable. matched: src/ov015/FUN_overlay_15__02120624.c
/* Configure AOSS IP parameters and start the SOC network stack. */
#define OV_SELF_02120624
#define OV015A_V_G_WIFIPLAYA_AOSSSESSIONVARS_2
#include "psz_ov015_a.h"

int WifiPlayA_AossStartupNetwork(int a, int b, int c) {
    g_WifiPlayA_AossSessionVars[6] = WifiPlayA_Htonl(a);
    g_WifiPlayA_AossSessionVars[7] = WifiPlayA_Htonl(b);
    g_WifiPlayA_AossSessionVars[8] = WifiPlayA_Htonl(c);
    if (SOC_Startup(OV_VPTR(((unsigned int)g_WifiPlayA_AossBroadcastMac))) < 0)
        return -1;
    while (g_WifiPlayA_SocStartupConfig == 0)
        OS_Sleep(100);
    return 0;
}
