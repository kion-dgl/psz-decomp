// FUN_overlay_19__02198f9c - readable. matched: src/ov019/FUN_overlay_19__02198f9c.c
/* Deleting destructor for a Dark Falz burst-effect sub-object. */
#define OV_SELF_02198F9C
#include "psz_ov019.h"

char *BossDarkFalz_BurstFxDeletingDtor(char *burst_fx)
{
    psz_delete(burst_fx);
    return burst_fx;
}
