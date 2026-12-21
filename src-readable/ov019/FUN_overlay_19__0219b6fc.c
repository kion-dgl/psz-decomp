// FUN_overlay_19__0219b6fc - readable. matched: src/ov019/FUN_overlay_19__0219b6fc.c
/* Return 1 if any of the 4 party members lies within the forward dot-product cone threshold of Dark Falz. */
#define OV_SELF_0219B6FC
#include "psz_ov019.h"

#ifdef __cplusplus
#pragma always_inline on
struct BossDarkFalzConeVec {
    int v[3];
    inline BossDarkFalzConeVec() { v[0] = 0; v[1] = 0; v[2] = 0; }
    inline BossDarkFalzConeVec(int x, int y, int z) { v[0] = x; v[1] = y; v[2] = z; }
    inline BossDarkFalzConeVec operator-(const BossDarkFalzConeVec &other) const { return BossDarkFalzConeVec(v[0] - other.v[0], v[1] - other.v[1], v[2] - other.v[2]); }
};
struct BossDarkFalzConeFx {
    int val;
    inline BossDarkFalzConeFx() {}
    inline BossDarkFalzConeFx(int x) : val(x) {}
    inline int operator>(const BossDarkFalzConeFx &other) const { return OV_BOOL_TEST(val > other.val); }
};
struct BossDarkFalzConeActor {
    char pad[0x38];
    BossDarkFalzConeVec pos;
};
struct BossDarkFalzConePlayer {
    char pad[0x9c];
    BossDarkFalzConeVec pos;
};
struct BossDarkFalzConeAi {
    int vtable_word;
    BossDarkFalzConeActor *actor;
};
extern "C" {
int BossDarkFalz_AiHasPlayerInFrontCone(BossDarkFalzConeAi *ai_ctrl, const BossDarkFalzConeFx *threshold)
{
    BossDarkFalzConeActor *actor = ai_ctrl->actor;
    BossDarkFalzConeVec forward;

    G8EnemyActor_GetForward(actor, &forward);
    for (int slot_idx = 0; slot_idx < 4; slot_idx++) {
        BossDarkFalzConePlayer *player = OV_PTR(BossDarkFalzConePlayer *, Gp3_PartyGetActorBySlot(slot_idx));
        if (player) {
            const BossDarkFalzConeVec &player_pos = player->pos;
            const BossDarkFalzConeVec &actor_pos = actor->pos;
            BossDarkFalzConeVec delta = player_pos - actor_pos;
            BossDarkFalzConeFx dot_val(Arm_VecDotV5(&forward, &delta));
            if (dot_val > *threshold)
                return 1;
        }
    }
    return 0;
}
}
#endif
