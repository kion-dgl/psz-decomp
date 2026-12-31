// FUN_overlay_12__02130da4 - readable. matched: src/ov012/FUN_overlay_12__02130da4.c
/* Enter the selected play-record category when the category list is non-empty. */
#define OV_SELF_02130DA4
#include "psz_ov012_c.h"

int CityFacC_PlayRecord_OnConfirm(int *obj)
{
    if(obj[16]!=1)return 0;
    if(obj[17]==0 && obj[18]>0) {
        obj[31]=obj[35];
        obj[32]=obj[36];
        CityFacC_PlayRecord_EnterRecordList(obj);
        return 1;
    }
    return 0;
}
