// FUN_overlay_21__0219bf44 - readable. matched: src/ov021/FUN_overlay_21__0219bf44.c
/* Disable hitboxes and release active collider and prop handles on slam exit. */
#define OV_SELF_0219BF44
#include "psz_ov021.h"

void BossOctoDiablo_TentState03SlamExit(int *p) {void *c=OV_VPTR(p[1]);int *s=OV_PTR(int *, p[2]);int d;s[7]=0;G9EnemyPart_SetHitFlag(c,s[11],1);G9EnemyPart_SetHitFlag(c,s[12],1);d=g_BossOctoDiablo_DefaultHandleToken;if(p[9]!=d){ColliderPool_ReleaseSlot(c,p[9]);p[9]=d;}d=g_BossOctoDiablo_InvalidHandleId;if(p[10]!=d){FieldHandleTable_ReleaseEntry(c,p[10]);p[10]=d;}}
