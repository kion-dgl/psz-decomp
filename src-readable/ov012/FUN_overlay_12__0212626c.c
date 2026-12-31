// FUN_overlay_12__0212626c - readable. matched: src/ov012/FUN_overlay_12__0212626c.c
/* Destroy the Custom Shop child controller and run the base destructor. */
#define OV_SELF_0212626C
#include "psz_ov012_a.h"

void *CityFacA_CustomShopScreenDtorBase(CityFacA_Object_0212626C **self){CityFacA_Object_0212626C *child;self[0]=(CityFacA_Object_0212626C *)((unsigned int)g_CityFacA_CustomShopScrVtbl);child=self[1];if(child){if(child)child->vtable->destroy(child);self[1]=0;}CityFacA_ScreenBaseNoOpDtor(self);return self;}
