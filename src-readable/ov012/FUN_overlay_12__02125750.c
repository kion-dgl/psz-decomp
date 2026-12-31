// FUN_overlay_12__02125750 - readable. matched: src/ov012/FUN_overlay_12__02125750.c
/* Clean up active dialog widgets when exiting a Password Machine state. */
#define OV_SELF_02125750
#include "psz_ov012_a.h"

void CityFacA_PassMachineExitState(char *self, unsigned unused_previous){
    CityFacA_Object_02125750 *child=*(CityFacA_Object_02125750 **)(self+40);
    if(child){
        if(child)child->vtable->destroy(child);
        *(CityFacA_Object_02125750 **)(self+40)=0;
    }
    OV012A_DEREF_U32(self+44)=0;
}
