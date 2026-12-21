// FUN_overlay_27__02199c88 - readable. matched: src/ov027/FUN_overlay_27__02199c88.c
/* Write the Mole AI alert flag into the network sync buffer. */
#define OV_SELF_02199C88
#include "psz_ov027.h"

void EnemyMakara_MoleWriteSyncState(EnemyMakaraActorBase *actor, int *out_alert)
{
    EnemyMakaraMoleAi *ai = OV_PTR(EnemyMakaraMoleAi *, actor->ai_ctrl);
    *out_alert = ai->alert_flag;
}
