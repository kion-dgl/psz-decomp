// FUN_overlay_22__0219a5b8 - readable. matched: src/ov022/FUN_overlay_22__0219a5b8.c
/* Read the owning enemy actor's boss species ID (63=Chaos&Mobius, 65=Humilias). */
#define OV_SELF_0219A5B8
#include "psz_ov022.h"

int BossMech_SubGetBossKind(void **self)
{
    char *owner=self[1];
    void *holder=*OV_PTR(void **, (owner+20));
    return **OV_PTR(signed char **, holder);
}
