// FUN_overlay_15__02132b54 - readable. matched: src/ov015/FUN_overlay_15__02132b54.c
/* Inspect scanned WM beacon entries, track peer MACs, and notify on ready peer. */
#define OV_SELF_02132B54
#include "psz_ov015_b.h"

void WifiPlayB_ProcessScanBeacons(struct WifiPlayB_02132B54_ScanHdr *hdr) {
    int i, j;
    for (i = 0; i < hdr->count; i++) {
        unsigned char *ent = hdr->entries[i];
        DC_InvalidateRange(ent, 0xc0);
        if (CRT_MemCmp(ent + 12, g_WifiPlayB_ScanServiceMagic, 8) == 0) {
            struct WifiPlayB_02132B54_Cfg *cfg;
            j = 0;
            cfg = g_WifiPlayB_ApScanCtx;
            for (; j < 16; j++) {
                if (CRT_MemCmp(ent + 4, cfg->slots[j].mac, 6) == 0) {
                    if (cfg->slots[j].flag == 0 && (ent[0x15] & 1)) {
                        if (cfg->cb)
                            cfg->cb(1);
                        return;
                    }
                    goto next_entry; /* note: outer-loop continue avoids cmp+branch */
                }
            }
            for (j = 0; j < 16; j++) {
                if (CRT_MemCmp(cfg->slots[j].mac, g_WifiPlayB_ZeroMacAddr, 6) == 0) {
                    AT1_MI_CpuCopy8(ent + 4, cfg->slots[j].mac, 6);
                    g_WifiPlayB_ApScanCtx->slots[j].flag = OV_BOOL_TEST(ent[0x15] & 1);
                    break;
                }
            }
        }
next_entry: /* note: outer-loop continue target */
        continue;
    }
}
