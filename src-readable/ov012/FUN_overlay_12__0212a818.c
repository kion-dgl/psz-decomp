// FUN_overlay_12__0212a818 - readable. matched: src/ov012/FUN_overlay_12__0212a818.c
/* Step the trade manager's base task state and invoke its active state handler. */
#define OV_SELF_0212A818
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_Update(void *self) { CityFac_Task_UpdateState(self); CityFacB_TradeMgr_InvokeMainHandler(self); }
