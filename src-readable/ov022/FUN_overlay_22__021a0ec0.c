// FUN_overlay_22__021a0ec0 - readable. matched: src/ov022/FUN_overlay_22__021a0ec0.c
/* Initialize the 9 arena floor-grid XZ coordinates and null Core state table slots. */
#define OV_SELF_021A0EC0
#include "psz_ov022.h"

void BossMech_InitCoreStaticTables(void)
{
    BossMechVolatilePair local;
    int first,second;
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoords),-40960,-40960);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord1),0,-40960);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord2),40960,-40960);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord3),-40960,0);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord4),0,0);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord5),40960,0);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord6),-40960,40960);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord7),0,40960);
    BossMech_GridCoordInit(OV_VPTR(g_BossMech_GridCellCoord8),40960,40960);
    first=g_StaticZeroPair64.x;
    second=g_StaticZeroPair64.y;
    local.x=first;
    g_BossMech_CoreStateTable.words[0]=first;
    g_BossMech_CoreStateTable.words[1]=second;
    g_BossMech_CoreStateTable.words[2]=first;
    g_BossMech_CoreStateTable.words[3]=second;
    g_BossMech_CoreStateTable.words[4]=first;
    g_BossMech_CoreStateTable.words[5]=second;
    g_BossMech_CoreStateTable.words[8]=first;
    g_BossMech_CoreStateTable.words[9]=second;
    g_BossMech_CoreStateTable.words[10]=first;
    g_BossMech_CoreStateTable.words[11]=second;
    g_BossMech_CoreStateTable.words[14]=first;
    g_BossMech_CoreStateTable.words[15]=second;
    g_BossMech_CoreStateTable.words[20]=first;
    local.y=second;
    g_BossMech_CoreStateTable.words[21]=second;
}
