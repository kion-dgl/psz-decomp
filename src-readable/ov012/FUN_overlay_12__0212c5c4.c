// FUN_overlay_12__0212c5c4 - readable. matched: src/ov012/FUN_overlay_12__0212c5c4.c
/* Invoke the cancel callback if allowed and close the confirmation dialog. */
#define OV_SELF_0212C5C4
#include "psz_ov012_b.h"

int CityFacB_ConfirmDlg_OnCancel(int *self)
{
    CityFacB_VoidCb callback;
    if(g_CityFacB_ConfirmDlgCancelTable[self[20]].field[0]){
        callback=OV_PTR(CityFacB_VoidCb, self[23]);if(callback)callback();
        CityFac_Task_MarkDone(self);return 1;
    }
    if(self[20]==0){
        callback=OV_PTR(CityFacB_VoidCb, self[23]);
        if(callback){callback();CityFac_Task_MarkDone(self);return 1;}
    }
    return 0;
}
