// FUN_overlay_12__02126898 - readable. matched: src/ov012/FUN_overlay_12__02126898.c
/* Clean up active dialogs when leaving an Element Synthesis state. */
#define OV_SELF_02126898
#include "psz_ov012_a.h"

void CityFacA_ElemSynthExitState(char *self, unsigned unused_previous){
    CityFacA_Object_02126898 *child=*(CityFacA_Object_02126898 **)(self+24);
    if(child){
        if(child)child->vtable->destroy(child);
        *(CityFacA_Object_02126898 **)(self+24)=0;
    }
    OV012A_DEREF_U32(self+28)=0;
}
