// FUN_overlay_12__02129350 - readable. matched: src/ov012/FUN_overlay_12__02129350.c
/* Tear down the Storage Meseta panel and release its UI singletons. */
#define OV_SELF_02129350
#include "psz_ov012_b.h"

void *CityFacB_StorageMesetaPanel_Dtor(char *self){
 Object *child;*OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_StorageMesetaPanelVtbl);
 CityFac_UiInput_SetBlocked(1);CityFacB_StorageMesetaPanel_ClosePrompt(self);
 CityFac_GfxBank_Destroy();CityFacB_TextMgr_Destroy();
 child=*OV_PTR(Object **, (self+28));
 if(child){if(child)child->table->destroy(child);*OV_PTR(Object **, (self+28))=0;}
 *OV_U32PTR(OV012B_SYM_U32(g_CityFacB_StorageMesetaPanelPtr))=0;
 return self;
}
