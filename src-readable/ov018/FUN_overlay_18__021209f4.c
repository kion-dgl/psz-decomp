// FUN_overlay_18__021209f4 - readable. matched: src/ov018/FUN_overlay_18__021209f4.c
/* Flush data cache and upload a texture or palette buffer to VRAM in VBlank-paced 40 KB chunks. */
#define OV_SELF_021209F4
#include "psz_ov018.h"

unsigned int WirelessMenu_AnimUploadVramChunked(void *player, WirelessMenuVramTransferRec *transfer_rec)
{
    WirelessMenuVramTransferRec chunk;
    unsigned int remaining;
    if (!transfer_rec)
        return 0;
    chunk = *transfer_rec;
    DC_StoreRange(chunk.source, chunk.count);
    while ((remaining = chunk.count) > WIRELESSMENU_VRAM_CHUNK_BYTES) {
        chunk.count = WIRELESSMENU_VRAM_CHUNK_BYTES;
        OS_WaitVBlankIntr();
        WirelessMenu_AnimBeginVramTransfer(player, chunk.kind);
        WirelessMenu_AnimExecVramTransfer(player, &chunk);
        WirelessMenu_AnimEndVramTransfer(player, chunk.kind);
        chunk.count = remaining - WIRELESSMENU_VRAM_CHUNK_BYTES;
        chunk.source += WIRELESSMENU_VRAM_CHUNK_BYTES;
        chunk.destination += WIRELESSMENU_VRAM_CHUNK_BYTES;
    }
    OS_WaitVBlankIntr();
    WirelessMenu_AnimBeginVramTransfer(player, chunk.kind);
    WirelessMenu_AnimExecVramTransfer(player, &chunk);
    WirelessMenu_AnimEndVramTransfer(player, chunk.kind);
    return transfer_rec->destination;
}
