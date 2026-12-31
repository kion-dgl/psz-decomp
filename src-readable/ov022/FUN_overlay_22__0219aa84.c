// FUN_overlay_22__0219aa84 - readable. matched: src/ov022/FUN_overlay_22__0219aa84.c
/* Spawn and attach the shadow/aura projectile node owned by this sub-actor. */
#define OV_SELF_0219AA84
#include "psz_ov022.h"

void BossMech_SubSpawnAuraNode(int *self)
{
    BossMechAuraDesc d;
    int i;

    d.ids[0] = 65535;
    d.ids[1] = 65535;
    for (i = 0; i < 5; i++)
        d.ids[i + 2] = 65535;
    d.a16 = -1;
    d.a20 = -1;
    d.rate = 4096;
    d.flags = 0;
    vec3_set(&d.position, 0, 0, 0);
    vec3_set(&d.scale, 4096, 4096, 4096);
    d.rotation[0] = 0;
    d.rotation[1] = 0;
    d.rotation[2] = 0;
    d.rotation[3] = 0;
    d.v64 = -1;
    d.v68 = -1;
    d.v72 = -1;
    d.v76 = -1;
    d.v80 = 0;
    d.flags |= 2;
    d.kind = 149;
    d.owner = -1;
    d.v92 = 0;
    d.v96 = 0;
    d.kind = 6;
    self[20] = (int)G10_ProjSpawnObject(&d, 0, 0);
    if (self[20]) {
        *(int *)(self[20] + 228) |= 1;
    }
}
