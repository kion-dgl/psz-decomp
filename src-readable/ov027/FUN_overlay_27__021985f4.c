// FUN_overlay_27__021985f4 - readable. matched: src/ov027/FUN_overlay_27__021985f4.c
/* Handle Armadillo death callback by disabling hit parts via the Thumb handler. */
#define OV_SELF_021985F4
#include "psz_ov027.h"

void EnemyMakara_ArmadilloAiOnDeath(EnemyMakaraArmadilloAi *ai)
{
    OV027_CALL_ARMADILLO_DISABLE_HIT(ai->actor);
}
