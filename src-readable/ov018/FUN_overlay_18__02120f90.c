// FUN_overlay_18__02120f90 - readable. matched: src/ov018/FUN_overlay_18__02120f90.c
/* Look up a printable glyph code from a character table for key codes 0..49. */
#define OV_SELF_02120F90
#include "psz_ov018.h"

unsigned int WirelessMenu_KbCharTableGetGlyph(void *char_tbl, unsigned int key_code)
{
    if (key_code <= 49)
        return WirelessMenu_KbCharTableGet(char_tbl, key_code);
    return 0;
}
