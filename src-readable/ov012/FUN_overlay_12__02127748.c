// FUN_overlay_12__02127748 - readable. matched: src/ov012/FUN_overlay_12__02127748.c
/* Render player Meseta and weapon status panel for Weapon Fortification. */
#define OV_SELF_02127748
#define OV012A_V_SAVEMGR_GETACTIVERECORD_1
#define OV012A_V_SUBHUDSPRITE_SUBMIT_6
#include "psz_ov012_a.h"

void CityFacA_FortifyDrawStatusBar(void){CityFacA_Draw_02127748 d;unsigned a,b;int h=CityFacA_SharedRes_GetHandle(6);d.a=0;d.b=0;d.c=0;d.a=0;d.b=0;d.c=0;d.x=0;d.y=0;d.x=0;d.y=0x5000;d.a=2;SubHudSprite_Submit(&d,h);a=((unsigned int)g_CityFacA_StatusPanelCoords);CityFacA_CustomShopExt_DrawMesetaBox(&a,EquipBag_GetInstance()+16,0);{char *p=SaveMgr_GetActiveRecord(EquipBag_GetInstance());b=((unsigned int)g_CityFacA_MesetaIconCoords);CityFacA_CustomShopExt_FormatStatus(&b,OV012A_DEREF_S32(p+52));}}
