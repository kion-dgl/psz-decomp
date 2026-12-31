// FUN_overlay_12__0213300c - readable. matched: src/ov012/FUN_overlay_12__0213300c.c
/* Mark the active shop list panel as needing a text and info redraw. */
#define OV_SELF_0213300C
#include "psz_ov012_c.h"

void *CityFacC_ShopList_MarkDirty(unsigned int *self)
{
    if(self[23]==1) self[30]=1;
    return self;
}
