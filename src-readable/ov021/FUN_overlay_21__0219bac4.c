// FUN_overlay_21__0219bac4 - readable. matched: src/ov021/FUN_overlay_21__0219bac4.c
/* Release Tentacle State 03 (Slam) resources and free the state. */
#define OV_SELF_0219BAC4
#include "psz_ov021.h"

int *BossOctoDiablo_TentState03SlamDelDtor(int *p) {int sentinel;void *child;p[0]=OV021_ADDR_U32(g_BossOctoDiablo_TentState03SlamVtable);sentinel=g_BossOctoDiablo_DefaultHandleToken;child=OV_VPTR(p[1]);if(p[9]!=sentinel){ColliderPool_ReleaseSlot(child,p[9]);p[9]=sentinel;}sentinel=g_BossOctoDiablo_InvalidHandleId;if(p[10]!=sentinel){FieldHandleTable_ReleaseEntry(child,p[10]);p[10]=sentinel;}BossOctoDiablo_TentStateBaseNoop(p);psz_delete(p);return p;}
