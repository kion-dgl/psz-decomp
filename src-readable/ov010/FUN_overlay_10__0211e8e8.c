// FUN_overlay_10__0211e8e8 - readable. matched: src/ov010/FUN_overlay_10__0211e8e8.c
/* Look up a wide character in a keyboard character map with signed bounds checking. */
#define OV_SELF_0211E8E8
#include "psz_ov010.h"

unsigned int WifiMenu_KbCharMap_GetAt(WifiMenuKbCharMap *charMap, int charIdx)
{
    unsigned short *chars = charMap->chars;

    if (chars && charIdx >= 0 && charIdx < charMap->count)
        return chars[charIdx];
    return 0;
}
