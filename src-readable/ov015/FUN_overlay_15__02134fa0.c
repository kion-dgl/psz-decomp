// FUN_overlay_15__02134fa0 - readable. matched: src/ov015/FUN_overlay_15__02134fa0.c
/* Exchange 64-byte framed packets over WM data sharing and track peer state. */
#define OV_SELF_02134FA0
#include "psz_ov015_b.h"

void WifiPlayB_SessionStepDataLink(void) {
    unsigned short sequence;
    switch (WifiPlayB_WmGetState()) {
    case 1:
        WifiPlayB_WmConfigureParent(4, OV_U16((*OV_U16PTR((g_WifiPlayB_SessionCtx + 1608)) + 1)),
            *OV_U16PTR((g_WifiPlayB_SessionCtx + 1610)));
        break;
    case 4: case 5: case 6:
        sequence = *OV_U16PTR((g_WifiPlayB_SessionCtx + 512));
        WifiPlayB_SessionExchangePacket(0, sequence, *OV015B_U8PPTR((g_WifiPlayB_SessionCtx + 2724)) + (OV_S32(sequence) % 16) * 64);
        WifiPlayB_SessionProcessRxFrames();
        if (g_WifiPlayB_SessionCtx[0xa90] == 27) return;
        if (*OV_U32PTR((g_WifiPlayB_SessionCtx + 516)) > 480) { g_WifiPlayB_SessionCtx[0xa90] = 27; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 16 || WifiPlayB_SessionGetRemoteStatus() == 32) {
            WifiPlayB_SessionGetRemoteStatus();
            g_WifiPlayB_SessionCtx[0xa90] = 10;
            return;
        }
        if (WifiPlayB_SessionGetRemoteStatus() == 64) { g_WifiPlayB_SessionCtx[0xa90] = 11; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 255) { g_WifiPlayB_SessionCtx[0xa90] = 27; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 80) { g_WifiPlayB_SessionCtx[0xa90] = 21; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 96) { g_WifiPlayB_SessionCtx[0xa90] = 24; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 112) { g_WifiPlayB_SessionCtx[0xa90] = 27; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 0) { g_WifiPlayB_SessionCtx[0xa90] = 8; return; }
        if (WifiPlayB_SessionGetRemoteStatus() == 189) { g_WifiPlayB_SessionCtx[0xa90] = 9; return; }
        g_WifiPlayB_SessionCtx[0xa90] = 31;
        break;
    }
}
