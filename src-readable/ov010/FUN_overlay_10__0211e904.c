// FUN_overlay_10__0211e904 - readable. matched: src/ov010/FUN_overlay_10__0211e904.c
/* Resolve a standard character-key index (0..49) through a keyboard character map. */
#define OV_SELF_0211E904
#include "psz_ov010.h"

unsigned int WifiMenu_KbCharMap_GetKeyChar(void *charMap, unsigned int keyIdx)
{
    if (keyIdx <= 49)
        return WifiMenu_KbCharMap_GetAt(charMap, keyIdx);
    return 0;
}
