// FUN_overlay_20__0219e434 - readable. matched: src/ov020/FUN_overlay_20__0219e434.c
/* Free the aerial barrage AI state instance. */
#define OV_SELF_0219E434
#include "psz_ov020.h"

char *BossReyburn_AerialBarrageDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
