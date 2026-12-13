// FUN_overlay_19__02199064 - readable. matched: src/ov019/FUN_overlay_19__02199064.c
/* Deleting destructor for a Dark Falz ground-pillar sub-object. */
#define OV_SELF_02199064
#include "psz_ov019.h"

char *BossDarkFalz_GroundPillarDeletingDtor(char *pillar)
{
    psz_delete(pillar);
    return pillar;
}
