// FUN_overlay_15__0211e660 - readable. matched: src/ov015/FUN_overlay_15__0211e660.c
/* Validate an AOSS setup request and run the handshake session. */
#define OV_SELF_0211E660
#define OV015A_V_G_WIFIPLAYA_AOSSCALLBACKS_1
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_2
#define OV015A_V_G_WIFIPLAYA_AOSSFREECALLBACK_1
#define OV015A_V_WIFIPLAYA_AOSSNOTIFYSTATE_1
#include "psz_ov015_a.h"

int WifiPlayA_AossStartSession(WifiPlayA_Request_0211E660 *request)
{
    int status_code;
    unsigned int length;
    if (request->fld_106 == 0 || request->fld_106 < -1 ||
        request->fld_108 < -1 || request->f10a == 0 ||
        request->f10a < -1 || request->f10c < -1 ||
        request->f10e < -1 ||
        (length = request->len) == 0 || length > 256 ||
        request->str[length - 1]) status_code = -1;
    else status_code = 0;
    if (!g_WifiPlayA_AossCallbacks || !g_WifiPlayA_AossFreeCallback) status_code = -1;
    if (status_code == -1) {
        request->status = 15;
        WifiPlayA_AossFreeBuffers();
        return -1;
    }
    g_WifiPlayA_AossContext[5] = WifiPlayA_AossAlloc(0x5f8);
    if (!g_WifiPlayA_AossContext[5]) {
        request->status = 15;
        WifiPlayA_AossFreeBuffers();
        return -1;
    }
    WifiPlayA_AossNotifyState(-1);
    status_code = WifiPlayA_AossRunHandshake(request);
    WifiPlayA_AossFree(g_WifiPlayA_AossContext[5]);
    WifiPlayA_AossFreeBuffers();
    if (g_WifiPlayA_AossSessionVars[0] != -1) WifiPlayA_SockClose(g_WifiPlayA_AossSessionVars[0]);
    return status_code;
}
