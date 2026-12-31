// FUN_overlay_9__02120294 - readable. matched: src/ov009/FUN_overlay_9__02120294.c
/* Construct the difficulty/area filter menu, load its BG/sprite assets, and compute unlocked filter bitmasks. */
#define OV_SELF_02120294
#include "psz_ov009.h"

void *OptionMenu_FilterMenuCtor(unsigned int *menu)
{
    OptionMenuCanvasDesc canvas_desc;

    ShopRangeCursor_Ctor(menu, 4, 1);
    menu[0] = OV_U32(g_OptionMenu_FilterMenuVtable);
    G2dBgLayer_Ctor(menu + 4);
    menu[5] = -1;
    G8SoundSubHandler_Init(menu + 6);
    FbMem_ZeroBytes(menu + 8, 12);
    FbMem_ZeroBytes(menu + 11, 12);
    menu[14] = 0;
    crt_construct_array(menu + 15, 1, 60, OV_VPTR(PaletteFade_Ctor), OV_VPTR(PaletteFade_NullCallback));
    menu[30] = 0;
    G8Audio_ConfigureMode(8);
    OptionMenu_SetSubBg3Control(0, 1, 4, 4);
    G2dBgLayer_LoadSync(menu + 4, g_OptionMenu_FilterAssetIds[1], 7, 4, 4);
    G8Audio_ConfigureMode(16);
    {
        int sub_asset_id = g_OptionMenu_FilterAssetIds[0];

        menu[5] = G10_GfxLoadSubAsset(G2dResMgr_GetInstance(), sub_asset_id, sub_asset_id, 2);
    }
    AT1_MI_CpuFillFast(0, G10_GxSubBg1ScrPtr(), 2048);
    canvas_desc = g_OptionMenu_FilterCanvasDesc;
    canvas_desc.words[0] = 1;
    canvas_desc.words[4] = 35;
    TextCanvas_InitFromDesc(menu + 15, &canvas_desc);
    TextBoxCanvas_ClearSurface(menu + 15, 0);
    TextBox_CalcTileSpan(menu + 15, 10, 35);
    TextBox_CalcTileSpan(menu + 15, 256, 0);
    AT1_MI_CpuFillFast(0, G10_GxSubBg1CharPtr(), 32);
    AT1_MI_CpuFillFast(0, menu + 11, 12);
    if (G8SaveMgr_HasLoadedProfile(EquipBag_GetInstance())) {
        unsigned char *save_rec = SaveMgr_GetActiveRecord(EquipBag_GetInstance());
        int bit_idx;

        menu[11] |= 1;
        if (OptionMenu_TestFlagBit(save_rec + 3368, 41) || save_rec[86] >= 30)
            menu[11] |= 2;
        if (OptionMenu_TestFlagBit(save_rec + 3368, 42) || save_rec[86] >= 60)
            menu[11] |= 4;
        bit_idx = 0;
        for (; bit_idx < 3; bit_idx++)
            menu[12] |= (1 << g_OptionMenu_DefaultAreaBits[bit_idx]);
        for (bit_idx = 1; bit_idx <= 7; bit_idx++)
            if (OptionMenu_TestFlagBit(save_rec + 3368, bit_idx + 42))
                menu[12] |= (1 << bit_idx);
    }
    menu[8] = menu[11];
    menu[9] = menu[12];
    OptionMenu_FilterMenuSetPhase(menu, 0);
    return menu;
}
