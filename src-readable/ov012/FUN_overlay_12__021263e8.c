// FUN_overlay_12__021263e8 - readable. matched: src/ov012/FUN_overlay_12__021263e8.c
/* Release Element Synthesis shared sub-widgets and clear its singleton. */
#define OV_SELF_021263E8
#include "psz_ov012_a.h"

void *CityFacA_ElemSynthDtorBase(char *self){
    CityFacA_Object_021263E8 *child;
    OV012A_DEREF_U32(self)=((unsigned int)g_CityFacA_ElemSynthVtbl);
    CityFacA_ItemList_Destroy();CityFacA_EquipPreview_Destroy();CityFacA_SharedRes_Destroy();CityFacA_OverlayText_Destroy();
    child=*(CityFacA_Object_021263E8 **)(self+24);
    if(child){if(child)child->vtable->destroy(child);*(CityFacA_Object_021263E8 **)(self+24)=0;}
    g_CityFacA_ElemSynthInstance=0;
    return self;
}
