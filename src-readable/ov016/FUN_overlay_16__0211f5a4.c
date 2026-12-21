// FUN_overlay_16__0211f5a4 - readable. matched: src/ov016/FUN_overlay_16__0211f5a4.c
/* Wait for any pending async read, seek the backing FSFile to position, and update cached offset. */
#define OV_SELF_0211F5A4
#include "psz_ov016.h"

int MovieStream_Seek(char *stream, int position)
{
    if (OV_U8(stream[16]) == 1) {
        FS_WaitAsync(OV_VPTR_AT(stream, 12));
        stream[16] = 0;
    }
    if (!FbFs_SeekFile(OV_VPTR_AT(stream, 12), position, 0))
        return 0;
    OV_S32_AT(stream, 8) = position;
    return 1;
}
