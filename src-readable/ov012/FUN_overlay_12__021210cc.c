// FUN_overlay_12__021210cc - readable. matched: src/ov012/FUN_overlay_12__021210cc.c
/* Advance the 4-way hub menu cursor, skipping disabled entries. */
#define OV_SELF_021210CC
#include "psz_ov012_a.h"

void CityFacA_HubStepSelection(int *self, int step){StageAudio_PlayCue(0,2,0,0,-1);self[6]+=step;CityFacA_HubWrapSelection(self);if(self[15]<4)while(self[11+self[6]]){self[6]+=step;CityFacA_HubWrapSelection(self);}}
