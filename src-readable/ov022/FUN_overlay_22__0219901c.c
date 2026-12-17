// FUN_overlay_22__0219901c - readable. matched: src/ov022/FUN_overlay_22__0219901c.c
/* Advance Humilias phase counter and hide model and hitboxes while split. */
#define OV_SELF_0219901C
#include "psz_ov022.h"

void BossMech_CoreStateHideEnter(char *p)
{
    if(*OV_PTR(signed char *, (p+312))<3)(*OV_PTR(signed char *, (p+312)))++;
    *(int *)(p+320)=0;
    BossMech_SubSetVisible(p,0);
    BossMech_SubSetHitFlags(p,0);
}
