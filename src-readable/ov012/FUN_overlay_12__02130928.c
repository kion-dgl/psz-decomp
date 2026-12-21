// FUN_overlay_12__02130928 - readable. matched: src/ov012/FUN_overlay_12__02130928.c
/* Open the individual play-record ranking entries for the selected category. */
#define OV_SELF_02130928
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_EnterRecordList(int *self)
{
    int cur_selected=(self+self[31])[19];
    self[18]=CityFacC_FriendRecord_CountActive(PlayRecord_GetActive()+ 604+60*cur_selected);
    CityFacC_ScrollList_Init(self+33,self[18],5,0);
    self[17]=1;
    self[37]=1;
}
