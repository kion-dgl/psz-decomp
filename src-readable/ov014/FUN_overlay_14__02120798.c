// FUN_overlay_14__02120798 - readable. matched: src/ov014/FUN_overlay_14__02120798.c
/* Copy the 36-byte character identity block (two 16-byte tagged names plus 4 flag bytes). */
#define OV_SELF_02120798
#include "psz_ov014.h"

void *MainMenu_CharRecCopyIdentity(signed char *dst_id, const signed char *src_id)
{
    OV_PTR_AT(MainMenuTaggedName, dst_id, 0) = OV_PTR_AT(const MainMenuTaggedName, src_id, 0);
    OV_PTR_AT(MainMenuTaggedName, dst_id, 16) = OV_PTR_AT(const MainMenuTaggedName, src_id, 16);
    dst_id[32] = src_id[32];
    dst_id[33] = src_id[33];
    dst_id[34] = src_id[34];
    dst_id[35] = src_id[35];
    return dst_id;
}
