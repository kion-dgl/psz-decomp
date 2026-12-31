// FUN_overlay_12__0212d7b8 - readable. matched: src/ov012/FUN_overlay_12__0212d7b8.c
/* Reconfigure VRAM banks and clear BG/OBJ/palette RAM for 3D Bestiary mode. */
#define OV_SELF_0212D7B8
#include "psz_ov012_b.h"

void CityFacB_CatalogHw_Enter3DPreviewVram(void) {
    CityFac_QuestHud_ReleaseSprites();
    CityFac_GfxBank_Destroy();
    CityFacB_TextMgr_Destroy();
    Display_ResetLayer00();
    Display_ResetLayer01();
    GX_SetBankForTex(3);
    GX_SetBankForBG(16);
    AT1_MI_CpuFillFast(0,OV012B_VRAM_BG_MAIN,0x80000);
    AT1_MI_CpuFillFast(0,OV012B_PLTT_BG_MAIN,0x200);
    Gx_SetBankForOBJ(32);
    AT1_MI_CpuFillFast(0,OV012B_VRAM_OBJ_MAIN,0x40000);
    CityFacB_Hw_SetMainScreenSwap(0);
    CityFacB_BgMgr_ConfigureBg3(1,2);
    CityFacB_TextMgr_Create(1);
    CityFac_GfxBank_Create(1);
    CityFacB_CatalogUi_LoadWifiIcon(1);
}
