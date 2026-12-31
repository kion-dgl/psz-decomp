// FUN_overlay_12__02128a40 - readable. matched: src/ov012/FUN_overlay_12__02128a40.c
/* Create a save-progress or save-result prompt for shared-trunk commits. */
#define OV_SELF_02128A40
#include "psz_ov012_b.h"

void CityFacB_StorageItemPanel_OpenSavePrompt(char *self, int kind){
 void *ptr,*parent,*text;Adapter *adapter;int handle;
 CityFacB_StorageItemPanel_ClosePrompt(self);
 if(*OV012B_VPPTR((self+28))||!*OV012B_VPPTR((self+24)))return;
 switch(kind){
 case 3:
  ptr=HeapSys_AllocSmall(364);
  if(ptr){handle=CityFac_GfxBank_GetHandle(2);parent=g_CityFacB_RootTaskPtr;ptr=CityFac_SavePrompt_Ctor(ptr,*OV012B_VPPTR((self+24)),handle,7,14,parent);}
  *OV012B_VPPTR((self+28))=ptr;
  if(ptr){adapter=*OV_PTR(Adapter **, (self+24));text=adapter->table->text(adapter,19);CityFac_Prompt_SetMessage(*OV012B_VPPTR((self+28)),text);
  }
  break;
 case 5:
  ptr=HeapSys_AllocSmall(364);
  if(ptr){handle=CityFac_GfxBank_GetHandle(2);parent=g_CityFacB_RootTaskPtr;ptr=CityFac_SavePrompt_Ctor(ptr,*OV012B_VPPTR((self+24)),handle,7,14,parent);}
  *OV012B_VPPTR((self+28))=ptr;
  if(ptr){adapter=*OV_PTR(Adapter **, (self+24));text=adapter->table->text(adapter,21);CityFac_Prompt_SetMessage(*OV012B_VPPTR((self+28)),text);
   CityFac_Prompt_AddOption(*OV012B_VPPTR((self+28)),17);
  }
  break;
 case 6:
  ptr=HeapSys_AllocSmall(364);
  if(ptr){handle=CityFac_GfxBank_GetHandle(2);parent=g_CityFacB_RootTaskPtr;ptr=CityFac_SavePrompt_Ctor(ptr,*OV012B_VPPTR((self+24)),handle,7,14,parent);}
  *OV012B_VPPTR((self+28))=ptr;
  if(ptr){adapter=*OV_PTR(Adapter **, (self+24));text=adapter->table->text(adapter,20);CityFac_Prompt_SetMessage(*OV012B_VPPTR((self+28)),text);
   CityFac_Prompt_AddOption(*OV012B_VPPTR((self+28)),17);
  }
  break;
 }
}
