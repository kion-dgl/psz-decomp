// FUN_overlay_16__02120ae0 - readable. matched: src/ov016/FUN_overlay_16__02120ae0.c
/* Map a case-insensitive credits command tag character (N/C/W/S/E) to its alignment/control code. */
#define OV_SELF_02120AE0
#include "psz_ov016.h"

#ifdef __cplusplus
extern "C" {
#endif

int MovieCredits_ParseAlignTag(int tag_char)
{
    int out_of_range = 1;
    if (tag_char >= 0 && tag_char < 128)
        out_of_range = 0;
    if (!out_of_range)
        tag_char = g_MoviePlayer_ToUpperTable[tag_char];
    switch (OV_S8(tag_char)) {
    case 78:
        return 1;
    case 87:
        return 3;
    case 83:
        return 4;
    case 67:
        return 2;
    case 69:
        return 5;
    default:
        return 0;
    }
}

#ifdef __cplusplus
}
#endif
