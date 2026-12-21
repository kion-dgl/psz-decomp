// FUN_overlay_15__02131fbc - readable. matched: src/ov015/FUN_overlay_15__02131fbc.c
/* Update validity bitmask and CRC16 checksums, then write modified NVRAM blocks. */
#define OV_SELF_02131FBC
#include "psz_ov015_b.h"

void WifiPlayB_FlushNvramSlot(int idx)
{
    void *buf;
    int flags[4];
    int i;
    int st = g_WifiPlayB_NvramCtx->slots[idx].st;
    int mask = 1 << idx;
    int has_bit = 0;

    AT1_MI_CpuFill8(flags, 0, 16);
    flags[idx] = 1;

    if (idx <= 2) {
        WifiPlayB_02131FBC_SaveData *p = g_WifiPlayB_NvramCtx;
        if (p->slots[0].flag_ef & mask)
            has_bit = 1;
        if (st == 0xff && has_bit) {
            p->slots[0].flag_ef &= ~mask;
            g_WifiPlayB_NvramCtx->slots[1].flag_ef &= ~mask;
            flags[1] = 1;
            flags[0] = 1;
        } else if (st != 0xff && has_bit == 0) {
            p->slots[0].flag_ef |= mask;
            g_WifiPlayB_NvramCtx->slots[1].flag_ef |= mask;
            flags[1] = 1;
            flags[0] = 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (flags[i]) {
            g_WifiPlayB_NvramCtx->slots[i].crc =
                MATH_CalcCRC16(g_WifiPlayB_NvramCtx->crc_table, &g_WifiPlayB_NvramCtx->slots[i], 0xfe);
        }
    }

    buf = WifiPlayB_HeapCalloc(0x100, 0x20);
    DwcNvram_WriteModifiedBlocks(g_WifiPlayB_NvramCtx, flags, buf);
    WifiPlayB_HeapFreeSlot(&buf);
}
