// FUN_overlay_15__02135194 - readable. matched: src/ov015/FUN_overlay_15__02135194.c
/* Pack outgoing frame, step WM data sharing, and copy received child frames. */
#define OV_SELF_02135194
#include "psz_ov015_b.h"

void WifiPlayB_SessionExchangePacket(unsigned short tag, unsigned short value, const void *payload) {
    unsigned short i;
    const void *received;
    if (g_WifiPlayB_SessionCtx[0xa93] == 1) {
        **OV015B_U16PPTR((g_WifiPlayB_SessionCtx + 2736)) = tag;
        (*OV015B_U16PPTR((g_WifiPlayB_SessionCtx + 2736)))[1] = value;
        AT1_MI_CpuCopy8(payload, *OV015B_U8PPTR((g_WifiPlayB_SessionCtx + 2736)) + 4, 64);
    } else {
        (*OV_U32PTR((g_WifiPlayB_SessionCtx + 516)))++;
        **OV015B_U16PPTR((g_WifiPlayB_SessionCtx + 2736)) = 188;
        (*OV015B_U8PPTR((g_WifiPlayB_SessionCtx + 2736)))[4] = g_WifiPlayB_SessionCtx[0xa92];
    }
    if (WifiPlayB_WmGetState() != 5) return;
    if (!WifiPlayB_WmStepDataSharing(g_WifiPlayB_SessionCtx)) {
        *OV_U32PTR((g_WifiPlayB_SessionCtx + 516)) += 4;
        return;
    }
    if (!g_WifiPlayB_SessionCtx[0xa93]) (*OV_U32PTR((g_WifiPlayB_SessionCtx + 516)))++;
    else {
        *OV_U32PTR((g_WifiPlayB_SessionCtx + 516)) = 0;
        if (WifiPlayB_WmGetConnectedAidMask() != 3) {
            g_WifiPlayB_SessionCtx[0xa90] = 27;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        received = WifiPlayB_WmGetSharedDataPtr(i);
        if (received) {
            AT1_MI_CpuCopy8(received, g_WifiPlayB_SessionCtx + 256 + i * 68, 68);
            (OV_U32PTR((g_WifiPlayB_SessionCtx + 520)))[i] = 1;
        } else (OV_U32PTR((g_WifiPlayB_SessionCtx + 520)))[i] = 0;
    }
}
