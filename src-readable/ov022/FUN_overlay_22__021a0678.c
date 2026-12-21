// FUN_overlay_22__021a0678 - readable. matched: src/ov022/FUN_overlay_22__021a0678.c
/* Forward a floor-grid trap command to Core when fighting Humilias (ID 65). */
#define OV_SELF_021A0678
#include "psz_ov022.h"

void BossMech_CtrlApplyGridTrap(void **p,void *record)
{
    void **parent=p[1];
    if(parent && **OV_PTR(signed char **, parent[5])==65 && p[12])BossMech_CoreActivateGridTrap(p[12],record);
}
