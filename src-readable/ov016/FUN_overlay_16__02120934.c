// FUN_overlay_16__02120934 - readable. matched: src/ov016/FUN_overlay_16__02120934.c
/* Wait for the periodic frame tick, optionally sync VBlank for silent movies, and blit to LCDC VRAM. */
#define OV_SELF_02120934
#define OV16_CONVERT_FRAME_4ARGS
#include "psz_ov016.h"

void MoviePlayer_PresentFrame(char *player, void *decoder)
{
    int filter_mode;
    while (OV16_VS32_AT(player, 1212) != 1) {}
    filter_mode = 0;
    OV_S32_AT(player, 1212) = 0;
    if (OV_S32_AT(player, 1172) == 0) {
        OS_WaitVBlankIntr();
        if (OV_S32_AT(player, 1192) > 10)
            filter_mode = 1;
    }
    MovieDecoder_ConvertVideoFrame(decoder, OV16_LCDC_VRAM_BASE, OV16_LCDC_VRAM_STRIDE, filter_mode);
}
