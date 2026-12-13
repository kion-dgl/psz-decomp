// FUN_overlay_20__0219d9a8 - readable. matched: src/ov020/FUN_overlay_20__0219d9a8.c
/* Free the rush-charge AI state instance. */
#define OV_SELF_0219D9A8
#include "psz_ov020.h"

char *BossReyburn_RushChargeDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
