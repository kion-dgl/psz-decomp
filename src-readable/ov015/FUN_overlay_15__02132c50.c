// FUN_overlay_15__02132c50 - readable. matched: src/ov015/FUN_overlay_15__02132c50.c
/* Re-scan peer MAC table for newly ready peers and dispatch scan callback. */
#define OV_SELF_02132C50
#include "psz_ov015_b.h"

void WifiPlayB_CheckScanPeerUpdate(struct WifiPlayB_02132C50_ScanHdr *hdr) {
    int i;
    struct WifiPlayB_02132C50_Cfg *cfg;
    int cnt;
    cfg = g_WifiPlayB_ApScanCtx;

    if (cfg->flag_1b95) {
        if (cfg->cb)
            cfg->cb(cfg->flag_1b95);
        return;
    }

    DC_InvalidateRange(cfg->buf, 0x400);
    i = 0;
    cnt = hdr->count;
    if (cnt <= 0)
        return;
    cfg = g_WifiPlayB_ApScanCtx;
    do {
        unsigned char *ent = hdr->entries[0];
        if (CRT_MemCmp(ent + 12, g_WifiPlayB_ScanServiceMagic, 8) == 0 && (ent[0x15] & 1)) {
            int j;
            for (j = 0; j < 16; j++) {
                if (CRT_MemCmp(ent + 4, cfg->peers[j].mac, 6) == 0) {
                    if (cfg->peers[j].flag == 0) {
                        if (cfg->cb) {
                            cfg->cb(1);
                            return;
                        }
                        cfg->flag_1b95 = 1;
                        return;
                    }
                    break;
                }
            }
        }
        hdr = (struct WifiPlayB_02132C50_ScanHdr *)(OV_CPTR(hdr) + 4);
        i++;
    } while (i < cnt);
}
