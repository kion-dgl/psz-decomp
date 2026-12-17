// FUN_overlay_12__02131bbc - readable. matched: src/ov012/FUN_overlay_12__02131bbc.c
/* Initialize the facility sprite manager with mode flag and 8 empty resource handles. */
#define OV_SELF_02131BBC
#include "psz_ov012_c.h"

struct S_02131bbc *CityFacC_SpriteMgr_Ctor(struct S_02131bbc *obj, unsigned int value)
{
    unsigned int *cursor;
    obj->a = value;
    obj->b = 0;
    cursor = obj->arr;
    do {
        *cursor++ = 0xFFFFFFFFU;
    } while (cursor < obj->arr + 8);
    return obj;
}
