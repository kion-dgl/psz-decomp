// FUN_overlay_12__0212911c - readable. matched: src/ov012/FUN_overlay_12__0212911c.c
/* Allocate and construct the chosen Storage item or Meseta sub-panel. */
#define OV_SELF_0212911C
#include "psz_ov012_b.h"

void *CityFacB_StorageCtrl_CreateSubPanel(char *self, unsigned kind){
 Child *old=*OV_PTR(Child **, (self+24));void *ptr;
 if(old){if(old){if(old)old->table->destroy(old);*OV_PTR(Child **, (self+24))=0;}}
 switch(kind){
 case 0:*OV_U32PTR((self+16))=0;ptr=psz_new(52);if(ptr)ptr=CityFacB_StorageItemPanel_Ctor(ptr,self+16,self+28);*OV012B_VPPTR((self+24))=ptr;return ptr;
 case 1:*OV_U32PTR((self+16))=1;ptr=psz_new(52);if(ptr)ptr=CityFacB_StorageItemPanel_Ctor(ptr,self+16,self+28);*OV012B_VPPTR((self+24))=ptr;return ptr;
 case 2:*OV_U32PTR((self+16))=0;ptr=psz_new(36);if(ptr)ptr=CityFacB_StorageMesetaPanel_Ctor(ptr,self+16,self+28);*OV012B_VPPTR((self+24))=ptr;return ptr;
 case 3:*OV_U32PTR((self+16))=1;ptr=psz_new(36);if(ptr)ptr=CityFacB_StorageMesetaPanel_Ctor(ptr,self+16,self+28);*OV012B_VPPTR((self+24))=ptr;return ptr;
 default:return 0;
 }
}
