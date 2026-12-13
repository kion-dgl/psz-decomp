/* Readable-layer structs, constants, and symbol bridges for boot/title/error
 * overlays: ov000 (TitleSeq), ov001 (BootNotice), ov002 (CardInit),
 * ov005 (BootLogos), and ov008 (DlpBoot).
 */
#ifndef PSZ_OV_BOOT_H
#define PSZ_OV_BOOT_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void *(*OvBootCtorFn)(void *);
typedef void  (*OvBootDtorFn)(void *);
typedef void *(*OvBootDtorRetFn)(void *);

/* ---- Shared ARM9 symbol bridges (proven by exact address) ---- */
#define OvBoot_MemCopy             FUN_020014d4
#define OvBoot_FloatMul            FUN_0200923c
#define OvBoot_FloatToInt          FUN_02009c50
#define OvBoot_IntToFloat          FUN_02009c84
#define OvBoot_ConstructArray      FUN_0200c394
#define OvBoot_DestroyArray        FUN_0200c4d4
#define OvBoot_RegisterAtExit      FUN_0200c594
#define OvBoot_MemZero             FUN_0200c938
#define OvBoot_GetGameStateMgr     FUN_0200d16c
#define OvBoot_RequestGameState    FUN_0200d3a4
#define OvBoot_FxDiv               FUN_0205c520
#define OvBoot_GetWifiPeerTable    FUN_02073850
#define OvBoot_GetSaveMgr          FUN_02086e3c
#define OvBoot_SelectSaveSlot      FUN_02086e48
#define OvBoot_GetActiveSaveSlot   FUN_020870c4
#define OvBoot_OpenMsgArchive      FUN_0208ef48
#define OvBoot_GetMsgString        FUN_0208efa8
#define OvBoot_CloseMsgArchive     FUN_0208efd4
#define OvBoot_GetMsgMgr           FUN_0208f068
#define OvBoot_AllocObj            FUN_020ba894
#define OvBoot_IsButtonPressed     FUN_020bbf6c
#define OvBoot_BgHolderCtor        FUN_020c2b50
#define OvBoot_BgHolderDtor        FUN_020c2b68
#define OvBoot_LoadBgResource      FUN_020c2b84
#define OvBoot_StartScreenFade     FUN_020c2d94
#define OvBoot_IsFadeIdle          FUN_020c2e14
#define OvBoot_TextBoxCtor         FUN_020c3564
#define OvBoot_TextBoxSetEngine    FUN_020c35ac
#define OvBoot_TextBoxApplySetup   FUN_020c35d4
#define OvBoot_TextBoxDrawText     FUN_020c3788
#define OvBoot_TextBoxSetVisible   FUN_020c38f0
#define OvBoot_IsAudioStreamReady  FUN_020c4848

#define g_OvBoot_DefaultLangId     data_020fa984
#define g_OvBoot_BgHolderCtorThumb DAT_020c2b51
#define g_OvBoot_BgHolderDtorThumb DAT_020c2b69

/* ---- ov000 (Title Sequence) bridges ---- */
#define TitleSeq_SpriteSlotDtor    FUN_overlay_0__0211e6c0
#define TitleSeq_Ctor              FUN_overlay_0__0211e6c4
#define TitleSeq_SetDisplaySwap    FUN_overlay_0__0211ea78
#define TitleSeq_FxMul             FUN_overlay_0__0211ed60
#define TitleSeq_SpriteSlotCtor    FUN_overlay_0__0211efc0
#define TitleSeq_InitTimer         FUN_overlay_0__0211efd0
#define TitleSeq_Dtor              FUN_overlay_0__0211f090
#define TitleSeq_StaticInit        FUN_overlay_0__0211f498

#define g_TitleSeq_ScaleTable      DAT_overlay_0__0211f520
#define g_TitleSeq_AtExitNode      DAT_overlay_0__0211f760
#define g_TitleSeq_Instance        DAT_overlay_0__0211f76c

/* ---- ov001 (Boot Notice) bridges ---- */
#define BootNotice_Enter           FUN_overlay_1__0211e640
#define BootNotice_Exit            FUN_overlay_1__0211e708
#define BootNotice_Update          FUN_overlay_1__0211e774

#define g_BootNotice_TextTemplate  DAT_overlay_1__0211e778
#define g_BootNotice_MsgArchiveId  DAT_overlay_1__0211e7a0
#define g_BootNotice_MsgPath       DAT_overlay_1__0211e7a4
#define g_BootNotice_TextBox       DAT_overlay_1__0211e7e0

/* ---- ov002 bridges ---- */
#define Ov002_InitContext          FUN_overlay_2__0211e93c
#define Ov002_GetSingleton         FUN_overlay_2__0211ed58
#define g_Ov002_SingletonBuf       DAT_overlay_2__0211ee04

/* ---- ov005 (Boot Logos) bridges ---- */
#define BootLogos_Ctor             FUN_overlay_5__0211e680
#define BootLogos_Update           FUN_overlay_5__0211e7b0
#define BootLogos_UpdateMainTrack  FUN_overlay_5__0211e7d8
#define BootLogos_UpdateSubTrack   FUN_overlay_5__0211e8bc
#define BootLogos_AdvanceTrack     FUN_overlay_5__0211e938
#define BootLogos_Dtor             FUN_overlay_5__0211e980
#define BootLogos_StaticInit       FUN_overlay_5__0211e9e4

#define g_BootLogos_DtorThumb      DAT_overlay_5__0211e981
#define g_BootLogos_SubLogoPaths   DAT_overlay_5__0211e99c
#define g_BootLogos_MainLogoPaths  DAT_overlay_5__0211e9a8
#define g_BootLogos_Durations      DAT_overlay_5__0211e9b4
#define g_BootLogos_SkipDelays     DAT_overlay_5__0211e9cc
#define g_BootLogos_AtExitNode     DAT_overlay_5__0211eaa0
#define g_BootLogos_Instance       DAT_overlay_5__0211eaac

/* ---- ov008 bridges ---- */
#define Ov008_SetBg3Control        FUN_overlay_8__0211e640
#define Ov008_InitContext          FUN_overlay_8__0211eec8
#define Ov008_GetSingleton         FUN_overlay_8__0211ef24
#define g_Ov008_SingletonBuf       DAT_overlay_8__0211f064

/* ---- Data structures ---- */
typedef struct {
    int words[8]; /* 0x00..0x1f */
} BootNoticeTemplate;

typedef struct {
    int       bg_holders[2];  /* 0x00..0x07 */
    int       elapsed[2];     /* 0x08..0x0f */
    long long duration[2];    /* 0x10..0x1f */
    int       page_index[2];  /* 0x20..0x27 */
    int       page_state[2];  /* 0x28..0x2f */
} BootLogosState;

typedef struct {
    unsigned int       header[3];   /* 0x00..0x0b */
    unsigned int       range_bound; /* 0x0c */
    unsigned long long trigger_at;  /* 0x10..0x17 */
    unsigned int       elapsed;     /* 0x18 */
    unsigned int       active;      /* 0x1c */
} TitleSeqTimer;

/* ---- Extern declarations (per-file ABI guards where needed) ---- */
extern void *OvBoot_MemCopy(void *, const void *, unsigned int);
extern void *OvBoot_GetGameStateMgr(void);
extern int   OvBoot_RequestGameState(void *, int, int);
extern void *OvBoot_GetWifiPeerTable(void);
extern void *OvBoot_GetSaveMgr(void);
extern void  OvBoot_SelectSaveSlot(void *, int);
extern char *OvBoot_GetActiveSaveSlot(void *);
extern int   OvBoot_OpenMsgArchive(void *, const void *, int);
extern const signed char *OvBoot_GetMsgString(void *, int, int, int);
extern void  OvBoot_CloseMsgArchive(void *, int);
extern void *OvBoot_GetMsgMgr(void);
extern void *OvBoot_AllocObj(unsigned int);
extern int   OvBoot_IsButtonPressed(unsigned int);
extern void  OvBoot_LoadBgResource(void *, const void *, int, int, int);
extern int   OvBoot_StartScreenFade(int, int, int);
extern int   OvBoot_IsFadeIdle(int);
extern void *OvBoot_TextBoxCtor(void *);
extern void  OvBoot_TextBoxSetEngine(void *, int);
extern void  OvBoot_TextBoxApplySetup(void *, void *);
extern void  OvBoot_TextBoxDrawText(void *, const signed char *, int, int, unsigned int);
extern void  OvBoot_TextBoxSetVisible(void *, int);
extern int   OvBoot_IsAudioStreamReady(void);
extern void *OvBoot_BgHolderCtor(void *);

#ifdef OV_BOOT_DTOR_RET_PTR
extern void *OvBoot_BgHolderDtor(void *);
extern void *TitleSeq_SpriteSlotDtor(void *);
extern void  OvBoot_DestroyArray(void *, int, int, OvBootDtorRetFn);
#elif defined(OV_BOOT_DTOR_VOID_ZERO)
extern void  OvBoot_BgHolderDtor(void);
extern void  OvBoot_DestroyArray(void *, int, int, OvBootDtorRetFn);
#else
extern void  OvBoot_BgHolderDtor(void *);
extern void  TitleSeq_SpriteSlotDtor(void *);
#endif

extern void *TitleSeq_SpriteSlotCtor(void *);

#ifdef OV_BOOT_ARM_HELPERS
#pragma thumb off
extern void *OvBoot_MemZero(void *, int);
extern void  OvBoot_ConstructArray(void *, unsigned int, unsigned int, OvBootCtorFn, OvBootDtorFn);
extern unsigned int OvBoot_IntToFloat(int);
extern unsigned int OvBoot_FloatMul(unsigned int, unsigned int);
extern int   OvBoot_FloatToInt(unsigned int);
extern int   OvBoot_FxDiv(int, int);
extern void  OvBoot_RegisterAtExit(void *, OvBootDtorRetFn, void *);
#pragma thumb on
#elif defined(OV_BOOT_ATEXIT_VOID)
extern void  OvBoot_RegisterAtExit(void *, void *, void *);
#else
extern void *OvBoot_MemZero(void *, int);
extern void  OvBoot_ConstructArray(void *, int, int, OvBootCtorFn, OvBootCtorFn);
#endif

extern unsigned int TitleSeq_FxMul(int, int);
#ifndef OV_SELF_0211E6C4
extern void *TitleSeq_Ctor(void *);
#endif
#ifndef OV_SELF_0211F090
extern void *TitleSeq_Dtor(void *);
#endif
extern unsigned int g_TitleSeq_ScaleTable[];
extern char g_TitleSeq_AtExitNode[];
extern char g_TitleSeq_Instance[];

extern const BootNoticeTemplate g_BootNotice_TextTemplate;
extern void *g_BootNotice_TextBox;
extern int   g_BootNotice_MsgArchiveId;
extern int   g_OvBoot_DefaultLangId;
extern const char g_BootNotice_MsgPath[];

extern char  g_Ov002_SingletonBuf[];
extern void *Ov002_InitContext(void *);

extern unsigned char g_OvBoot_BgHolderCtorThumb[];
extern unsigned char g_OvBoot_BgHolderDtorThumb[];
extern unsigned char g_BootLogos_DtorThumb[];
extern unsigned char g_BootLogos_AtExitNode[];
extern unsigned char g_BootLogos_Instance[];
extern const void *g_BootLogos_SubLogoPaths[];
extern const char *g_BootLogos_MainLogoPaths[];
extern int   g_BootLogos_Durations[2][3];
extern int   g_BootLogos_SkipDelays[];
#ifndef OV_SELF_0211E680
extern void *BootLogos_Ctor(void *);
#endif
#ifndef OV_SELF_0211E7D8
extern void  BootLogos_UpdateMainTrack(void *);
#endif
#ifndef OV_SELF_0211E8BC
extern void  BootLogos_UpdateSubTrack(void *);
#endif
#ifndef OV_SELF_0211E938
extern void  BootLogos_AdvanceTrack(void *, int);
#endif

extern char  g_Ov008_SingletonBuf[];
extern void *Ov008_InitContext(void *);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV_BOOT_H */
