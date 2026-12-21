// FUN_overlay_19__0219b650 - readable. matched: src/ov019/FUN_overlay_19__0219b650.c
/* Return 1 if Dark Falz should cast its orb-and-meteor summon (respecting orb cooldown and airborne weight). */
#define OV_SELF_0219B650
#include "psz_ov019.h"

#ifdef __cplusplus
extern "C" {
int BossDarkFalz_AiShouldCastOrbMeteor(int *ai_ctrl)
{
    if (OV_S8_AT(ai_ctrl, 100) == 6)
        return 0;
    void *actor = OV_VPTR(ai_ctrl[1]);
    if (ai_ctrl[38] < 12 && BossDarkFalz_HasActiveOrbitOrb(actor) == 1)
        return 0;
    unsigned int roll_bound = 2;
    if (ai_ctrl[36] == 1)
        roll_bound <<= 2;
    int chosen = OV_BOOL_TEST(StageActor_RandRange(OV_VPTR(ai_ctrl[1]), roll_bound) == 0);
    if (chosen == 1)
        ai_ctrl[38] = 0;
    return chosen;
}
}
#endif
