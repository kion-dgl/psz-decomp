// FUN_overlay_10__0211ec8c - readable. matched: src/ov010/FUN_overlay_10__0211ec8c.c
/* Reset keyboard action/finish state and optionally clear the text buffer and canvas. */
#define OV_SELF_0211EC8C
#include "psz_ov010.h"

void WifiMenu_Kb_ResetInput(int *kb, int clearBuffer)
{
    int isWide = 0;
    int idx;

    kb[41] = 0;
    kb[42] = 0;
    if (clearBuffer) {
        OV_S16_AT(kb, 162) = 0;
        OV_S16_AT(kb, 160) = 0;
        if (OV_U32(kb[0]) <= 3 && (11 & (1 << kb[0])))
            isWide = 1;
        if (!isWide) {
            if (kb[35]) {
                for (idx = 0; idx < kb[36]; idx++)
                    OV_PTR(char *, kb[35])[idx] = 0;
            }
        } else {
            if (kb[34]) {
                for (idx = 0; idx < kb[36]; idx++)
                    OV_PTR(short *, kb[34])[idx] = 0;
            }
        }
        TextBoxCanvas_ClearSurface(kb + 44, 0);
    }
}
