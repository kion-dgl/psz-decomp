// FUN_overlay_31__0219876c - readable. matched: src/ov031/FUN_overlay_31__0219876c.c
/* Update the Blade orbiting orb part state machine and refresh its model offset. */
#define OV_SELF_0219876C
#include "psz_ov031.h"

void BossMother_OrbPartUpdate(BossMotherOrbPart *orb)
{
    BossMotherOrbUpdateFrame frame;

    if (orb->owner_actor) {
        switch (orb->state) {
        case 0:
            BossMother_OrbPartCalcHomePos(&frame.first, orb);
            orb->current_pos = frame.first;
            break;
        case 1:
            BossMother_OrbPartCalcHomePos(&frame.second, orb);
            orb->current_pos = frame.second;
            if (orb->move_delay <= orb->frame_timer)
                orb->state = 2;
            break;
        case 2:
            BossMother_OrbPartLerpPos(&frame.third, orb, orb->frame_timer - orb->move_delay, 20);
            orb->current_pos = frame.third;
            if (orb->move_delay + 20 <= orb->frame_timer)
                orb->state = 3;
            break;
        case 4:
            BossMother_OrbPartLerpPos(&frame.fourth, orb, 40 - orb->frame_timer, 40);
            orb->current_pos = frame.fourth;
            if (orb->frame_timer >= 40)
                orb->state = 0;
            break;
        case 5:
            break;
        }
        ModelPartList_SetPartOffset(orb->owner_actor, orb->part_index, &orb->current_pos);
    }
    orb->frame_timer++;
}
