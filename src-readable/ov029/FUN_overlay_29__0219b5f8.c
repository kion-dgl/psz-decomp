// FUN_overlay_29__0219b5f8 - readable. matched: src/ov029/FUN_overlay_29__0219b5f8.c
/* Dispatch Arkzein charge state across aim, rush, and recovery phases. */
#define OV_SELF_0219B5F8
#include "psz_ov029.h"

void EnemyArca_ArkzeinChargeUpdate(EnemyArcaArkzeinChargeState *state)
{
    switch (state->phase) {
    case 0:
        EnemyArca_ArkzeinChargeAim(state);
        break;
    case 1:
        EnemyArca_ArkzeinChargeRush(state);
        break;
    case 2:
        EnemyArca_ArkzeinChargeRecover(state);
        break;
    }
}
