// FUN_overlay_4__0212d054 - readable. matched: src/ov004/FUN_overlay_4__0212d054.c
/* Apply translated AI tactic modes to each listed NPC partner and clear dirty flag. */
#define OV_SELF_0212D054
#include "psz_ov004.h"

void FieldHud_OptionMenuApplyModes(int *p)
{
    int i;
    for (i=0; i<p[26]; i++) {
        int mode=FieldHud_OptionMenuMapTacticMode(p, p[20+i]);
        NetSession_QueryPeerPair(p[23+i], mode);
    }
    p[17]=0;
}
