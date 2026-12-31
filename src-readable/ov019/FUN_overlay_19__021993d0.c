// FUN_overlay_19__021993d0 - readable. matched: src/ov019/FUN_overlay_19__021993d0.c
/* Deleting destructor for a Dark Falz laser beam sub-object. */
#define OV_SELF_021993D0
#include "psz_ov019.h"

char *BossDarkFalz_BeamDeletingDtor(char *beam)
{
    psz_delete(beam);
    return beam;
}
