// FUN_overlay_12__02128fe4 - readable. matched: src/ov012/FUN_overlay_12__02128fe4.c
/* Step the Storage facility controller menu, fades, and active sub-panel. */
#define OV_SELF_02128FE4
#include "psz_ov012_b.h"

int CityFacB_StorageCtrl_Update(char *self){
 Child *child;
 switch(*OV_U32PTR((self+4))){
 case 0:
  if(ScreenFade_IsAnyActive()){CityFacB_DialogCanvas_DrawMenuButtons(self+48,self+28,*OV_S32PTR((self+12)),*OV_S32PTR((self+20)));return 0;}
  CityFacB_DialogCanvas_DrawMenuButtons(self+48,self+28,*OV_S32PTR((self+12)),*OV_S32PTR((self+20)));
  if(CityFacB_StorageCtrl_PollNavInput(self)){ScreenFade_Start(0,2,0);*OV_U32PTR((self+8))=*OV_U32PTR((self+4));*OV_U32PTR((self+4))=2;}
  if(Pad_IsRepeatPressed(2)){StageAudio_PlayCue(0,1,0,0,-1);return 1;}
  break;
 case 1:
  child=*OV_PTR(Child **, (self+24));if(child){
   if(child->table->update(child)){ScreenFade_Start(0,2,0);*OV_U32PTR((self+8))=*OV_U32PTR((self+4));*OV_U32PTR((self+4))=2;}
   child=*OV_PTR(Child **, (self+24));child->table->draw(child,self+28);
  }
  break;
 case 2:
  if(ScreenFade_IsAnyActive())return 0;
  ScreenFade_Start(0,1,0);
  if(*OV_U32PTR((self+8))==1){
   child=*OV_PTR(Child **, (self+24));if(child){if(child)child->table->destroy(child);*OV_PTR(Child **, (self+24))=0;}
   CityFac_Bg3_ClearAndLoadSync(CityFac_SceneState_IsReady(),OV012B_SYM_VPTR(g_CityFacB_StorageSubBgPath));
   CityFacB_StorageRes_LoadPrimaryGfx(self+28);CityFacB_DialogCanvas_BuildMenuLabels(self+48,self+28);
   *OV_U32PTR((self+8))=*OV_U32PTR((self+4));*OV_U32PTR((self+4))=0;
  }else if(*OV_U32PTR((self+8))==0){
   CityFacB_StorageRes_ReleasePrimaryGfx(self+28);CityFacB_DialogCanvas_ClearAndFree(self+48,self+28);
   *OV012B_VPPTR((self+24))=CityFacB_StorageCtrl_CreateSubPanel(self,*OV_U32PTR((self+12)));
   *OV_U32PTR((self+8))=*OV_U32PTR((self+4));*OV_U32PTR((self+4))=1;
  }
  break;
 }
 return 0;
}
