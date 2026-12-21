// FUN_overlay_15__0212c55c - readable. matched: src/ov015/FUN_overlay_15__0212c55c.c
/* Render the four dotted IP octet strings onto the entry canvas. */
#define OV_SELF_0212C55C
#define OV015A_V_G_WIFIPLAYA_IPINPUTLIMITS_1
#define OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_1
#include "psz_ov015_a.h"

void WifiPlayA_IpInputDrawOctets(void) {
    unsigned short cell[6];
    int i;
    const unsigned char *p;
    cell[2] = g_WifiPlayA_IpInputLimits.c[0];
    cell[3] = g_WifiPlayA_IpInputLimits.c[1];
    cell[4] = g_WifiPlayA_IpInputLimits.c[2];
    cell[5] = g_WifiPlayA_IpInputLimits.c[3];
    cell[4] = 11; cell[5] = 16;
    WifiPlayB_CanvasInvokeVfunc(*OV_PTR(void **, g_WifiPlayA_IpInputState), 0);
    cell[1] = 0;
    p = g_WifiPlayA_ErrorCodeTable;
    for (i = 0; i < 12; i++, p++) {
        unsigned char *owner = g_WifiPlayA_IpInputState;
        int x;
        cell[0] = owner[i + 8];
        x = *p;
        cell[2] = x;
        WifiPlayB_CanvasDrawWrapped(*OV_PTR(void **, owner), x, cell[3], cell[4], cell[5], 2, 1152, cell);
    }
    WifiPlayB_CanvasFlush(*OV_PTR(void **, g_WifiPlayA_IpInputState));
}
