// FUN_overlay_12__02127094 - readable. matched: src/ov012/FUN_overlay_12__02127094.c
/* Release Weapon Fortification shared sub-widgets and clear its singleton. */
#define OV_SELF_02127094
#include "psz_ov012_a.h"

void *CityFacA_FortifyDtorBase(char *self){
    CityFacA_Object_02127094 *child;
    OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_FortifyVtbl);
    CityFacA_ItemList_Destroy();CityFacA_EquipPreview_Destroy();CityFacA_SharedRes_Destroy();CityFacA_OverlayText_Destroy();
    child=*(CityFacA_Object_02127094 **)(self+16);
    if(child){if(child)child->vtable->destroy(child);*(CityFacA_Object_02127094 **)(self+16)=0;}
    g_CityFacA_FortifyInstance=0;
    return self;
}
