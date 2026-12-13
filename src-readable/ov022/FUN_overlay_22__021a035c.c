// FUN_overlay_22__021a035c - readable. matched: src/ov022/FUN_overlay_22__021a035c.c
/* Recalculate HP ratio tuning and notify the Humilias core of incoming damage. */
#define OV_SELF_021A035C
#include "psz_ov022.h"

void BossMech_CtrlOnDamaged(unsigned int *p,signed char *record)
{
    BossMech_CtrlRefreshHpTuning(p);
    if(p[12])BossMech_CoreOnDamageTrigger(OV_VPTR(p[12]),record[20],p[24]);
}
