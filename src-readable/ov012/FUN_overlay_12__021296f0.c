// FUN_overlay_12__021296f0 - readable. matched: src/ov012/FUN_overlay_12__021296f0.c
/* Destroy the active modal prompt owned by the Storage Meseta panel. */
#define OV_SELF_021296F0
#include "psz_ov012_b.h"

void CityFacB_StorageMesetaPanel_ClosePrompt(char *self){
    Object *child=*OV_PTR(Object **, (self+32));
    if(child){
        if(child)child->vtable->destroy(child);
        *OV_PTR(Object **, (self+32))=0;
    }
}
