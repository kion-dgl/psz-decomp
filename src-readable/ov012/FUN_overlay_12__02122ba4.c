// FUN_overlay_12__02122ba4 - readable. matched: src/ov012/FUN_overlay_12__02122ba4.c
/* Drive fade transitions and menu updates for the storage bank sub-facility. */
#define OV_SELF_02122BA4
#include "psz_ov012_a.h"

void CityFacA_BankScreenUpdate(int *s){switch(s[3]){case 0:if(!g_CityFacA_BankExitPending){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[3]=1;}else {if(!CityFacA_BankExt_UpdateMenu(g_CityFacA_BankExitPending) && !s[2])s[2]=ScreenFade_Start(0,2,0);if(s[2] && !ScreenFade_IsAnyActive()){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[3]=1;}}break;case 1:break;}}
