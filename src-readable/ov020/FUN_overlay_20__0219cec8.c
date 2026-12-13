// FUN_overlay_20__0219cec8 - readable. matched: src/ov020/FUN_overlay_20__0219cec8.c
/* Free the landing AI state instance. */
#define OV_SELF_0219CEC8
#include "psz_ov020.h"

char *BossReyburn_LandingDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
