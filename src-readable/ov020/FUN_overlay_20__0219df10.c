// FUN_overlay_20__0219df10 - readable. matched: src/ov020/FUN_overlay_20__0219df10.c
/* Free the walk/stalk AI state instance. */
#define OV_SELF_0219DF10
#include "psz_ov020.h"

char *BossReyburn_WalkStalkDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
