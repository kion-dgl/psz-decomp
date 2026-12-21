// FUN_overlay_12__02137564 - readable. matched: src/ov012/FUN_overlay_12__02137564.c
/* Return 3 stat pages for weapons or 1 page for non-weapon items. */
#define OV_SELF_02137564
#include "psz_ov012_c.h"

int CityFacC_ItemStat_GetPageCount(char *self)
{
    if(*OV_U8PTR((self+ 316))==0) return 3;
    return 1;
}
