// FUN_overlay_20__0219b1c8 - readable. matched: src/ov020/FUN_overlay_20__0219b1c8.c
/* Free the takeoff AI state instance. */
#define OV_SELF_0219B1C8
#include "psz_ov020.h"

char *BossReyburn_TakeoffDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
