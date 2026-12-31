// FUN_overlay_20__021990bc - readable. matched: src/ov020/FUN_overlay_20__021990bc.c
/* Return the additive pitch angle bias applied to the body model. */
#define OV_SELF_021990BC
#include "psz_ov020.h"

unsigned int BossReyburn_FlightGetPitchBias(void **p) {return *OV_PTR(unsigned short *, (OV_CPTR(p[53])+ 112));}
