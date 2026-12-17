// FUN_overlay_12__02128f20 - readable. matched: src/ov012/FUN_overlay_12__02128f20.c
/* Destroy the Storage controller and free its allocation. */
#define OV_SELF_02128F20
#include "psz_ov012_b.h"

void *CityFacB_StorageCtrl_Delete(char *self){
 Child *ptr;*OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_StorageCtrlVtbl);ptr=*OV_PTR(Child **, (self+24));
 if(ptr){if(ptr)ptr->table->destroy(ptr);*OV_PTR(Child **, (self+24))=0;}
 QuestBanner_DestroyGlobal();CityFacB_DialogCanvas_Dtor(self+48);CityFacB_StorageRes_Dtor(self+28);
 psz_delete(self);
 return self;
}
