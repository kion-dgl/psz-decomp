// FUN_overlay_16__02120978 - readable. matched: src/ov016/FUN_overlay_16__02120978.c
/* Flush PCM buffers and start mono or stereo NitroSND PCM playback synchronized with an SND alarm. */
#define OV_SELF_02120978
#define OV16_THUMB_CALLS_ARM
#include "psz_ov016.h"

void MoviePlayer_StartAudio(unsigned char *player, unsigned int sample_rate, unsigned int samples_per_pkt)
{
    unsigned int snd_timer = 0xffb0ffu / sample_rate;
    unsigned int alarm_period = (samples_per_pkt >> 6) * (snd_timer << 1);
    switch (OV_S32_AT(player, 1172)) {
    case 2:
        DC_StoreRange(OV_VPTR_AT(player, 20), (OV_U32_AT(player, 12) * samples_per_pkt) << 1);
        DC_StoreRange(OV_VPTR_AT(player, 24), (OV_U32_AT(player, 12) * samples_per_pkt) << 1);
        SND_SetChannelVolume(3, 0);
        SND_SetupChannelPcm(0, 1, OV_VPTR_AT(player, 20), 1, 0, (OV_U32_AT(player, 12) * samples_per_pkt) >> 1, 127, 0, snd_timer, 0);
        SND_SetupChannelPcm(1, 1, OV_VPTR_AT(player, 24), 1, 0, (OV_U32_AT(player, 12) * samples_per_pkt) >> 1, 127, 0, snd_timer, 127);
        SND_SetupAlarm(0, alarm_period, alarm_period, MoviePlayer_AudioAlarmCb, 0);
        SND_SetupChannelNoise(3, 0, 1, 0);
        SND_FlushCommand(1);
        break;
    case 1:
        DC_StoreRange(OV_VPTR_AT(player, 16), (OV_U32_AT(player, 12) * samples_per_pkt) << 1);
        SND_SetChannelVolume(1, 0);
        SND_SetupChannelPcm(0, 1, OV_VPTR_AT(player, 16), 1, 0, (OV_U32_AT(player, 12) * samples_per_pkt) >> 1, 127, 0, snd_timer, 64);
        SND_SetupAlarm(0, alarm_period, alarm_period, MoviePlayer_AudioAlarmCb, 0);
        SND_SetupChannelNoise(1, 0, 1, 0);
        SND_FlushCommand(1);
        break;
    }
}
