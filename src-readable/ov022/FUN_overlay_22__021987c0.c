// FUN_overlay_22__021987c0 - readable. matched: src/ov022/FUN_overlay_22__021987c0.c
/* Track player and boss foot positions across the 3x3 floor grid to trigger step traps. */
#define OV_SELF_021987C0
#include "psz_ov022.h"

void BossMech_CoreTrackGridOccupancy(char *self)
{
    signed char marked[9];
    BossMechVec3 position;
    unsigned short angle;
    int i, changed;
    for (i = 0; i < 9; i++) marked[i] = 0;
    for (i = 0; i < 4; i++) {
        int *player = BossMech_FindActivePlayer(i, 0);
        if (player) marked[BossMech_CoreWorldToGridCell(player[45], player[47])] = 1;
    }
    position = *(BossMechVec3 *)(self + 16);
    BossMech_SubGetJointPosYaw(self, 5, &position, &angle);
    marked[BossMech_CoreWorldToGridCell(position.x, position.z)] = 1;
    BossMech_SubGetJointPosYaw(self, 6, &position, &angle);
    marked[BossMech_CoreWorldToGridCell(position.x, position.z)] = 1;
    changed = 0;
    for (i = 0; i < 9; i++) {
        signed char *entry = OV_OFF_T(signed char, self, 92) + 24 * i;
        entry[20] = entry[21];
        entry[21] = marked[i];
        if (entry[20] == 0 && entry[21] == 1) changed = 1;
        else marked[i] = 0;
    }
    if ((OV_PTR(signed char *, self))[308] && (OV_PTR(signed char *, self))[308] == 1 && changed == 1)
        BossMech_CoreEvalGridTrigger(self, marked);
}
