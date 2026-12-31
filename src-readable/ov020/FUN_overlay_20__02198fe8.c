// FUN_overlay_20__02198fe8 - readable. matched: src/ov020/FUN_overlay_20__02198fe8.c
/* Set the maximum pitch tilt limit on the flight controller. */
#define OV_SELF_02198FE8
#include "psz_ov020.h"

void BossReyburn_FlightSetPitchLimit(void **p,unsigned int value) {*OV_PTR(unsigned int *, (OV_CPTR(p[53])+ 108))=value;}
