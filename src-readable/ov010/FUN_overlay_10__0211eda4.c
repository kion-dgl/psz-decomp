// FUN_overlay_10__0211eda4 - readable. matched: src/ov010/FUN_overlay_10__0211eda4.c
/* Copy non-empty wide text from the software keyboard and zero-pad the remaining capacity. */
#define OV_SELF_0211EDA4
#include "psz_ov010.h"

int WifiMenu_Kb_CopyWideText(int *kb, unsigned short *outBuf, int capacity)
{
    int copyIdx, padIdx;
    int isWide = 0;

    if (OV_U32(kb[0]) <= 3 && (11 & (1u << kb[0])))
        isWide = 1;
    if (!isWide)
        return -1;
    if (!WifiMenu_Kb_HasNonSpaceText(kb))
        return -1;
    if (outBuf && OV_PTR_AT(unsigned short *, kb, 136)) {
        for (copyIdx = 0; copyIdx < capacity && copyIdx < kb[36] &&
             OV_PTR_AT(unsigned short *, kb, 136)[copyIdx]; copyIdx++)
            outBuf[copyIdx] = OV_PTR_AT(unsigned short *, kb, 136)[copyIdx];
        for (padIdx = copyIdx; padIdx < capacity; padIdx++)
            outBuf[padIdx] = 0;
        return copyIdx;
    }
    return -1;
}
