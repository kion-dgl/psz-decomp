// FUN_overlay_31__0219886c - readable. matched: src/ov031/FUN_overlay_31__0219886c.c
/* Recall the orbiting orb back to its blade home position. */
#define OV_SELF_0219886C
#include "psz_ov031.h"

void BossMother_OrbPartRecall(BossMotherOrbPart *orb)
{
    switch (orb->state) {
    case 0:
    case 4:
    case 5:
        break;
    case 1:
        orb->state = 0;
        break;
    case 2:
        orb->frame_timer = 0;
        orb->state = 4;
        orb->target_pos = orb->current_pos;
        break;
    case 3:
        orb->frame_timer = 0;
        orb->state = 4;
        break;
    }
}
