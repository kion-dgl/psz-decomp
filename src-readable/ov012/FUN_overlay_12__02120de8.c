// FUN_overlay_12__02120de8 - readable. matched: src/ov012/FUN_overlay_12__02120de8.c
/* Configure main-screen BG1/BG3 planes and load the hub main background. */
#define OV_SELF_02120DE8
#include "psz_ov012_a.h"

void CityFacA_HubBgSetupMain(char *s){G2_SetVisiblePlaneMask(2);CityFacA_HubSetMainBg1Control(0,0,0,1,0);G2_SetVisiblePlaneMask(8);OV012A_REG_BG3CNT_MAIN_VAL=(OV012A_REG_BG3CNT_MAIN_VAL&67)|400;G2dBgLayer_LoadSync(s+4,OV_VPTR((unsigned int)g_CityFacA_HubMainBgPath),3,1,4);}
