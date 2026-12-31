// FUN_overlay_21__0219909c - readable. matched: src/ov021/FUN_overlay_21__0219909c.c
/* Release expired or active handles across the ten-slot spawned prop array. */
#define OV_SELF_0219909C
#include "psz_ov021.h"

void BossOctoDiablo_ReleasePropHandles(int *p) {int sentinel=g_BossOctoDiablo_InvalidHandleId,i;for(i=0;i<10;i++){if(p[70+i]!=sentinel&&HandleTable_IsHandleExpired(p,p[70+i])){FieldHandleTable_ReleaseEntry(p,p[70+i]);p[70+i]=sentinel;}}}
