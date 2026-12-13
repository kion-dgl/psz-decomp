// FUN_overlay_12__02126294 - readable. matched: src/ov012/FUN_overlay_12__02126294.c
/* Destroy the Custom Shop child controller and clear its singleton pointer. */
#define OV_SELF_02126294
#include "psz_ov012_a.h"

void CityFacA_CustomShopScreenClose(CityFacA_Object_02126294 **self){CityFacA_Object_02126294 *child=self[1];if(child){if(child)child->vtable->destroy(child);self[1]=0;}child=*(CityFacA_Object_02126294 * *)g_CityFacA_CustomShopScrInst;if(child){if(child)child->vtable->destroy(child);*(CityFacA_Object_02126294 * *)g_CityFacA_CustomShopScrInst=0;}}
