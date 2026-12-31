// FUN_overlay_12__0213323c - readable. matched: src/ov012/FUN_overlay_12__0213323c.c
/* Load a shop list tab's count, cursor, and scroll offset into a clamped scroll state. */
#define OV_SELF_0213323C
#include "psz_ov012_c.h"

void CityFacC_ShopList_LoadTabScroll(char *obj, int *out)
{
    int cur_selected=*OV012C_S32PTR((obj+4008));
    int count=*OV012C_S32PTR((obj+4000));
    int offset=*OV012C_S32PTR((obj+4004));
    out[3]=offset;
    out[2]=cur_selected;
    out[0]=count;
    out[1]=5;
    CityFacC_ScrollList_ClampSelection(out);
}
