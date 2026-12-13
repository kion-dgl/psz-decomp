// FUN_overlay_15__02135ee8 - readable. matched: src/ov015/FUN_overlay_15__02135ee8.c
/* Allocate an OBJ VRAM char canvas, clear it, and bind font metrics. */
#define OV_SELF_02135EE8
#include "psz_ov015_b.h"

void *WifiPlayB_CreateObjTextCanvas(int screen, unsigned char width, unsigned char height, unsigned char forward, unsigned int *size, int font) {
    int start;
    WifiPlayB_02135EE8_Self *self;
    unsigned char *base;
    unsigned char *fnt;
    self = WifiPlayB_RingQueuePop(*OV015B_VPPTR((g_WifiPlayB_TextCanvasMgr + 1648)));
    self->tile_w = width;
    self->tile_h = height;
    self->vram_node = WifiPlayB_AllocObjVramBlock(screen, width * height, forward, &start);
    self->base_tile = start;
    *size = NNS_G2dCharCanvasCalcRequiredOBJ1D(width, height);
    base = OV_U8PTR((screen == 1 ? 0x06600000 : 0x06400000));
    base += start << 7;
    NNS_G2dCharCanvasInitForOBJ1D(self, base, width, height, 4);
    self->vtbl->fn(self, 0);
    fnt = g_WifiPlayB_TextCanvasMgr + font * 8;
    self->canvas_self = self;
    self->font_ptr = fnt;
    self->char_space = 1;
    self->line_space = 1;
    return self;
}
