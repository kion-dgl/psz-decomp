/* Readable-layer structs, constants, and symbol bridges for overlay ov006
 * (EndingCredits — ending sequence, event script runner, and staff roll credits).
 */
#ifndef PSZ_OV006_H
#define PSZ_OV006_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void *(*Ov006LifecycleFn)(void *);
typedef void  (*Ov006DtorFn)(void *);

typedef struct {
    int x;
    int y;
    int z;
} EndingCreditsVec;

typedef struct {
    unsigned int word0;
    unsigned int word1;
} EndingCreditsPair;

typedef struct {
    int words[14]; /* 0x00..0x37 (56 bytes) */
} EndingCreditsBgRec;

typedef struct {
    unsigned char pad[0xdcc];
    EndingCreditsBgRec bg_recs[15]; /* 0xdcc..0x1113 */
} EndingCreditsBgView;

typedef struct {
    unsigned char pad_head[0x108];
    int pos_y;        /* 0x108 */
    int pad_mid;      /* 0x10c */
    int scroll_speed; /* 0x110 */
    unsigned char pad_tail[0x0c];
} EndingCreditsLineLayout;

typedef struct {
    int cur_line;                     /* 0x000 */
    int active;                       /* 0x004 */
    EndingCreditsLineLayout lines[9]; /* 0x008..0xa27 */
    int elapsed;                      /* 0xa28 */
    int default_speed;                /* 0xa2c */
} EndingCreditsRollLayout;

typedef struct {
    unsigned int pad[70];      /* 0x000..0x117 */
    unsigned int scroll_speed; /* 0x118 (lines[i].scroll_speed from roll base) */
    unsigned int tail;         /* 0x11c */
} EndingCreditsRollSpeedSlot;

typedef struct {
    signed char *buf;          /* 0x000 */
    int size;                  /* 0x004 */
    int pos;                   /* 0x008 */
    int header_pad[5];         /* 0x00c..0x01f */
    signed char fields[10][64]; /* 0x020..0x29f */
} EndingCreditsScript;

/* ---- Constants & codegen-neutral helpers ---- */
#define OV006_LINE_COUNT               9
#define OV006_LINE_STRIDE              288
#define OV006_GLYPH_BUF_BYTES          256
#define OV006_SCRIPT_FIELDS_BYTES      640
#define OV006_BG_REC_COUNT             15
#define OV006_BG_REC_STRIDE            56
#define OV006_DEFAULT_SCROLL_SPEED     12288
#define OV006_CMD_DEFAULT_SCROLL_SPEED 8192

#define OV006_CTYPE_UPPER              0x200
#define OV006_CTYPE_LOWER              0x20
#define OV006_CTYPE_DIGIT              0x08
#define OV006_GLYPH_LOWER_BIAS         0x47
#define OV006_GLYPH_DIGIT_BIAS         0x0e

#define OV006_DEG_TO_IDX_MUL           0x000000b60b60b60bLL
#define OV006_DEG_TO_IDX_ROUND         0x0000080000000000LL
#define OV006_DEG_TO_IDX_SHIFT         44

#define OV006_REG_MASTER_BRIGHT_MAIN   OV_REG_U16_PTR(0x0400006cu)
#define OV006_REG_MASTER_BRIGHT_SUB    OV_REG_U16_PTR(0x0400106cu)

#define OV006_VOL_S32_AT(p, off)       (*(OvVs32 *)((char *)(p) + (off)))
#define OV006_ENDING_PROP_VPTR(ctrl)   (*(void **)((ctrl) + 4400))
#define OV006_ENDING_PROP_CPTR(ctrl)   (*(char **)((ctrl) + 4400))
#define OV006_CTYPE_HAS(ch, mask)      (((ch) < 0 || (ch) >= 128) ? 0 : (g_EndingCredits_AsciiCtype[(ch)] & (mask)))
#define OV006_SCRIPT_FIELD_CHAR(p, f, col) (*(signed char *)((col) + ((int)(p) + ((f) << 6)) + 32))
#define OV006_FX32_TO_ROUNDED_F(v)     (((v) > 0) ? (0.5f + (float)(int)((unsigned int)(v) << 12)) : ((float)(int)((unsigned int)(v) << 12) - 0.5f))

/* ---- Established ARM9 symbol bridges (arm9_bridges.json) ---- */
#define Mem_FillZeroBytes              FUN_02001540
#define G10_StrLen                     FUN_02003c70
#define G10_StrCmp                     FUN_02003e24
#define MSL_AsciiToDouble              FUN_02005340
#define G10_Atoi                       FUN_02005898
#define crt_construct_array            FUN_0200c394
#define crt_destroy_array              FUN_0200c4d4
#define crt_register_atexit            FUN_0200c594
#define FbMem_ZeroBytes                FUN_0200c938
#define NNS_G2dBGSetup                 FUN_02015c1c
#define vec3_set                       FUN_02035408
#define PlayerActor_TeleportVec        FUN_02037ff0
#define G10_ActorSetWorldPos           FUN_02038000
#define Participant_SetState           FUN_02038084
#define PlayerBase_PlayBankAnim        FUN_020385b4
#define EntitySlot_Resolve             FUN_0204225c
#define EntitySlot_SetCounter          FUN_02046b94
#define AnimTrack_GetClipId            FUN_02046bb8
#define AnimTrack_GetClipDurationFx    FUN_02046bc8
#define AuraFxBase_SetAllAnimFrames    FUN_0204b49c
#define G9WeaponObj_SetVisibility      FUN_0204fbec
#define AT1_FX_Div                     FUN_0205c520
#define GXx_SetMasterBrightness        FUN_0205cf10
#define GX_GetMasterBrightnessReg      FUN_0205cf38
#define File_LoadSync                  FUN_020ba374
#define psz_delete_array               FUN_020ba8c4
#define ScreenFade_ClearBlock          FUN_020c2b30
#define ScreenFade_Start               FUN_020c2d94
#define PSZ_Str16_Init                 FUN_020c4434

#define g_EndingCredits_AsciiCtype     DAT_020eba58
#define g_EndingCredits_InitHandler    data_020ebb98

/* ---- Overlay ov006 symbol bridges ---- */
#define EndingCredits_LineCtor         FUN_overlay_6__0211e640
#define EndingCredits_LineReset        FUN_overlay_6__0211e690
#define EndingCredits_LineSetText      FUN_overlay_6__0211e6e4
#define EndingCredits_EncodeGlyphs     FUN_overlay_6__0211e77c
#define EndingCredits_RollCtor         FUN_overlay_6__0211ea48
#define EndingCredits_RollDtor         FUN_overlay_6__0211eaa0
#define EndingCredits_RollStart        FUN_overlay_6__0211eab8
#define EndingCredits_RollSetSpeed     FUN_overlay_6__0211eb40
#define EndingCredits_ScriptCtor       FUN_overlay_6__0211ec78
#define EndingCredits_ScriptDtor       FUN_overlay_6__0211ecb4
#define EndingCredits_ScriptOpen       FUN_overlay_6__0211ecc8
#define EndingCredits_ScriptLoadFile   FUN_overlay_6__0211ecf4
#define EndingCredits_ScriptReadLine   FUN_overlay_6__0211ed24
#define EndingCredits_LookupCommand    FUN_overlay_6__0211edcc
#define EndingCredits_CmdSetVisible    FUN_overlay_6__0211ef70
#define EndingCredits_CmdSetPos        FUN_overlay_6__0211f000
#define EndingCredits_CmdSetYaw        FUN_overlay_6__0211f128
#define EndingCredits_CmdPlayAnim      FUN_overlay_6__0211f1f8
#define EndingCredits_CmdSetAnimFrame  FUN_overlay_6__0211f220
#define EndingCredits_CmdStartCredits  FUN_overlay_6__0211f24c
#define EndingCredits_Ctor             FUN_overlay_6__0211f30c
#define EndingCredits_Tick             FUN_overlay_6__0211fdb4
#define EndingCredits_UpdateSlideshow  FUN_overlay_6__0211fdd0
#define EndingCredits_UpdateFinale     FUN_overlay_6__0211ff70
#define EndingCredits_StartRoll        FUN_overlay_6__02120170
#define EndingCredits_SetVisibility    FUN_overlay_6__021201a0
#define EndingCredits_ApplyActorPose   FUN_overlay_6__0212020c
#define EndingCredits_Dtor             FUN_overlay_6__02120424
#define EndingCredits_StaticInit       FUN_overlay_6__021232c0

/* ---- Overlay ov006 globals ---- */
#define g_EndingCredits_LineCtorThumb      DAT_overlay_6__0211e641
#define g_EndingCredits_LineDtorThumb      DAT_overlay_6__0211e68d
#define g_EndingCredits_AlignXTable        DAT_overlay_6__02120440
#define g_EndingCredits_CommandNames       DAT_overlay_6__02120458
#define g_EndingCredits_FinalePoseTable    DAT_overlay_6__021204e4
#define g_EndingCredits_StageOverlayFlags  DAT_overlay_6__0212058c
#define g_EndingCredits_StageDurations     DAT_overlay_6__021205d4
#define g_EndingCredits_PoseTableByClass   DAT_overlay_6__02123418
#define g_EndingCredits_StateHandlerTable  DAT_a_02123418
#define g_EndingCredits_DefaultCameraVec   DAT_overlay_6__02123430
#define g_EndingCredits_AtExitNode         DAT_overlay_6__021237e0
#define g_EndingCredits_Instance           DAT_overlay_6__021237ec

/* ---- Extern declarations ---- */
extern unsigned short g_EndingCredits_AsciiCtype[];
extern EndingCreditsPair g_EndingCredits_InitHandler;

extern void *Mem_FillZeroBytes(void *, int, unsigned int);
extern int   G10_StrCmp(const char *, const char *);
extern int   G10_Atoi(const char *);
extern void  crt_construct_array(void *, int, int, Ov006LifecycleFn, Ov006LifecycleFn);
extern void  crt_destroy_array(void *, int, int, Ov006DtorFn);
extern void  crt_register_atexit(void *, unsigned int, void *);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  vec3_set(void *, int, int, int);
extern void  PlayerActor_TeleportVec(void *, const void *);
extern void  G10_ActorSetWorldPos(void *, int, int, int);
extern void  Participant_SetState(void *, unsigned short);
extern int   PlayerBase_PlayBankAnim(void *, int, unsigned int, int);
extern void *EntitySlot_Resolve(void *, int);
extern unsigned int EntitySlot_SetCounter(void *, int);
extern int   AnimTrack_GetClipId(void *);
extern int   AnimTrack_GetClipDurationFx(void *);
extern void  AuraFxBase_SetAllAnimFrames(void *, int);
extern void  G9WeaponObj_SetVisibility(void *, int);
extern int   AT1_FX_Div(int, int);
extern void  GXx_SetMasterBrightness(OvVu16 *, int);
extern int   GX_GetMasterBrightnessReg(OvVu16 *);
extern void *File_LoadSync(const char *, int *, int);
extern void  psz_delete_array(void *);
extern void  ScreenFade_ClearBlock(void *);
extern void  ScreenFade_Start(int, int, int);
extern void  PSZ_Str16_Init(void *);

#pragma thumb off
extern unsigned int G10_StrLen(const char *);
extern void NNS_G2dBGSetup(int, int, int, int, int, int, int, int);
#ifdef OV006_ARM_ATOF
extern double MSL_AsciiToDouble(const char *);
#endif
#pragma thumb on

#ifndef OV006_ARM_ATOF
extern double MSL_AsciiToDouble(const char *);
#endif

extern unsigned char g_EndingCredits_LineCtorThumb[];
extern unsigned char g_EndingCredits_LineDtorThumb[];
extern const int     g_EndingCredits_AlignXTable[];
extern const char   *g_EndingCredits_CommandNames[];
extern char          g_EndingCredits_FinalePoseTable[];
extern int           g_EndingCredits_StageOverlayFlags[];
extern int           g_EndingCredits_StageDurations[];
extern unsigned int  g_EndingCredits_PoseTableByClass[];
extern unsigned int  g_EndingCredits_StateHandlerTable[];
extern char          g_EndingCredits_DefaultCameraVec[];
extern char          g_EndingCredits_AtExitNode[];
extern char          g_EndingCredits_Instance[];

#ifndef OV_SELF_0211E690
extern void  EndingCredits_LineReset(void *);
#endif
#ifndef OV_SELF_0211E77C
extern void  EndingCredits_EncodeGlyphs(void *, const signed char *, void *);
#endif
#ifndef OV_SELF_0211EA48
extern void  EndingCredits_RollCtor(void *);
#endif
#ifndef OV_SELF_0211EAA0
extern void *EndingCredits_RollDtor(void *);
#endif
#ifndef OV_SELF_0211EAB8
extern void  EndingCredits_RollStart(void *);
#endif
#ifndef OV_SELF_0211EB40
extern void  EndingCredits_RollSetSpeed(void *, unsigned int);
#endif
#ifndef OV_SELF_0211EC78
extern void  EndingCredits_ScriptCtor(void *);
#endif
#ifndef OV_SELF_0211ECB4
extern void *EndingCredits_ScriptDtor(void *);
#endif
#ifndef OV_SELF_0211ECF4
extern int   EndingCredits_ScriptLoadFile(void *, const char *);
#endif
#ifndef OV_SELF_0211F30C
extern void *EndingCredits_Ctor(void *);
#endif
#ifndef OV_SELF_02120170
extern void  EndingCredits_StartRoll(void *, int);
#endif
#ifndef OV_SELF_021201A0
extern void  EndingCredits_SetVisibility(void *, int, int, int);
#endif
#ifndef OV_SELF_0212020C
extern void  EndingCredits_ApplyActorPose(void *, const int *);
#endif
#ifndef OV_SELF_02120424
extern void  EndingCredits_Dtor(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV006_H */
