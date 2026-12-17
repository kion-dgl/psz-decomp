// FUN_overlay_16__0211f5f0 - readable. matched: src/ov016/FUN_overlay_16__0211f5f0.c
/* Sync any pending async read, synchronously read bytes from the backing FSFile, and advance offset. */
#define OV_SELF_0211F5F0
#include "psz_ov016.h"

int MovieStream_ReadSync(char *stream, void *dest, unsigned int size)
{
    if (OV_U8(stream[16]) == 1) {
        FS_WaitAsync(OV_VPTR_AT(stream, 12));
        FbFs_SeekFile(OV_VPTR_AT(stream, 12), OV_S32_AT(stream, 8), 0);
        stream[16] = 0;
    }
    if (AT1_FS_ReadFile(OV_VPTR_AT(stream, 12), dest, OV_INT(size)) == -1)
        return 0;
    OV_U32_AT(stream, 8) += size;
    return 1;
}
