// FUN_overlay_30__0219a340 - readable. matched: src/ov030/FUN_overlay_30__0219a340.c
/* Recall and deactivate Phobos's boomerang blade, releasing its collider and trail VFX. */
#define OV_SELF_0219A340
#include "psz_ov030.h"

void EnemyShrine_PhobosBladeRecall(EnemyShrinePhobosActor *actor)
{
    EnemyShrinePhobosBlade *blade = actor->blade;
    ModelPartList_SetPartVisible(actor, 3, 0);
    ColliderPool_ReleaseSlot(actor, blade->col_handle);
    FieldHandleTable_ReleaseEntry(actor, blade->effect_id);
    EnemyShrine_PhobosBladeReset(blade);
}
