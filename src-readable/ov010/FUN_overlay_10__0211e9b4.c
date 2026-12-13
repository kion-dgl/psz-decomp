// FUN_overlay_10__0211e9b4 - readable. matched: src/ov010/FUN_overlay_10__0211e9b4.c
/* Construct the software-keyboard singleton, allocating text buffers, pages, and graphics. */
#define OV_SELF_0211E9B4
#define OV10_ARM_CALLS
#include "psz_ov010.h"

char *WifiMenu_Kb_Ctor(char *kb, unsigned int *kbConfig)
{
    void *tables;
    int pageIdx, charsetId;
    int isWide;

    OV_U32_AT(kb, 0) = kbConfig[0];
    OV_U32_AT(kb, 4) = kbConfig[1];
    OV_U32_AT(kb, 8) = 0;
    crt_construct_array(kb + 12, 2, 24, OV_PTR(WifiMenuObjCb, WifiMenu_KbPageSlot_Ctor),
                        WifiMenu_KbPageSlot_Dtor);
    WifiMenu_KbPageSlot_Ctor(kb + 60);
    WifiMenu_KbKeyGrid_Ctor(kb + 84, 2, 1, g_WifiMenu_KbBottomBarKeys);
    crt_construct_array(kb + 96, 2, 20, WifiMenu_KbCursor_DefaultCtor, WifiMenu_KbCursor_Dtor);
    OV_U32_AT(kb, 136) = 0;
    OV_U32_AT(kb, 140) = 0;
    OV_U32_AT(kb, 144) = OV_U32(g_WifiMenu_KbModeConfigTable[OV_U32_AT(kb, 0)][0]);
    OV_U32_AT(kb, 148) = 0;
    OV_U32_AT(kb, 152) = 0;
    OV_U32_AT(kb, 156) = 2;
    OV_U16_AT(kb, 160) = 0;
    OV_U16_AT(kb, 162) = 0;
    OV_U32_AT(kb, 164) = 0;
    OV_U32_AT(kb, 168) = 0;
    G2dBgLayer_Ctor(kb + 172);
    PaletteFade_Ctor(kb + 176);
    FbMem_ZeroBytes(kb + 236, 16);
    OV_U16_AT(kb, 252) = 0;
    OV_U16_AT(kb, 254) = 0;
    OV_U32_AT(kb, 256) = 0;

    tables = psz_new(120);
    if (tables)
        tables = WifiMenu_KbTables_Ctor(tables);
    OV_VPTR_AT(kb, 8) = tables;

    isWide = 0;
    if (OV_U32_AT(kb, 0) <= 3 && ((1U << OV_U32_AT(kb, 0)) & 11))
        isWide = 1;
    if (isWide == 0) {
        OV_U32_AT(kb, 136) = 0;
        OV_VPTR_AT(kb, 140) = psz_new_array(OV_U32_AT(kb, 144) + 1);
        AT1_MI_CpuFill8(OV_VPTR_AT(kb, 140), 0, OV_U32_AT(kb, 144) + 1);
    } else {
        OV_U32_AT(kb, 140) = 0;
        OV_VPTR_AT(kb, 136) = psz_new_array((OV_U32_AT(kb, 144) + 1) * 2);
        AT1_MI_CpuFill16(0, OV_VPTR_AT(kb, 136), (OV_U32_AT(kb, 144) + 1) * 2);
    }

    WifiMenu_KbCursor_SetBounds(kb + 96, 11, 5);
    WifiMenu_KbCursor_SetBounds(kb + 116, 2, 1);
    OV_U32_AT(kb, 152) = 0;
    for (pageIdx = 0; pageIdx < 2; pageIdx++) {
        charsetId = g_WifiMenu_KbModeConfigTable[OV_U32_AT(kb, 0)][pageIdx + 1];
        WifiMenu_KbTables_CopyPage(OV_VPTR_AT(kb, 8), kb + 12 + 24 * OV_U32(pageIdx), charsetId);
        if (charsetId != -1 && charsetId == OV_S32_AT(kb, 4))
            OV_S32_AT(kb, 152) = pageIdx;
    }
    OV_VPTR_AT(kb, 60) = kb + 84;
    WifiMenu_Kb_InitGraphics(kb);
    return kb;
}
