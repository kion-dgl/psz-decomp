// FUN_overlay_14__021207ec - readable. matched: src/ov014/FUN_overlay_14__021207ec.c
/* Copy the 8-byte character class and appearance descriptor in byte order. */
#define OV_SELF_021207EC
#include "psz_ov014.h"

void *MainMenu_CharRecCopyAppearance(unsigned char *dst_app, const unsigned char *src_app)
{
    dst_app[0] = src_app[0];
    dst_app[1] = src_app[1];
    dst_app[2] = src_app[2];
    dst_app[3] = src_app[3];
    dst_app[4] = src_app[4];
    dst_app[5] = src_app[5];
    dst_app[6] = src_app[6];
    dst_app[7] = src_app[7];
    return dst_app;
}
