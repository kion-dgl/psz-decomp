// FUN_overlay_12__0212c224 - readable. matched: src/ov012/FUN_overlay_12__0212c224.c
/* Allocate and construct a modal confirmation dialog and return its task ID. */
#define OV_SELF_0212C224
#include "psz_ov012_b.h"

int CityFacB_ConfirmDlg_Create(void *owner, const void *config) {
    unsigned int *ptr=HeapSys_AllocSmall(368);
    if(ptr)ptr=CityFacB_ConfirmDlg_Ctor(ptr,owner,config);
    if(ptr)return ptr[2];
    return -1;
}
