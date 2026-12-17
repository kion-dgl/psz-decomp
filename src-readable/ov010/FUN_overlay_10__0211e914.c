// FUN_overlay_10__0211e914 - readable. matched: src/ov010/FUN_overlay_10__0211e914.c
/* Search a keyboard character map for a target wide character, returning its index or -1. */
#define OV_SELF_0211E914
#include "psz_ov010.h"

#ifdef __cplusplus
extern "C" {
#endif
int WifiMenu_KbCharMap_FindChar(WifiMenuKbCharMap *charMap, unsigned short targetChar)
{
    int foundIdx = -1;

    if (charMap->chars) {
        for (int idx = 0; idx < charMap->count; idx++) {
            if (charMap->chars[idx] == targetChar) {
                foundIdx = idx;
                break;
            }
        }
    }
    return foundIdx;
}
#ifdef __cplusplus
}
#endif
