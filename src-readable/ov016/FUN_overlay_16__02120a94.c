// FUN_overlay_16__02120a94 - readable. matched: src/ov016/FUN_overlay_16__02120a94.c
/* Stop active mono or stereo NitroSND movie channels and timers and flush sound commands. */
#define OV_SELF_02120A94
#define OV16_THUMB_CALLS_ARM
#include "psz_ov016.h"

void MoviePlayer_StopAudio(char *player)
{
    switch (OV_U32_AT(player, 1172)) {
    case 2:
        SND_StopTimer(3, 0, 1, 0);
        SND_SetChannelTimer(3, 0);
        SND_FlushCommand(1);
        break;
    case 1:
        SND_StopTimer(1, 0, 1, 0);
        SND_SetChannelTimer(1, 0);
        SND_FlushCommand(1);
        break;
    }
}
