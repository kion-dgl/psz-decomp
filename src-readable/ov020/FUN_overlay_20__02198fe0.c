// FUN_overlay_20__02198fe0 - readable. matched: src/ov020/FUN_overlay_20__02198fe0.c
/* Set the maximum banking roll limit on the flight controller. */
#define OV_SELF_02198FE0
#include "psz_ov020.h"

void BossReyburn_FlightSetRollLimit(void **p,unsigned int value) {*OV_PTR(unsigned int *, (OV_CPTR(p[53])+ 104))=value;}
