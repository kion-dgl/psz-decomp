// FUN_overlay_22__021a0658 - readable. matched: src/ov022/FUN_overlay_22__021a0658.c
/* Forward a floor-grid wave command to Core when fighting Humilias (ID 65). */
#define OV_SELF_021A0658
#include "psz_ov022.h"

void BossMech_CtrlApplyGridWave(void **p,void *record)
{
    void **parent=p[1];
    if(parent && **OV_PTR(signed char **, parent[5])==65 && p[12])BossMech_CoreStartGridWave(p[12],record);
}
