// FUN_overlay_12__02133228 - readable. matched: src/ov012/FUN_overlay_12__02133228.c
/* Store the updated scroll offset and cursor position back into a shop list tab buffer. */
#define OV_SELF_02133228
#include "psz_ov012_c.h"

void *CityFacC_ShopList_SaveTabScroll(char *self, unsigned int *source)
{
    *OV012C_U32PTR((self+ 4004))=source[3];
    *OV012C_U32PTR((self+ 4008))=source[2];
    return self;
}
