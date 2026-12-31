// FUN_overlay_20__0219ae38 - readable. matched: src/ov020/FUN_overlay_20__0219ae38.c
/* Free the death AI state instance. */
#define OV_SELF_0219AE38
#include "psz_ov020.h"

char *BossReyburn_DeathDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
