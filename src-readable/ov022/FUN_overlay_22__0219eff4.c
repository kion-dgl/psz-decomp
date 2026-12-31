// FUN_overlay_22__0219eff4 - readable. matched: src/ov022/FUN_overlay_22__0219eff4.c
/* Map a model part index (0..11) to its owning unit species ID (64, 63, or 65). */
#define OV_SELF_0219EFF4
#include "psz_ov022.h"

int BossMech_ActorMapPartToSpecies(void *self,unsigned int kind)
{
    switch(kind) {
        case 0:
        case 1:
        case 2:
        return 64;
        case 3:
        case 4:
        case 5:
        case 6:
        return 63;
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        return 65;
        default:
        return -1;
    }
}
