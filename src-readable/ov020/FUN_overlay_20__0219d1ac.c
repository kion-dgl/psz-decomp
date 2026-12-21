// FUN_overlay_20__0219d1ac - readable. matched: src/ov020/FUN_overlay_20__0219d1ac.c
/* Free the fire-breath AI state instance. */
#define OV_SELF_0219D1AC
#include "psz_ov020.h"

char *BossReyburn_FireBreathDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
