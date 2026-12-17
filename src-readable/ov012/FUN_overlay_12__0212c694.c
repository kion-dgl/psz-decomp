// FUN_overlay_12__0212c694 - readable. matched: src/ov012/FUN_overlay_12__0212c694.c
/* Load a 2D background resource synchronously into the main BG3 layer. */
#define OV_SELF_0212C694
#include "psz_ov012_b.h"

void CityFacB_BgMgr_LoadMainBg3(const void *resource) {
    unsigned int *ptr=g_CityFacB_BgMgrPtr;
    if(ptr)G2dBgLayer_LoadSync(ptr,resource,ptr[1],ptr[2],ptr[3]);
}
