// FUN_overlay_20__0219aa3c - readable. matched: src/ov020/FUN_overlay_20__0219aa3c.c
/* Free the stagger AI state instance. */
#define OV_SELF_0219AA3C
#include "psz_ov020.h"

char *BossReyburn_StaggerDeletingDtor(char *state_obj)
{
    psz_delete(state_obj);
    return state_obj;
}
