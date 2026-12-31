// FUN_overlay_15__02133644 - readable. matched: src/ov015/FUN_overlay_15__02133644.c
/* Open multiboot ROM/file, read segment into buffer, and call MB_RegisterFile. */
#define OV_SELF_02133644
#include "psz_ov015_b.h"

int WifiPlayB_MbLoadAndRegisterFile(const void **input_arg) {
    unsigned char file[0x48];
    void *fp;
    int registered = 0;

    if (*input_arg == 0)
        fp = 0;
    else {
        AT1_FS_InitFile(file);
        if (!FS_OpenFile(file, *input_arg))
            return 0;
        fp = file;
    }
    if (MB_GetSegmentLength(fp)) {
        *OV015B_VPPTR((g_WifiPlayB_MbParentCtx + 110916)) = g_WifiPlayB_MbParentCtx + 44;
        if (*OV015B_VPPTR((g_WifiPlayB_MbParentCtx + 110916))) {
            if (MB_ReadSegment(fp, *OV015B_VPPTR((g_WifiPlayB_MbParentCtx + 110916)), 0x10000)) {
                if (MB_RegisterFile(input_arg, *OV015B_VPPTR((g_WifiPlayB_MbParentCtx + 110916))))
                    registered = 1;
            }
        }
    }
    if (fp == file)
        AT1_FS_CloseFile(file);
    return registered;
}
