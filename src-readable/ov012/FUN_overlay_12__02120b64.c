// FUN_overlay_12__02120b64 - readable. matched: src/ov012/FUN_overlay_12__02120b64.c
/* Drive fade transitions and state updates for the storage/trunk screen. */
#define OV_SELF_02120B64
#include "psz_ov012_a.h"

void CityFacA_StorageScreenUpdate(int *s){switch(s[4]){case 0:if(!s[1]){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[4]=1;}else {if(CityFacA_StorageExt_ChildUpdate(OV_VPTR(s[1]),s[2]) && !s[3])s[3]=ScreenFade_Start(0,2,0);if(s[3] && !ScreenFade_IsAnyActive()){G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);s[4]=1;}}break;case 1:break;}}
