// FUN_overlay_21__021992a8 - readable. matched: src/ov021/FUN_overlay_21__021992a8.c
/* Spawn a stage prop actor along a scaled model offset into the first free handle slot. */
#define OV_SELF_021992A8
#include "psz_ov021.h"

typedef struct {
    char pad[0x118];
    int slots[10];
} Self_021992a8;
void BossOctoDiablo_SpawnScaledProp(char *self, int scalar, int index) {
    int i = 0, invalid = g_BossOctoDiablo_InvalidHandleId;
    for (; i < 10; i++) {
        if (invalid == ((Self_021992a8 *)self)->slots[i]) {
            ((Self_021992a8 *)self)->slots[i] = FieldPropMgr_SpawnActor(self, 15, 0, 0);
            if (invalid != ((Self_021992a8 *)self)->slots[i]) {
                char *child = HandleTable_ResolveObject(self, ((Self_021992a8 *)self)->slots[i]);
                if (child) {
                    BossOctoVec3 position, scale = OV021_VEC_AT(child, 0x50);
                    G8Vec3_ScaleByFx(&scale, &scalar);
                    OV021_VEC_AT(child, 0x50) = scale;
                    if (index == -1) position = OV021_VEC_AT(self, 0x38);
                    else position = OV021_VEC_AT(OV_PTR_AT(char *, self, 0xec) + index * 188, 0x60);
                    OV021_VEC_AT(child, 0x5c) = position;
                }
                break;
            }
        }
    }
}
