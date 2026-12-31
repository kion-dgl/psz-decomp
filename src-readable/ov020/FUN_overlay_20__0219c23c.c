// FUN_overlay_20__0219c23c - readable. matched: src/ov020/FUN_overlay_20__0219c23c.c
/* Spawn a fireball slot at a world position with heading and aim parameters. */
#define OV_SELF_0219C23C
#include "psz_ov020.h"

void BossReyburn_FireballSpawnAimed(int *p, void *position, unsigned short heading, int value, int kind) {
    int i;
    for (i = 0; i < 6; i++) {
        BossReyburnFireballRec *r = &OV020_PTR_FIREBALL_REC(p[54])[i];
        if (OV020_ENUM_RAW(r->active)) continue;
        if (kind) {
            r->kind = 1;
            r->effect_handle = FieldPropMgr_SpawnActor(p, 1, 1, 0);
            r->flight_param = g_BossReyburn_FireballParams[3];
            r->dur_short = 318;
        } else {
            r->kind = 0;
            r->effect_handle = FieldPropMgr_SpawnActor(p, 0, 1, 0);
            r->flight_param = g_BossReyburn_FireballParams[4];
            r->dur_short = 45;
        }
        r->active = 1;
        r->pos = *(BossReyburnVec3 *)position;
        r->heading = heading;
        r->target_val = value;
        r->counter = 1;
        {
            int *effect = OV_PTR(int *, HandleTable_ResolveObject(p, r->effect_handle));
            if (effect) *(BossReyburnVec3 *)(effect + 23) = r->pos;
        }
        return;
    }
}
