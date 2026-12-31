// FUN_overlay_19__02198c5c - readable. matched: src/ov019/FUN_overlay_19__02198c5c.c
/* Construct the base Dark Falz sub-object, clearing position, timers, and sentinel handle slots. */
#define OV_SELF_02198C5C
#include "psz_ov019.h"

int *BossDarkFalz_SubObjBaseCtor(int *sub_obj)
{
    sub_obj[0] = OV_U32(g_BossDarkFalz_SubObjBaseVtable);
    sub_obj[1] = -1;
    sub_obj[2] = 0;
    vec3_set(sub_obj + 3, 0, 0, 0);
    OV_S16_AT(sub_obj, 24) = 0;
    sub_obj[7] = 0;
    sub_obj[8] = 0;
    sub_obj[9] = 0;
    sub_obj[10] = -1;
    sub_obj[11] = -1;
    return sub_obj;
}
