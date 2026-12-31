// FUN_overlay_22__0219a624 - readable. matched: src/ov022/FUN_overlay_22__0219a624.c
/* Return the 2D Manhattan distance |a - x| + |b - y|. */
#define OV_SELF_0219A624
#include "psz_ov022.h"

int BossMech_ManhattanDist2D(int x,int y,int a,int b)
{
    int dx=a-x,dy=b-y;
    if(dx<0)dx=-dx;
    if(dy<0)dy=-dy;
    return dx+dy;
}
