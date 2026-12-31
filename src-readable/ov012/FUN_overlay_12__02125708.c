// FUN_overlay_12__02125708 - readable. matched: src/ov012/FUN_overlay_12__02125708.c
/* Return one of the two Password Machine resource handles by index, or -1. */
#define OV_SELF_02125708
#include "psz_ov012_a.h"

unsigned int CityFacA_PassMachineGetResHandle(struct CityFacA_S_ov12_25708_02125708 *self, int index) { if(index>=0 && index<2) return self->a[index]; return ~0u; }
