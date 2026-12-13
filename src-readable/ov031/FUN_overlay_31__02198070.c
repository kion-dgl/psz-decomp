// FUN_overlay_31__02198070 - readable. matched: src/ov031/FUN_overlay_31__02198070.c
/* Deleting destructor for the shatter debris effect. */
#define OV_SELF_02198070
#include "psz_ov031.h"

char *BossMother_DebrisFxDelDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    psz_delete(fx);
    return fx;
}
