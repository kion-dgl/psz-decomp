/* Readable-layer structs, constants, and symbol bridges for overlay ov016
 * (MoviePlayer — Mobiclip MODS N2/N3 FMV decoder, audio/timer sync, and credits scroller).
 */
#ifndef PSZ_OV016_H
#define PSZ_OV016_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef volatile ov_u64 Ov16Vu64;

/* ---- Established ARM9 symbol bridges (proven by exact address) ---- */
#define AT1_CardNotifyInit          FUN_02000b9c
#define Mem_FillZeroBytes           FUN_02001540
#define G10_StrLen                  FUN_02003c70
#define MSL_AsciiToDouble           FUN_02005340
#define crt_register_atexit         FUN_0200c594
#define FbMem_ZeroBytes             FUN_0200c938
#define FaApp_GetTotalTicks         FUN_0200d058
#define AT1_FS_InitFile             FUN_02059cd4
#define FS_OpenFile                 FUN_02059fb4
#define AT1_FS_CloseFile            FUN_02059ffc
#define FS_WaitAsync                FUN_0205a038
#define FS_ReadFileAsync            FUN_0205a140
#define AT1_FS_ReadFile             FUN_0205a150
#define FbFs_SeekFile               FUN_0205a160
#define AT1_MI_CpuFillFast          FUN_0206557c
#define MI_CpuCopyFast              FUN_020655d8
#define AT1_MI_CpuFill8             FUN_020656b8
#define OS_GetConsoleType           FUN_02066ef4
#define DC_StoreAll                 FUN_02067374
#define DC_StoreRange               FUN_020673f0
#define OS_GetMainArenaHi           FUN_0206763c
#define OS_GetMainArenaLo           FUN_02067650
#define OS_GetTick                  FUN_02067e0c
#define OS_CreateAlarm              FUN_02067fd8
#define OS_SetPeriodicAlarm         FUN_02068180
#define OS_CancelAlarm              FUN_020681f0
#define OS_WaitVBlankIntr           FUN_02068450
#define SND_SetupChannelNoise       FUN_02069650
#define SND_StopTimer               FUN_02069678
#define SND_SetupAlarm              FUN_020696dc
#define SND_SetChannelVolume        FUN_0206971c
#define SND_SetChannelTimer         FUN_0206973c
#define SND_SetupChannelPcm         FUN_020697a4
#define SND_FlushCommand            FUN_02069c30
#define QuestTransition_Commit      FUN_02079308
#define MsgMgr_LoadBank             FUN_0208ef48
#define ResourceTable_LookupEntry   FUN_0208efa8
#define MsgMgr_UnloadBank           FUN_0208efd4
#define Gp2_MsgMgrGetInstance       FUN_0208f068
#define psz_new                     FUN_020ba894
#define psz_delete                  FUN_020ba8ac
#define psz_alloc_array_aligned     FUN_020ba8bc
#define psz_delete_array            FUN_020ba8c4
#define Pad_IsRepeatPressed         FUN_020bbf6c
#define ScreenFade_Start            FUN_020c2d94
#define ScreenFade_IsChannelIdle    FUN_020c2e14
#define G8Sprite_Draw2D             FUN_020c324c
#define PaletteFade_Ctor            FUN_020c3564
#define PaletteFade_UploadBlackPltt FUN_020c35ac
#define TextCanvas_InitFromDesc     FUN_020c35d4
#define TextLayer_DrawControlStr    FUN_020c3788
#define TextBoxCanvas_ClearSurface  FUN_020c38f0

#define g_MoviePlayer_MobiclipTag   DAT_02000c6c
#define g_MoviePlayer_ToUpperTable  DAT_020eb9d8
#define g_MoviePlayer_CtypeTable    data_020eba58

/* ---- ov016 Mobiclip decoder & stream bridges ---- */
#define MovieDecoder_OpenWithNotify          FUN_overlay_16__0211e640
#define MovieDecoder_CreateFromFile          FUN_overlay_16__0211e670
#define MovieDecoder_Destroy                 FUN_overlay_16__0211e758
#define MovieDecoder_GetAudioSampleRate      FUN_overlay_16__0211e778
#define MovieDecoder_GetAudioChannels        FUN_overlay_16__0211e790
#define MovieDecoder_GetFpsFixed             FUN_overlay_16__0211e7a8
#define MovieDecoder_GetTotalFrames          FUN_overlay_16__0211e7c0
#define MovieDecoder_GetAudioSamplesPerPkt   FUN_overlay_16__0211e7d8
#define MovieDecoder_BeginFrame              FUN_overlay_16__0211e7f0
#define MovieDecoder_DecodeVideoFrame        FUN_overlay_16__0211e814
#define MovieDecoder_ConvertVideoFrame       FUN_overlay_16__0211e838
#define MovieDecoder_SkipVideoFrame          FUN_overlay_16__0211e85c
#define MovieDecoder_GetPendingAudioPackets  FUN_overlay_16__0211e880
#define MovieDecoder_DecodeAudioPacket       FUN_overlay_16__0211e898
#define MovieDecoder_DeleteSelf              FUN_overlay_16__0211e8c0
#define MovieDecoder_Alloc                   FUN_overlay_16__0211e8d4
#define MovieDecoder_Free                    FUN_overlay_16__0211e8e0
#define MovieDecoder_Ctor                    FUN_overlay_16__0211e8ec
#define MovieDecoder_Dtor                    FUN_overlay_16__0211e91c
#define MovieDecoder_InitFromStream          FUN_overlay_16__0211e930
#define MovieDecoder_Cleanup                 FUN_overlay_16__0211eed4
#define MovieDecoder_GetSampleRateField      FUN_overlay_16__0211f03c
#define MovieDecoder_GetChannelCountField    FUN_overlay_16__0211f044
#define MovieDecoder_GetFpsField             FUN_overlay_16__0211f04c
#define MovieDecoder_GetFrameCountField      FUN_overlay_16__0211f054
#define MovieDecoder_GetAudioFrameSamples    FUN_overlay_16__0211f05c
#define MovieDecoder_AdvancePacket           FUN_overlay_16__0211f080
#define MovieDecoder_DecodeFrame             FUN_overlay_16__0211f1b8
#define MovieDecoder_BlitFrame               FUN_overlay_16__0211f288
#define MovieDecoder_DropFrame               FUN_overlay_16__0211f40c
#define MovieDecoder_GetActiveAudioPackets   FUN_overlay_16__0211f44c
#define MovieDecoder_DecodeAudioChunk        FUN_overlay_16__0211f45c
#define MovieStream_Alloc                    FUN_overlay_16__0211f554
#define MovieStream_Free                     FUN_overlay_16__0211f560
#define MovieStream_AttachFile               FUN_overlay_16__0211f56c
#define MovieStream_Seek                     FUN_overlay_16__0211f5a4
#define MovieStream_ReadSync                 FUN_overlay_16__0211f5f0
#define MovieStream_ReadAsyncAligned         FUN_overlay_16__0211f660
#define MovieStream_SyncAsync                FUN_overlay_16__0211f6dc
#define MovieStream_Finish                   FUN_overlay_16__0211f704
#define MovieDecoder_YuvToRgb555             FUN_overlay_16__0211f71c
#define MovieFastMem_GetCodePoolSize         FUN_overlay_16__0211fcdc
#define MovieFastMem_GetDataPoolSize         FUN_overlay_16__0211fce8
#define MovieFastMem_SetCodeArena            FUN_overlay_16__0211fcf0
#define MovieFastMem_SetDataArena            FUN_overlay_16__0211fd10
#define MovieFastMem_AcquireDecoderCode      FUN_overlay_16__0211fd38
#define MovieFastMem_AcquireCodecLut         FUN_overlay_16__0211fdb4
#define MovieFastMem_AcquireYuvLut           FUN_overlay_16__0211fe24
#define MovieFastMem_AcquireFilterLut        FUN_overlay_16__0211fe94

/* ---- ov016 MoviePlayer scene, sync, & credits bridges ---- */
#define MovieScene_Update                    FUN_overlay_16__02120000
#define MovieCredits_Ctor                    FUN_overlay_16__021200d4
#define MovieCredits_Init                    FUN_overlay_16__021200f8
#define MovieCredits_Shutdown                FUN_overlay_16__02120184
#define MovieCredits_Update                  FUN_overlay_16__021201b8
#define MovieSceneState_Ctor                 FUN_overlay_16__02120284
#define MovieCredits_Dtor                    FUN_overlay_16__02120290
#define MoviePlayer_FrameAlarmCb             FUN_overlay_16__021202c0
#define MoviePlayer_AudioAlarmCb             FUN_overlay_16__021202d8
#define MoviePlayer_AllocAligned             FUN_overlay_16__021202f8
#define MoviePlayer_FreeAligned              FUN_overlay_16__02120304
#define MoviePlayer_GetInstance              FUN_overlay_16__0212030c
#define MoviePlayer_Ctor                     FUN_overlay_16__02120388
#define MoviePlayer_Tick                     FUN_overlay_16__02120404
#define MoviePlayer_Start                    FUN_overlay_16__02120620
#define MoviePlayer_IsPlaying                FUN_overlay_16__0212087c
#define MoviePlayer_Stop                     FUN_overlay_16__02120894
#define MoviePlayer_PresentFrame             FUN_overlay_16__02120934
#define MoviePlayer_StartAudio               FUN_overlay_16__02120978
#define MoviePlayer_StopAudio                FUN_overlay_16__02120a94
#define MovieCredits_ParseAlignTag           FUN_overlay_16__02120ae0
#define MovieCreditsScript_Ctor              FUN_overlay_16__02120b38
#define MovieCreditsScript_Dtor              FUN_overlay_16__02120b48
#define MovieCreditsScript_Reset             FUN_overlay_16__02120b4c
#define MovieCreditsScript_Step              FUN_overlay_16__02120b5c
#define MovieCredits_DrawLine                FUN_overlay_16__02120cd8
#define MovieAudio_DecodeCodec1              FUN_overlay_16__02120d1c
#define MovieAudio_DecodeCodec2              FUN_overlay_16__021216dc
#define MovieDecoder_ApplyDeblockFilter      FUN_overlay_16__0212d224
#define MovieScene_StaticInit                FUN_overlay_16__0212de98
#define MoviePlayer_StaticInit               FUN_overlay_16__0212dec4

/* ---- ov016 global data bridges ---- */
#define g_MovieCredits_DtorThumb             DAT_overlay_16__02120291
#define g_MoviePlayer_DtorThumb              DAT_overlay_16__02120401
#define g_MovieDecoder_CodecTableA           DAT_overlay_16__02122a88
#define g_MovieDecoder_CodecLutSrc           DAT_overlay_16__02124b88
#define g_MovieDecoder_CodeSrc               DAT_overlay_16__02126c88
#define g_MovieDecoder_FilterLutSrc          DAT_overlay_16__0212d770
#define g_MovieDecoder_YuvLutSrc             DAT_overlay_16__0212d8f0
#define g_MovieCredits_MsgBankPath           DAT_overlay_16__0212dbf0
#define g_MovieCredits_TextBoxCfg            DAT_overlay_16__0212dbfc
#define g_MovieCredits_AlignXTable           DAT_overlay_16__0212de80
#define g_MovieStream_BaseVtable             DAT_overlay_16__0212df08
#define g_MovieStream_FileVtable             DAT_overlay_16__0212df2c
#define g_MovieFastMem_Pool                  DAT_overlay_16__0212dfa0
#define g_MovieScene_State                   DAT_overlay_16__0212dfc4
#define g_MovieCredits_AtExitNode            DAT_overlay_16__0212dfd0
#define g_MovieCredits_Instance              DAT_overlay_16__0212dfdc
#define g_MoviePlayer_AtExitNode             DAT_overlay_16__0212e00c
#define g_MoviePlayer_Instance               DAT_overlay_16__0212e018

/* ---- Constants & codegen-neutral helpers ---- */
#define OV16_FAST_CODE_SIZE                  26012u
#define OV16_FAST_DATA_SIZE                  9600u
#define OV16_CODEC_LUT_SIZE                  0x2100u
#define OV16_YUV_LUT_SIZE                    768u
#define OV16_FILTER_LUT_SIZE                 384u
#define OV16_AUDIO_CH_STRIDE                 5368u
#define OV16_LCDC_VRAM_BASE                  0x06800000
#define OV16_LCDC_VRAM_STRIDE                0x100

#define OV16_IS_DIGIT(ch) \
    (((ch) < 0 || (ch) >= 0x80) ? 0 : (g_MoviePlayer_CtypeTable[(ch)] & 8))

#define OV16_VU64_AT(ptr, off)               (*(Ov16Vu64 *)((char *)(ptr) + (off)))
#define OV16_VS32_AT(ptr, off)               (*(OvVs32 *)((char *)(ptr) + (off)))
#define OV16_DEREF_U32_PTR_AT(ptr, off)      (**(unsigned int **)((char *)(ptr) + (off)))
#define OV16_DEREF_U16_PTR(ptr)              (**(unsigned short **)(ptr))
#define OV16_U32_SLOT(base_u32, idx)         (((unsigned int *)(base_u32))[(idx)])
#define OV16_VCALL_SLOT1_RET(obj)            (((void *(*)(void *))(*(unsigned int **)(obj))[1])(obj))

enum Ov16FlagState {
    OV16_FLAG_CLEAR = 0,
    OV16_FLAG_SET   = 1
};

#define OV16_FILE_IS_OPEN(player_ptr) \
    (((OV_U32_AT((player_ptr), 1112) & 0x10) ? OV16_FLAG_SET : OV16_FLAG_CLEAR) == 1)

/* ---- Data structures ---- */
typedef struct MovieStream MovieStream;
typedef void (*MovieStreamCallback)(void *);

typedef struct MovieStreamVtable {
    void        *reserved_slot0;
    MovieStream *(*destroy)(MovieStream *);
    void        *reserved_slots[4];
    void        (*finish)(MovieStream *);
} MovieStreamVtable;

struct MovieStream {
    MovieStreamVtable *vtable;
    unsigned int       length;
    unsigned int       position;
    void              *file;
    unsigned char      async_pending;
};

typedef struct MovieFastMemPool {
    void         *yuv_lut;     /* 0x00 */
    void         *codec_lut;   /* 0x04 */
    void         *code_buf;    /* 0x08 */
    unsigned int  data_avail;  /* 0x0c */
    char         *data_cur;    /* 0x10 */
    unsigned int  code_avail;  /* 0x14 */
    char         *code_cur;    /* 0x18 */
    unsigned int  reserved_1c; /* 0x1c */
    void         *filter_lut;  /* 0x20 */
} MovieFastMemPool;

typedef struct MovieAudioChannel {
    ov_u8  pad_head[0x1cc];
    ov_u32 codec2_mode;              /* 0x1cc */
    ov_u8  pad_mid[0x8c0 - 0x1d0];
    ov_u8  codec1_table[0xc34];      /* 0x8c0 */
    ov_u32 codec1_mode;              /* 0x14f4 */
} MovieAudioChannel;

typedef struct MovieDecoderCleanupView {
    MovieStream   *stream;           /* 0x00 */
    unsigned char  pad_header[0x30]; /* 0x04..0x33 */
    void          *codec_state;      /* 0x34 */
    unsigned char  pad_blit[0x20];   /* 0x38..0x57 */
    void          *audio_channels;   /* 0x58 */
    void         **planes_y;         /* 0x5c */
    void         **planes_uv;        /* 0x60 */
    void          *frame_flags;      /* 0x64 */
    void          *filter_y;         /* 0x68 */
    void          *filter_uv;        /* 0x6c */
    void          *pkt_buf[2];       /* 0x70..0x77 */
    unsigned char  pad_pkt[0x1c];    /* 0x78..0x93 */
    void          *keyframe_table;   /* 0x94 */
    unsigned char  pad_counters[0x0c]; /* 0x98..0xa3 */
    unsigned int   ring_capacity;    /* 0xa4 */
} MovieDecoderCleanupView;

typedef struct MovieDecoderDecodeView {
    signed char    pad_head[8];
    signed char    format_tag[2];          /* 0x08 */
    signed char    pad_meta[0x2a];
    unsigned char *codec_state;            /* 0x34 */
    unsigned int (*decode_fn)(void *);     /* 0x38 */
    signed char    pad_mid[0x28];
    unsigned int  *frame_flags;            /* 0x64 */
    signed char    pad_ring[0x34];
    unsigned int   frames_displayed;       /* 0x9c */
    unsigned int   frames_decoded;         /* 0xa0 */
    unsigned int   ring_capacity;          /* 0xa4 */
    unsigned int   decode_ring[6];         /* 0xa8..0xbf */
    signed char    pad_audio[8];           /* 0xc0..0xc7 */
    unsigned int   audio_packets_decoded;  /* 0xc8 */
    unsigned int   audio_channel_cursor;   /* 0xcc */
} MovieDecoderDecodeView;

typedef struct MovieDecoderAudioPacketView {
    unsigned int pad_before[34];
    unsigned int pkt_audio_count[2]; /* 0x88..0x8f */
    unsigned int active_pkt_buf;     /* 0x90 */
} MovieDecoderAudioPacketView;

typedef struct MovieSkipSpriteDraw {
    unsigned short glyph;
    unsigned short reserved_02;
    unsigned short depth;
    unsigned short pad_06;
    int            pos_x;
    int            pos_y;
} MovieSkipSpriteDraw;

typedef struct MovieTextBoxConfig {
    unsigned int words[8];
} MovieTextBoxConfig;

/* ---- Global data declarations ---- */
extern unsigned char         g_MoviePlayer_MobiclipTag[];
extern unsigned char         g_MoviePlayer_ToUpperTable[];
extern const unsigned short  g_MoviePlayer_CtypeTable[];

extern unsigned char         g_MovieCredits_DtorThumb[];
extern unsigned char         g_MoviePlayer_DtorThumb[];
extern unsigned char         g_MovieDecoder_CodecTableA[];
extern unsigned char         g_MovieDecoder_CodecLutSrc[];
extern char                  g_MovieDecoder_CodeSrc[];
extern unsigned char         g_MovieDecoder_FilterLutSrc[];
extern unsigned char         g_MovieDecoder_YuvLutSrc[];
extern unsigned char         g_MovieCredits_MsgBankPath[];
extern unsigned char         g_MovieCredits_TextBoxCfg[];
extern const int             g_MovieCredits_AlignXTable[];
extern MovieStreamVtable     g_MovieStream_BaseVtable;
extern MovieStreamVtable     g_MovieStream_FileVtable;
extern MovieFastMemPool      g_MovieFastMem_Pool;
extern int                   g_MovieScene_State[];
extern unsigned char         g_MovieCredits_AtExitNode[];
extern char                  g_MovieCredits_Instance[];
extern unsigned char         g_MoviePlayer_AtExitNode[];
extern unsigned char         g_MoviePlayer_Instance[];

/* ---- Extern declarations: ARM9 & Thumb/ARM interwork groups ---- */
#ifdef OV16_THUMB_CALLS_ARM
#pragma thumb off
extern unsigned int       OS_GetMainArenaLo(int);
extern unsigned int       OS_GetMainArenaHi(int);
extern unsigned int       OS_GetConsoleType(void);
extern void               DC_StoreAll(void);
extern void               DC_StoreRange(void *, unsigned int);
extern unsigned long long OS_GetTick(void);
extern void               OS_CreateAlarm(void *);
extern void               OS_SetPeriodicAlarm(void *, unsigned long long, unsigned long long, void (*)(void), void *);
extern void               OS_CancelAlarm(void *);
extern void               OS_WaitVBlankIntr(void);
extern void               AT1_FS_InitFile(void *);
extern int                FS_OpenFile(void *, const void *);
extern int                AT1_FS_CloseFile(void *);
extern void               Mem_FillZeroBytes(void *, int, unsigned int);
extern double             MSL_AsciiToDouble(const void *);
extern unsigned int       G10_StrLen(const void *);
extern void               SND_SetupChannelNoise(int, int, int, int);
extern void               SND_StopTimer(unsigned int, unsigned int, unsigned int, unsigned int);
extern void               SND_SetupAlarm(int, unsigned int, unsigned int, void (*)(void), int);
extern void               SND_SetChannelVolume(int, int);
extern void               SND_SetChannelTimer(unsigned int, unsigned int);
extern void               SND_SetupChannelPcm(unsigned int, unsigned int, void *, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
extern void               SND_FlushCommand(int);
extern unsigned int       MovieFastMem_GetCodePoolSize(void);
extern unsigned int       MovieFastMem_GetDataPoolSize(void);
extern void               MovieFastMem_SetCodeArena(unsigned int, unsigned int);
extern void               MovieFastMem_SetDataArena(unsigned int, unsigned int);
extern void              *MovieDecoder_CreateFromFile(void *, unsigned int);
extern void               MovieDecoder_Destroy(void *);
extern unsigned int       MovieDecoder_GetAudioSampleRate(void *);
extern unsigned int       MovieDecoder_GetAudioChannels(void *);
extern unsigned int       MovieDecoder_GetFpsFixed(void *);
extern unsigned int       MovieDecoder_GetTotalFrames(void *);
extern unsigned int       MovieDecoder_GetAudioSamplesPerPkt(void *);
extern int                MovieDecoder_BeginFrame(void *);
extern void               MovieDecoder_DecodeVideoFrame(void *);
extern void               MovieDecoder_SkipVideoFrame(void *);
extern unsigned int       MovieDecoder_GetPendingAudioPackets(void *);
#ifdef OV16_DECODE_AUDIO_2ARGS
extern void               MovieDecoder_DecodeAudioPacket(void *, void *);
#else
extern int                MovieDecoder_DecodeAudioPacket(void *);
#endif
#pragma thumb on
#else
extern void               AT1_CardNotifyInit(const void *);
extern void               Mem_FillZeroBytes(void *, int, unsigned int);
extern void               crt_register_atexit(void *, void *, void *);
extern void               FbMem_ZeroBytes(void *, int);
extern unsigned long long FaApp_GetTotalTicks(void);
extern int                FS_WaitAsync(void *);
extern int                FS_ReadFileAsync(void *, void *, int);
extern int                AT1_FS_ReadFile(void *, void *, int);
extern int                FbFs_SeekFile(void *, int, int);
extern void               AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
extern void               MI_CpuCopyFast(const void *, void *, unsigned int);
extern void               AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
extern void               OS_WaitVBlankIntr(void);
#ifndef OV_SELF_0211E640
extern int                MovieDecoder_OpenWithNotify(void *, void *, unsigned int);
#endif
#ifndef OV_SELF_0211E838
#ifdef OV16_CONVERT_FRAME_4ARGS
extern void               MovieDecoder_ConvertVideoFrame(void *, int, int, int);
#else
extern int                MovieDecoder_ConvertVideoFrame(void *);
#endif
#endif
#ifndef OV_SELF_0211E8D4
extern void              *MovieDecoder_Alloc(unsigned int);
#endif
#ifndef OV_SELF_0211E8E0
extern void               MovieDecoder_Free(void *);
#endif
#ifndef OV_SELF_0211E8EC
extern void              *MovieDecoder_Ctor(void *);
#endif
#ifndef OV_SELF_0211E91C
extern void              *MovieDecoder_Dtor(void *);
#endif
#ifndef OV_SELF_0211E930
extern int                MovieDecoder_InitFromStream(void *, void *, unsigned int);
#endif
#ifndef OV_SELF_0211EED4
extern void               MovieDecoder_Cleanup(void *);
#endif
#ifndef OV_SELF_0211F03C
extern unsigned int       MovieDecoder_GetSampleRateField(void *);
#endif
#ifndef OV_SELF_0211F044
extern unsigned int       MovieDecoder_GetChannelCountField(void *);
#endif
#ifndef OV_SELF_0211F04C
extern unsigned int       MovieDecoder_GetFpsField(void *);
#endif
#ifndef OV_SELF_0211F054
extern unsigned int       MovieDecoder_GetFrameCountField(void *);
#endif
#ifndef OV_SELF_0211F05C
extern unsigned int       MovieDecoder_GetAudioFrameSamples(void *);
#endif
#ifndef OV_SELF_0211F080
extern int                MovieDecoder_AdvancePacket(void *);
#endif
#ifndef OV_SELF_0211F1B8
extern int                MovieDecoder_DecodeFrame(void *);
#endif
#ifndef OV_SELF_0211F288
extern int                MovieDecoder_BlitFrame(void *);
#endif
#ifndef OV_SELF_0211F40C
extern int                MovieDecoder_DropFrame(void *);
#endif
#ifndef OV_SELF_0211F44C
extern unsigned int       MovieDecoder_GetActiveAudioPackets(void *);
#endif
#ifndef OV_SELF_0211F45C
extern int                MovieDecoder_DecodeAudioChunk(void *);
#endif
#ifndef OV_SELF_0211F554
extern void              *MovieStream_Alloc(unsigned int);
#endif
#ifndef OV_SELF_0211F56C
extern int                MovieStream_AttachFile(void *, void *);
#endif
#ifndef OV_SELF_0211FD38
extern void              *MovieFastMem_AcquireDecoderCode(void);
#endif
#ifndef OV_SELF_0211FDB4
extern void              *MovieFastMem_AcquireCodecLut(void);
#endif
#ifndef OV_SELF_0211FE24
extern void              *MovieFastMem_AcquireYuvLut(void);
#endif
#ifndef OV_SELF_0211FE94
extern void              *MovieFastMem_AcquireFilterLut(void);
#endif
extern void               MovieDecoder_YuvToRgb555(void *);
extern unsigned int       MovieAudio_DecodeCodec1(void *);
extern void               MovieAudio_DecodeCodec2(void *);
extern void               MovieDecoder_ApplyDeblockFilter(void *);
#endif /* OV16_THUMB_CALLS_ARM */

#ifdef OV16_ARM_CALLS_THUMB
#pragma thumb on
extern void               psz_delete(void *);
extern void              *MoviePlayer_AllocAligned(unsigned int);
extern void               MoviePlayer_FreeAligned(void *);
#pragma thumb off
#else
extern void              *psz_new(unsigned int);
extern void              *psz_alloc_array_aligned(unsigned int, int);
extern void               psz_delete_array(void *);
#endif /* OV16_ARM_CALLS_THUMB */

/* ---- Thumb-mode ARM9 & ov016 extern declarations ---- */
extern unsigned long long FaApp_GetTotalTicks(void);
extern void               QuestTransition_Commit(int);
extern int                MsgMgr_LoadBank(void *, unsigned int, unsigned int);
extern signed char       *ResourceTable_LookupEntry(void *, int, int, unsigned int);
extern void               MsgMgr_UnloadBank(void *, int);
extern void              *Gp2_MsgMgrGetInstance(void);
extern int                Pad_IsRepeatPressed(unsigned int);
extern int                ScreenFade_Start(int, int, int);
extern int                ScreenFade_IsChannelIdle(int);
extern void               G8Sprite_Draw2D(MovieSkipSpriteDraw *, int);
extern void              *PaletteFade_Ctor(void *);
extern void               PaletteFade_UploadBlackPltt(void *, unsigned int);
extern void               TextCanvas_InitFromDesc(void *, MovieTextBoxConfig *);
extern void               TextLayer_DrawControlStr(void *, void *, int, int, int);
extern void               TextBoxCanvas_ClearSurface(void *, unsigned int);

#ifndef OV_SELF_021200D4
extern void              *MovieCredits_Ctor(void *);
#endif
#ifndef OV_SELF_021201B8
extern void               MovieCredits_Update(void *);
#endif
#ifndef OV_SELF_02120284
extern void              *MovieSceneState_Ctor(void *);
#endif
extern void               MoviePlayer_FrameAlarmCb(void);
extern void               MoviePlayer_AudioAlarmCb(void);
#ifndef OV_SELF_0212030C
extern void              *MoviePlayer_GetInstance(void);
#endif
#ifndef OV_SELF_02120388
extern void              *MoviePlayer_Ctor(void *);
#endif
#ifndef OV_SELF_02120404
extern void               MoviePlayer_Tick(void *);
#endif
#ifndef OV_SELF_0212087C
extern int                MoviePlayer_IsPlaying(void *);
#endif
#ifndef OV_SELF_02120934
extern void               MoviePlayer_PresentFrame(void *, void *);
#endif
#ifndef OV_SELF_02120978
extern void               MoviePlayer_StartAudio(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120A94
extern void               MoviePlayer_StopAudio(void *);
#endif
#ifndef OV_SELF_02120AE0
extern int                MovieCredits_ParseAlignTag(int);
#endif
#ifndef OV_SELF_02120B38
extern void              *MovieCreditsScript_Ctor(void *);
#endif
#ifndef OV_SELF_02120B48
extern void               MovieCreditsScript_Dtor(void *);
#endif
#ifndef OV_SELF_02120B4C
extern void               MovieCreditsScript_Reset(void *);
#endif
#ifndef OV_SELF_02120B5C
extern int                MovieCreditsScript_Step(void *, void *);
#endif
#ifndef OV_SELF_02120CD8
extern void               MovieCredits_DrawLine(void *, const void *, int, int);
#endif

#ifdef __cplusplus
}

/* ---- C++ vtable & layout views for Mobiclip C++ translation units ---- */
struct MovieDecoderDeleter {
    inline ~MovieDecoderDeleter() { MovieDecoder_Dtor(this); }
    inline void operator delete(void *ptr) { MovieDecoder_Free(ptr); }
};

struct MovieStreamBaseObj {
    virtual void reserved_v0();
    virtual void destroy();
};

struct MovieStreamReadIface {
    virtual void         reserved_v0();
    virtual void         reserved_v1();
    virtual int          seek(ov_u32);
    virtual int          read(void *, ov_u32);
    ov_u32               length;
    ov_u32               position;
    void                *file;
    ov_u8                async_pending;
};

struct MovieStreamAsyncIface {
    virtual void         reserved_v0() = 0;
    virtual void         reserved_v1() = 0;
    virtual void         reserved_v2() = 0;
    virtual void         reserved_v3() = 0;
    virtual unsigned int read_async(void *, unsigned int) = 0;
    virtual void         sync() = 0;
};

struct MovieDecoderInitLayout {
    MovieStreamReadIface *stream;                /* 0x00 */
    signed char           magic[6];              /* 0x04 */
    ov_u16                version;               /* 0x0a */
    ov_u32                total_frames;          /* 0x0c */
    ov_u32                width;                 /* 0x10 */
    ov_u32                height;                /* 0x14 */
    ov_u32                fps_fixed;             /* 0x18 */
    ov_u16                audio_type;            /* 0x1c */
    ov_u16                audio_channels;        /* 0x1e */
    ov_u32                audio_rate;            /* 0x20 */
    ov_u32                max_frame;             /* 0x24 */
    ov_u32                audio_table_off;       /* 0x28 */
    ov_u32                keyframe_table_off;    /* 0x2c */
    ov_u32                keyframe_count;        /* 0x30 */
    char                 *codec_state;           /* 0x34 */
    void                 *decode_fn;             /* 0x38 */
    ov_u32                pad_blit_ptrs[3];      /* 0x3c..0x47 */
    ov_u32                blit_stride;           /* 0x48 */
    ov_u32                blit_width;            /* 0x4c */
    ov_u32                blit_height;           /* 0x50 */
    void                 *yuv_lut;               /* 0x54 */
    MovieAudioChannel    *audio;                 /* 0x58 */
    void                **planes_y;              /* 0x5c */
    void                **planes_uv;             /* 0x60 */
    void                 *frame_flags;           /* 0x64 */
    ov_u32                pad_filter[2];         /* 0x68..0x6f */
    void                 *pkt_buf[2];            /* 0x70..0x77 */
    ov_u32                pkt_size_0;            /* 0x78 */
    ov_u32                pkt_size_1;            /* 0x7c */
    ov_u32                pkt_off_0;             /* 0x80 */
    ov_u32                pkt_off_1;             /* 0x84 */
    ov_u32                pkt_audio_0;           /* 0x88 */
    ov_u32                pkt_audio_1;           /* 0x8c */
    ov_u32                active_pkt_buf;        /* 0x90 */
    void                 *keyframe_table;        /* 0x94 */
    ov_u32                frame_read_count;      /* 0x98 */
    ov_u32                frames_displayed;      /* 0x9c */
    ov_u32                frames_decoded;        /* 0xa0 */
    ov_u32                ring_capacity;         /* 0xa4 */
    ov_u32                decode_ring[6];        /* 0xa8..0xbf */
    ov_u32                display_ring_idx;      /* 0xc0 */
    ov_u32                pad_audio_counters[3]; /* 0xc4..0xcf */
    ov_u32                stream_start_pos;      /* 0xd0 */
};

struct MovieDecoderAdvanceLayout {
    MovieStreamAsyncIface *stream;               /* 0x00 */
    unsigned int           pad_magic[2];         /* 0x04..0x0b */
    unsigned int           total_frames;         /* 0x0c */
    unsigned int           pad_dim[3];           /* 0x10..0x1b */
    unsigned short         audio_type;           /* 0x1c */
    unsigned short         audio_channels;       /* 0x1e */
    unsigned int           pad_meta[5];          /* 0x20..0x33 */
    unsigned int          *codec_state;          /* 0x34 */
    unsigned int           pad_blit[9];          /* 0x38..0x5b */
    unsigned int          *planes_y;             /* 0x5c */
    unsigned int          *planes_uv;            /* 0x60 */
    unsigned int           pad_filter[3];        /* 0x64..0x6f */
    unsigned char         *pkt_buf[2];           /* 0x70..0x77 */
    unsigned int           pkt_size[2];          /* 0x78..0x7f */
    unsigned int           pkt_off[2];           /* 0x80..0x87 */
    unsigned int           pkt_audio[2];         /* 0x88..0x8f */
    int                    active_pkt_buf;       /* 0x90 */
    unsigned int           pad_keyframe;         /* 0x94 */
    unsigned int           frame_read_count;     /* 0x98 */
    unsigned int           pad_counts[3];        /* 0x9c..0xa7 */
    unsigned int           decode_ring[6];       /* 0xa8..0xbf */
    unsigned int           display_ring_idx;     /* 0xc0 */
    unsigned int           audio_packets_avail;  /* 0xc4 */
};
#endif /* __cplusplus */

#endif /* PSZ_OV016_H */
