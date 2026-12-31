// FUN_overlay_12__0212576c - readable. matched: src/ov012/FUN_overlay_12__0212576c.c
/* Save previous state, set new state, and run exit then entry handlers. */
#define OV_SELF_0212576C
#include "psz_ov012_a.h"

void CityFacA_PassMachineSetState(unsigned int *p, unsigned int state) {p[2]=p[1];p[1]=state;CityFacA_PassMachineExitState(p,p[2]);CityFacA_PassMachineEnterState(p,p[1]);}
