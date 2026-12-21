// FUN_overlay_12__02124ef0 - readable. matched: src/ov012/FUN_overlay_12__02124ef0.c
/* Destroy the Password Machine child and run the base screen destructor. */
#define OV_SELF_02124EF0
#include "psz_ov012_a.h"

void *CityFacA_PassMachineScreenDtorBase(CityFacA_Object_02124EF0 **self){CityFacA_Object_02124EF0 *child;self[0]=(CityFacA_Object_02124EF0 *)((unsigned int)g_CityFacA_PassScreenVtbl);child=self[1];if(child){if(child)child->vtable->destroy(child);self[1]=0;}CityFacA_ScreenBaseNoOpDtor(self);return self;}
