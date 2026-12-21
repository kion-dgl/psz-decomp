// FUN_overlay_12__021284d8 - readable. matched: src/ov012/FUN_overlay_12__021284d8.c
/* Tear down the Storage item-transfer panel and free its memory. */
#define OV_SELF_021284D8
#include "psz_ov012_b.h"

void *CityFacB_StorageItemPanel_Delete(char *self){
 Object *child;*OV_U32PTR(self)=OV012B_SYM_U32(g_CityFacB_StorageItemPanelVtbl);
 CityFac_UiInput_SetBlocked(1);CityFacB_StorageItemPanel_ClosePrompt(self);CityFac_ItemList_Destroy();CityFac_ItemCard_Destroy();
 CityFac_GfxBank_Destroy();CityFacB_TextMgr_Destroy();
 child=*OV_PTR(Object **, (self+24));
 if(child){if(child)child->table->destroy(child);*OV_PTR(Object **, (self+24))=0;}
 *OV_U32PTR(OV012B_SYM_U32(g_CityFacB_StorageItemPanelPtr))=0;psz_delete(self);
 return self;
}
