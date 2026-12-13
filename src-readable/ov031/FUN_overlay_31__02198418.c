// FUN_overlay_31__02198418 - readable. matched: src/ov031/FUN_overlay_31__02198418.c
/* Non-deleting destructor for the landing/stagger ring effect. */
#define OV_SELF_02198418
#include "psz_ov031.h"

char *BossMother_RingFxDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    return fx;
}
