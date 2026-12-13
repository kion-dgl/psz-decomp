// FUN_overlay_27__0219a014 - readable. matched: src/ov027/FUN_overlay_27__0219a014.c
/* Set the Mole AI alert flag so the burrowed actor can emerge. */
#define OV_SELF_0219A014
#include "psz_ov027.h"

void EnemyMakara_MoleAiMarkAlert(EnemyMakaraMoleAi *ai)
{
    ai->alert_flag = 1;
}
