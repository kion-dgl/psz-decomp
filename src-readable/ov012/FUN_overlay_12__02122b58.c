// FUN_overlay_12__02122b58 - readable. matched: src/ov012/FUN_overlay_12__02122b58.c
/* Configure BG planes and initialize the storage bank sub-facility. */
#define OV_SELF_02122B58
#include "psz_ov012_a.h"

void CityFacA_BankScreenEnter(char *s){G2_SetVisiblePlaneMask(2);OV012A_REG_BG1CNT_MAIN=(OV012A_REG_BG1CNT_MAIN&67)|4;G2_SetVisiblePlaneMask(8);OV012A_REG_BG3CNT_MAIN_VAL=(OV012A_REG_BG3CNT_MAIN_VAL&67)|400;CityFacA_TouchFacExt_LoadBg(s+4,4);CityFacA_BankExt_CreateMgr(g_CityFacA_SharedFacilityCtx);}
