// FUN_overlay_12__02124ec0 - readable. matched: src/ov012/FUN_overlay_12__02124ec0.c
/* Destroy the Password Machine child, run base destructor, and free singleton. */
#define OV_SELF_02124EC0
#include "psz_ov012_a.h"

void *CityFacA_PassMachineScreenDtorDel(CityFacA_Object_02124EC0 **self){CityFacA_Object_02124EC0 *child;self[0]=(CityFacA_Object_02124EC0 *)((unsigned int)g_CityFacA_PassScreenVtbl);child=self[1];if(child){if(child)child->vtable->destroy(child);self[1]=0;}CityFacA_ScreenBaseNoOpDtor(self);psz_delete(self);return self;}
