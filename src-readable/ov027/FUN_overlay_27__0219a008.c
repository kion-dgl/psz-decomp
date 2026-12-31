// FUN_overlay_27__0219a008 - readable. matched: src/ov027/FUN_overlay_27__0219a008.c
/* Invoke the Mole actor packet-0 handler via its Thumb trampoline. */
#define OV_SELF_0219A008
#include "psz_ov027.h"

void EnemyMakara_MoleAiNotifyPacket(EnemyMakaraMoleAi *ai)
{
    OV027_CALL_MOLE_PACKET0(ai->actor);
}
