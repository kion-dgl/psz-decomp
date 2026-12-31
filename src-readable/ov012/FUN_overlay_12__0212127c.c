// FUN_overlay_12__0212127c - readable. matched: src/ov012/FUN_overlay_12__0212127c.c
/* Transition the hub facility state and start a screen fade when entering state 2. */
#define OV_SELF_0212127C
#include "psz_ov012_a.h"

void CityFacA_HubSetState(unsigned int *p, unsigned int state) {p[5]=p[4];p[4]=state;if(state==2)ScreenFade_Start(CityFacA_HubIsLowerSelection(p),2,0);}
