// FUN_overlay_22__021a05a8 - readable. matched: src/ov022/FUN_overlay_22__021a05a8.c
/* Sample a random integer (x, z) tile coordinate within the arena tile radius. */
#define OV_SELF_021A05A8
#include "psz_ov022.h"

int BossMech_CtrlPickRandomTile(void *p,signed char *x,signed char *y)
{
    int radius=BossMech_CtrlGetArenaTileRadius(p);
    int width=radius*2;
    unsigned int a=FieldRand_Mod(width+1);
    unsigned int b=FieldRand_Mod(width+1);
    *x=a-radius;
    *y=b-radius;
    return 1;
}
