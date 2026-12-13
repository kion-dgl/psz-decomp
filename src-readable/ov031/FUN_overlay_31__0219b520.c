// FUN_overlay_31__0219b520 - readable. matched: src/ov031/FUN_overlay_31__0219b520.c
/* Block the three center cells on Mother Core's embedded 5x5 arena grid. */
#define OV_SELF_0219B520
#include "psz_ov031.h"

void BossMother_CoreBlockCenterCells(BossMotherCoreActor *core)
{
    signed char cell_a;
    signed char cell_b;
    signed char cell_c;

    cell_a = BossMother_GridCoordsToCell(&core->grid, g_BossMother_BlockCellCol0, g_BossMother_BlockCellRow0);
    BossMother_GridBlockCell(&core->grid, &cell_a);
    cell_b = BossMother_GridCoordsToCell(&core->grid, g_BossMother_BlockCellCol1, g_BossMother_BlockCellRow1);
    BossMother_GridBlockCell(&core->grid, &cell_b);
    cell_c = BossMother_GridCoordsToCell(&core->grid, g_BossMother_BlockCellCol2, OV031_PTR_S8(g_BossMother_CoreParams));
    BossMother_GridBlockCell(&core->grid, &cell_c);
}
