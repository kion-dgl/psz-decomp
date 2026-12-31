// FUN_overlay_19__0219a604 - readable. matched: src/ov019/FUN_overlay_19__0219a604.c
/* Deleting destructor for Dark Falz's ground shadow-aura sub-object. */
#define OV_SELF_0219A604
#include "psz_ov019.h"

char *BossDarkFalz_ShadowAuraDeletingDtor(char *aura)
{
    psz_delete(aura);
    return aura;
}
