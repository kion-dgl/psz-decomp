// FUN_overlay_12__0212ad7c - readable. matched: src/ov012/FUN_overlay_12__0212ad7c.c
/* Show the confirmation dialog for committing and notify partner if needed. */
#define OV_SELF_0212AD7C
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void CityFacB_TradeMgr_OnLocalReadyPrompt(int *self) {
    CityFacB_TradeMgr_ShowDialog(self, 1, 1, -1, CityFacB_TradeMgr_EnterFinalize, 0);
    CityFacB_TradeMgr_ClearHandlers(self);
    int active = OV_BOOL_TEST((self[115] != 0));
    if (!active)
        CityFacB_TradeNet_SendAccept(self);
}

#ifdef __cplusplus
}
#endif
