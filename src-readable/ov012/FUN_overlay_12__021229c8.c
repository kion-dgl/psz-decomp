// FUN_overlay_12__021229c8 - readable. matched: src/ov012/FUN_overlay_12__021229c8.c
/* Configure BG planes and initialize the item/weapon shop sub-facility. */
#define OV_SELF_021229C8
#include "psz_ov012_a.h"

void CityFacA_ShopScreenEnter(char *s){G2_SetVisiblePlaneMask(2);OV012A_REG_BG1CNT_MAIN=(OV012A_REG_BG1CNT_MAIN&0x43)|4;G2_SetVisiblePlaneMask(8);OV012A_REG_BG3CNT_MAIN_VAL=(OV012A_REG_BG3CNT_MAIN_VAL&0x43)|0x190;CityFacA_TouchFacExt_LoadBg(s+4,3);CityFacA_OverlayText_Create(0);CityFacA_ShopExt_InitSubMenu();CityFacA_ShopExt_CreateMgr();CityFacA_ShopExt_AttachMenu(CityFacA_ShopExt_GetMgr(),g_CityFacA_SharedFacilityCtx,4);}
