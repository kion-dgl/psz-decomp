// FUN_overlay_11__02120fdc - readable. matched: src/ov011/FUN_overlay_11__02120fdc.c
/* Dispatch the VRAM transfer callback for a non-null upload request. */
#define OV_SELF_02120FDC
#include "psz_ov011.h"

void CharCreate_AnimExecVramUpload(unsigned int player_unused, CharCreateAnimVramTransfer *req)
{
    if (req->src_ptr)
        g_CharCreate_VramTransferFns[req->kind](req->src_ptr, req->vram_offset, req->size);
}
