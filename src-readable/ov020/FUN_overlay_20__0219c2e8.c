// FUN_overlay_20__0219c2e8 - readable. matched: src/ov020/FUN_overlay_20__0219c2e8.c
/* Spawn a fireball slot with explicit initial position, velocity vector, and mode. */
#define OV_SELF_0219C2E8
#include "psz_ov020.h"

void BossReyburn_FireballSpawnDirected(BossReyburnFireballHost *self, BossReyburnVec3 *position, BossReyburnVec3 *velocity, int special) {
    int i;
    for (i = 0; i < 6; i++) {
        BossReyburnFireballRec *entry = &self->entries[i];
        int act = !!entry->active;
        if (act == 0) {
            BossReyburnEffectChild *child;
            if (special) {
                entry->kind = 1;
                entry->collider_handle = EffectPool_AllocSlot(self, 3, 0, 0);
                entry->effect_handle = FieldPropMgr_SpawnActor(self, 1, 1, 0);
            } else {
                entry->kind = 0;
                entry->collider_handle = EffectPool_AllocSlot(self, 2, 0, 0);
                entry->effect_handle = FieldPropMgr_SpawnActor(self, 0, 1, 0);
            }
            entry->active = 1;
            entry->pos = *position;
            entry->vel = *velocity;
            entry->counter = 0;
            ColliderPool_SetSlotPos(self, entry->collider_handle, &entry->pos);
            child = HandleTable_ResolveObject(self, entry->effect_handle);
            if (child)
                child->pos = entry->pos;
            return;
        }
    }
}
