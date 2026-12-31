// FUN_overlay_15__021339b0 - readable. matched: src/ov015/FUN_overlay_15__021339b0.c
/* Dispatch multiboot parent events, updating child state bitmasks and records. */
#define OV_SELF_021339B0
#include "psz_ov015_b.h"

void WifiPlayB_MbParentEventCallback(int aid, unsigned int event, const unsigned char *payload) {
    unsigned char *p, *dest;
    unsigned int bit;
    unsigned short mask;
    int irq, offset;
    void *source;
    switch (event) {
    case 2:
        if (WifiPlayB_MbGetState() != 2) break;
        p = g_WifiPlayB_MbParentCtx;
        irq = AT1_OS_DisableInterrupts();
        *OV_U16PTR((p + 2)) |= 1U << aid;
        AT1_OS_RestoreInterrupts(irq);
        offset = (aid - 1) * 30;
        dest = g_WifiPlayB_MbParentCtx + 36 + offset;
        dest[0] = payload[10];
        dest[1] = payload[11];
        dest[2] = payload[12];
        dest[3] = payload[13];
        dest[4] = payload[14];
        dest[5] = payload[15];
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + offset + 42)) = aid;
        break;
    case 3:
        if (WifiPlayB_MbGetChildStatus(aid) == 6) break;
        mask = ~(1U << aid);
        irq = AT1_OS_DisableInterrupts();
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 2)) &= mask;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 4)) &= mask;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 6)) &= mask;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 8)) &= mask;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 10)) &= mask;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 12)) &= mask;
        AT1_OS_RestoreInterrupts(irq);
        WifiPlayB_MbFinishIfAllBooted();
        break;
    case 10:
        if (WifiPlayB_MbGetState() != 2) { WifiPlayB_MbRejectChildEntry(aid); break; }
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 4)) |= 1U << aid;
        WifiPlayB_MbAcceptChildEntry(aid);
        source = MB_CommGetChildUser(aid);
        if (source) AT1_MI_CpuCopy8(source, g_WifiPlayB_MbParentCtx + 14 + (aid - 1) * 30, 22);
        break;
    case 14:
        bit = 1U << aid;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 4)) &= ~bit;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 6)) |= bit;
        if (WifiPlayB_MbGetState() == 3) WifiPlayB_MbAllowChildDownload(aid);
        break;
    case 7:
        bit = 1U << aid;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 8)) &= ~bit;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 10)) |= bit;
        break;
    case 9:
        bit = 1U << aid;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 10)) &= ~bit;
        *OV_U16PTR((g_WifiPlayB_MbParentCtx + 12)) |= bit;
        WifiPlayB_MbFinishIfAllBooted();
        break;
    case 12:
        if (WifiPlayB_MbGetState() == 4)
            WifiPlayB_MbSetState(5);
        else
            WifiPlayB_MbSetState(0);
        if (*OV_S32PTR((g_WifiPlayB_MbParentCtx + 110916))) *OV_S32PTR((g_WifiPlayB_MbParentCtx + 110916)) = 0;
        if (*OV_S32PTR((g_WifiPlayB_MbParentCtx + 110912))) *OV_S32PTR((g_WifiPlayB_MbParentCtx + 110912)) = 0;
        break;
    case 13:
        switch (*OV015B_CU16PTR(payload)) {
        case 1: case 2: case 9: WifiPlayB_MbSetState(7); break;
        case 8: break;
        }
        break;
    case 1: case 4: case 5: case 6: case 8: case 11: break;
    default: OS_Terminate(); break;
    }
}
