// FUN_overlay_12__02121d30 - readable. matched: src/ov012/FUN_overlay_12__02121d30.c
/* Start a screen fade-out and mark the guild scene as transitioning on success. */
#define OV_SELF_02121D30
#include "psz_ov012_a.h"

int CityFacA_GuildStartFadeOut(char *p) {OV012A_DEREF_S32(p+3236)=ScreenFade_Start(0,2,0);if(OV012A_DEREF_S32(p+3236))OV012A_DEREF_S32(p+3112)=1;return OV012A_DEREF_S32(p+3236);}
