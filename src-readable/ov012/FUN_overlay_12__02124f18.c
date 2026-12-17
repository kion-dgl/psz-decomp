// FUN_overlay_12__02124f18 - readable. matched: src/ov012/FUN_overlay_12__02124f18.c
/* Destroy the Password Machine child and clear the screen singleton pointer. */
#define OV_SELF_02124F18
#include "psz_ov012_a.h"

void CityFacA_PassMachineScreenClose(CityFacA_Object_02124F18 **self){CityFacA_Object_02124F18 *child=self[1];if(child){if(child)child->vtable->destroy(child);self[1]=0;}child=*(CityFacA_Object_02124F18 * *)g_CityFacA_PassScreenInstance;if(child){if(child)child->vtable->destroy(child);*(CityFacA_Object_02124F18 * *)g_CityFacA_PassScreenInstance=0;}}
