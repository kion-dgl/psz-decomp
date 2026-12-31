// FUN_overlay_23__0219ce10 - readable. matched: src/ov023/FUN_overlay_23__0219ce10.c
/* Release the Mother aura-burst effect handle on state exit. */
#define OV_SELF_0219CE10
#include "psz_ov023.h"

void EnemyTower_MotherBurstExit(unsigned int *p) { FieldHandleTable_ReleaseEntry(OV_VPTR(p[1]),p[3]); p[3]=g_EnemyTower_InvalidPropHandle; }
