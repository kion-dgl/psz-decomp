// FUN_overlay_15__0213553c - readable. matched: src/ov015/FUN_overlay_15__0213553c.c
/* Read an FS file, automatically LZ-decompressing files with compressed suffix. */
#define OV_SELF_0213553C
#include "psz_ov015_b.h"

void *WifiPlayB_LoadAssetFile(const char *path, unsigned int *size_out, int alignment) {
    unsigned int file[18];
    void *data, *decoded;
    unsigned int size;
    int load_alignment;
    WifiPlayB_RingQueuePop(*OV015B_VPPTR((g_WifiPlayB_AssetLoaderCtx + 132)));
    AT1_FS_InitFile(file);
    if (!FS_OpenFile(file, path)) OS_Terminate();
    size = file[10] - file[9];
    if (size_out) *size_out = size;
    if (WifiPlayB_HasFileSuffix(path, g_WifiPlayB_CompressedSuffix, 2)) load_alignment = -4;
    else load_alignment = alignment;
    data = WifiPlayB_HeapCalloc(size, load_alignment);
    AT1_FS_ReadFile(file, data, size);
    AT1_FS_CloseFile(file);
    if (load_alignment > 0) return data;
    size = *OV_U32PTR(data) >> 8;
    if (size_out) *size_out = size;
    decoded = WifiPlayB_HeapCalloc(size, alignment);
    MI_UncompressLZ8(data, decoded);
    WifiPlayB_HeapFreeSlot(&data);
    return decoded;
}
