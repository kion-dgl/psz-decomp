// FUN_overlay_12__021295e8 - readable. matched: src/ov012/FUN_overlay_12__021295e8.c
/* Create a save-progress or save-result prompt for Meseta commits. */
#define OV_SELF_021295E8
#include "psz_ov012_b.h"

void CityFacB_StorageMesetaPanel_OpenSavePrompt(char *self, int kind){
 void *ptr,*parent,*text;Adapter *adapter;int handle;
 CityFacB_StorageMesetaPanel_ClosePrompt(self);
 if(*OV012B_VPPTR((self+32))||!*OV012B_VPPTR((self+28)))return;
 switch(kind){
 case 1:
  ptr=HeapSys_AllocSmall(364);
  if(ptr){handle=CityFac_GfxBank_GetHandle(2);parent=g_CityFacB_RootTaskPtr;ptr=CityFac_SavePrompt_Ctor(ptr,*OV012B_VPPTR((self+28)),handle,7,14,parent);}
  *OV012B_VPPTR((self+32))=ptr;
  if(ptr){adapter=*OV_PTR(Adapter **, (self+28));text=adapter->table->text(adapter,19);CityFac_Prompt_SetMessage(*OV012B_VPPTR((self+32)),text);
  }
  break;
 case 3:
  ptr=HeapSys_AllocSmall(364);
  if(ptr){handle=CityFac_GfxBank_GetHandle(2);parent=g_CityFacB_RootTaskPtr;ptr=CityFac_SavePrompt_Ctor(ptr,*OV012B_VPPTR((self+28)),handle,7,14,parent);}
  *OV012B_VPPTR((self+32))=ptr;
  if(ptr){adapter=*OV_PTR(Adapter **, (self+28));text=adapter->table->text(adapter,21);CityFac_Prompt_SetMessage(*OV012B_VPPTR((self+32)),text);
   CityFac_Prompt_AddOption(*OV012B_VPPTR((self+32)),17);
  }
  break;
 case 4:
  ptr=HeapSys_AllocSmall(364);
  if(ptr){handle=CityFac_GfxBank_GetHandle(2);parent=g_CityFacB_RootTaskPtr;ptr=CityFac_SavePrompt_Ctor(ptr,*OV012B_VPPTR((self+28)),handle,7,14,parent);}
  *OV012B_VPPTR((self+32))=ptr;
  if(ptr){adapter=*OV_PTR(Adapter **, (self+28));text=adapter->table->text(adapter,20);CityFac_Prompt_SetMessage(*OV012B_VPPTR((self+32)),text);
   CityFac_Prompt_AddOption(*OV012B_VPPTR((self+32)),17);
  }
  break;
 }
}
