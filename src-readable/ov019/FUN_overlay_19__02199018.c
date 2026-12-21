// FUN_overlay_19__02199018 - readable. matched: src/ov019/FUN_overlay_19__02199018.c
/* Construct a Dark Falz ground-pillar eruption sub-object snapped to Y=0 at the target position. */
#define OV_SELF_02199018
#include "psz_ov019.h"

int *BossDarkFalz_GroundPillarCtor(int *pillar, BossDarkFalzVec3 *spawn_pos, unsigned short yaw_angle, int play_sfx)
{
    BossDarkFalz_SubObjBaseCtor(pillar);
    pillar[0] = OV_U32(g_BossDarkFalz_GroundPillarVtable);
    pillar[12] = -1;
    pillar[13] = -1;
    pillar[14] = -1;
    pillar[15] = *g_BossDarkFalz_InvalidColliderArr;
    pillar[16] = *g_BossDarkFalz_InvalidColliderArr;
    pillar[17] = 0;
    OV_PTR_AT(BossDarkFalzVec3, pillar, 12) = *spawn_pos;
    pillar[4] = 0;
    OV_U16_AT(pillar, 24) = yaw_angle;
    pillar[17] = play_sfx;
    return pillar;
}
