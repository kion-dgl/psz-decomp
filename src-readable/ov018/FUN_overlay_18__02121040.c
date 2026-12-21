// FUN_overlay_18__02121040 - readable. matched: src/ov018/FUN_overlay_18__02121040.c
/* Construct the soft keyboard controller, allocate its text buffer and key bank, and init VRAM. */
#define OV_SELF_02121040
#define OV018_ARM_CRT_MEM
#include "psz_ov018.h"

char *WirelessMenu_KbCtor(char *kb, unsigned int *config)
{
    void *key_bank;
    int page_slot, page_id, is_wide;
    OV_U32_AT(kb, 0) = config[0];
    OV_U32_AT(kb, 4) = config[1];
    OV_U32_AT(kb, 8) = 0;
    crt_construct_array(kb + 12, 2, 24, WirelessMenu_KbPageEntryCtor, WirelessMenu_KbPageEntryDtor);
    WirelessMenu_KbPageEntryCtor(kb + 60);
    WirelessMenu_KbGridCtor(kb + 84, 2, 1, g_WirelessMenu_KbActionBarCells);
    crt_construct_array(kb + 96, 2, 20, WirelessMenu_KbCursorDefaultCtor, WirelessMenu_KbCursorDtor);
    OV_U32_AT(kb, 136) = 0;
    OV_U32_AT(kb, 140) = 0;
    OV_U32_AT(kb, 144) = OV_U32(g_WirelessMenu_KbModeConfigTable[OV_U32_AT(kb, 0)][0]);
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
    key_bank = psz_new(120);
    if (key_bank)
        key_bank = WirelessMenu_KbKeyBankCtor(key_bank);
    OV_VPTR_AT(kb, 8) = key_bank;
    is_wide = 0;
    if (WIRELESSMENU_KB_IS_WIDE(OV_U32_AT(kb, 0)))
        is_wide = 1;
    if (is_wide == 0) {
        OV_U32_AT(kb, 136) = 0;
        OV_VPTR_AT(kb, 140) = psz_new_array(OV_U32_AT(kb, 144) + 1);
        AT1_MI_CpuFill8(OV_VPTR_AT(kb, 140), 0, OV_U32_AT(kb, 144) + 1);
    } else {
        OV_U32_AT(kb, 140) = 0;
        OV_VPTR_AT(kb, 136) = psz_new_array((OV_U32_AT(kb, 144) + 1) * 2);
        AT1_MI_CpuFill16(0, OV_VPTR_AT(kb, 136), (OV_U32_AT(kb, 144) + 1) * 2);
    }
    WirelessMenu_KbCursorSetBounds(kb + 96, 11, 5);
    WirelessMenu_KbCursorSetBounds(kb + 116, 2, 1);
    OV_U32_AT(kb, 152) = 0;
    for (page_slot = 0; page_slot < 2; page_slot++) {
        page_id = g_WirelessMenu_KbModeConfigTable[OV_U32_AT(kb, 0)][page_slot + 1];
        WirelessMenu_KbKeyBankCopyPage(OV_VPTR_AT(kb, 8), kb + 12 + 24 * OV_U32(page_slot), page_id);
        if (page_id != -1 && page_id == OV_S32_AT(kb, 4))
            OV_S32_AT(kb, 152) = page_slot;
    }
    OV_VPTR_AT(kb, 60) = kb + 84;
    WirelessMenu_KbInitGraphics(kb);
    return kb;
}
