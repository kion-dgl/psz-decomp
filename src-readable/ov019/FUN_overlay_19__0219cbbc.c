// FUN_overlay_19__0219cbbc - readable. matched: src/ov019/FUN_overlay_19__0219cbbc.c
/* Spawn ground-pillar eruptions beneath the local player and one distinct secondary party target. */
#define OV_SELF_0219CBBC
#include "psz_ov019.h"

typedef struct BossDarkFalzPillarVolleyFrame {
    unsigned int yaw_angle;
    BossDarkFalzVec3 second_pos;
    BossDarkFalzVec3 first_pos;
} BossDarkFalzPillarVolleyFrame;

void BossDarkFalz_GroundPillarSpawnVolley(int *state)
{
    BossDarkFalzPillarVolleyFrame frame;
    int *actor = OV_PTR(int *, state[1]);
    int *ai_ctrl = OV_PTR(int *, state[2]);
    int local_slot, second_slot, alt_slot;

    frame.yaw_angle = OV_U16_AT(actor, 0x44);
    local_slot = G8NetMode_GetLocalSlot(g_BossDarkFalz_GameConfig);
    alt_slot = ai_ctrl[26];
    second_slot = ai_ctrl[27];
    if (local_slot != -1 && G10_ActorGetWorldPos(local_slot, &frame.first_pos) == 1 &&
        BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        void *pillar;
        frame.first_pos.y = 0;
        pillar = psz_new(72);
        if (pillar)
            pillar = BossDarkFalz_GroundPillarCtor(pillar, &frame.first_pos, frame.yaw_angle, 1);
        BossDarkFalz_AddSubObj(actor, pillar);
    }
    if (local_slot == second_slot) {
        if (local_slot == alt_slot)
            alt_slot = -1;
        second_slot = alt_slot;
    }
    if (second_slot != -1 && G10_ActorGetWorldPos(second_slot, &frame.second_pos) == 1 &&
        BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        void *pillar;
        frame.second_pos.y = 0;
        pillar = psz_new(72);
        if (pillar)
            pillar = BossDarkFalz_GroundPillarCtor(pillar, &frame.second_pos, frame.yaw_angle, 0);
        BossDarkFalz_AddSubObj(actor, pillar);
    }
}
