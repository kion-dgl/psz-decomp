// FUN_overlay_12__0212d844 - readable. matched: src/ov012/FUN_overlay_12__0212d844.c
/* Restore normal 2D facility VRAM banks and rebuild menu graphics layers. */
#define OV_SELF_0212D844
#include "psz_ov012_b.h"

void CityFacB_CatalogHw_Exit3DPreviewVram(void) {
    CityFacB_CatalogUi_UnloadWifiIcon();
    CityFac_GfxBank_Destroy();
    CityFacB_TextMgr_Destroy();
    Display_ResetLayer00();
    Display_ResetLayer04();
    GX_SetBankForBG(1);
    AT1_MI_CpuFillFast(0,OV012B_VRAM_BG_MAIN,0x80000);
    AT1_MI_CpuFillFast(0,OV012B_PLTT_BG_MAIN,0x200);
    Gx_SetBankForOBJ(2);
    AT1_MI_CpuFillFast(0,OV012B_VRAM_OBJ_MAIN,0x40000);
    CityFacB_Hw_SetMainScreenSwap(1);
    CityFacB_BgMgr_ResetDefaultBg3();
    CityFacB_TextMgr_Create(0);
    CityFac_GfxBank_Create(0);
    CityFac_QuestHud_EnsureSprites();
}
