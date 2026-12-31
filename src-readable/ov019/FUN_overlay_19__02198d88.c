// FUN_overlay_19__02198d88 - readable. matched: src/ov019/FUN_overlay_19__02198d88.c
/* Deleting destructor for a Dark Falz meteor projectile. */
#define OV_SELF_02198D88
#include "psz_ov019.h"

char *BossDarkFalz_MeteorDeletingDtor(char *meteor)
{
    psz_delete(meteor);
    return meteor;
}
