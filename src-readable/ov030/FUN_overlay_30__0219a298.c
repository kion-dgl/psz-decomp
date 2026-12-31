// FUN_overlay_30__0219a298 - readable. matched: src/ov030/FUN_overlay_30__0219a298.c
/* Release the Phobos boomerang blade VFX handle and free its state record. */
#define OV_SELF_0219A298
#include "psz_ov030.h"

void EnemyShrine_PhobosBladeFree(EnemyShrinePhobosActor *actor)
{
    FieldHandleTable_ReleaseEntry(actor, actor->blade->effect_id);
    if (actor->blade) {
        psz_delete(actor->blade);
        actor->blade = 0;
    }
}
