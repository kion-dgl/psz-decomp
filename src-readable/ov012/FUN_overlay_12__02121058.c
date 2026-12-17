// FUN_overlay_12__02121058 - readable. matched: src/ov012/FUN_overlay_12__02121058.c
/* Process D-pad navigation and confirm/cancel buttons on the 4-way hub menu. */
#define OV_SELF_02121058
#define OV012A_V_PAD_ISHELD_1
#include "psz_ov012_a.h"

int CityFacA_HubHandleInput(struct CityFacA_S_ov12_21058_02121058 *self){if(Pad_IsHeld(64))CityFacA_HubStepSelection(self,-1);else if(Pad_IsHeld(128))CityFacA_HubStepSelection(self,1);if(Pad_IsRepeatPressed(1)){if(self->disabled[self->idx])StageAudio_PlayCue(0,5,0,0,-1);else{StageAudio_PlayCue(0,0,0,0,-1);return 1;}}return 0;}
