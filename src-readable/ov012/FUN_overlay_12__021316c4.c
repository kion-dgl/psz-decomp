// FUN_overlay_12__021316c4 - readable. matched: src/ov012/FUN_overlay_12__021316c4.c
/* Open the reward-claim confirmation dialog for the highlighted title. */
#define OV_SELF_021316C4
#include "psz_ov012_c.h"

int CityFacC_TitleReward_OnConfirm(int *self)
{
    void *cur_record;
    if(self[16]!=1)return 0;
    if(self[17]<=0)return 0;
    cur_record=CityFacC_CatalogText_Lookup(0,12);
    CityFacC_TitleReward_ShowDialog(self,cur_record,3,0,CityFacC_TitleReward_ClaimSelected,CityFacC_TitleReward_CloseDialog);
    return 1;
}
