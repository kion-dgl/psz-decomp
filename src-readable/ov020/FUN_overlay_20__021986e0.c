// FUN_overlay_20__021986e0 - readable. matched: src/ov020/FUN_overlay_20__021986e0.c
/* Allocate and reset Reyburn's flight-spline movement controller. */
#define OV_SELF_021986E0
#include "psz_ov020.h"

void BossReyburn_FlightCtrlAlloc(char *p) { *OV_PTR(void **, (p+ 212))=psz_new(116); BossReyburn_FlightCtrlReset(*OV_PTR(void **, (p+ 212))); }
