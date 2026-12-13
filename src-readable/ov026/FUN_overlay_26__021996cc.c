// FUN_overlay_26__021996cc - readable. matched: src/ov026/FUN_overlay_26__021996cc.c
/* Allocate and construct a Hildegigas AI controller. */
#define OV_SELF_021996CC
#include "psz_ov026.h"

void *EnemyRioh_HildegigasCreateAi(void)
{
    void *ai_ctrl = psz_new(ENEMY_RIOH_HILDEGIGAS_AI_SIZE);
    if (ai_ctrl)
        return EnemyRioh_HildegigasAiCtor(ai_ctrl);
    return ai_ctrl;
}
