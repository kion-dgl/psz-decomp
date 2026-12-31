// FUN_overlay_12__021270d0 - readable. matched: src/ov012/FUN_overlay_12__021270d0.c
/* Release Weapon Fortification sub-widgets, clear singleton, and free memory. */
#define OV_SELF_021270D0
#include "psz_ov012_a.h"

void *CityFacA_FortifyDtorDel(char *self){
    CityFacA_Object_021270D0 *child;
    OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_FortifyVtbl);
    CityFacA_ItemList_Destroy();CityFacA_EquipPreview_Destroy();CityFacA_SharedRes_Destroy();CityFacA_OverlayText_Destroy();
    child=*(CityFacA_Object_021270D0 **)(self+16);
    if(child){if(child)child->vtable->destroy(child);*(CityFacA_Object_021270D0 **)(self+16)=0;}
    g_CityFacA_FortifyInstance=0;
    psz_delete(self);
    return self;
}
