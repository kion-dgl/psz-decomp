// FUN_overlay_16__02120894 - readable. matched: src/ov016/FUN_overlay_16__02120894.c
/* Stop movie audio and frame alarm, free PCM buffers, destroy the decoder, and close the FSFile. */
#define OV_SELF_02120894
#define OV16_THUMB_CALLS_ARM
#include "psz_ov016.h"

void MoviePlayer_Stop(char *player)
{
    if ((OS_GetConsoleType() & 0x40000000u) || (OS_GetConsoleType() & 0x80000000u)) {
        if (OV_U32_AT(player, 1176) == 1)
            MoviePlayer_StopAudio(player);
    }
    OS_CancelAlarm(player + 28);
    if (OV_VPTR_AT(player, 20)) {
        psz_delete_array(OV_VPTR_AT(player, 20));
        OV_VPTR_AT(player, 20) = 0;
    }
    if (OV_VPTR_AT(player, 24)) {
        psz_delete_array(OV_VPTR_AT(player, 24));
        OV_VPTR_AT(player, 24) = 0;
    }
    if (OV_VPTR_AT(player, 16)) {
        psz_delete_array(OV_VPTR_AT(player, 16));
        OV_VPTR_AT(player, 16) = 0;
    }
    if (OV_VPTR_AT(player, 1096))
        MovieDecoder_Destroy(OV_VPTR_AT(player, 1096));
    if (OV16_FILE_IS_OPEN(player)) {
        AT1_FS_CloseFile(player + 1100);
        AT1_FS_InitFile(player + 1100);
    }
}
