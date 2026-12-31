// FUN_overlay_20__02199054 - readable. matched: src/ov020/FUN_overlay_20__02199054.c
/* Return non-zero if the flight controller currently owns an active spline path. */
#define OV_SELF_02199054
#include "psz_ov020.h"

int BossReyburn_FlightHasSplinePath(char *self) { void **child=*(void ***)(self+ 212); return child[1]!=0; }
