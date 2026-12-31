// FUN_overlay_19__021984f4 - readable. matched: src/ov019/FUN_overlay_19__021984f4.c
/* Deleting destructor for the Dark Falz sub-object base class. */
#define OV_SELF_021984F4
#include "psz_ov019.h"

char *BossDarkFalz_SubObjBaseDeletingDtor(char *sub_obj)
{
    psz_delete(sub_obj);
    return sub_obj;
}
