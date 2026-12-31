// FUN_overlay_22__021a05d4 - readable. matched: src/ov022/FUN_overlay_22__021a05d4.c
/* Clamp an integer (x, z) tile coordinate to the boss arena's tile radius. */
#define OV_SELF_021A05D4
#include "psz_ov022.h"

void BossMech_CtrlClampTile(void *p,signed char *x,signed char *y)
{
    signed char hi=(signed char)BossMech_CtrlGetArenaTileRadius(p),lo=(signed char)-hi;
    if(*x<lo)*x=lo;
    else if(*x>hi)*x=hi;
    if(*y<lo)*y=lo;
    else if(*y>hi)*y=hi;
}
