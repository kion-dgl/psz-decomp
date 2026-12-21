// FUN_overlay_11__02120ffc - readable. matched: src/ov011/FUN_overlay_11__02120ffc.c
/* Flush DCache and upload a texture or palette buffer to VRAM across VBlank-paced 40KB chunks. */
#define OV_SELF_02120FFC
#define OV011_ARM_DMA_SYNC
#include "psz_ov011.h"

unsigned int CharCreate_AnimSubmitVramDma(void *player, const CharCreateAnimVramReq *input_req)
{
    CharCreateAnimVramReq chunk;
    unsigned int remaining;

    if (!input_req)
        return 0;
    chunk = *input_req;
    DC_StoreRange(chunk.src_addr, chunk.size);
    while ((remaining = chunk.size) > CHARCREATE_ANIM_DMA_CHUNK) {
        chunk.size = CHARCREATE_ANIM_DMA_CHUNK;
        OS_WaitVBlankIntr();
        CharCreate_AnimBeginVramUpload(player, chunk.kind);
        CharCreate_AnimExecVramUpload(player, &chunk);
        CharCreate_AnimEndVramUpload(player, chunk.kind);
        chunk.size = remaining - CHARCREATE_ANIM_DMA_CHUNK;
        chunk.src_addr += CHARCREATE_ANIM_DMA_CHUNK;
        chunk.vram_offset += CHARCREATE_ANIM_DMA_CHUNK;
    }
    OS_WaitVBlankIntr();
    CharCreate_AnimBeginVramUpload(player, chunk.kind);
    CharCreate_AnimExecVramUpload(player, &chunk);
    CharCreate_AnimEndVramUpload(player, chunk.kind);
    return input_req->vram_offset;
}
