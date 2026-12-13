// FUN_overlay_20__0219b1f4 - readable. matched: src/ov020/FUN_overlay_20__0219b1f4.c
/* Free the stand-idle AI state instance. */
#define OV_SELF_0219B1F4
#include "psz_ov020.h"

char *BossReyburn_StandIdleDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
