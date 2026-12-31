// FUN_overlay_19__0219a8d8 - readable. matched: src/ov019/FUN_overlay_19__0219a8d8.c
/* Deleting destructor for a Dark Falz perimeter crystal sub-object. */
#define OV_SELF_0219A8D8
#include "psz_ov019.h"

char *BossDarkFalz_CrystalDeletingDtor(char *crystal)
{
    psz_delete(crystal);
    return crystal;
}
