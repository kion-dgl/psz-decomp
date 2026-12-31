// FUN_overlay_30__02199f30 - readable. matched: src/ov030/FUN_overlay_30__02199f30.c
/* Advance Phobos boomerang blade simulation and elapsed animation time when active. */
#define OV_SELF_02199F30
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyShrine_PhobosBladeTick(EnemyShrinePhobosActor *actor)
{
    EnemyShrinePhobosBlade *blade = actor->blade;
    int is_active = OV_BOOL_TEST(blade->flags & 1u);
    if (OV030_BOOL_NEZ(is_active)) {
        if (blade->paused == 0)
            EnemyShrine_PhobosBladeUpdate(actor);
        blade->anim_elapsed += G9AnimSys_GetBaseDelta(actor);
    }
}

#ifdef __cplusplus
}
#endif
