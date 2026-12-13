// FUN_overlay_23__0219b5ec - readable. matched: src/ov023/FUN_overlay_23__0219b5ec.c
/* Release the Mother ranged-shot prop handle if active. */
#define OV_SELF_0219B5EC
#include "psz_ov023.h"

void EnemyTower_MotherShotExit(unsigned int *p) { FieldHandleTable_ReleaseEntry(OV_VPTR(p[1]),p[6]); p[6]=g_EnemyTower_InvalidPropHandle; }
