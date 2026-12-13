// FUN_overlay_12__02122a28 - readable. matched: src/ov012/FUN_overlay_12__02122a28.c
/* Drive fade transitions and menu updates for the shop sub-facility. */
#define OV_SELF_02122A28
#include "psz_ov012_a.h"

void CityFacA_ShopScreenUpdate(int *s){switch(s[3]){case 0:CityFacA_ShopExt_DrawOverlay(5);StageObjTarget_Dispatch();if(!CityFacA_ShopExt_UpdateMenu(CityFacA_ShopExt_GetMgr()) && !s[2])s[2]=ScreenFade_Start(0,2,0);if(s[2] && !ScreenFade_IsAnyActive()){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[3]=1;}break;case 1:break;}}
