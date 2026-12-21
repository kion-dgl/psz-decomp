// FUN_overlay_12__0212c200 - readable. matched: src/ov012/FUN_overlay_12__0212c200.c
/* Return whether a child dialog task with the given ID exists. */
#define OV_SELF_0212C200
#include "psz_ov012_b.h"

int CityFacB_ConfirmDlg_IsOpen(unsigned int key, void *owner) { return CityFac_Task_FindChildById(key,owner)!=0; }
