// FUN_overlay_12__021366c0 - readable. matched: src/ov012/FUN_overlay_12__021366c0.c
/* Return whether the reward summary message popup is still active. */
#define OV_SELF_021366C0
#include "psz_ov012_c.h"

int CityFacC_PassReward_IsPopupBusy(void)
{
    return CityFacC_MsgPopup_IsBusy()!=0;
}
