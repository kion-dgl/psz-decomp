// FUN_overlay_12__02125430 - readable. matched: src/ov012/FUN_overlay_12__02125430.c
/* Play the one-shot Password Machine entry sound cue if not yet played. */
#define OV_SELF_02125430
#include "psz_ov012_a.h"

void CityFacA_PassMachinePlayOpenSfx(unsigned int *p) {if(!p[11]){p[11]=1;StageAudio_PlayCue(0,5,0,0,-1);}}
