// FUN_overlay_20__0219cc84 - readable. matched: src/ov020/FUN_overlay_20__0219cc84.c
/* Free the aerial flyby AI state instance. */
#define OV_SELF_0219CC84
#include "psz_ov020.h"

char *BossReyburn_AerialFlybyDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
