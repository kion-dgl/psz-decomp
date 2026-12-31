// FUN_overlay_12__02123688 - readable. matched: src/ov012/FUN_overlay_12__02123688.c
/* Poll pad and touch inputs to move cursor, press keys, delete, or switch pages. */
#define OV_SELF_02123688
#define OV012A_V_PAD_ISREPEATPRESSED_1
#define OV012A_V_STAGEAUDIO_PLAYCUE_1
#define OV012A_V_CITYFACA_SOFTKBDGETCURSOR_3
#define OV012A_V_CITYFACA_SOFTKBDSTEPGRIDCURSOR_1
#include "psz_ov012_a.h"

#define CITYFACA_KBD_SFX(n) StageAudio_PlayCue(0,n,0,0,-1)

void CityFacA_SoftKbdProcessInput(char *self){
 if(Pad_IsRepeatPressed(1)){if(CityFacA_SoftKbdCommitKey(self))CITYFACA_KBD_SFX(0);else CITYFACA_KBD_SFX(5);}
 else if(Pad_IsRepeatPressed(2)){if(CityFacA_SoftKbdBackspace(self))CITYFACA_KBD_SFX(1);}
 else if(Pad_IsRepeatPressed(256)){if(CityFacA_SoftKbdMoveCursor(self,1))CITYFACA_KBD_SFX(0);else CITYFACA_KBD_SFX(5);}
 else if(Pad_IsRepeatPressed(512)){if(CityFacA_SoftKbdMoveCursor(self,0))CITYFACA_KBD_SFX(0);else CITYFACA_KBD_SFX(5);}
 else if(Pad_IsRepeatPressed(8)){
  OV012A_DEREF_U32(self+148)=1;CityFacA_SoftKbdCursorSetX(CityFacA_SoftKbdGetCursor(self),1);
  CityFacA_SoftKbdCursorSetY(CityFacA_SoftKbdGetCursor(self),0);CITYFACA_KBD_SFX(2);
 }
 else if(Pad_IsHeld(64)){if(CityFacA_SoftKbdStepGridCursor(self,0))CITYFACA_KBD_SFX(2);}
 else if(Pad_IsHeld(128)){if(CityFacA_SoftKbdStepGridCursor(self,1))CITYFACA_KBD_SFX(2);}
 else if(Pad_IsHeld(32)){if(CityFacA_SoftKbdStepGridCursor(self,2))CITYFACA_KBD_SFX(2);}
 else if(Pad_IsHeld(16)){if(CityFacA_SoftKbdStepGridCursor(self,3))CITYFACA_KBD_SFX(2);}
}
