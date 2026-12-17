// FUN_overlay_20__02197f80 - readable. matched: src/ov020/FUN_overlay_20__02197f80.c
/* Allocate and construct a BossReyburn actor instance for the given owner. */
#define OV_SELF_02197F80
#include "psz_ov020.h"

void *BossReyburn_CreateActor(void *owner) { void *p=psz_new(240); if(p)return BossReyburn_ActorCtor(p,owner); return p; }
