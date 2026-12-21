// FUN_overlay_22__021a0790 - readable. matched: src/ov022/FUN_overlay_22__021a0790.c
/* Update the boss defeat cutscene, dispatching to Chaos/Mobius or Humilias handler. */
#define OV_SELF_021A0790
#include "psz_ov022.h"

void BossMech_PhaseDefeatUpdate(unsigned char *s) {
    unsigned char *a = *OV_PTR(unsigned char **, (s + 4));
    unsigned char *b = *OV_PTR(unsigned char **, (s + 8));
    if (a && b) {
        switch (**OV_PTR(signed char **, (*OV_PTR(void **, (a + 20))))) {
        case 63: BossMech_DefeatTwinUpdate(s, a, b); break;
        case 65: BossMech_DefeatHumiliasUpdate(s, a, b); break;
        }
    }
}
