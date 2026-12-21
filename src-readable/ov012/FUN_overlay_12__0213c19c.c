// FUN_overlay_12__0213c19c - readable. matched: src/ov012/FUN_overlay_12__0213c19c.c
/* Initialize the static shop global subobject at overlay load time. */
#define OV_SELF_0213C19C
#include "psz_ov012_c.h"

void CityFacC_StaticInit_ShopSubobject(void)
{
    CityFacC_ShopSubobj_Init(OV_VPTR(((unsigned int)g_CityFacC_ShopSubobjGlobal)));
}
