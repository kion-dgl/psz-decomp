// FUN_overlay_22__02198778 - readable. matched: src/ov022/FUN_overlay_22__02198778.c
/* Map world XZ fixed-point coordinates to a clamped 3x3 arena grid cell index (0..8). */
#define OV_SELF_02198778
#include "psz_ov022.h"

int BossMech_CoreWorldToGridCell(int x,int y)
{
    int a=(x+61440)/40960,b=(y+61440)/40960;
    if(a<0)a=0;
    else if(a>2)a=2;
    if(b<0)b=0;
    else if(b>2)b=2;
    return a+b*3;
}
