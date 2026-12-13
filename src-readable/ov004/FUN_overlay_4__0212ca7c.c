// FUN_overlay_4__0212ca7c - readable. matched: src/ov004/FUN_overlay_4__0212ca7c.c
/* Cycle the party member list cursor up/down with wrap-around and cursor SFX. */
#define OV_SELF_0212CA7C
#include "psz_ov004.h"

void FieldHud_PartyMenuMoveCursor(int *p, int count)
{
    if (Pad_IsHeld(128)) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        p[4]++;
        if (p[4]>=count)p[4]=0;
    } else if (Pad_IsHeld(64)) {
        StageAudio_PlayCue(0, 2, 0, 0, -1);
        p[4]--;
        if (p[4]<0)p[4]=count-1;
    }
}
