// FUN_overlay_27__02199c90 - readable. matched: src/ov027/FUN_overlay_27__02199c90.c
/* Apply a received network sync alert flag to the Mole AI controller. */
#define OV_SELF_02199C90
#include "psz_ov027.h"

void EnemyMakara_MoleApplySyncState(EnemyMakaraActorBase *actor, const unsigned int *sync_record)
{
    unsigned int alerted = *sync_record;
    void *ai = actor->ai_ctrl;
    if (alerted)
        EnemyMakara_MoleAiMarkAlert(ai);
}
