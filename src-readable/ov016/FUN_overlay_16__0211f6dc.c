// FUN_overlay_16__0211f6dc - readable. matched: src/ov016/FUN_overlay_16__0211f6dc.c
/* Wait for any pending asynchronous FSFile read on this stream and clear the pending flag. */
#define OV_SELF_0211F6DC
#include "psz_ov016.h"

void MovieStream_SyncAsync(char *stream)
{
    if (OV_U8(stream[16]) == 1)
        FS_WaitAsync(OV_VPTR_AT(stream, 12));
    stream[16] = 0;
}
