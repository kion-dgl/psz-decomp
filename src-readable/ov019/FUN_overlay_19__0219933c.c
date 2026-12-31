// FUN_overlay_19__0219933c - readable. matched: src/ov019/FUN_overlay_19__0219933c.c
/* Construct a Dark Falz laser beam sub-object and copy its embedded beam descriptor. */
#define OV_SELF_0219933C
#include "psz_ov019.h"

int *BossDarkFalz_BeamCtor(int *beam, const void *desc)
{
    BossDarkFalz_SubObjBaseCtor(beam);
    beam[0] = OV_U32(g_BossDarkFalz_BeamVtable);
    beam[12] = -1;
    beam[13] = -1;
    beam[14] = g_BossDarkFalz_InvalidCollider;
    BossDarkFalz_BeamDescInit(beam + 15);
    BossDarkFalz_BeamDescCopy(beam + 15, desc);
    return beam;
}
