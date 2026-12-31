// FUN_overlay_22__021a019c - readable. matched: src/ov022/FUN_overlay_22__021a019c.c
/* Construct a base stage phase state object with the shared ARM9 vtable. */
#define OV_SELF_021A019C
#include "psz_ov022.h"

void *BossMech_PhaseBaseCtor(unsigned int *self)
{
    self[0]=((unsigned int)g_StageStateBaseVtable);
    self[1]=0;
    self[2]=0;
    return self;
}
