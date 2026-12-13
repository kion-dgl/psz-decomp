// FUN_overlay_22__02198370 - readable. matched: src/ov022/FUN_overlay_22__02198370.c
/* Arm the 3x3 arena floor-grid element trap (1..4) and reset tile occupancy flags. */
#define OV_SELF_02198370
#include "psz_ov022.h"

void BossMech_CoreActivateGridTrap(BossMechCoreGridObj *self, signed char *record) {
    signed char i;
    if (self->trap_active)
        return;
    if (record[0] < 1 || record[0] > 4)
        return;
    BossMech_SubPlayCueAtPlayer(self, 0x16);
    self->trap_active = 0;
    self->trap_elem = 0;
    self->trap_active = 1;
    self->trap_elem = record[0];
    for (i = 0; i < 9; i++) {
        BossMechGridCell *c = &self->cells[i];
        c->prev_occ = 0;
        c->cur_occ = 0;
    }
    self->grid_timer = 0;
}
