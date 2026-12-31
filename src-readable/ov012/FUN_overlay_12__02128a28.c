// FUN_overlay_12__02128a28 - readable. matched: src/ov012/FUN_overlay_12__02128a28.c
/* Destroy the active modal prompt owned by the Storage item panel. */
#define OV_SELF_02128A28
#include "psz_ov012_b.h"

void CityFacB_StorageItemPanel_ClosePrompt(char *self){
    Object *child=*OV_PTR(Object **, (self+28));
    if(child){
        if(child)child->vtable->destroy(child);
        *OV_PTR(Object **, (self+28))=0;
    }
}
