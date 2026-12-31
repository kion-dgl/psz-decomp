// FUN_overlay_17__0211f9a0 - readable. matched: src/ov017/FUN_overlay_17__0211f9a0.c
/* Flush data cache and upload a texture/palette buffer to VRAM across VBlanks in 40 KiB chunks. */
#define OV_SELF_0211F9A0
#include "psz_ov017.h"

unsigned int StorySprite_UploadVramChunked(void *sprite, StoryVramTransfer *xfer_desc)
{
    StoryVramTransfer chunk;
    unsigned int bytes_left;

    if (!xfer_desc)
        return 0;
    chunk = *xfer_desc;
    DC_StoreRange(chunk.source, chunk.count);
    while ((bytes_left = chunk.count) > 0xa000) {
        chunk.count = 0xa000;
        OS_WaitVBlankIntr();
        StorySprite_BeginVramTransfer(sprite, chunk.kind);
        StorySprite_DispatchVramLoad(sprite, &chunk);
        StorySprite_EndVramTransfer(sprite, chunk.kind);
        chunk.count = bytes_left - 0xa000;
        chunk.source += 0xa000;
        chunk.destination += 0xa000;
    }
    OS_WaitVBlankIntr();
    StorySprite_BeginVramTransfer(sprite, chunk.kind);
    StorySprite_DispatchVramLoad(sprite, &chunk);
    StorySprite_EndVramTransfer(sprite, chunk.kind);
    return xfer_desc->destination;
}
