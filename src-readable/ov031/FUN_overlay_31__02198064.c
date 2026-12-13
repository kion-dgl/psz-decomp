// FUN_overlay_31__02198064 - readable. matched: src/ov031/FUN_overlay_31__02198064.c
/* Non-deleting destructor for the shatter debris effect. */
#define OV_SELF_02198064
#include "psz_ov031.h"

char *BossMother_DebrisFxDtor(char *fx)
{
    Gp4_SaveActorBaseDtor(fx);
    return fx;
}
