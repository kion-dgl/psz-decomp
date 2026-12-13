// FUN_overlay_12__0212c214 - readable. matched: src/ov012/FUN_overlay_12__0212c214.c
/* Find a child dialog task by ID and mark it done. */
#define OV_SELF_0212C214
#include "psz_ov012_b.h"

void CityFacB_ConfirmDlg_CloseById(int id, void *owner)
{
    void *object=CityFac_Task_FindChildById(id,owner);
    if(object)CityFac_Task_MarkDone(object);
}
