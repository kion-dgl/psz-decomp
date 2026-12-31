// FUN_overlay_22__0219a2d0 - readable. matched: src/ov022/FUN_overlay_22__0219a2d0.c
/* Return 1 if XZ coordinates lie within the inner arena playfield bounds. */
#define OV_SELF_0219A2D0
#include "psz_ov022.h"

int BossMech_SubIsInsideInnerArena(void *p,int x,int y)
{
    int bound=0;
    switch(BossMech_SubGetBossKind(p)) {
        case 63:
        bound=61440;
        break;
        case 65:
        bound=61440;
        break;
    }
    if(x< -bound||x>bound||y< -bound||y>bound)return 0;
    return 1;
}
