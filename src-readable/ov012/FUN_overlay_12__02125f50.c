// FUN_overlay_12__02125f50 - readable. matched: src/ov012/FUN_overlay_12__02125f50.c
/* Redraw dirty dialog contents and handle directional choice navigation. */
#define OV_SELF_02125F50
#define OV012A_V_PAD_ISHELD_1
#include "psz_ov012_a.h"

void CityFacA_DialogBoxUpdate(int *self){int old;if(self[24]&4){self[24]&=~4;CityFacA_DialogBoxDrawSprites(self);if(self[24]&1){CityFacA_DialogBoxDrawText(self);self[24]&=~1;}}if(self[16]>0){old=self[22];if(Pad_IsHeld(64))self[22]--;else if(Pad_IsHeld(128))self[22]++;if(self[22]>=self[16])self[22]=0;else if(self[22]<0)self[22]=self[16]-1;if(old!=self[22])StageAudio_PlayCue(0,2,0,0,-1);}}
