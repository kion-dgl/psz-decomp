// FUN_overlay_12__02120a4c - readable. matched: src/ov012/FUN_overlay_12__02120a4c.c
/* Drive fade transitions and state updates for the title/record sub-facility. */
#define OV_SELF_02120A4C
#include "psz_ov012_a.h"

void CityFacA_TitleListScreenUpdate(int *s){switch(s[3]){case 0:if(!s[1]){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[3]=1;}else {if(CityFacA_TitleListExt_ChildUpdate(OV_VPTR(s[1])) && !s[2])s[2]=ScreenFade_Start(0,2,0);if(s[2] && !ScreenFade_IsAnyActive()){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[3]=1;}}break;case 1:break;}}
