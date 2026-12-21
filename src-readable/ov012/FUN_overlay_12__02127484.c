// FUN_overlay_12__02127484 - readable. matched: src/ov012/FUN_overlay_12__02127484.c
/* Transition Weapon Fortification state and invoke exit then entry handlers. */
#define OV_SELF_02127484
#include "psz_ov012_a.h"

void CityFacA_FortifySetState(unsigned int *p, unsigned int state) {p[2]=p[1];p[1]=state;CityFacA_FortifyExitState(p,p[2]);CityFacA_FortifyEnterState(p,p[1]);}
