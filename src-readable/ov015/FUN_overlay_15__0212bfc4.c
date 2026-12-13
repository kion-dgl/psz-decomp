// FUN_overlay_15__0212bfc4 - readable. matched: src/ov015/FUN_overlay_15__0212bfc4.c
/* Allocate IP-entry screen state and populate initial octet digits. */
#define OV_SELF_0212BFC4
#define OV015A_V_WIFIPLAYB_HEAPALLOC_1
#include "psz_ov015_a.h"

void WifiPlayA_IpInputInit(void) {
    struct WifiPlayA_LoaderTable_0212BFC4 loaders = g_WifiPlayA_IpInputLoaders;
    /* note: declaration order preserved for stack layout */
    unsigned char messages[5];
    int mode;
    unsigned char *owner;
    unsigned short *sprite;
    void *created;
    messages[0] = g_WifiPlayA_IpInputLimits.m[0];
    messages[1] = g_WifiPlayA_IpInputLimits.m[1];
    messages[2] = g_WifiPlayA_IpInputLimits.m[2];
    messages[3] = g_WifiPlayA_IpInputLimits.m[3];
    messages[4] = g_WifiPlayA_IpInputLimits.m[4];
    g_WifiPlayA_IpInputState = WifiPlayB_HeapAlloc(24, 4);
    WifiPlayA_SceneGetSubModes(&mode, 0);
    loaders.fn[mode](OV_PTR(char *, (g_WifiPlayA_IpInputState + 8)));
    owner = g_WifiPlayA_IpInputState;
    if (CRT_MemCmp(owner + 8, g_WifiPlayA_IpInputDefaultFmt, 3))
        owner[0x14] = 3; else {
        AT1_MI_CpuFill8(owner + 8, 0, 12);
        g_WifiPlayA_IpInputState[0x14] = 0;
    }
    WifiPlayA_IpInputScreenEnter();
    WifiPlayA_LoadSubBgScreen(mode + 11);
    WifiPlayA_DialogOpen(messages[mode], -1, 0);
    WifiPlayA_ShowStepBanner(2);
    *OV_PTR(void **, g_WifiPlayA_IpInputState) = WifiPlayB_CanvasGetShared(0, 0);
    created = WifiPlayB_SpriteGetCellBase(0, 63);
    OV_VPTR_AT(g_WifiPlayA_IpInputState, 4) = created;
    sprite = OV015A_U16P_AT(g_WifiPlayA_IpInputState, 4);
    sprite[2] = (sprite[2] & ~0xc00) | 0xc00;
    WifiPlayA_IpInputUpdateCaret();
    WifiPlayA_IpInputDrawOctets();
    WifiPlayA_SceneSetNext(WifiPlayA_IpInputCleanup);
}
