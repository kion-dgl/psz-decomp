// FUN_overlay_31__02198424 - readable. matched: src/ov031/FUN_overlay_31__02198424.c
/* Deleting destructor for the landing/stagger ring effect. */
#define OV_SELF_02198424
#include "psz_ov031.h"

char *BossMother_RingFxDelDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    psz_delete(fx);
    return fx;
}
