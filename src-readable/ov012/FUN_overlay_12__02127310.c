// FUN_overlay_12__02127310 - readable. matched: src/ov012/FUN_overlay_12__02127310.c
/* Play the one-shot Weapon Fortification menu entry sound cue. */
#define OV_SELF_02127310
#include "psz_ov012_a.h"

void CityFacA_FortifyPlayOpenSfx(unsigned int *p) {if(!p[9]){p[9]=1;StageAudio_PlayCue(0,5,0,0,-1);}}
