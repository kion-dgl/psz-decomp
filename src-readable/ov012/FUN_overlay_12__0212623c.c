// FUN_overlay_12__0212623c - readable. matched: src/ov012/FUN_overlay_12__0212623c.c
/* Destroy the Custom Shop child controller, run base dtor, and free singleton. */
#define OV_SELF_0212623C
#include "psz_ov012_a.h"

void *CityFacA_CustomShopScreenDtorDel(CityFacA_Object_0212623C **self){CityFacA_Object_0212623C *child;self[0]=(CityFacA_Object_0212623C *)((unsigned int)g_CityFacA_CustomShopScrVtbl);child=self[1];if(child){if(child)child->vtable->destroy(child);self[1]=0;}CityFacA_ScreenBaseNoOpDtor(self);psz_delete(self);return self;}
