// FUN_overlay_12__02126424 - readable. matched: src/ov012/FUN_overlay_12__02126424.c
/* Release Element Synthesis sub-widgets, clear singleton, and free memory. */
#define OV_SELF_02126424
#include "psz_ov012_a.h"

void *CityFacA_ElemSynthDtorDel(char *self){
    CityFacA_Object_02126424 *child;
    OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_ElemSynthVtbl);
    CityFacA_ItemList_Destroy();CityFacA_EquipPreview_Destroy();CityFacA_SharedRes_Destroy();CityFacA_OverlayText_Destroy();
    child=*(CityFacA_Object_02126424 **)(self+24);
    if(child){if(child)child->vtable->destroy(child);*(CityFacA_Object_02126424 **)(self+24)=0;}
    g_CityFacA_ElemSynthInstance=0;
    psz_delete(self);
    return self;
}
