// FUN_overlay_12__0212c978 - readable. matched: src/ov012/FUN_overlay_12__0212c978.c
/* Fill a rectangular region on the primary facility text canvas. */
#define OV_SELF_0212C978
#include "psz_ov012_b.h"

void CityFacB_TextMgr_FillMainRect(unsigned int arg_a, unsigned int arg_b, unsigned int arg_c, unsigned int desc) {
    char *ptr=g_CityFacB_TextMgrPtr;
    if(ptr)TextBoxCanvas_FillSurfaceRect(ptr+4,arg_a,arg_b,arg_c,desc);
}
