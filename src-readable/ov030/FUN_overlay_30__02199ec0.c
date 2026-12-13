// FUN_overlay_30__02199ec0 - readable. matched: src/ov030/FUN_overlay_30__02199ec0.c
/* Allocate and reset the Phobos boomerang blade state record. */
#define OV_SELF_02199EC0
#include "psz_ov030.h"

void EnemyShrine_PhobosBladeAlloc(EnemyShrinePhobosActor *actor)
{
    actor->blade = OV_PTR(EnemyShrinePhobosBlade *, psz_new(ENEMY_SHRINE_PHOBOS_BLADE_SIZE));
    EnemyShrine_PhobosBladeReset(actor->blade);
}
