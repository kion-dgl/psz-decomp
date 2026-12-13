// FUN_overlay_12__02121744 - readable. matched: src/ov012/FUN_overlay_12__02121744.c
/* Process confirm and cancel input in the guild counter quest flow. */
#define OV_SELF_02121744
#define OV012A_V_G8FIELDMENU_OPENMODE_2
#include "psz_ov012_a.h"

void CityFacA_GuildHandleConfirmCancel(unsigned char *self){if(OV012A_DEREF_S32(self+ 3236)){if(OV012A_DEREF_S32(self+ 3232)==0&&!ScreenFade_IsAnyActive()){OV012A_DEREF_S32(self+ 3232)=1;G8FieldMenu_OpenMode(g_FieldMenuCtrl,14);}}else if(OV012A_DEREF_S32(self+ 36)&&OV012A_DEREF_S32(self+ 3228)){if(Pad_IsRepeatPressed(1)&&CityFacA_QuestListHasAnySelectable(self+ 72)){int old=OV012A_DEREF_S32(self+ 3216);if(CityFacA_GuildProcessAction(self,self+ 3216)&&old!=5)StageAudio_PlayCue(0,0,0,0,-1);}else if(Pad_IsRepeatPressed(2)){if(CityFacA_GuildProcessSubState(self,self+ 3216))StageAudio_PlayCue(0,1,0,0,-1);}}CityFacA_QuestListUpdatePage(self+ 72,OV012A_DEREF_S32(self+ 3216));}
