// FUN_overlay_12__02128ee8 - readable. matched: src/ov012/FUN_overlay_12__02128ee8.c
/* Destroy the Storage controller child panel, banner, and resources. */
#define OV_SELF_02128EE8
#include "psz_ov012_b.h"

void *CityFacB_StorageCtrl_Dtor(char *self){
 Child *ptr;*OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_StorageCtrlVtbl);ptr=*OV_PTR(Child **, (self+24));
 if(ptr){if(ptr)ptr->table->destroy(ptr);*OV_PTR(Child **, (self+24))=0;}
 QuestBanner_DestroyGlobal();CityFacB_DialogCanvas_Dtor(self+48);CityFacB_StorageRes_Dtor(self+28);

 return self;
}
