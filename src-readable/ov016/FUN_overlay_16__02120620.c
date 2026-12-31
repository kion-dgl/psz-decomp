// FUN_overlay_16__02120620 - readable. matched: src/ov016/FUN_overlay_16__02120620.c
/* Initialize fast-RAM pools, open a movie file, allocate PCM buffers, and start the periodic frame alarm. */
#define OV_SELF_02120620
#define OV16_THUMB_CALLS_ARM
#include "psz_ov016.h"

int MoviePlayer_Start(unsigned char *player, const void *file_path)
{
    ov_u32 code_avail, data_avail, arena_lo, sample_rate, fps_fixed, pcm_bytes, alarm_period;
    ov_u64 start_tick;

    OV_U32_AT(player, 0) = 0;
    OV_U32_AT(player, 4) = 0;
    OV_U32_AT(player, 8) = 0;
    OV_U32_AT(player, 12) = 0;
    OV_U32_AT(player, 16) = 0;
    OV_U32_AT(player, 20) = 0;
    OV_U32_AT(player, 24) = 0;
    OV_U32_AT(player, 1096) = 0;
    OV_U32_AT(player, 1172) = 0;
    OV_U32_AT(player, 1176) = 0;
    OV_U32_AT(player, 1180) = 0;
    OV_U32_AT(player, 1184) = 0;
    OV_U32_AT(player, 1188) = 0;
    OV_U32_AT(player, 1192) = 0;
    OV_U32_AT(player, 1196) = 0;
    OV_U32_AT(player, 1200) = 0;
    OV_U32_AT(player, 1204) = 0;
    OV_U32_AT(player, 1208) = 0;
    OV_U32_AT(player, 1212) = 0;
    OV_U32_AT(player, 1216) = 0;
    OV_U32_AT(player, 1220) = 0;
    OV_U32_AT(player, 1204) = 6;

    arena_lo = OS_GetMainArenaLo(3);
    code_avail = OS_GetMainArenaHi(3) - arena_lo;
    if (code_avail >= MovieFastMem_GetCodePoolSize())
        code_avail = MovieFastMem_GetCodePoolSize();
    arena_lo = OS_GetMainArenaLo(4);
    data_avail = OS_GetMainArenaHi(4) - arena_lo;
    if (data_avail >= MovieFastMem_GetDataPoolSize())
        data_avail = MovieFastMem_GetDataPoolSize();
    MovieFastMem_SetCodeArena(OS_GetMainArenaLo(3), code_avail);
    MovieFastMem_SetDataArena(OS_GetMainArenaLo(4), data_avail);
    AT1_FS_InitFile(player + 1100);

    if (file_path) {
        if (!FS_OpenFile(player + 1100, file_path))
            return 0;
        OV_VPTR_AT(player, 1096) = MovieDecoder_CreateFromFile(player + 1100, OV_U32_AT(player, 1204));
        if (!OV_VPTR_AT(player, 1096))
            return 0;
        OS_WaitVBlankIntr();
    }

    OV_U32_AT(player, 1196) = MovieDecoder_GetTotalFrames(OV_VPTR_AT(player, 1096));
    OV_U32_AT(player, 1184) = MovieDecoder_GetAudioSamplesPerPkt(OV_VPTR_AT(player, 1096));
    sample_rate = MovieDecoder_GetAudioSampleRate(OV_VPTR_AT(player, 1096));
    fps_fixed = MovieDecoder_GetFpsFixed(OV_VPTR_AT(player, 1096));
    OV_U32_AT(player, 1188) = OV_U32((OV_U64(sample_rate) << 24) / (OV_U64(OV_U32_AT(player, 1184)) * fps_fixed)) + 1;
    OV_U32_AT(player, 12) = OV_U32_AT(player, 1188) * (OV_U32_AT(player, 1204) + 1);
    pcm_bytes = (((OV_U32_AT(player, 12) * OV_U32_AT(player, 1184) << 1) - 1) >> 2) + 1;
    pcm_bytes <<= 2;
    OV_U32_AT(player, 1172) = MovieDecoder_GetAudioChannels(OV_VPTR_AT(player, 1096));

    switch (OV_U32_AT(player, 1172)) {
    case 2:
        OV_VPTR_AT(player, 20) = psz_alloc_array_aligned(pcm_bytes, 16);
        OV_VPTR_AT(player, 24) = psz_alloc_array_aligned(pcm_bytes, 16);
        Mem_FillZeroBytes(OV_VPTR_AT(player, 20), 0, pcm_bytes);
        Mem_FillZeroBytes(OV_VPTR_AT(player, 24), 0, pcm_bytes);
        break;
    case 1:
        OV_VPTR_AT(player, 16) = psz_alloc_array_aligned(pcm_bytes, 16);
        Mem_FillZeroBytes(OV_VPTR_AT(player, 16), 0, pcm_bytes);
        break;
    }

    DC_StoreAll();
    OV_U32_AT(player, 1216) = 0;
    OV_U32_AT(player, 1220) = 0;
    OV_U32_AT(player, 8) = 0;
    OV_U32_AT(player, 0) = 0;
    OV_U32_AT(player, 4) = 0;
    OS_CreateAlarm(player + 28);
    start_tick = OS_GetTick();
    fps_fixed = MovieDecoder_GetFpsFixed(OV_VPTR_AT(player, 1096));
    alarm_period = OV_U32(((0xf4240000000ULL / fps_fixed * 0x82eaULL) >> 6) / 1000);
    OS_SetPeriodicAlarm(player + 28, start_tick + 5, OV_U64(alarm_period), MoviePlayer_FrameAlarmCb, 0);
    return 1;
}
