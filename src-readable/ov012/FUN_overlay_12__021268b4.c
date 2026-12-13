// FUN_overlay_12__021268b4 - readable. matched: src/ov012/FUN_overlay_12__021268b4.c
/* Transition Element Synthesis state and invoke exit then entry handlers. */
#define OV_SELF_021268B4
#include "psz_ov012_a.h"

void CityFacA_ElemSynthSetState(unsigned int *p, unsigned int state) {p[2]=p[1];p[1]=state;CityFacA_ElemSynthExitState(p,p[2]);CityFacA_ElemSynthEnterState(p,p[1]);}
