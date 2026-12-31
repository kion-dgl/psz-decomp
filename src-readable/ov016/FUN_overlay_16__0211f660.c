// FUN_overlay_16__0211f660 - readable. matched: src/ov016/FUN_overlay_16__0211f660.c
/* Start a 512-byte sector-aligned async FSFile read, advance stream position, and return lead-in offset. */
#define OV_SELF_0211F660
#include "psz_ov016.h"

unsigned int MovieStream_ReadAsyncAligned(char *stream, void *dest, unsigned int size)
{
    unsigned int cur_pos = OV_U32_AT(stream, 8);
    unsigned int sector_pos = cur_pos & ~511u;
    unsigned int lead_in = cur_pos - sector_pos;
    unsigned int read_bytes = size + lead_in;
    if (read_bytes & 511)
        read_bytes = (read_bytes & ~511u) + 512;
    FbFs_SeekFile(OV_VPTR_AT(stream, 12), OV_INT(sector_pos), 0);
    if (FS_ReadFileAsync(OV_VPTR_AT(stream, 12), dest, OV_INT(read_bytes)) == -1)
        return 0;
    OV_U32_AT(stream, 8) += size;
    stream[16] = 1;
    return lead_in;
}
