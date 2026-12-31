// FUN_overlay_27__02199ce4 - readable. matched: src/ov027/FUN_overlay_27__02199ce4.c
/* Handle Mole network alert packet by notifying its AI controller via Thumb trampoline. */
#define OV_SELF_02199CE4
#include "psz_ov027.h"

void EnemyMakara_MoleHandlePacketAlert(EnemyMakaraActorBase *actor)
{
    OV027_CALL_MOLE_MARK_ALERT(actor->ai_ctrl);
}
