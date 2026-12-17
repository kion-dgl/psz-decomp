// FUN_overlay_22__0219eee4 - readable. matched: src/ov022/FUN_overlay_22__0219eee4.c
/* Allocate and construct the top-level BossMech enemy actor. */
#define OV_SELF_0219EEE4
#include "psz_ov022.h"

void *BossMech_ActorCreate(unsigned int a,unsigned int b)
{
    void *p=psz_new(212);
    if(p)return BossMech_ActorCtor(p,a,b);
    return p;
}
