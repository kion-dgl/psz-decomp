// FUN_overlay_12__02128148 - readable. matched: src/ov012/FUN_overlay_12__02128148.c
/* Initialize a facility dialog canvas wrapper with its vtable and null surface. */
#define OV_SELF_02128148
#include "psz_ov012_b.h"

void *CityFacB_DialogCanvas_Ctor(void **self) {
    self[0]=OV012B_SYM_VPTR(g_CityFacB_DialogCanvasVtbl);
    self[1]=0;
    return self;
}
