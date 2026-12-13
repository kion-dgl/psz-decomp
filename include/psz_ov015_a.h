/* Readable-layer structs, constants, and symbol bridges for overlay ov015
 * lower half (WifiPlayA — Nintendo WFC Setup Utility: AOSS protocol, WCM
 * wireless driver, soft keyboards, and connection configuration UI).
 */
#ifndef PSZ_OV015_A_H
#define PSZ_OV015_A_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral overlay-15 helpers (keeps .c bodies E1/E2/W7-free) ---- */
#define OV015A_VOL_S32(expr)          (*(OvVs32 *)&(expr))
#define OV015A_VOL_U8_AT(p, off)      (*(OvVu8 *)((char *)(p) + (off)))
#define OV015A_VOL_U16_AT(p, off)     (*(OvVu16 *)((char *)(p) + (off)))
#define OV015A_VOL_U32_AT(p, off)     (*(OvVu32 *)((char *)(p) + (off)))
#define OV015A_REG_BG0CNT_MAIN        OV_REG_U16_PTR(0x04000008u)
#define OV015A_REG_BG1CNT_MAIN        OV_REG_U16_PTR(0x0400000au)
#define OV015A_REG_BG2CNT_MAIN        OV_REG_U16_PTR(0x0400000cu)
#define OV015A_REG_BG0OFS_MAIN        OV_REG_U32_PTR(0x04000010u)
#define OV015A_REG_BG0CNT_SUB         OV_REG_U16_PTR(0x04001008u)
#define OV015A_REG_BG1CNT_SUB         OV_REG_U16_PTR(0x0400100au)
#define OV015A_REG_BG0OFS_SUB_S32     (*(OvVs32 *)0x04001010u)
#define OV015A_U8P_AT(p, off)         (*(unsigned char **)((char *)(p) + (off)))
#define OV015A_U16P_AT(p, off)        (*(unsigned short **)((char *)(p) + (off)))
#define OV015A_U32P_AT(p, off)        (*(unsigned int **)((char *)(p) + (off)))
#define OV015A_CU8_AT(p, off)         (*(const unsigned char *)((const char *)(p) + (off)))
#define OV015A_CU16_AT(p, off)        (*(const unsigned short *)((const char *)(p) + (off)))
#define OV015A_CS16_AT(p, off)        (*(const short *)((const char *)(p) + (off)))
#define OV015A_CU32_AT(p, off)        (*(const unsigned int *)((const char *)(p) + (off)))
#define OV015A_OFF_U8(p, off)         ((unsigned char *)((char *)(p) + (off)))
#define OV015A_OFF_CU8(p, off)        ((const unsigned char *)((const char *)(p) + (off)))
#define OV015A_OFF_U16(p, off)        ((unsigned short *)((char *)(p) + (off)))
#define OV015A_OFF_S16(p, off)        ((short *)((char *)(p) + (off)))
#define OV015A_OFF_U32(p, off)        ((unsigned int *)((char *)(p) + (off)))
#define OV015A_OFF_S32(p, off)        ((int *)((char *)(p) + (off)))
#define OV015A_OFF_CCHAR(p, off)      ((const char *)((const char *)(p) + (off)))
#define OV015A_DEREF_U8(p)            (*(unsigned char *)(p))
#define OV015A_DEREF_S8(p)            (*(signed char *)(p))
#define OV015A_DEREF_U16(p)           (*(unsigned short *)(p))
#define OV015A_DEREF_S16(p)           (*(short *)(p))
#define OV015A_DEREF_U32(p)           (*(unsigned int *)(p))
#define OV015A_DEREF_S32(p)           (*(int *)(p))
#define OV015A_DEREF_VPTR(p)          (*(void **)(p))
#define OV015A_DEREF_U32P(p)          (*(unsigned int **)(p))
#define OV015A_DEREF_CU8(p)           (*(const unsigned char *)(p))
#define OV015A_DEREF_CU16(p)          (*(const unsigned short *)(p))
#define OV015A_DEREF_CU32(p)          (*(const unsigned int *)(p))
#define OV015A_IS_NZ(x)               ((x) != 0)
#define OV015A_ADDR_OF(sym)           ((void *)((unsigned int)(sym) + 0u))
#define OV015A_U32_ADDR(sym)          ((unsigned int)(sym) + 0u)
#define OV015A_CALL_ALLOC_CB(slot, sz) ((*(void *(**)(unsigned int))((unsigned int)(slot)))(sz))
#define OV015A_CALL_FREE_CB(slot, ptr) ((*(void (**)(void *))((unsigned int)(slot)))(ptr))
#define OV015A_CALL_VALLOC(fn, sz)    (((void *(*)(int))(fn))(sz))
#define OV015A_CALL_VFREE(fn, ptr)    (((void (*)(void *))(fn))(ptr))
#define OV015A_CALL_FN1_VOID(fn, a)   (((void (*)(void *))(fn))(a))
#define OV015A_CALL_FN2_VOID(fn, a, b) (((void (*)(void *, int))(fn))((a), (b)))
#define OV015A_CALL_FN3_VOID(fn, a, b, c) (((void (*)(void *, int, unsigned int))(fn))((a), (b), (c)))
#define OV015A_OAM_CLEAR_BITS(p)      (*(p) &= 0xc1fffcffU)
#define OV015A_OAM_SET_XY(p, x, y)    (*(p) = (*(p) & 0xfe00ff00U) | ((y) & 0xffU) | (((x) & 0x1ffU) << 16))

/* ---- Established ARM9 symbol bridges ---- */
#define Mem_FillZeroBytes                    FUN_02001540
#define CRT_MemCmp                           FUN_020015ac
#define Upper5_StrNCpy                       FUN_02003d54
#define G10_Atoi                             FUN_02005898
#define FixedMath_Div                        FUN_0200a3a0
#define SOCL_GetHostID                       FUN_02027d48
#define SOC_Socket                           FUN_02027fe4
#define SOC_Bind                             FUN_02028010
#define SOC_RecvFrom                         FUN_020280bc
#define SOC_SendTo                           FUN_02028170
#define SOC_Close                            FUN_02028200
#define SOC_Startup                          FUN_020284ac
#define SOC_Cleanup                          FUN_02028620
#define SOC_U32to4U8                         FUN_02028730
#define SOC_Poll                             FUN_02028750
#define WCM_StartupAsync                     FUN_0202d8f8
#define WCM_SearchIndexed                    FUN_0202dbec
#define WCM_ConnectAsync                     FUN_0202de28
#define WCM_DisconnectAsync                  FUN_0202e02c
#define WCM_ClearApList                      FUN_0202f8f4
#define WCM_CountApList                      FUN_0202f948
#define WCM_LockApList                       FUN_0202f9a0
#define WCM_PointApList                      FUN_0202fa1c
#define FX_DivS32                            FUN_0205c700
#define FX_ModS32                            FUN_0205c73c
#define GX_LoadBGPltt                        FUN_0205eb64
#define GX_LoadOBJPltt                       FUN_0205ec10
#define GXS_LoadBG0Scr                       FUN_0205ee7c
#define GX_LoadBG1Scr                        FUN_0205eedc
#define GX_LoadBG2Scr                        FUN_0205ef9c
#define GX_LoadBG3Scr                        FUN_0205f05c
#define GX_LoadBG2Char                       FUN_0205f29c
#define GX_LoadBG3Char                       FUN_0205f35c
#define AT1_MI_CpuFill16                     FUN_020654b4
#define AT1_MI_CpuCopy16                     FUN_020654dc
#define AT1_MI_CpuCopy32                     FUN_0206552c
#define MI_CpuCopyFast                       FUN_020655d8
#define AT1_MI_CpuFill8                      FUN_020656b8
#define AT1_MI_CpuCopy8                      FUN_02065774
#define Upper_Snprintf                       FUN_020662b4
#define OS_Sleep                             FUN_02066c68
#define OS_ReceiveMessage                    FUN_02066fc8
#define OS_LockMutex                         FUN_0206719c
#define OS_UnlockMutex                       FUN_02067220
#define AT1_DC_FlushRange                    FUN_0206740c
#define OS_CreateAlarm                       FUN_02067fd8
#define OS_SetAlarm                          FUN_02068114
#define OS_CancelAlarm                       FUN_020681f0
#define AT1_OS_DisableInterrupts             FUN_020683d4
#define AT1_OS_RestoreInterrupts             FUN_020683e8
#define RTC_GetTime                          FUN_02068be8
#define DwcNvram_UnpackUserId                FUN_020e9ebc
#define DwcNet_IsValidUnicastOctet           FUN_020ea1ec

/* ---- ov015 lower-half (WifiPlayA) function bridges ---- */
#define WifiPlayA_AossAlloc                      FUN_overlay_15__0211e640
#define WifiPlayA_AossFree                       FUN_overlay_15__0211e650
#define WifiPlayA_AossStartSession               FUN_overlay_15__0211e660
#define WifiPlayA_AossRunHandshake               FUN_overlay_15__0211e750
#define WifiPlayA_AossAdvanceMaskedBits          FUN_overlay_15__0211f168
#define WifiPlayA_AossFreeBuffers                FUN_overlay_15__0211f180
#define WifiPlayA_AossInitContext                FUN_overlay_15__0211f1ac
#define WifiPlayA_AossSetStatus                  FUN_overlay_15__0211f204
#define WifiPlayA_AossGetStatus                  FUN_overlay_15__0211f210
#define WifiPlayA_AossParseApProfile             FUN_overlay_15__0211f21c
#define WifiPlayA_IsPrintableAscii               FUN_overlay_15__0211f414
#define WifiPlayA_AossSelectApRecord             FUN_overlay_15__0211f438
#define WifiPlayA_AossBuildDefaultSsid           FUN_overlay_15__0211f4b4
#define WifiPlayA_AossFillMacPrefixTable         FUN_overlay_15__0211f4f8
#define WifiPlayA_AossNotifyState                FUN_overlay_15__0211f528
#define WifiPlayA_AossHandleHelloPacket          FUN_overlay_15__0211f554
#define WifiPlayA_AossHandleOfferPacket          FUN_overlay_15__0211f5f4
#define WifiPlayA_AossHandleKeyPacket            FUN_overlay_15__0211f6d0
#define WifiPlayA_AossHandleConfigPacket         FUN_overlay_15__0211f7a8
#define WifiPlayA_AossDecryptPacket              FUN_overlay_15__0211f84c
#define WifiPlayA_AossVerifyPeerToken            FUN_overlay_15__0211f940
#define WifiPlayA_AossCheckSeqDelta              FUN_overlay_15__0211f984
#define WifiPlayA_AossParseKeyTlv                FUN_overlay_15__0211f9d0
#define WifiPlayA_ReadBeUint                     FUN_overlay_15__0211fa8c
#define WifiPlayA_AossParseConfigTlv             FUN_overlay_15__0211fab0
#define WifiPlayA_AossParseSecurityTlv           FUN_overlay_15__0211fc04
#define WifiPlayA_AossReadSubRecord              FUN_overlay_15__0211fcbc
#define WifiPlayA_AossExtractApEntries           FUN_overlay_15__0211fcec
#define WifiPlayA_AossHasFlagBit4                FUN_overlay_15__0211fdfc
#define WifiPlayA_AossDispatchCommand            FUN_overlay_15__0211fe0c
#define WifiPlayA_AossSendKeyRequest             FUN_overlay_15__0211fe60
#define WifiPlayA_AossSendConfigAck              FUN_overlay_15__0211ffa4
#define WifiPlayA_AossSendHelloRequest           FUN_overlay_15__02120080
#define WifiPlayA_AossWritePacketHeader          FUN_overlay_15__021200ec
#define WifiPlayA_AossProtectPayload             FUN_overlay_15__02120178
#define WifiPlayA_AossBuildFrame                 FUN_overlay_15__021201cc
#define WifiPlayA_AossSendUdpPacket              FUN_overlay_15__02120224
#define WifiPlayA_AossRc4Encrypt                 FUN_overlay_15__0212028c
#define WifiPlayA_AossRc4DecryptVerify           FUN_overlay_15__02120308
#define WifiPlayA_Rc4Init                        FUN_overlay_15__02120390
#define WifiPlayA_Rc4Crypt                       FUN_overlay_15__021203f4
#define WifiPlayA_Rc4NextByte                    FUN_overlay_15__02120420
#define WifiPlayA_CalcCrc8                       FUN_overlay_15__02120460
#define WifiPlayA_UpdateCrc32                    FUN_overlay_15__02120488
#define WifiPlayA_InitCrc32Table                 FUN_overlay_15__021204c0
#define WifiPlayA_AossScrambleBuffer             FUN_overlay_15__021204f8
#define WifiPlayA_AossXorHalfKey                 FUN_overlay_15__02120574
#define WifiPlayA_AossInterleaveHalves           FUN_overlay_15__021205a8
#define WifiPlayA_AossSwapHalves                 FUN_overlay_15__021205cc
#define WifiPlayA_AossStartupNetwork             FUN_overlay_15__02120624
#define WifiPlayA_AossCleanupNetwork             FUN_overlay_15__0212067c
#define WifiPlayA_MemCmp                         FUN_overlay_15__021206a0
#define WifiPlayA_MemCpy                         FUN_overlay_15__021206c0
#define WifiPlayA_MemSet                         FUN_overlay_15__021206d0
#define WifiPlayA_SockRecvFrom                   FUN_overlay_15__021206dc
#define WifiPlayA_SockSelect                     FUN_overlay_15__021206f0
#define WifiPlayA_SockSendTo                     FUN_overlay_15__02120744
#define WifiPlayA_SockSetOpt                     FUN_overlay_15__02120754
#define WifiPlayA_SockOpen                       FUN_overlay_15__02120758
#define WifiPlayA_SockBind                       FUN_overlay_15__02120760
#define WifiPlayA_SockClose                      FUN_overlay_15__0212076c
#define WifiPlayA_Htonl                          FUN_overlay_15__02120774
#define WifiPlayA_Htons                          FUN_overlay_15__0212079c
#define WifiPlayA_Ntohl                          FUN_overlay_15__021207b4
#define WifiPlayA_Ntohs                          FUN_overlay_15__021207dc
#define WifiPlayA_StrLen                         FUN_overlay_15__021207f4
#define WifiPlayA_AossNextRandom                 FUN_overlay_15__02120808
#define WifiPlayA_WcmResetApInfo                 FUN_overlay_15__02120878
#define WifiPlayA_WcmSetApTag                    FUN_overlay_15__02120884
#define WifiPlayA_WcmParseBeacon                 FUN_overlay_15__0212088c
#define WifiPlayA_WcmCopySsid                    FUN_overlay_15__02120918
#define WifiPlayA_WcmStoreApEntry                FUN_overlay_15__0212093c
#define WifiPlayA_WcmDisconnectSync              FUN_overlay_15__02120ad0
#define WifiPlayA_WcmScanAccessPoints            FUN_overlay_15__02120b08
#define WifiPlayA_WcmConnectToAp                 FUN_overlay_15__02120c80
#define WifiPlayA_SleepMs                        FUN_overlay_15__02120e50
#define WifiPlayA_WcmNotifyEvent                 FUN_overlay_15__02120e58
#define WifiPlayA_WcmWaitIdle                    FUN_overlay_15__02121124
#define WifiPlayA_WcmSnapshotApList              FUN_overlay_15__0212118c
#define WifiPlayA_WcmStartSearch                 FUN_overlay_15__021211d0
#define WifiPlayA_WcmStopSearch                  FUN_overlay_15__021212c0
#define WifiPlayA_WcmDisconnect                  FUN_overlay_15__021212fc
#define WifiPlayA_WcmStartConnect                FUN_overlay_15__0212138c
#define WifiPlayA_WfcMutexAlloc                  FUN_overlay_15__02121b44
#define WifiPlayA_WfcMutexFree                   FUN_overlay_15__02121b74
#define WifiPlayA_UdpSendToAddr                  FUN_overlay_15__0212231c
#define WifiPlayA_UdpBroadcast                   FUN_overlay_15__02122334
#define WifiPlayA_BusyIconCreate                 FUN_overlay_15__02124cb0
#define WifiPlayA_BusyIconDestroy                FUN_overlay_15__02124d40
#define WifiPlayA_BusyIconTick                   FUN_overlay_15__02124d68
#define WifiPlayA_FooterBarCreate                FUN_overlay_15__02124df4
#define WifiPlayA_FooterBarClose                 FUN_overlay_15__02124e94
#define WifiPlayA_FooterBarGetResult             FUN_overlay_15__02124eb4
#define WifiPlayA_FooterBarSetResultIfEmpty      FUN_overlay_15__02124ec4
#define WifiPlayA_FooterBarSetResult             FUN_overlay_15__02124edc
#define WifiPlayA_FooterBarIsIdle                FUN_overlay_15__02124ee8
#define WifiPlayA_FooterBarDisable               FUN_overlay_15__02124f08
#define WifiPlayA_FooterBarEnable                FUN_overlay_15__02124f18
#define WifiPlayA_FooterBarSetY                  FUN_overlay_15__02124f28
#define WifiPlayA_FooterBarSlideInTask           FUN_overlay_15__02124f88
#define WifiPlayA_FooterBarSlideOutTask          FUN_overlay_15__021250ec
#define WifiPlayA_FooterBarCleanupTask           FUN_overlay_15__02125128
#define WifiPlayA_DialogOpen                     FUN_overlay_15__02125214
#define WifiPlayA_DialogClose                    FUN_overlay_15__02125298
#define WifiPlayA_ResolveLocalizedPath           FUN_overlay_15__021252bc
#define WifiPlayA_LoadAssetWithCallback          FUN_overlay_15__021252f8
#define WifiPlayA_ShowStepBanner                 FUN_overlay_15__02125320
#define WifiPlayA_ShowFooterForMode              FUN_overlay_15__0212534c
#define WifiPlayA_DrawMessageById                FUN_overlay_15__0212536c
#define WifiPlayA_DrawLabeledMessage             FUN_overlay_15__021253b4
#define WifiPlayA_IsTouchInBackButton            FUN_overlay_15__02125430
#define WifiPlayA_CursorShowPair                 FUN_overlay_15__0212546c
#define WifiPlayA_CursorShowBox                  FUN_overlay_15__021254e0
#define WifiPlayA_CursorClear                    FUN_overlay_15__02125570
#define WifiPlayA_LoadSubBgScreen                FUN_overlay_15__021255f8
#define WifiPlayA_LoadSubBgAltStep               FUN_overlay_15__02125638
#define WifiPlayA_LoadSubBgStep                  FUN_overlay_15__0212564c
#define WifiPlayA_SubBgUploadTask                FUN_overlay_15__02125660
#define WifiPlayA_SpinnerCreate                  FUN_overlay_15__02125688
#define WifiPlayA_SpinnerDestroy                 FUN_overlay_15__02125704
#define WifiPlayA_AlphaKbdCreate                 FUN_overlay_15__021257a8
#define WifiPlayA_AlphaKbdClose                  FUN_overlay_15__02125a10
#define WifiPlayA_AlphaKbdGetChar                FUN_overlay_15__02125a3c
#define WifiPlayA_AlphaKbdSetModeFlagA           FUN_overlay_15__02125a4c
#define WifiPlayA_AlphaKbdSetModeFlagB           FUN_overlay_15__02125a60
#define WifiPlayA_AlphaKbdIsOpen                 FUN_overlay_15__02125a70
#define WifiPlayA_AlphaKbdSlideInRow0            FUN_overlay_15__02125a84
#define WifiPlayA_AlphaKbdSlideInRow1            FUN_overlay_15__02125aec
#define WifiPlayA_AlphaKbdSlideInRow2            FUN_overlay_15__02125b54
#define WifiPlayA_AlphaKbdSlideInRow3            FUN_overlay_15__02125bc0
#define WifiPlayA_AlphaKbdSlideInRow4            FUN_overlay_15__02125c2c
#define WifiPlayA_AlphaKbdOnTouchPress           FUN_overlay_15__02125ca0
#define WifiPlayA_AlphaKbdOnTouchRelease         FUN_overlay_15__02125ddc
#define WifiPlayA_AlphaKbdToggleSymbols          FUN_overlay_15__02125fb8
#define WifiPlayA_AlphaKbdToggleCaps             FUN_overlay_15__02125fe0
#define WifiPlayA_AlphaKbdOnTouchHold            FUN_overlay_15__02126008
#define WifiPlayA_AlphaKbdSetHighlight           FUN_overlay_15__0212614c
#define WifiPlayA_AlphaKbdHandleButtons          FUN_overlay_15__02126184
#define WifiPlayA_AlphaKbdPositionGroup          FUN_overlay_15__02126314
#define WifiPlayA_AlphaKbdSwitchBank             FUN_overlay_15__021264a8
#define WifiPlayA_AlphaKbdSetKeyState            FUN_overlay_15__0212650c
#define WifiPlayA_AlphaKbdUpdateCursor           FUN_overlay_15__0212659c
#define WifiPlayA_AlphaKbdMoveCursor             FUN_overlay_15__02126634
#define WifiPlayA_AlphaKbdSlideOutRow4           FUN_overlay_15__02126908
#define WifiPlayA_AlphaKbdSlideOutRow3           FUN_overlay_15__02126960
#define WifiPlayA_AlphaKbdSlideOutRow2           FUN_overlay_15__021269b0
#define WifiPlayA_AlphaKbdSlideOutRow1           FUN_overlay_15__02126a00
#define WifiPlayA_AlphaKbdSlideOutRow0           FUN_overlay_15__02126a4c
#define WifiPlayA_NumKbdCreate                   FUN_overlay_15__02126b38
#define WifiPlayA_NumKbdClose                    FUN_overlay_15__02126d50
#define WifiPlayA_NumKbdGetChar                  FUN_overlay_15__02126d74
#define WifiPlayA_NumKbdSetModeFlagA             FUN_overlay_15__02126d84
#define WifiPlayA_NumKbdSetModeFlagB             FUN_overlay_15__02126d94
#define WifiPlayA_NumKbdSetModeFlagC             FUN_overlay_15__02126da4
#define WifiPlayA_NumKbdIsOpen                   FUN_overlay_15__02126db4
#define WifiPlayA_NumKbdSlideInRow0              FUN_overlay_15__02126dc8
#define WifiPlayA_NumKbdSlideInRow1              FUN_overlay_15__02126e20
#define WifiPlayA_NumKbdSlideInRow2              FUN_overlay_15__02126e78
#define WifiPlayA_NumKbdSlideInRow3              FUN_overlay_15__02126ed0
#define WifiPlayA_NumKbdSlideInRow4              FUN_overlay_15__02126f28
#define WifiPlayA_NumKbdOnTouchPress             FUN_overlay_15__02126f88
#define WifiPlayA_NumKbdOnTouchRelease           FUN_overlay_15__021270ac
#define WifiPlayA_NumKbdOnTouchHold              FUN_overlay_15__021271d0
#define WifiPlayA_NumKbdSetHighlight             FUN_overlay_15__02127318
#define WifiPlayA_NumKbdHandleButtons            FUN_overlay_15__0212734c
#define WifiPlayA_NumKbdPositionGroup            FUN_overlay_15__02127468
#define WifiPlayA_NumKbdSetKeyState              FUN_overlay_15__021275e8
#define WifiPlayA_NumKbdUpdateCursor             FUN_overlay_15__02127674
#define WifiPlayA_NumKbdMoveCursor               FUN_overlay_15__021276d4
#define WifiPlayA_NumKbdSlideOutRow4             FUN_overlay_15__02127758
#define WifiPlayA_NumKbdSlideOutRow3             FUN_overlay_15__021277a4
#define WifiPlayA_NumKbdSlideOutRow2             FUN_overlay_15__021277e8
#define WifiPlayA_NumKbdSlideOutRow1             FUN_overlay_15__0212782c
#define WifiPlayA_NumKbdSlideOutRow0             FUN_overlay_15__02127870
#define WifiPlayA_NumKbdCleanupTask              FUN_overlay_15__021278b4
#define WifiPlayA_SceneSetNext                   FUN_overlay_15__02127de4
#define WifiPlayA_SceneSetBannerModes            FUN_overlay_15__02127df0
#define WifiPlayA_SceneGetBannerModes            FUN_overlay_15__02127dfc
#define WifiPlayA_SceneSetSubModes               FUN_overlay_15__02127e18
#define WifiPlayA_SceneGetSubModes               FUN_overlay_15__02127e24
#define WifiPlayA_SceneGetCurrent                FUN_overlay_15__02127e40
#define WifiPlayA_SceneGetLanguageNibble         FUN_overlay_15__02127e4c
#define WifiPlayA_SceneHasOptionMask             FUN_overlay_15__02127e5c
#define WifiPlayA_MsgTableGetString              FUN_overlay_15__02127f30
#define WifiPlayA_MsgTablePatchDigit             FUN_overlay_15__02127f40
#define WifiPlayA_ConnTestStartPoll              FUN_overlay_15__02128000
#define WifiPlayA_ConnTestPollTask               FUN_overlay_15__02128014
#define WifiPlayA_ConnTestIsClosed               FUN_overlay_15__0212803c
#define WifiPlayA_ConnTestSetStatus              FUN_overlay_15__02128050
#define WifiPlayA_ConnTestAbort                  FUN_overlay_15__02128064
#define WifiPlayA_ConnTestGetWorkBuf             FUN_overlay_15__0212806c
#define WifiPlayA_OptionsScreenEnter             FUN_overlay_15__0212905c
#define WifiPlayA_OptionsScreenLoadAssets        FUN_overlay_15__021290ec
#define WifiPlayA_OptionsScreenInput             FUN_overlay_15__02129280
#define WifiPlayA_OptionsScreenIdle              FUN_overlay_15__0212931c
#define WifiPlayA_OptionsScreenConfirm           FUN_overlay_15__02129320
#define WifiPlayA_OptionsScreenMoveCursor        FUN_overlay_15__0212949c
#define WifiPlayA_OptionsScreenApplyPalette      FUN_overlay_15__021294f8
#define WifiPlayA_UserInfoScreenEnter            FUN_overlay_15__02129540
#define WifiPlayA_UserInfoScreenIdleA            FUN_overlay_15__021295e4
#define WifiPlayA_UserInfoScreenIdleB            FUN_overlay_15__021295e8
#define WifiPlayA_SysInfoScreenEnter             FUN_overlay_15__021296e4
#define WifiPlayA_SysInfoScreenInput             FUN_overlay_15__02129794
#define WifiPlayA_SysInfoScreenIdle              FUN_overlay_15__021297a8
#define WifiPlayA_SysInfoScreenExit              FUN_overlay_15__021297ac
#define WifiPlayA_EraseNoticeScreenEnter         FUN_overlay_15__0212984c
#define WifiPlayA_EraseNoticeScreenInput         FUN_overlay_15__02129904
#define WifiPlayA_EraseNoticeScreenIdle          FUN_overlay_15__02129918
#define WifiPlayA_EraseNoticeScreenExit          FUN_overlay_15__0212991c
#define WifiPlayA_EraseConfirmScreenEnter        FUN_overlay_15__021299e4
#define WifiPlayA_EraseConfirmScreenInput        FUN_overlay_15__02129abc
#define WifiPlayA_EraseConfirmScreenIdle         FUN_overlay_15__02129ae0
#define WifiPlayA_EraseConfirmScreenCommit       FUN_overlay_15__02129ae4
#define WifiPlayA_TimedNoticeScreenEnter         FUN_overlay_15__02129c10
#define WifiPlayA_TimedNoticeScreenIdle          FUN_overlay_15__02129ca8
#define WifiPlayA_TimedNoticeScreenTick          FUN_overlay_15__02129d18
#define WifiPlayA_TransferConfirmScreenEnter     FUN_overlay_15__02129d64
#define WifiPlayA_TransferConfirmScreenInput     FUN_overlay_15__02129e58
#define WifiPlayA_TransferConfirmScreenIdle      FUN_overlay_15__02129e7c
#define WifiPlayA_TransferConfirmScreenCommit    FUN_overlay_15__02129e80
#define WifiPlayA_TransferWaitScreenEnter        FUN_overlay_15__0212a008
#define WifiPlayA_TransferWaitScreenIdleA        FUN_overlay_15__0212a0fc
#define WifiPlayA_TransferWaitScreenIdleB        FUN_overlay_15__0212a100
#define WifiPlayA_TransferOnComplete             FUN_overlay_15__0212a488
#define WifiPlayA_ApListRefreshRows              FUN_overlay_15__0212b318
#define WifiPlayA_ApListDrawSsidRow              FUN_overlay_15__0212b380
#define WifiPlayA_ApListUpdateRowIcons           FUN_overlay_15__0212b454
#define WifiPlayA_ApListUpdateScrollOam          FUN_overlay_15__0212b4b0
#define WifiPlayA_ApListOnScrollEvent            FUN_overlay_15__0212b5b0
#define WifiPlayA_ApListUpdateCursor             FUN_overlay_15__0212b654
#define WifiPlayA_TextInputInit                  FUN_overlay_15__0212b864
#define WifiPlayA_TextInputScreenEnter           FUN_overlay_15__0212b934
#define WifiPlayA_TextInputHandleKey             FUN_overlay_15__0212ba64
#define WifiPlayA_TextInputIdle                  FUN_overlay_15__0212bb90
#define WifiPlayA_TextInputDrawField             FUN_overlay_15__0212bd0c
#define WifiPlayA_TextInputUpdateCaret           FUN_overlay_15__0212bda0
#define WifiPlayA_TextInputCheckDone             FUN_overlay_15__0212be2c
#define WifiPlayA_TextInputValidateSave          FUN_overlay_15__0212be9c
#define WifiPlayA_IpInputInit                    FUN_overlay_15__0212bfc4
#define WifiPlayA_IpInputScreenEnter             FUN_overlay_15__0212c0bc
#define WifiPlayA_IpInputHandleKey               FUN_overlay_15__0212c1f8
#define WifiPlayA_IpInputCheckOctetLimit         FUN_overlay_15__0212c3e8
#define WifiPlayA_IpInputIdle                    FUN_overlay_15__0212c44c
#define WifiPlayA_IpInputDrawOctets              FUN_overlay_15__0212c55c
#define WifiPlayA_IpInputUpdateCaret             FUN_overlay_15__0212c5dc
#define WifiPlayA_IpInputNormalizeZeros          FUN_overlay_15__0212c6c0
#define WifiPlayA_IpInputValidateSave            FUN_overlay_15__0212c708
#define WifiPlayA_ErrorScreenEnter               FUN_overlay_15__0212c84c
#define WifiPlayA_ErrorScreenDraw                FUN_overlay_15__0212c89c
#define WifiPlayA_ErrorScreenInput               FUN_overlay_15__0212cb70
#define WifiPlayA_ErrorScreenIdle                FUN_overlay_15__0212cb84
#define WifiPlayA_ErrorScreenExit                FUN_overlay_15__0212cb88
#define WifiPlayA_ErrorScreenSetReturnScene      FUN_overlay_15__0212cc6c
#define WifiPlayA_ManualSettingsLoadAssets       FUN_overlay_15__0212cdc8
#define WifiPlayA_ManualSettingsResetScroll      FUN_overlay_15__0212cf0c
#define WifiPlayA_ManualSettingsInput            FUN_overlay_15__0212cf98
#define WifiPlayA_ManualSettingsPollAction       FUN_overlay_15__0212d134
#define WifiPlayA_ManualSettingsActivateItem     FUN_overlay_15__0212d190
#define WifiPlayA_ManualSettingsSetAutoFlag      FUN_overlay_15__0212d294
#define WifiPlayA_ManualSettingsSetSubMode       FUN_overlay_15__0212d2e4
#define WifiPlayA_ManualSettingsTick             FUN_overlay_15__0212d30c
#define WifiPlayA_ManualSettingsRefreshRows      FUN_overlay_15__0212d6f8
#define WifiPlayA_ManualSettingsDrawItemValue    FUN_overlay_15__0212d770
#define WifiPlayA_ManualSettingsDrawItemState    FUN_overlay_15__0212d87c
#define WifiPlayA_ManualSettingsIsItemEnabled    FUN_overlay_15__0212d964
#define WifiPlayA_ManualSettingsSetToggleOam     FUN_overlay_15__0212d9cc
#define WifiPlayA_ManualSettingsDrawStringRow    FUN_overlay_15__0212da74
#define WifiPlayA_ManualSettingsDrawIpRow        FUN_overlay_15__0212db3c
#define WifiPlayA_ManualSettingsUpdateScrollOam  FUN_overlay_15__0212db94
#define WifiPlayA_ManualSettingsTouchHitTest     FUN_overlay_15__0212dcf0
#define WifiPlayA_ManualSettingsFindVisibleRow   FUN_overlay_15__0212de6c
#define WifiPlayA_ManualSettingsRowToItem        FUN_overlay_15__0212de98
#define WifiPlayA_ManualSettingsOnScrollEvent    FUN_overlay_15__0212df28
#define WifiPlayA_ManualSettingsUpdateBox        FUN_overlay_15__0212df88
#define WifiPlayA_ManualSettingsDrawActionBox    FUN_overlay_15__0212dfe0
#define WifiPlayA_ManualSettingsRefreshHighlight FUN_overlay_15__0212e064
#define WifiPlayA_ManualSettingsSelectItem       FUN_overlay_15__0212e0d8
#define WifiPlayA_ManualSettingsMoveCursor       FUN_overlay_15__0212e0f8
#define WifiPlayA_ManualSettingsSyncActionIcon   FUN_overlay_15__0212e2c4
#define WifiPlayA_ManualSettingsRefreshChoices   FUN_overlay_15__0212e314

/* ---- ov015 external/upper-half function bridges ---- */
#define WifiPlayA_WcmNotifyScanDone              FUN_overlay_15__02120960
#define WifiPlayA_SpinnerTick                    FUN_overlay_15__02125730
#define WifiPlayA_AlphaKbdUpdateTask             FUN_overlay_15__02125c8c
#define WifiPlayA_AlphaKbdCleanupTask            FUN_overlay_15__02126a98
#define WifiPlayA_OptionsScreenCleanup           FUN_overlay_15__021291f0
#define WifiPlayA_OptionsScreenTransition        FUN_overlay_15__02129390
#define WifiPlayA_ErasePerformReset              FUN_overlay_15__02129b18
#define WifiPlayA_TransferStartTask              FUN_overlay_15__02129eb8
#define WifiPlayA_TextInputCleanup               FUN_overlay_15__0212b9b4
#define WifiPlayA_TextInputExit                  FUN_overlay_15__0212bb94
#define WifiPlayA_IpInputCleanup                 FUN_overlay_15__0212c13c
#define WifiPlayA_IpInputExit                    FUN_overlay_15__0212c450
#define WifiPlayA_ManualSettingsScrollAnim       FUN_overlay_15__0212d494
#define WifiPlayA_ManualSettingsScrollStep       FUN_overlay_15__0212deb0
#define WifiPlayA_ManualSettingsValidateConfig   FUN_overlay_15__0212e380
#define WifiPlayA_ManualSettingsCommitAndExit    FUN_overlay_15__0212e3fc
#define WifiPlayB_FadeStart                      FUN_overlay_15__02130f80
#define WifiPlayB_FadeIsBusy                     FUN_overlay_15__02130fe0
#define WifiPlayB_BgScreenWriteRect              FUN_overlay_15__02130ff4
#define WifiPlayB_BgPaletteCopySlot              FUN_overlay_15__02131064
#define WifiPlayB_ScrollbarGetPos                FUN_overlay_15__0213119c
#define WifiPlayB_ScrollbarIsDragging            FUN_overlay_15__021311a8
#define WifiPlayB_ScrollbarSetCallback           FUN_overlay_15__021311b4
#define WifiPlayB_ScrollbarReset                 FUN_overlay_15__021311bc
#define WifiPlayB_ScrollbarSync                  FUN_overlay_15__021311cc
#define WifiPlayB_ConfigGetActiveSlot            FUN_overlay_15__021318ac
#define WifiPlayB_ConfigSetSlotFlagA             FUN_overlay_15__021318bc
#define WifiPlayB_ConfigSetSlotFlagB             FUN_overlay_15__021318d0
#define WifiPlayB_NvramReadUserId                FUN_overlay_15__02131a9c
#define WifiPlayB_FormatHexText                  FUN_overlay_15__021320a8
#define WifiPlayB_SoundPlaySe                    FUN_overlay_15__02132190
#define WifiPlayB_SoundStopAll                   FUN_overlay_15__021321d4
#define WifiPlayB_TopBannerShow                  FUN_overlay_15__021321f0
#define WifiPlayB_StepIconSetMode                FUN_overlay_15__0213257c
#define WifiPlayB_StepHeaderLoad                 FUN_overlay_15__021328b0
#define WifiPlayB_PopupShow                      FUN_overlay_15__02132e00
#define WifiPlayB_PopupIsActive                  FUN_overlay_15__02133040
#define WifiPlayB_ConnTestStep                   FUN_overlay_15__02134970
#define WifiPlayB_ConnTestCancel                 FUN_overlay_15__02134ab0
#define WifiPlayB_AssetLoadDecompress            FUN_overlay_15__0213553c
#define WifiPlayB_AssetRelease                   FUN_overlay_15__021355e0
#define WifiPlayB_OamPoolAlloc                   FUN_overlay_15__02135718
#define WifiPlayB_SpriteDestroy                  FUN_overlay_15__02135820
#define WifiPlayB_SpriteGetOam                   FUN_overlay_15__0213587c
#define WifiPlayB_SpriteSetAttrs                 FUN_overlay_15__02135888
#define WifiPlayB_SpriteSetPriority              FUN_overlay_15__0213590c
#define WifiPlayB_SpriteSetPos                   FUN_overlay_15__0213596c
#define WifiPlayB_SpriteSetPalette               FUN_overlay_15__02135a10
#define WifiPlayB_SpriteGetPos                   FUN_overlay_15__02135a54
#define WifiPlayB_SpriteApplyCell                FUN_overlay_15__02135aac
#define WifiPlayB_SpriteGetCellBase              FUN_overlay_15__02135af8
#define WifiPlayB_SpriteCreate                   FUN_overlay_15__02135b14
#define WifiPlayB_CanvasCreate                   FUN_overlay_15__02135ee8
#define WifiPlayB_CanvasDestroy                  FUN_overlay_15__02135f78
#define WifiPlayB_CanvasGetShared                FUN_overlay_15__02135f98
#define WifiPlayB_CanvasClearShared              FUN_overlay_15__0213614c
#define WifiPlayB_CanvasDrawString               FUN_overlay_15__02136168
#define WifiPlayB_CanvasDrawGlyph                FUN_overlay_15__02136208
#define WifiPlayB_CanvasDrawWrapped              FUN_overlay_15__0213627c
#define WifiPlayB_CanvasInvokeVfunc              FUN_overlay_15__021362f8
#define WifiPlayB_CanvasBindSprite               FUN_overlay_15__02136304
#define WifiPlayB_CanvasFlush                    FUN_overlay_15__02136368
#define WifiPlayB_RectAddOffset                  FUN_overlay_15__021363a4
#define WifiPlayB_HeapAlloc                      FUN_overlay_15__021366c4
#define WifiPlayB_HeapFree                       FUN_overlay_15__021366dc
#define WifiPlayB_InputIsTriggered               FUN_overlay_15__02136978
#define WifiPlayB_InputIsRepeat                  FUN_overlay_15__021369a8
#define WifiPlayB_InputIsHeld                    FUN_overlay_15__021369d8
#define WifiPlayB_TouchIsHeldInRect              FUN_overlay_15__02136a08
#define WifiPlayB_TouchIsPressedInRect           FUN_overlay_15__02136a68
#define WifiPlayB_TouchIsReleasedInRect          FUN_overlay_15__02136b28
#define WifiPlayB_TouchIsHeldInBox               FUN_overlay_15__02136b88
#define WifiPlayB_OamPoolFree                    FUN_overlay_15__02136e60
#define WifiPlayB_StrNLen                        FUN_overlay_15__02137084
#define WifiPlayB_AsciiToUtf16                   FUN_overlay_15__0213709c
#define WifiPlayB_TaskCreate                     FUN_overlay_15__021373d8
#define WifiPlayB_TaskSetCallback                FUN_overlay_15__0213743c
#define WifiPlayB_TaskDestroySelf                FUN_overlay_15__02137440
#define WifiPlayB_TaskDestroy                    FUN_overlay_15__02137458
#define WifiPlayA_WcmAlarmCb                     func_02120960

/* ---- ov015 global symbol bridges ---- */
#define g_WifiPlayA_WcmScanParamA                DAT_020ec174
#define g_WifiPlayA_WcmScanParamB                DAT_020ec17c
#define g_WifiPlayA_SocStartupConfig             DAT_021070a4
#define g_WifiPlayA_BusyIconPtrAddr              DAT_a_0213e784
#define g_WifiPlayA_FooterBarPtrAddr             DAT_a_0213e788
#define g_WifiPlayA_SpinnerPtrAddr               DAT_a_0213e7d8
#define g_WifiPlayA_NumKbdPtrAddr                DAT_a_0213e7e0
#define g_WifiPlayA_WcmCallbackThumb             DAT_overlay_15__02120e6d
#define g_WifiPlayA_FooterBarInputThumb          DAT_overlay_15__02124fc9
#define g_WifiPlayA_NumKbdInputThumb             DAT_overlay_15__02126f75
#define g_WifiPlayA_SysInfoReturnScene           DAT_overlay_15__021297c9
#define g_WifiPlayA_EraseNoticeReturnScene       DAT_overlay_15__02129939
#define g_WifiPlayA_TimedNoticeReturnScene       DAT_overlay_15__02129cad
#define g_WifiPlayA_TransferDoneScene            DAT_overlay_15__0212a369
#define g_WifiPlayA_TextInputSceneA              DAT_overlay_15__0212b9ed
#define g_WifiPlayA_TextInputSceneB              DAT_overlay_15__0212bc55
#define g_WifiPlayA_ErrorDefaultReturnScene      DAT_overlay_15__0212cba5
#define g_WifiPlayA_AossRetryConfig              DAT_overlay_15__02137540
#define g_WifiPlayA_BusyIconAnimTable            DAT_overlay_15__02139d74
#define g_WifiPlayA_FooterBarBtnOffsets          DAT_overlay_15__02139d80
#define g_WifiPlayA_FooterBarCellIds             DAT_overlay_15__02139d88
#define g_WifiPlayA_FooterBarBtnCoords           DAT_overlay_15__02139d96
#define g_WifiPlayA_FooterBarBtnCounts           DAT_overlay_15__02139da4
#define g_WifiPlayA_BackButtonRect               DAT_overlay_15__02139dbc
#define g_WifiPlayA_LabeledMsgCoords             DAT_overlay_15__02139dd8
#define g_WifiPlayA_LangPrefixChars              DAT_overlay_15__02139df4
#define g_WifiPlayA_BracketCellIds               DAT_overlay_15__02139dfc
#define g_WifiPlayA_SpinnerCellIds               DAT_overlay_15__02139e08
#define g_WifiPlayA_AlphaKbdKeyPalNormal         DAT_overlay_15__02139e10
#define g_WifiPlayA_AlphaKbdKeyPalPressed        DAT_overlay_15__02139e14
#define g_WifiPlayA_AlphaKbdKeyRectSize          DAT_overlay_15__02139e18
#define g_WifiPlayA_AlphaKbdBankKeyCodes         DAT_overlay_15__02139e1c
#define g_WifiPlayA_AlphaKbdSpecialSize          DAT_overlay_15__02139e20
#define g_WifiPlayA_AlphaKbdGroupCounts          DAT_overlay_15__02139e24
#define g_WifiPlayA_AlphaKbdMidSize              DAT_overlay_15__02139e28
#define g_WifiPlayA_AlphaKbdCharSize             DAT_overlay_15__02139e2c
#define g_WifiPlayA_AlphaKbdMidCoords            DAT_overlay_15__02139e40
#define g_WifiPlayA_AlphaKbdActionCoords         DAT_overlay_15__02139e48
#define g_WifiPlayA_AlphaKbdActionSizeA          DAT_overlay_15__02139e4c
#define g_WifiPlayA_AlphaKbdExtraCoords          DAT_overlay_15__02139e58
#define g_WifiPlayA_AlphaKbdExtraSize            DAT_overlay_15__02139e5c
#define g_WifiPlayA_AlphaKbdKeyCoords            DAT_overlay_15__02139e68
#define g_WifiPlayA_AlphaKbdCursorX              DAT_overlay_15__02139f24
#define g_WifiPlayA_AlphaKbdCursorY              DAT_overlay_15__02139f26
#define g_WifiPlayA_AlphaKbdNavTable             DAT_overlay_15__02139ff8
#define g_WifiPlayA_AlphaKbdSpecialCodes         DAT_overlay_15__0213a0cc
#define g_WifiPlayA_NumKbdKeyPalNormal           DAT_overlay_15__0213a0d4
#define g_WifiPlayA_NumKbdDigitLabels            DAT_overlay_15__0213a0d8
#define g_WifiPlayA_NumKbdSpecialSize            DAT_overlay_15__0213a0dc
#define g_WifiPlayA_NumKbdKeyPalPressed          DAT_overlay_15__0213a0e0
#define g_WifiPlayA_NumKbdDigitCodes             DAT_overlay_15__0213a0e4
#define g_WifiPlayA_NumKbdActionCodes            DAT_overlay_15__0213a0e8
#define g_WifiPlayA_NumKbdLayoutInfo             DAT_overlay_15__0213a0ec
#define g_WifiPlayA_NumKbdMidSize                DAT_overlay_15__0213a0f4
#define g_WifiPlayA_NumKbdExtraSize              DAT_overlay_15__0213a0f8
#define g_WifiPlayA_NumKbdMidCoords              DAT_overlay_15__0213a114
#define g_WifiPlayA_NumKbdExtraCoords            DAT_overlay_15__0213a11c
#define g_WifiPlayA_NumKbdKeySizes               DAT_overlay_15__0213a124
#define g_WifiPlayA_NumKbdKeyCoords              DAT_overlay_15__0213a13e
#define g_WifiPlayA_NumKbdCursorCoords           DAT_overlay_15__0213a166
#define g_WifiPlayA_NumKbdNavTable               DAT_overlay_15__0213a19e
#define g_WifiPlayA_NumKbdExtraCodes             DAT_overlay_15__0213a1d8
#define g_WifiPlayA_OptionsPalSlots              DAT_overlay_15__0213a228
#define g_WifiPlayA_OptionsBgPathA               DAT_overlay_15__0213a230
#define g_WifiPlayA_OptionsBgPathB               DAT_overlay_15__0213a246
#define g_WifiPlayA_OptionsTouchRects            DAT_overlay_15__0213a25e
#define g_WifiPlayA_OptionsCursorBox             DAT_overlay_15__0213a276
#define g_WifiPlayA_OptionsCursorRight           DAT_overlay_15__0213a278
#define g_WifiPlayA_OptionsCursorTop             DAT_overlay_15__0213a27a
#define g_WifiPlayA_OptionsCursorBottom          DAT_overlay_15__0213a27c
#define g_WifiPlayA_ApListBackRectX              DAT_overlay_15__0213a2e8
#define g_WifiPlayA_ApListBackRectY              DAT_overlay_15__0213a2ea
#define g_WifiPlayA_ApListBackRectW              DAT_overlay_15__0213a2ec
#define g_WifiPlayA_TextInputConfig              DAT_overlay_15__0213a318
#define g_WifiPlayA_TextInputMaxLen              DAT_overlay_15__0213a330
#define g_WifiPlayA_TextInputTitleIds            DAT_overlay_15__0213a334
#define g_WifiPlayA_IpInputLimits                DAT_overlay_15__0213a344
#define g_WifiPlayA_IpInputLoaders               DAT_overlay_15__0213a35c
#define g_WifiPlayA_ErrorCodeTable               DAT_overlay_15__0213a384
#define g_WifiPlayA_ErrorMsgTable                DAT_overlay_15__0213a390
#define g_WifiPlayA_ErrorLayoutX                 DAT_overlay_15__0213a3a0
#define g_WifiPlayA_ErrorLayoutY                 DAT_overlay_15__0213a3a2
#define g_WifiPlayA_ManualActionIcons            DAT_overlay_15__0213a3bc
#define g_WifiPlayA_ManualChoiceData             DAT_overlay_15__0213a3c0
#define g_WifiPlayA_ManualActionMap              DAT_overlay_15__0213a3dc
#define g_WifiPlayA_ManualActionRects            DAT_overlay_15__0213a3ea
#define g_WifiPlayA_ManualRowLabelIds            DAT_overlay_15__0213a3fa
#define g_WifiPlayA_ManualScrollTable            DAT_overlay_15__0213a44e
#define g_WifiPlayA_ManualActionLeft             DAT_overlay_15__0213a466
#define g_WifiPlayA_ManualActionTop              DAT_overlay_15__0213a468
#define g_WifiPlayA_ManualActionRight            DAT_overlay_15__0213a46a
#define g_WifiPlayA_ManualToggleTiles            DAT_overlay_15__0213a4a0
#define g_WifiPlayA_ManualTogglePals             DAT_overlay_15__0213a4ac
#define g_WifiPlayA_ManualToggleOffsets          DAT_overlay_15__0213a4b8
#define g_WifiPlayA_FullScreenRect               DAT_overlay_15__0213a81c
#define g_WifiPlayA_AossPacketTypeIds            DAT_overlay_15__0213a840
#define g_WifiPlayA_AossSessionVars              DAT_overlay_15__0213a844
#define g_WifiPlayA_AossBroadcastMac             DAT_overlay_15__0213a84c
#define g_WifiPlayA_AossDefaultSsid              DAT_overlay_15__0213a8a4
#define g_WifiPlayA_AossScrambleKey              DAT_overlay_15__0213a8b0
#define g_WifiPlayA_WcmSecurityFlags             DAT_overlay_15__0213a8b8
#define g_WifiPlayA_DialogAssetPath              DAT_overlay_15__0213a9b0
#define g_WifiPlayA_SubBgScreenPaths             DAT_overlay_15__0213ab94
#define g_WifiPlayA_AlphaKbdCharTables           DAT_overlay_15__0213abf8
#define g_WifiPlayA_AlphaKbdGlyphTable           DAT_overlay_15__0213ac04
#define g_WifiPlayA_AlphaKbdTouchMeta            DAT_overlay_15__0213ac10
#define g_WifiPlayA_OptionsStrA                  DAT_overlay_15__0213b0a4
#define g_WifiPlayA_OptionsStrB                  DAT_overlay_15__0213b0bc
#define g_WifiPlayA_UserInfoBgPath               DAT_overlay_15__0213b0d4
#define g_WifiPlayA_EraseConfirmBgPath           DAT_overlay_15__0213b0e8
#define g_WifiPlayA_TimedNoticeBgPath            DAT_overlay_15__0213b0fc
#define g_WifiPlayA_TransferConfirmBgPath        DAT_overlay_15__0213b110
#define g_WifiPlayA_TransferWaitBgPath           DAT_overlay_15__0213b124
#define g_WifiPlayA_TextInputBgPathA             DAT_overlay_15__0213b1bc
#define g_WifiPlayA_TextInputBgPathB             DAT_overlay_15__0213b1d0
#define g_WifiPlayA_TextInputBgPathC             DAT_overlay_15__0213b1e8
#define g_WifiPlayA_TextInputBgPathD             DAT_overlay_15__0213b200
#define g_WifiPlayA_IpInputDefaultFmt            DAT_overlay_15__0213b22c
#define g_WifiPlayA_IpInputBgPathA               DAT_overlay_15__0213b230
#define g_WifiPlayA_IpInputBgPathB               DAT_overlay_15__0213b244
#define g_WifiPlayA_IpInputBgPathC               DAT_overlay_15__0213b25c
#define g_WifiPlayA_IpInputBgPathD               DAT_overlay_15__0213b274
#define g_WifiPlayA_ErrorScreenBgPath            DAT_overlay_15__0213b2a4
#define g_WifiPlayA_ErrorCodeFmt                 DAT_overlay_15__0213b2b8
#define g_WifiPlayA_IpAddrFmt                    DAT_overlay_15__0213b32c
#define g_WifiPlayA_AossContext                  DAT_overlay_15__0213c2c0
#define g_WifiPlayA_AossPacketMeta               DAT_overlay_15__0213c2e0
#define g_WifiPlayA_AossPeerNonce                DAT_overlay_15__0213c2e4
#define g_WifiPlayA_AossWorkBufA                 DAT_overlay_15__0213c300
#define g_WifiPlayA_Crc32Table                   DAT_overlay_15__0213c580
#define g_WifiPlayA_AossSessionKey               DAT_overlay_15__0213c980
#define g_WifiPlayA_AossDecodedBlockA            DAT_overlay_15__0213c988
#define g_WifiPlayA_AossDecodedBlockB            DAT_overlay_15__0213cab8
#define g_WifiPlayA_AossDecodedBlockC            DAT_overlay_15__0213cbe8
#define g_WifiPlayA_AossDecodedBlockD            DAT_overlay_15__0213cc58
#define g_WifiPlayA_AossPeerMac                  DAT_overlay_15__0213d020
#define g_WifiPlayA_AossRc4SaltA                 DAT_overlay_15__0213d028
#define g_WifiPlayA_AossRc4SaltB                 DAT_overlay_15__0213d02a
#define g_WifiPlayA_AossCallbacks                DAT_overlay_15__0213d0a0
#define g_WifiPlayA_AossFreeCallback             DAT_overlay_15__0213d0ac
#define g_WifiPlayA_WcmMsgQueue                  DAT_overlay_15__0213d0c0
#define g_WifiPlayA_WcmDriverState               DAT_overlay_15__0213d200
#define g_WifiPlayA_WcmScanBssid                 DAT_overlay_15__0213d228
#define g_WifiPlayA_WcmScanSsid                  DAT_overlay_15__0213d230
#define g_WifiPlayA_WfcAllocHooks                DAT_overlay_15__0213d250
#define g_WifiPlayA_WfcAllocMutex                DAT_overlay_15__0213d2e4
#define g_WifiPlayA_BusyIconState                DAT_overlay_15__0213e784
#define g_WifiPlayA_FooterBarState               DAT_overlay_15__0213e788
#define g_WifiPlayA_DialogState                  DAT_overlay_15__0213e78c
#define g_WifiPlayA_PathScratchBuf               DAT_overlay_15__0213e790
#define g_WifiPlayA_CursorSprites                DAT_overlay_15__0213e7d0
#define g_WifiPlayA_SubBgScreenBuf               DAT_overlay_15__0213e7d4
#define g_WifiPlayA_SpinnerState                 DAT_overlay_15__0213e7d8
#define g_WifiPlayA_AlphaKbdState                DAT_overlay_15__0213e7dc
#define g_WifiPlayA_NumKbdState                  DAT_overlay_15__0213e7e0
#define g_WifiPlayA_SceneState                   DAT_overlay_15__0213e7ec
#define g_WifiPlayA_ConnTestState                DAT_overlay_15__0213e810
#define g_WifiPlayA_MsgArchive                   DAT_overlay_15__0213e818
#define g_WifiPlayA_OptionsState                 DAT_overlay_15__0213e828
#define g_WifiPlayA_EraseConfirmState            DAT_overlay_15__0213e838
#define g_WifiPlayA_TimedNoticeTimer             DAT_overlay_15__0213e83c
#define g_WifiPlayA_TransferConfirmState         DAT_overlay_15__0213e840
#define g_WifiPlayA_TransferStatus               DAT_overlay_15__0213e848
#define g_WifiPlayA_ApListState                  DAT_overlay_15__0213e858
#define g_WifiPlayA_TextInputState               DAT_overlay_15__0213e860
#define g_WifiPlayA_IpInputState                 DAT_overlay_15__0213e864
#define g_WifiPlayA_ErrorScreenState             DAT_overlay_15__0213e868
#define g_WifiPlayA_ManualSettingsState          DAT_overlay_15__0213e86c
#define g_WifiPlayA_WcmConnectCfgU16             G_overlay_15__0213d0e0
#define g_WifiPlayA_WcmMsgQueueRaw               data_overlay_15__0213d0c0
#define g_WifiPlayA_WcmConnectCfg                data_overlay_15__0213d0e0
#define g_WifiPlayA_WcmConnectKey                data_overlay_15__0213d1a0

/* ---- Shared & screen-local structures ---- */
typedef struct {
    unsigned char pad0[4];
    unsigned short len;
    unsigned char str[256];
    short fld_106;
    short fld_108;
    short f10a;
    short f10c;
    short f10e;
    unsigned char pad110[6];
    unsigned char status;
} WifiPlayA_Request_0211E660;
typedef struct {
    short a;
    short b;
} WifiPlayA_ShortPair_0211E750;
struct WifiPlayA_CfgG_0213c2c0_0211F21C {
    unsigned char pad[0x2c];
    unsigned int f2c;
    unsigned int fld_30;
};
typedef struct {
    int len;
    char name[0x4c];
    unsigned int flags;
} WifiPlayA_Rec_0211F438;
typedef struct {
    unsigned int count;
    WifiPlayA_Rec_0211F438 recs[64];
} WifiPlayA_RecList_0211F438;
struct WifiPlayA_S0213c2c0_0211F6D0 {
    unsigned char pad[0x2c];
    unsigned int f2c;
    unsigned int fld_30;
};
struct WifiPlayA_Hdr_0211F7A8 {
    unsigned char pad[0x10];
    unsigned char data[8];
};
struct WifiPlayA_S0213c2c0_0211F9D0 {
    unsigned char pad[0x34];
    unsigned int fld_34;
    unsigned int fld_38;
};
struct WifiPlayA_Dst_0211F9D0 {
    unsigned char fld_0[0x80];
    unsigned char fld_80[0x80];
    unsigned char fld_100[4];
};
struct WifiPlayA_DstFc04_0211FC04 {
    unsigned int fld_0;
    unsigned int len;
    unsigned char str[0x28];
    unsigned char bin[0x40];
};
struct WifiPlayA_SockAddrIn8_02120224 {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned int addr;
};
struct WifiPlayA_Rc4Ctx_0212028C {
    int i;
    int j;
    void *sbox;
    int len;
};
typedef struct { unsigned int i, j; void *buffer; unsigned int length; } WifiPlayA_State_02120308;
struct WifiPlayA_Rc4Ctx_02120390 {
    unsigned int i;
    unsigned int j;
    unsigned char *s;
    unsigned int n;
};
typedef struct { unsigned short mask; unsigned char value, padding; } WifiPlayA_Flag_088c_0212088C;
struct WifiPlayA_ScanEntry_02120B08 { unsigned char pad[192]; };
struct WifiPlayA_OutEntry_02120B08 { unsigned char pad[84]; };
struct WifiPlayA_OutList_02120B08 { int count; struct WifiPlayA_OutEntry_02120B08 entries[1]; };
typedef struct WifiPlayA_Address_02122334{unsigned char length,family;unsigned short port;unsigned ip;} WifiPlayA_Address_02122334;
typedef struct WifiPlayA_Local_02122334{unsigned ip;WifiPlayA_Address_02122334 address;} WifiPlayA_Local_02122334;
struct WifiPlayA_S0213e784_02124CB0 {
    void *task;
    unsigned int *obj;
    unsigned char idx;
};
struct WifiPlayA_S0213e788_02124DF4 {
    void *arr[2];
    void *sub;
    void *task;
    int fld_10;
    short fld_14;
    signed char fld_16;
    signed char fld_17;
};
typedef struct {
    void *arr[4];
    char pad[7];
    unsigned char mode;
} WifiPlayA_State_02124F28;
typedef struct { unsigned short x; unsigned short y; } WifiPlayA_Entry_02124F28;
struct WifiPlayA_Pair_021253B4 { unsigned short x, y; };
typedef struct {
    unsigned int *sprite;
    void *task;
    signed char mode;
} WifiPlayA_State_02125688_02125688;
typedef struct {
    void *canvas[3][4];
    void *sprites1[47];
    void *sprites2[4];
    void *sprites3[2];
    void *sprites4[4];
    void *sprite5;
    void *task;
    unsigned char f11c;
    unsigned char f11d;
    unsigned char f11e;
    unsigned char f11f;
    unsigned char fld_120;
    unsigned char fld_121;
    unsigned char fld_122;
    unsigned char fld_123;
    unsigned char fld_124;
    unsigned char pad[3];
} WifiPlayA_State_021257A8;
typedef struct { unsigned short x, y; } WifiPlayA_Pt_02125DDC;
typedef struct { unsigned char count[5]; } WifiPlayA_Counts_02126314;
typedef struct {
    void *row[3][4];
    void *keys[47];
    void *mid[4];
    void *last[2];
    void *extra[4];
} WifiPlayA_KbdState_02126314;
typedef struct {
    unsigned short x, y, w, h;
} WifiPlayA_Rect_02126B38;
typedef struct {
    void *fld_00[4];
    unsigned char *fld_10[10];
    unsigned char *fld_38[2];
    void *fld_40[2];
    void *fld_48[4];
    void *fld_58;
    void *f5c;
    unsigned char fld_60;
    unsigned char fld_61;
    unsigned char fld_62;
    unsigned char fld_63;
    unsigned char fld_64;
    unsigned char fld_65;
    unsigned char fld_66;
    unsigned char fld_67;
    unsigned char fld_68;
} WifiPlayA_OamMgr_02126B38;
typedef struct { unsigned char count[5]; } WifiPlayA_Counts_02127468;
typedef struct {
    unsigned int *fld_00[4];
    unsigned int *fld_10[10];
    unsigned int *fld_38[2];
    void *fld_40[2];
    void *fld_48[4];
} WifiPlayA_OamMgr_02127468;
typedef struct {
    char pad0[0x58];
    void *obj;
    char pad1[7];
    signed char idx;
} WifiPlayA_State_02127674;
typedef struct { unsigned short x; unsigned short y; } WifiPlayA_Pos_02127674;
struct WifiPlayA_S_02127E4C { unsigned int fld_0, fld_4; unsigned int nib:4, rest:28; };
struct WifiPlayA_T_0212905c_0212905C { unsigned short v, p1, p2, p3; };
typedef struct { char s[22]; } WifiPlayA_S22_021290EC;
typedef struct { char s[23]; } WifiPlayA_S23_021290EC;
typedef struct { unsigned long long id; ov_u32 rest[3]; } WifiPlayA_Identity_021290EC;
struct WifiPlayA_Id_02129320_02129320 {
    unsigned long long val;
    unsigned int rest[3];
};
typedef struct { unsigned short a, b, c, d; } WifiPlayA_Row_0212949C;
typedef void (*WifiPlayA_Copy_02129540)(void *,unsigned int,unsigned int);
typedef void (*WifiPlayA_Copy_021299E4)(void *,unsigned int,unsigned int);
typedef void (*WifiPlayA_Copy_02129C10)(void *,unsigned int,unsigned int);
typedef void (*WifiPlayA_Copy_02129D64)(void *,unsigned int,unsigned int);
typedef void (*WifiPlayA_Copy_0212A008)(void *,unsigned int,unsigned int);
typedef struct {
    unsigned char pad[0x26];
    unsigned short fld_26;
    unsigned char fld_28;
    unsigned char pad29;
} WifiPlayA_Rec_0212B454;
typedef struct {
    unsigned short fld_0;
    unsigned short fld_2;
    unsigned short fld_4;
    unsigned short fld_6;
} WifiPlayA_Sprite_0212B454;
typedef struct {
    WifiPlayA_Rec_0212B454 *recs;
    unsigned char pad4[0xc];
    WifiPlayA_Sprite_0212B454 *s10[5];
    WifiPlayA_Sprite_0212B454 *s24[5];
    unsigned char pad38[0xa];
    unsigned short tbl42[3];
    unsigned short tbl48[4];
    unsigned char pad50;
    unsigned char count;
} WifiPlayA_State_0212B454;
struct WifiPlayA_G_b454_0212B454 {
    unsigned short a;
    unsigned short b;
    WifiPlayA_State_0212B454 *state;
};
struct WifiPlayA_G_b4b0_0212B4B0 {
    unsigned short a;
    unsigned short b;
    unsigned char *state;
};
typedef struct { unsigned char b[2]; } WifiPlayA_Pair2_0212B864;
typedef void (*WifiPlayA_Copy_0212B934)(void *,unsigned int,unsigned int);
struct WifiPlayA_S_0212bda0_0212BDA0 {
    unsigned int pad0;
    unsigned int *word;
    unsigned char pad8[0x21];
    unsigned char code;
};
typedef void (*WifiPlayA_CbFn_0212BE2C)(void *);
struct WifiPlayA_CbPair_0212BE2C {
    WifiPlayA_CbFn_0212BE2C fn[2];
};
struct WifiPlayA_Data0213a318_0212BE2C {
    int pad[4];
    struct WifiPlayA_CbPair_0212BE2C cbs;
};
typedef int (*WifiPlayA_Loader_0212BFC4)(char *);
struct WifiPlayA_LoaderTable_0212BFC4 { WifiPlayA_Loader_0212BFC4 fn[5]; };
struct WifiPlayA_MsgSrc_0212BFC4 { unsigned char pad[8]; unsigned char m[5]; };
typedef void (*WifiPlayA_Copy_0212C0BC)(void *,unsigned int,unsigned int);
struct WifiPlayA_Tbl_0212C55C { unsigned char pad[14]; unsigned short c[4]; };
struct WifiPlayA_Obj_0212C5DC {
    unsigned int fld_0;
    unsigned int *reg;
    unsigned char pad[0xc];
    unsigned char idx;
};
typedef struct { unsigned char b[4]; } WifiPlayA_Str4_0212C708;
typedef void (*WifiPlayA_Copy_0212C84C)(void *,unsigned int,unsigned int);
typedef struct {
    unsigned char pad0[64];
    unsigned char ssid[128];
    unsigned char ip[4];
    unsigned char gw[4];
    unsigned char dns1[4];
    unsigned char dns2[4];
    unsigned char pad208[22];
    unsigned char sec_type : 2;
    unsigned char sec_mode : 6;
    unsigned char pad231[9];
    unsigned char subnet[4];
    unsigned char pad244;
    unsigned char auto_ip;
    unsigned char auto_dns;
} WifiPlayA_Settings_0212D770;
typedef struct {
    unsigned int pad0;
    unsigned int pad1;
    unsigned char *owner;
} WifiPlayA_Global0213e86c_0212D87C;
typedef struct {
    unsigned int y : 8;
    unsigned int attr0_hi : 8;
    unsigned int x : 9;
    unsigned int attr1_hi : 7;
    unsigned short tile : 10;
    unsigned short prio : 2;
    unsigned short pal : 4;
} WifiPlayA_Oam_0212D9CC;
struct WifiPlayA_G_0212DB3C { void *fld_0, *fld_4; char *mgr; };
typedef struct {
    unsigned int a;
    unsigned int b;
} WifiPlayA_GXOamAttr_0212DB94;
typedef struct {
    unsigned int pad0[6];
    WifiPlayA_GXOamAttr_0212DB94 *rows[5];
    WifiPlayA_GXOamAttr_0212DB94 *top;
    WifiPlayA_GXOamAttr_0212DB94 *bottom;
    WifiPlayA_GXOamAttr_0212DB94 *cursor;
    unsigned int pad38[3];
    unsigned char dirty;
} WifiPlayA_Mgr_0212DB94;
typedef struct {
    unsigned int fld_0;
    unsigned short scroll;
    unsigned short pad6;
    WifiPlayA_Mgr_0212DB94 *mgr;
} WifiPlayA_Global_0212DB94;
typedef struct { unsigned short x, y, w, h; } WifiPlayA_Rect_0212DCF0;
typedef struct {
    int pad0;
    unsigned short val;
    unsigned short pad1;
    unsigned char *ptr;
} WifiPlayA_State_0212DF88;
struct WifiPlayA_Map14_0212dfe0_0212DFE0 { unsigned char m[14]; };
struct WifiPlayA_Rect4_0212dfe0_0212DFE0 { unsigned short a, b, c, d; };
struct WifiPlayA_State6c_0212E0F8 {
    unsigned char st;
    unsigned char pad1;
    unsigned char sub;
    unsigned char pad3;
    unsigned short val;
    unsigned char *owner;
};
struct WifiPlayA_C4_0212e314_0212E314 { unsigned char c[4]; };
struct WifiPlayA_Arr_0212e314_0212E314 {
    int pad;
    unsigned char vals[8];
};

/* ---- ARM9 ARM-mode extern prototypes ---- */
#pragma thumb off
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
extern int CRT_MemCmp(const void *, const void *, unsigned int);
extern int G10_Atoi(const char *);
extern int FixedMath_Div(int,int);
extern unsigned SOCL_GetHostID(void);
extern int SOC_Bind(void *,void *);
extern int SOC_RecvFrom(void *,void *,unsigned,unsigned,void *);
#if defined(OV015A_V_SOC_SENDTO_1)
extern int SOC_SendTo(void *,const void *,unsigned,unsigned,const void *);
#else
extern int SOC_SendTo(void *,void *,unsigned,unsigned,void *);
#endif
extern void SOC_U32to4U8(unsigned,void *);
extern int FX_DivS32(int, int);
#if defined(OV015A_V_FX_MODS32_1)
extern unsigned int FX_ModS32(unsigned int, unsigned int);
#elif defined(OV015A_V_FX_MODS32_2)
extern int FX_ModS32(int,int);
#else
extern int FX_ModS32(int, int);
#endif
#if defined(OV015A_V_GX_LOADBGPLTT_1)
extern void GX_LoadBGPltt(const void *, ov_u32, ov_u32);
#elif defined(OV015A_V_GX_LOADBGPLTT_2)
extern void GX_LoadBGPltt(const void *,ov_u32,ov_u32);
#else
extern void GX_LoadBGPltt(void);
#endif
#if defined(OV015A_V_GX_LOADBG2SCR_1)
extern void GX_LoadBG2Scr(const void *, ov_u32, ov_u32);
#else
extern void GX_LoadBG2Scr(void);
#endif
#if defined(OV015A_V_GX_LOADBG2CHAR_1)
extern void GX_LoadBG2Char(const void *, ov_u32, ov_u32);
#elif defined(OV015A_V_GX_LOADBG2CHAR_2)
extern void GX_LoadBG2Char(const void *,ov_u32,ov_u32);
#else
extern void GX_LoadBG2Char(void);
#endif
extern void AT1_MI_CpuCopy16(const void *, void *, unsigned int);
#if defined(OV015A_V_AT1_MI_CPUFILL8_1)
extern void AT1_MI_CpuFill8(void *,unsigned int,unsigned int);
#elif defined(OV015A_V_AT1_MI_CPUFILL8_2)
extern void AT1_MI_CpuFill8(void *, int, unsigned);
#elif defined(OV015A_V_AT1_MI_CPUFILL8_3)
extern void AT1_MI_CpuFill8(int, void *, int);
#else
extern void AT1_MI_CpuFill8(void *, int, unsigned int);
#endif
#if defined(OV015A_V_AT1_MI_CPUCOPY8_1)
extern void AT1_MI_CpuCopy8(const void *, void *, unsigned);
#elif defined(OV015A_V_AT1_MI_CPUCOPY8_2)
extern void AT1_MI_CpuCopy8(const void *, void *, int);
#elif defined(OV015A_V_AT1_MI_CPUCOPY8_3)
extern void AT1_MI_CpuCopy8(const void *, void *, ov_u32);
#else
extern void AT1_MI_CpuCopy8(const void *,void *,unsigned int);
#endif
#if defined(OV015A_V_UPPER_SNPRINTF_1)
extern int Upper_Snprintf(char *, unsigned, const char *, ...);
#else
extern int Upper_Snprintf(char *, unsigned int, const char *, ...);
#endif
#if defined(OV015A_V_OS_RECEIVEMESSAGE_1)
extern int OS_ReceiveMessage(void *, unsigned int *, int);
#elif defined(OV015A_V_OS_RECEIVEMESSAGE_2)
extern int OS_ReceiveMessage(void *, unsigned *, int);
#else
extern int OS_ReceiveMessage(void *, int *, int);
#endif
#if defined(OV015A_V_AT1_DC_FLUSHRANGE_1)
extern void AT1_DC_FlushRange(void *,unsigned int);
#elif defined(OV015A_V_AT1_DC_FLUSHRANGE_2)
extern void AT1_DC_FlushRange(const void *, ov_u32);
#else
extern void AT1_DC_FlushRange(void *,unsigned);
#endif
#if defined(OV015A_V_AT1_OS_DISABLEINTERRUPTS_1)
extern int AT1_OS_DisableInterrupts(void);
#else
extern unsigned int AT1_OS_DisableInterrupts(void);
#endif
#if defined(OV015A_V_AT1_OS_RESTOREINTERRUPTS_1)
extern void AT1_OS_RestoreInterrupts(unsigned int);
#elif defined(OV015A_V_AT1_OS_RESTOREINTERRUPTS_2)
extern unsigned int AT1_OS_RestoreInterrupts(unsigned int);
#else
extern void AT1_OS_RestoreInterrupts(int);
#endif
#pragma thumb on

/* ---- ARM9 Thumb-mode extern prototypes ---- */
extern char *Upper5_StrNCpy(char *, const char *, unsigned int);
extern int SOC_Socket(int,int);
extern void SOC_Close(void *);
extern int SOC_Startup(void *);
extern int SOC_Cleanup(void);
extern int SOC_Poll(void *, int, unsigned long long);
extern int WCM_StartupAsync(void *, void *);
#if defined(OV015A_V_WCM_SEARCHINDEXED_1)
extern int WCM_SearchIndexed(const void *, const void *, unsigned int);
#elif defined(OV015A_V_WCM_SEARCHINDEXED_2)
extern int WCM_SearchIndexed(int,int,int);
#else
extern int WCM_SearchIndexed(int, int, int);
#endif
extern int WCM_ConnectAsync(void *, void *, int);
extern int WCM_DisconnectAsync(void);
extern void WCM_ClearApList(void);
extern int WCM_CountApList(void);
extern int WCM_LockApList(int);
extern void *WCM_PointApList(unsigned short);
#if defined(OV015A_V_GX_LOADOBJPLTT_1)
extern void GX_LoadOBJPltt(const void *,ov_u32,ov_u32);
#else
extern void GX_LoadOBJPltt(void);
#endif
extern void GXS_LoadBG0Scr(void);
extern void GX_LoadBG1Scr(void *,unsigned int,unsigned int);
extern void GX_LoadBG3Scr(const void *,ov_u32,ov_u32);
extern void GX_LoadBG3Char(const void *,ov_u32,ov_u32);
extern void AT1_MI_CpuFill16(unsigned int,void *,unsigned int);
#if defined(OV015A_V_AT1_MI_CPUCOPY32_1)
extern void AT1_MI_CpuCopy32(const void *, void *, int);
#else
extern void AT1_MI_CpuCopy32(const void *,void *,unsigned int);
#endif
extern void MI_CpuCopyFast(const void *,void *,unsigned int);
#if defined(OV015A_V_OS_SLEEP_1)
extern void OS_Sleep(void *);
#else
extern void OS_Sleep(int);
#endif
extern void OS_LockMutex(void *);
extern void OS_UnlockMutex(void *);
extern void OS_CreateAlarm(void *);
#if defined(OV015A_V_OS_SETALARM_1)
extern void OS_SetAlarm(void *, long long, int (*)(int), int);
#else
extern void OS_SetAlarm(void *, long long, void (*)(unsigned int), unsigned int);
#endif
extern void OS_CancelAlarm(void *);
extern int RTC_GetTime(void *);
extern void DwcNvram_UnpackUserId(void *);
extern int DwcNet_IsValidUnicastOctet(const unsigned char *);

/* ---- ov015 lower-half extern prototypes ---- */
#ifndef OV_SELF_0211E640
#if defined(OV015A_V_WIFIPLAYA_AOSSALLOC_1)
extern void *WifiPlayA_AossAlloc(int);
#else
extern void *WifiPlayA_AossAlloc(unsigned int);
#endif
#endif
#ifndef OV_SELF_0211E650
extern void WifiPlayA_AossFree(void *);
#endif
#ifndef OV_SELF_0211E750
extern int WifiPlayA_AossRunHandshake(void *);
#endif
#ifndef OV_SELF_0211F168
extern unsigned int WifiPlayA_AossAdvanceMaskedBits(unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211F180
extern void WifiPlayA_AossFreeBuffers(void);
#endif
#ifndef OV_SELF_0211F1AC
extern void WifiPlayA_AossInitContext(void *);
#endif
#ifndef OV_SELF_0211F204
extern void WifiPlayA_AossSetStatus(int);
#endif
#ifndef OV_SELF_0211F210
extern int WifiPlayA_AossGetStatus(void);
#endif
#ifndef OV_SELF_0211F21C
extern int WifiPlayA_AossParseApProfile(void *);
#endif
#ifndef OV_SELF_0211F414
extern int WifiPlayA_IsPrintableAscii(const char *, int);
#endif
#ifndef OV_SELF_0211F438
extern int WifiPlayA_AossSelectApRecord(void *);
#endif
#ifndef OV_SELF_0211F4B4
extern int WifiPlayA_AossBuildDefaultSsid(void *);
#endif
#ifndef OV_SELF_0211F4F8
extern void WifiPlayA_AossFillMacPrefixTable(int, void *, const void *);
#endif
#ifndef OV_SELF_0211F528
#if defined(OV015A_V_WIFIPLAYA_AOSSNOTIFYSTATE_1)
extern int WifiPlayA_AossNotifyState(int);
#else
extern void WifiPlayA_AossNotifyState(int);
#endif
#endif
#ifndef OV_SELF_0211F554
extern int WifiPlayA_AossHandleHelloPacket(int, void *, int *, void *, int);
#endif
#ifndef OV_SELF_0211F5F4
extern int WifiPlayA_AossHandleOfferPacket(int, void *, int *, void *);
#endif
#ifndef OV_SELF_0211F6D0
extern int WifiPlayA_AossHandleKeyPacket(int, void *, int *, void *);
#endif
#ifndef OV_SELF_0211F7A8
extern int WifiPlayA_AossHandleConfigPacket(int, void *, int *, void *);
#endif
#ifndef OV_SELF_0211F84C
extern int WifiPlayA_AossDecryptPacket(void *);
#endif
#ifndef OV_SELF_0211F940
extern int WifiPlayA_AossVerifyPeerToken(unsigned short, void *);
#endif
#ifndef OV_SELF_0211F984
extern int WifiPlayA_AossCheckSeqDelta(void *, void *);
#endif
#ifndef OV_SELF_0211F9D0
extern int WifiPlayA_AossParseKeyTlv(void *, void *);
#endif
#ifndef OV_SELF_0211FA8C
extern unsigned int WifiPlayA_ReadBeUint(const void *, int);
#endif
#ifndef OV_SELF_0211FAB0
extern int WifiPlayA_AossParseConfigTlv(const void *, void *);
#endif
#ifndef OV_SELF_0211FC04
extern int WifiPlayA_AossParseSecurityTlv(const void *, void *);
#endif
#ifndef OV_SELF_0211FCBC
extern int WifiPlayA_AossReadSubRecord(const void *, void *);
#endif
#ifndef OV_SELF_0211FCEC
extern int WifiPlayA_AossExtractApEntries(int, void *, int, void *, void *);
#endif
#ifndef OV_SELF_0211FDFC
extern unsigned int WifiPlayA_AossHasFlagBit4(unsigned short);
#endif
#ifndef OV_SELF_0211FE0C
extern int WifiPlayA_AossDispatchCommand(int, void *, void *, int);
#endif
#ifndef OV_SELF_0211FE60
extern int WifiPlayA_AossSendKeyRequest(void *, void *, int);
#endif
#ifndef OV_SELF_0211FFA4
extern int WifiPlayA_AossSendConfigAck(void *, void *, int);
#endif
#ifndef OV_SELF_02120080
extern int WifiPlayA_AossSendHelloRequest(void *, void *, int);
#endif
#ifndef OV_SELF_021200EC
extern int WifiPlayA_AossWritePacketHeader(void *);
#endif
#ifndef OV_SELF_02120178
#if defined(OV015A_V_WIFIPLAYA_AOSSPROTECTPAYLOAD_1)
extern void WifiPlayA_AossProtectPayload(int, void *, void *, short *, unsigned short *, signed char *);
#else
extern void WifiPlayA_AossProtectPayload(int, void *, void *, short *, short *, signed char *);
#endif
#endif
#ifndef OV_SELF_021201CC
extern void WifiPlayA_AossBuildFrame(void *, int, int, int, signed char, signed char, const void *);
#endif
#ifndef OV_SELF_02120224
extern void WifiPlayA_AossSendUdpPacket(void *, int, int, int);
#endif
#ifndef OV_SELF_0212028C
extern void WifiPlayA_AossRc4Encrypt(void *, void *, int, int, void *, void *, int);
#endif
#ifndef OV_SELF_02120308
extern int WifiPlayA_AossRc4DecryptVerify(const void *, void *, unsigned int, unsigned int,
    const void *, const void *, unsigned int);
#endif
#ifndef OV_SELF_02120390
#if defined(OV015A_V_WIFIPLAYA_RC4INIT_1)
extern void WifiPlayA_Rc4Init(WifiPlayA_State_02120308 *, const void *, unsigned int, unsigned int);
#else
extern void WifiPlayA_Rc4Init(struct WifiPlayA_Rc4Ctx_0212028C *, const void *, int, int);
#endif
#endif
#ifndef OV_SELF_021203F4
#if defined(OV015A_V_WIFIPLAYA_RC4CRYPT_1)
extern void WifiPlayA_Rc4Crypt(WifiPlayA_State_02120308 *, void *, const void *, unsigned int);
#else
extern void WifiPlayA_Rc4Crypt(struct WifiPlayA_Rc4Ctx_0212028C *, void *, const void *, int);
#endif
#endif
#ifndef OV_SELF_02120420
extern unsigned int WifiPlayA_Rc4NextByte(unsigned int *);
#endif
#ifndef OV_SELF_02120460
#if defined(OV015A_V_WIFIPLAYA_CALCCRC8_1)
extern unsigned int WifiPlayA_CalcCrc8(void *, unsigned int);
#else
extern unsigned char WifiPlayA_CalcCrc8(const void *, int);
#endif
#endif
#ifndef OV_SELF_02120488
extern unsigned int WifiPlayA_UpdateCrc32(unsigned int, const void *, int, int, void *);
#endif
#ifndef OV_SELF_021204C0
extern void WifiPlayA_InitCrc32Table(int, unsigned int *);
#endif
#ifndef OV_SELF_021204F8
#if defined(OV015A_V_WIFIPLAYA_AOSSSCRAMBLEBUFFER_1)
extern int WifiPlayA_AossScrambleBuffer(void *,int,void *,int);
#elif defined(OV015A_V_WIFIPLAYA_AOSSSCRAMBLEBUFFER_2)
extern void WifiPlayA_AossScrambleBuffer(void *, int, const void *, int);
#else
extern int WifiPlayA_AossScrambleBuffer(void *, int, const void *, int);
#endif
#endif
#ifndef OV_SELF_02120574
extern void WifiPlayA_AossXorHalfKey(int, void *, int, const void *, int);
#endif
#ifndef OV_SELF_021205A8
extern void WifiPlayA_AossInterleaveHalves(void *, void *, int);
#endif
#ifndef OV_SELF_021205CC
extern void WifiPlayA_AossSwapHalves(void *, int, void *);
#endif
#ifndef OV_SELF_02120624
extern int WifiPlayA_AossStartupNetwork(unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0212067C
extern int WifiPlayA_AossCleanupNetwork(void);
#endif
#ifndef OV_SELF_021206A0
#if defined(OV015A_V_WIFIPLAYA_MEMCMP_1)
extern int WifiPlayA_MemCmp(void *,void *,int);
#else
extern int WifiPlayA_MemCmp(const void *, const void *, int);
#endif
#endif
#ifndef OV_SELF_021206C0
#if defined(OV015A_V_WIFIPLAYA_MEMCPY_1)
extern void WifiPlayA_MemCpy(void *,const void *,int);
#elif defined(OV015A_V_WIFIPLAYA_MEMCPY_2)
extern void WifiPlayA_MemCpy(void *, const void *, unsigned int);
#elif defined(OV015A_V_WIFIPLAYA_MEMCPY_3)
extern void WifiPlayA_MemCpy(void *, void *, unsigned int);
#else
extern void WifiPlayA_MemCpy(void *, const void *, int);
#endif
#endif
#ifndef OV_SELF_021206D0
#if defined(OV015A_V_WIFIPLAYA_MEMSET_1)
extern void WifiPlayA_MemSet(void *, unsigned char, unsigned int);
#else
extern void WifiPlayA_MemSet(void *, int, int);
#endif
#endif
#ifndef OV_SELF_021206DC
extern int WifiPlayA_SockRecvFrom(int, void *, int, int, void *, int *);
#endif
#ifndef OV_SELF_021206F0
extern int WifiPlayA_SockSelect(int, void *, int, int, const int *);
#endif
#ifndef OV_SELF_02120744
extern int WifiPlayA_SockSendTo(int, void *, int, int, void *, int);
#endif
#ifndef OV_SELF_02120754
extern int WifiPlayA_SockSetOpt(int, int, int, const void *, int);
#endif
#ifndef OV_SELF_02120758
extern int WifiPlayA_SockOpen(int, int, int);
#endif
#ifndef OV_SELF_02120760
extern int WifiPlayA_SockBind(int, const void *, int);
#endif
#ifndef OV_SELF_0212076C
extern void WifiPlayA_SockClose(int);
#endif
#ifndef OV_SELF_02120774
#if defined(OV015A_V_WIFIPLAYA_HTONL_1)
extern unsigned int WifiPlayA_Htonl(unsigned int);
#else
extern unsigned int WifiPlayA_Htonl(int);
#endif
#endif
#ifndef OV_SELF_0212079C
extern unsigned short WifiPlayA_Htons(unsigned short);
#endif
#ifndef OV_SELF_021207B4
extern unsigned int WifiPlayA_Ntohl(unsigned int);
#endif
#ifndef OV_SELF_021207DC
#if defined(OV015A_V_WIFIPLAYA_NTOHS_1)
extern int WifiPlayA_Ntohs(int);
#elif defined(OV015A_V_WIFIPLAYA_NTOHS_2)
extern int WifiPlayA_Ntohs(unsigned short);
#else
extern unsigned short WifiPlayA_Ntohs(unsigned short);
#endif
#endif
#ifndef OV_SELF_021207F4
#if defined(OV015A_V_WIFIPLAYA_STRLEN_1)
extern int WifiPlayA_StrLen(const void *);
#elif defined(OV015A_V_WIFIPLAYA_STRLEN_2)
extern unsigned int WifiPlayA_StrLen(void *);
#elif defined(OV015A_V_WIFIPLAYA_STRLEN_3)
extern int WifiPlayA_StrLen(void *);
#else
extern int WifiPlayA_StrLen(const char *);
#endif
#endif
#ifndef OV_SELF_02120808
extern unsigned short WifiPlayA_AossNextRandom(void);
#endif
#ifndef OV_SELF_02120878
extern void WifiPlayA_WcmResetApInfo(void *);
#endif
#ifndef OV_SELF_02120884
extern void WifiPlayA_WcmSetApTag(int, void *);
#endif
#ifndef OV_SELF_0212088C
#if defined(OV015A_V_WIFIPLAYA_WCMPARSEBEACON_1)
extern void WifiPlayA_WcmParseBeacon(const void *, void *);
#else
extern void WifiPlayA_WcmParseBeacon(void *,void *);
#endif
#endif
#ifndef OV_SELF_02120918
extern void WifiPlayA_WcmCopySsid(const void *, void *);
#endif
#ifndef OV_SELF_0212093C
extern void WifiPlayA_WcmStoreApEntry(void *, const void *, unsigned);
#endif
#ifndef OV_SELF_02120AD0
extern int WifiPlayA_WcmDisconnectSync(void);
#endif
#ifndef OV_SELF_02120B08
extern int WifiPlayA_WcmScanAccessPoints(void *);
#endif
#ifndef OV_SELF_02120C80
extern int WifiPlayA_WcmConnectToAp(void *, void *);
#endif
#ifndef OV_SELF_02120E50
extern void WifiPlayA_SleepMs(int);
#endif
#ifndef OV_SELF_02120E58
extern int WifiPlayA_WcmNotifyEvent(int);
#endif
#ifndef OV_SELF_02121124
extern int WifiPlayA_WcmWaitIdle(void);
#endif
#ifndef OV_SELF_0212118C
extern int WifiPlayA_WcmSnapshotApList(void *, int);
#endif
#ifndef OV_SELF_021211D0
#if defined(OV015A_V_WIFIPLAYA_WCMSTARTSEARCH_1)
extern int WifiPlayA_WcmStartSearch(const void *, const void *, int, unsigned);
#else
extern int WifiPlayA_WcmStartSearch(const void *, const void *, int, unsigned int);
#endif
#endif
#ifndef OV_SELF_021212C0
extern int WifiPlayA_WcmStopSearch(void);
#endif
#ifndef OV_SELF_021212FC
extern int WifiPlayA_WcmDisconnect(void);
#endif
#ifndef OV_SELF_0212138C
extern int WifiPlayA_WcmStartConnect(const void *, const void *, unsigned);
#endif
#ifndef OV_SELF_0212231C
extern int WifiPlayA_UdpSendToAddr(void *,const WifiPlayA_Address_02122334 *,unsigned,const void *,unsigned);
#endif
#ifndef OV_SELF_02124D68
extern void WifiPlayA_BusyIconTick(void);
#endif
#ifndef OV_SELF_02124DF4
extern void WifiPlayA_FooterBarCreate(unsigned int);
#endif
#ifndef OV_SELF_02124EB4
extern int WifiPlayA_FooterBarGetResult(void);
#endif
#ifndef OV_SELF_02124EC4
#if defined(OV015A_V_WIFIPLAYA_FOOTERBARSETRESULTIFEMPTY_1)
extern void WifiPlayA_FooterBarSetResultIfEmpty(unsigned int);
#else
extern void WifiPlayA_FooterBarSetResultIfEmpty(int);
#endif
#endif
#ifndef OV_SELF_02124EDC
extern void WifiPlayA_FooterBarSetResult(int);
#endif
#ifndef OV_SELF_02124F28
extern void WifiPlayA_FooterBarSetY(int);
#endif
#ifndef OV_SELF_02124F88
extern void WifiPlayA_FooterBarSlideInTask(void);
#endif
#ifndef OV_SELF_021250EC
extern void WifiPlayA_FooterBarSlideOutTask(void *, unsigned);
#endif
#ifndef OV_SELF_02125128
extern void WifiPlayA_FooterBarCleanupTask(void);
#endif
#ifndef OV_SELF_02125214
extern int WifiPlayA_DialogOpen(int, int, int);
#endif
#ifndef OV_SELF_021252BC
#if defined(OV015A_V_WIFIPLAYA_RESOLVELOCALIZEDPATH_1)
extern const char *WifiPlayA_ResolveLocalizedPath(const char *);
#else
extern char *WifiPlayA_ResolveLocalizedPath(const char *);
#endif
#endif
#ifndef OV_SELF_021252F8
#if defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_1)
extern void WifiPlayA_LoadAssetWithCallback(const char *, void (*)(const void *, ov_u32, ov_u32));
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_2)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_02129540);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_3)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_021299E4);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_4)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_02129C10);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_5)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_02129D64);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_6)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_0212A008);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_7)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_0212B934);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_8)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_0212C0BC);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_9)
extern void WifiPlayA_LoadAssetWithCallback(void *,WifiPlayA_Copy_0212C84C);
#elif defined(OV015A_V_WIFIPLAYA_LOADASSETWITHCALLBACK_10)
extern void WifiPlayA_LoadAssetWithCallback(const char *,void (*)(const void *,ov_u32,ov_u32));
#else
extern void WifiPlayA_LoadAssetWithCallback(void *, void *);
#endif
#endif
#ifndef OV_SELF_02125320
extern void WifiPlayA_ShowStepBanner(int);
#endif
#ifndef OV_SELF_02125430
#if defined(OV015A_V_WIFIPLAYA_ISTOUCHINBACKBUTTON_1)
extern unsigned WifiPlayA_IsTouchInBackButton(void);
#else
extern int WifiPlayA_IsTouchInBackButton(void);
#endif
#endif
#ifndef OV_SELF_0212546C
#if defined(OV015A_V_WIFIPLAYA_CURSORSHOWPAIR_1)
extern void WifiPlayA_CursorShowPair(int, int, int, int);
#else
extern void WifiPlayA_CursorShowPair(unsigned int,unsigned int,unsigned int,unsigned int);
#endif
#endif
#ifndef OV_SELF_021254E0
#if defined(OV015A_V_WIFIPLAYA_CURSORSHOWBOX_1)
extern void WifiPlayA_CursorShowBox(unsigned int,unsigned int,unsigned int,unsigned int);
#elif defined(OV015A_V_WIFIPLAYA_CURSORSHOWBOX_2)
extern void WifiPlayA_CursorShowBox(int, int, int, int);
#else
extern void WifiPlayA_CursorShowBox(unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#endif
#ifndef OV_SELF_02125570
extern void WifiPlayA_CursorClear(void);
#endif
#ifndef OV_SELF_021255F8
#if defined(OV015A_V_WIFIPLAYA_LOADSUBBGSCREEN_1)
extern unsigned int WifiPlayA_LoadSubBgScreen(unsigned int);
#else
extern void WifiPlayA_LoadSubBgScreen(unsigned int);
#endif
#endif
#ifndef OV_SELF_02125660
extern void WifiPlayA_SubBgUploadTask(void);
#endif
#ifndef OV_SELF_02125A3C
extern int WifiPlayA_AlphaKbdGetChar(void);
#endif
#ifndef OV_SELF_02125A4C
extern void WifiPlayA_AlphaKbdSetModeFlagA(int);
#endif
#ifndef OV_SELF_02125A60
extern void WifiPlayA_AlphaKbdSetModeFlagB(int);
#endif
#ifndef OV_SELF_02125A84
extern void WifiPlayA_AlphaKbdSlideInRow0(void *);
#endif
#ifndef OV_SELF_02125AEC
extern void WifiPlayA_AlphaKbdSlideInRow1(void *);
#endif
#ifndef OV_SELF_02125B54
extern void WifiPlayA_AlphaKbdSlideInRow2(void *);
#endif
#ifndef OV_SELF_02125BC0
extern void WifiPlayA_AlphaKbdSlideInRow3(void *);
#endif
#ifndef OV_SELF_02125C2C
extern void WifiPlayA_AlphaKbdSlideInRow4(void *);
#endif
#ifndef OV_SELF_02125FB8
extern void WifiPlayA_AlphaKbdToggleSymbols(void);
#endif
#ifndef OV_SELF_02125FE0
extern void WifiPlayA_AlphaKbdToggleCaps(void);
#endif
#ifndef OV_SELF_0212614C
extern void WifiPlayA_AlphaKbdSetHighlight(int);
#endif
#ifndef OV_SELF_02126314
#if defined(OV015A_V_WIFIPLAYA_ALPHAKBDPOSITIONGROUP_1)
extern void WifiPlayA_AlphaKbdPositionGroup(int, int, int);
#else
extern void WifiPlayA_AlphaKbdPositionGroup(unsigned char, int, int);
#endif
#endif
#ifndef OV_SELF_021264A8
#if defined(OV015A_V_WIFIPLAYA_ALPHAKBDSWITCHBANK_1)
extern void WifiPlayA_AlphaKbdSwitchBank(unsigned int);
#else
extern void WifiPlayA_AlphaKbdSwitchBank(int);
#endif
#endif
#ifndef OV_SELF_0212650C
#if defined(OV015A_V_WIFIPLAYA_ALPHAKBDSETKEYSTATE_1)
extern void WifiPlayA_AlphaKbdSetKeyState(int, int);
#else
extern void WifiPlayA_AlphaKbdSetKeyState(int,int);
#endif
#endif
#ifndef OV_SELF_0212659C
extern void WifiPlayA_AlphaKbdUpdateCursor(void);
#endif
#ifndef OV_SELF_02126634
extern void WifiPlayA_AlphaKbdMoveCursor(int);
#endif
#ifndef OV_SELF_02126908
extern void WifiPlayA_AlphaKbdSlideOutRow4(void);
#endif
#ifndef OV_SELF_02126960
extern void WifiPlayA_AlphaKbdSlideOutRow3(void *);
#endif
#ifndef OV_SELF_021269B0
extern void WifiPlayA_AlphaKbdSlideOutRow2(void *);
#endif
#ifndef OV_SELF_02126A00
extern void WifiPlayA_AlphaKbdSlideOutRow1(void *);
#endif
#ifndef OV_SELF_02126A4C
extern void WifiPlayA_AlphaKbdSlideOutRow0(void *);
#endif
#ifndef OV_SELF_02126D74
extern int WifiPlayA_NumKbdGetChar(void);
#endif
#ifndef OV_SELF_02126D84
extern unsigned int WifiPlayA_NumKbdSetModeFlagA(unsigned int);
#endif
#ifndef OV_SELF_02126D94
extern unsigned int WifiPlayA_NumKbdSetModeFlagB(unsigned int);
#endif
#ifndef OV_SELF_02126DA4
extern unsigned int WifiPlayA_NumKbdSetModeFlagC(unsigned int);
#endif
#ifndef OV_SELF_02126DC8
extern void WifiPlayA_NumKbdSlideInRow0(void *);
#endif
#ifndef OV_SELF_02126E20
extern void WifiPlayA_NumKbdSlideInRow1(void *);
#endif
#ifndef OV_SELF_02126E78
extern void WifiPlayA_NumKbdSlideInRow2(void *);
#endif
#ifndef OV_SELF_02126ED0
extern void WifiPlayA_NumKbdSlideInRow3(void *);
#endif
#ifndef OV_SELF_02126F28
extern void WifiPlayA_NumKbdSlideInRow4(void *);
#endif
#ifndef OV_SELF_02127318
extern void WifiPlayA_NumKbdSetHighlight(int);
#endif
#ifndef OV_SELF_02127468
#if defined(OV015A_V_WIFIPLAYA_NUMKBDPOSITIONGROUP_1)
extern void WifiPlayA_NumKbdPositionGroup(int,int);
#else
extern void WifiPlayA_NumKbdPositionGroup(int, int);
#endif
#endif
#ifndef OV_SELF_021275E8
extern void WifiPlayA_NumKbdSetKeyState(int,int);
#endif
#ifndef OV_SELF_02127674
extern void WifiPlayA_NumKbdUpdateCursor(void);
#endif
#ifndef OV_SELF_021276D4
extern void WifiPlayA_NumKbdMoveCursor(int);
#endif
#ifndef OV_SELF_02127758
extern void WifiPlayA_NumKbdSlideOutRow4(void);
#endif
#ifndef OV_SELF_021277A4
extern void WifiPlayA_NumKbdSlideOutRow3(void *);
#endif
#ifndef OV_SELF_021277E8
extern void WifiPlayA_NumKbdSlideOutRow2(void *);
#endif
#ifndef OV_SELF_0212782C
extern void WifiPlayA_NumKbdSlideOutRow1(void *);
#endif
#ifndef OV_SELF_02127870
extern void WifiPlayA_NumKbdSlideOutRow0(void *);
#endif
#ifndef OV_SELF_021278B4
extern void WifiPlayA_NumKbdCleanupTask(void *);
#endif
#ifndef OV_SELF_02127DE4
#if defined(OV015A_V_WIFIPLAYA_SCENESETNEXT_1)
extern void WifiPlayA_SceneSetNext(void *);
#elif defined(OV015A_V_WIFIPLAYA_SCENESETNEXT_2)
extern void WifiPlayA_SceneSetNext(const void *);
#else
extern void WifiPlayA_SceneSetNext(void (*)(void));
#endif
#endif
#ifndef OV_SELF_02127DFC
#if defined(OV015A_V_WIFIPLAYA_SCENEGETBANNERMODES_1)
extern void WifiPlayA_SceneGetBannerModes(unsigned int *,unsigned int *);
#else
extern void WifiPlayA_SceneGetBannerModes(int *,int *);
#endif
#endif
#ifndef OV_SELF_02127E24
#if defined(OV015A_V_WIFIPLAYA_SCENEGETSUBMODES_1)
extern void WifiPlayA_SceneGetSubModes(unsigned int *,unsigned int *);
#else
extern void WifiPlayA_SceneGetSubModes(int *, int *);
#endif
#endif
#ifndef OV_SELF_02127E40
#if defined(OV015A_V_WIFIPLAYA_SCENEGETCURRENT_1)
extern unsigned WifiPlayA_SceneGetCurrent(void);
#elif defined(OV015A_V_WIFIPLAYA_SCENEGETCURRENT_2)
extern unsigned int WifiPlayA_SceneGetCurrent(void);
#elif defined(OV015A_V_WIFIPLAYA_SCENEGETCURRENT_3)
extern int WifiPlayA_SceneGetCurrent(void);
#else
extern unsigned char WifiPlayA_SceneGetCurrent(void);
#endif
#endif
#ifndef OV_SELF_02127F30
#if defined(OV015A_V_WIFIPLAYA_MSGTABLEGETSTRING_1)
extern void *WifiPlayA_MsgTableGetString(void *, unsigned);
#elif defined(OV015A_V_WIFIPLAYA_MSGTABLEGETSTRING_2)
extern void *WifiPlayA_MsgTableGetString(void **, unsigned int);
#else
extern void *WifiPlayA_MsgTableGetString(void *,unsigned);
#endif
#endif
#ifndef OV_SELF_02127F40
extern int WifiPlayA_MsgTablePatchDigit(void *, int, int, int);
#endif
#ifndef OV_SELF_02128014
extern void WifiPlayA_ConnTestPollTask(void);
#endif
#ifndef OV_SELF_02128050
extern void WifiPlayA_ConnTestSetStatus(int);
#endif
#ifndef OV_SELF_021290EC
extern void WifiPlayA_OptionsScreenLoadAssets(void);
#endif
#ifndef OV_SELF_0212949C
extern void WifiPlayA_OptionsScreenMoveCursor(int);
#endif
#ifndef OV_SELF_021294F8
extern void WifiPlayA_OptionsScreenApplyPalette(void);
#endif
#ifndef OV_SELF_0212B318
extern void WifiPlayA_ApListRefreshRows(void);
#endif
#ifndef OV_SELF_0212B380
extern void WifiPlayA_ApListDrawSsidRow(int, int);
#endif
#ifndef OV_SELF_0212B454
extern void WifiPlayA_ApListUpdateRowIcons(int, int);
#endif
#ifndef OV_SELF_0212B4B0
extern void WifiPlayA_ApListUpdateScrollOam(void);
#endif
#ifndef OV_SELF_0212B654
extern void WifiPlayA_ApListUpdateCursor(void);
#endif
#ifndef OV_SELF_0212B934
extern void WifiPlayA_TextInputScreenEnter(void);
#endif
#ifndef OV_SELF_0212BD0C
extern void WifiPlayA_TextInputDrawField(void);
#endif
#ifndef OV_SELF_0212BDA0
extern void WifiPlayA_TextInputUpdateCaret(void);
#endif
#ifndef OV_SELF_0212BE9C
extern int WifiPlayA_TextInputValidateSave(void);
#endif
#ifndef OV_SELF_0212C0BC
extern void WifiPlayA_IpInputScreenEnter(void);
#endif
#ifndef OV_SELF_0212C3E8
extern int WifiPlayA_IpInputCheckOctetLimit(int);
#endif
#ifndef OV_SELF_0212C55C
extern void WifiPlayA_IpInputDrawOctets(void);
#endif
#ifndef OV_SELF_0212C5DC
extern void WifiPlayA_IpInputUpdateCaret(void);
#endif
#ifndef OV_SELF_0212C6C0
extern void WifiPlayA_IpInputNormalizeZeros(void);
#endif
#ifndef OV_SELF_0212C708
extern int WifiPlayA_IpInputValidateSave(void);
#endif
#ifndef OV_SELF_0212D134
extern int WifiPlayA_ManualSettingsPollAction(void);
#endif
#ifndef OV_SELF_0212D190
#if defined(OV015A_V_WIFIPLAYA_MANUALSETTINGSACTIVATEITEM_1)
extern void WifiPlayA_ManualSettingsActivateItem(int);
#else
extern void WifiPlayA_ManualSettingsActivateItem(unsigned int);
#endif
#endif
#ifndef OV_SELF_0212D294
extern void WifiPlayA_ManualSettingsSetAutoFlag(int);
#endif
#ifndef OV_SELF_0212D2E4
extern void WifiPlayA_ManualSettingsSetSubMode(int);
#endif
#ifndef OV_SELF_0212D6F8
extern void WifiPlayA_ManualSettingsRefreshRows(void);
#endif
#ifndef OV_SELF_0212D770
extern void WifiPlayA_ManualSettingsDrawItemValue(int, int);
#endif
#ifndef OV_SELF_0212D87C
extern void WifiPlayA_ManualSettingsDrawItemState(int, int);
#endif
#ifndef OV_SELF_0212D964
#if defined(OV015A_V_WIFIPLAYA_MANUALSETTINGSISITEMENABLED_1)
extern int WifiPlayA_ManualSettingsIsItemEnabled(int);
#else
extern int WifiPlayA_ManualSettingsIsItemEnabled(unsigned int);
#endif
#endif
#ifndef OV_SELF_0212D9CC
extern void WifiPlayA_ManualSettingsSetToggleOam(int, int, int);
#endif
#ifndef OV_SELF_0212DA74
extern void WifiPlayA_ManualSettingsDrawStringRow(const unsigned char *, int);
#endif
#ifndef OV_SELF_0212DB3C
extern void WifiPlayA_ManualSettingsDrawIpRow(const unsigned char *, int);
#endif
#ifndef OV_SELF_0212DB94
extern void WifiPlayA_ManualSettingsUpdateScrollOam(void);
#endif
#ifndef OV_SELF_0212DCF0
extern int WifiPlayA_ManualSettingsTouchHitTest(void);
#endif
#ifndef OV_SELF_0212DE6C
extern int WifiPlayA_ManualSettingsFindVisibleRow(unsigned int);
#endif
#ifndef OV_SELF_0212DE98
extern int WifiPlayA_ManualSettingsRowToItem(int);
#endif
#ifndef OV_SELF_0212DF28
#if defined(OV015A_V_WIFIPLAYA_MANUALSETTINGSONSCROLLEVENT_1)
extern void WifiPlayA_ManualSettingsOnScrollEvent(void *, void *);
#elif defined(OV015A_V_WIFIPLAYA_MANUALSETTINGSONSCROLLEVENT_2)
extern void WifiPlayA_ManualSettingsOnScrollEvent(void);
#else
extern void WifiPlayA_ManualSettingsOnScrollEvent(void *,void *);
#endif
#endif
#ifndef OV_SELF_0212DFE0
extern void WifiPlayA_ManualSettingsDrawActionBox(void);
#endif
#ifndef OV_SELF_0212E064
extern void WifiPlayA_ManualSettingsRefreshHighlight(void);
#endif
#ifndef OV_SELF_0212E0D8
extern void WifiPlayA_ManualSettingsSelectItem(int);
#endif
#ifndef OV_SELF_0212E0F8
extern void WifiPlayA_ManualSettingsMoveCursor(int);
#endif
#ifndef OV_SELF_0212E2C4
extern void WifiPlayA_ManualSettingsSyncActionIcon(void);
#endif
#ifndef OV_SELF_0212E314
extern void WifiPlayA_ManualSettingsRefreshChoices(void);
#endif

/* ---- ov015 external/upper-half extern prototypes ---- */
extern void WifiPlayA_WcmNotifyScanDone(unsigned int);
extern void WifiPlayA_SpinnerTick(void *, unsigned int);
extern void WifiPlayA_AlphaKbdUpdateTask(void);
extern void WifiPlayA_AlphaKbdCleanupTask(void *);
extern void WifiPlayA_OptionsScreenCleanup(void);
extern void WifiPlayA_OptionsScreenTransition(void);
extern void WifiPlayA_ErasePerformReset(void);
extern void WifiPlayA_TransferStartTask(void);
extern void WifiPlayA_TextInputCleanup(void);
extern void WifiPlayA_TextInputExit(void);
extern void WifiPlayA_IpInputCleanup(void);
extern void WifiPlayA_IpInputExit(void);
extern void WifiPlayA_ManualSettingsScrollAnim(void);
#if defined(OV015A_V_WIFIPLAYA_MANUALSETTINGSSCROLLSTEP_1)
extern void WifiPlayA_ManualSettingsScrollStep(void *, void *);
#elif defined(OV015A_V_WIFIPLAYA_MANUALSETTINGSSCROLLSTEP_2)
extern void WifiPlayA_ManualSettingsScrollStep(void);
#else
extern void WifiPlayA_ManualSettingsScrollStep(void *,void *);
#endif
extern int WifiPlayA_ManualSettingsValidateConfig(void);
extern void WifiPlayA_ManualSettingsCommitAndExit(void);
extern void WifiPlayB_FadeStart(const void *);
extern void WifiPlayB_FadeIsBusy(void);
extern void WifiPlayB_BgScreenWriteRect(const void *, int, int, int);
#if defined(OV015A_V_WIFIPLAYB_BGPALETTECOPYSLOT_1)
extern void WifiPlayB_BgPaletteCopySlot(void *, unsigned int, unsigned int);
#else
extern void WifiPlayB_BgPaletteCopySlot(void *, unsigned, unsigned);
#endif
extern int WifiPlayB_ScrollbarGetPos(void);
extern int WifiPlayB_ScrollbarIsDragging(void);
extern void WifiPlayB_ScrollbarSetCallback(int);
extern void WifiPlayB_ScrollbarReset(void);
extern void WifiPlayB_ScrollbarSync(void);
#if defined(OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_1)
extern char *WifiPlayB_ConfigGetActiveSlot(void);
#elif defined(OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_2)
extern void *WifiPlayB_ConfigGetActiveSlot(void);
#elif defined(OV015A_V_WIFIPLAYB_CONFIGGETACTIVESLOT_3)
extern WifiPlayA_Settings_0212D770 *WifiPlayB_ConfigGetActiveSlot(void);
#else
extern unsigned char *WifiPlayB_ConfigGetActiveSlot(void);
#endif
extern void WifiPlayB_ConfigSetSlotFlagA(int);
#if defined(OV015A_V_WIFIPLAYB_CONFIGSETSLOTFLAGB_1)
extern void WifiPlayB_ConfigSetSlotFlagB(unsigned);
#else
extern void WifiPlayB_ConfigSetSlotFlagB(int);
#endif
extern void WifiPlayB_NvramReadUserId(void *);
extern void WifiPlayB_FormatHexText(const unsigned char *, unsigned char *);
#if defined(OV015A_V_WIFIPLAYB_SOUNDPLAYSE_1)
extern void WifiPlayB_SoundPlaySe(unsigned int);
#else
extern void WifiPlayB_SoundPlaySe(int);
#endif
extern void WifiPlayB_SoundStopAll(void);
extern void WifiPlayB_TopBannerShow(int);
extern void WifiPlayB_StepIconSetMode(int);
extern void WifiPlayB_StepHeaderLoad(unsigned int);
extern void WifiPlayB_PopupShow(int, int, int, int, int);
extern int WifiPlayB_PopupIsActive(void);
extern int WifiPlayB_ConnTestStep(void);
extern void WifiPlayB_ConnTestCancel(void *);
#if defined(OV015A_V_WIFIPLAYB_ASSETLOADDECOMPRESS_1)
extern void *WifiPlayB_AssetLoadDecompress(const char *,int *,int);
#elif defined(OV015A_V_WIFIPLAYB_ASSETLOADDECOMPRESS_2)
extern char *WifiPlayB_AssetLoadDecompress(const char *, ov_u32 *, int);
#elif defined(OV015A_V_WIFIPLAYB_ASSETLOADDECOMPRESS_3)
extern void *WifiPlayB_AssetLoadDecompress(const char *,ov_u32 *,int);
#else
extern void *WifiPlayB_AssetLoadDecompress(const char *,unsigned *,int);
#endif
extern void WifiPlayB_AssetRelease(void *);
extern void *WifiPlayB_OamPoolAlloc(int, unsigned int, int);
extern void WifiPlayB_SpriteDestroy(void *);
#if defined(OV015A_V_WIFIPLAYB_SPRITEGETOAM_1)
extern void *WifiPlayB_SpriteGetOam(void *,int);
#elif defined(OV015A_V_WIFIPLAYB_SPRITEGETOAM_2)
extern void *WifiPlayB_SpriteGetOam(void *, int);
#else
extern unsigned int *WifiPlayB_SpriteGetOam(void *, int);
#endif
extern void WifiPlayB_SpriteSetAttrs(void *, int, unsigned int, unsigned int);
extern void WifiPlayB_SpriteSetPriority(void *, int, int, int);
#if defined(OV015A_V_WIFIPLAYB_SPRITESETPOS_1)
extern void WifiPlayB_SpriteSetPos(void *, int, unsigned int, unsigned int);
#elif defined(OV015A_V_WIFIPLAYB_SPRITESETPOS_2)
extern void WifiPlayB_SpriteSetPos(void *,int,int,int);
#else
extern void WifiPlayB_SpriteSetPos(void *, int, int, int);
#endif
#if defined(OV015A_V_WIFIPLAYB_SPRITESETPALETTE_1)
extern void WifiPlayB_SpriteSetPalette(void *,int,int);
#else
extern void WifiPlayB_SpriteSetPalette(void *, int, int);
#endif
#if defined(OV015A_V_WIFIPLAYB_SPRITEGETPOS_1)
extern void WifiPlayB_SpriteGetPos(void *, int, int *, int *);
#else
extern void WifiPlayB_SpriteGetPos(void *,int,int *,int *);
#endif
#if defined(OV015A_V_WIFIPLAYB_SPRITEAPPLYCELL_1)
extern void WifiPlayB_SpriteApplyCell(int,int,void *);
#else
extern void WifiPlayB_SpriteApplyCell(int, int, void *);
#endif
#if defined(OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_1)
extern unsigned int *WifiPlayB_SpriteGetCellBase(int, int);
#elif defined(OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_2)
extern unsigned int *WifiPlayB_SpriteGetCellBase(unsigned int, unsigned int);
#elif defined(OV015A_V_WIFIPLAYB_SPRITEGETCELLBASE_3)
extern unsigned char *WifiPlayB_SpriteGetCellBase(int, int);
#else
extern void *WifiPlayB_SpriteGetCellBase(int, int);
#endif
extern void *WifiPlayB_SpriteCreate(int, int, int);
extern void *WifiPlayB_CanvasCreate(int, int, int, int, unsigned int *, int);
extern void WifiPlayB_CanvasDestroy(void *);
#if defined(OV015A_V_WIFIPLAYB_CANVASGETSHARED_1)
extern void *WifiPlayB_CanvasGetShared(unsigned,unsigned);
#elif defined(OV015A_V_WIFIPLAYB_CANVASGETSHARED_2)
extern void *WifiPlayB_CanvasGetShared(unsigned, unsigned);
#else
extern void *WifiPlayB_CanvasGetShared(int, int);
#endif
extern void WifiPlayB_CanvasClearShared(unsigned int);
extern void WifiPlayB_CanvasDrawString(void *, unsigned short, unsigned short, unsigned, unsigned, const char *);
#if defined(OV015A_V_WIFIPLAYB_CANVASDRAWGLYPH_1)
extern void WifiPlayB_CanvasDrawGlyph(void *, int, int, int, int, unsigned short *, int);
#else
extern void WifiPlayB_CanvasDrawGlyph(void *, int, int, int, int, const unsigned short *, int);
#endif
#if defined(OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_1)
extern void WifiPlayB_CanvasDrawWrapped(void *, int, int, int, int, int, int, const unsigned short *);
#elif defined(OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_2)
extern void WifiPlayB_CanvasDrawWrapped(void *, int, int, int, int, int, int, int);
#elif defined(OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_3)
extern void WifiPlayB_CanvasDrawWrapped(void *,unsigned,unsigned,unsigned,unsigned,unsigned,unsigned,void *);
#elif defined(OV015A_V_WIFIPLAYB_CANVASDRAWWRAPPED_4)
extern void WifiPlayB_CanvasDrawWrapped(void *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned, void *);
#else
extern void WifiPlayB_CanvasDrawWrapped(void *, int, int, int, int, int, int, const void *);
#endif
#if defined(OV015A_V_WIFIPLAYB_CANVASINVOKEVFUNC_1)
extern unsigned WifiPlayB_CanvasInvokeVfunc(void *, unsigned);
#else
extern void WifiPlayB_CanvasInvokeVfunc(void *, unsigned int);
#endif
extern int WifiPlayB_CanvasBindSprite(void *, int, int, void *, unsigned int);
extern void WifiPlayB_CanvasFlush(void *);
#if defined(OV015A_V_WIFIPLAYB_RECTADDOFFSET_1)
extern void WifiPlayB_RectAddOffset(const WifiPlayA_Pt_02125DDC *, const WifiPlayA_Pt_02125DDC *, unsigned short *);
#else
extern void WifiPlayB_RectAddOffset(const unsigned short *, const unsigned short *, unsigned short *);
#endif
#if defined(OV015A_V_WIFIPLAYB_HEAPALLOC_1)
extern void *WifiPlayB_HeapAlloc(unsigned int, int);
#elif defined(OV015A_V_WIFIPLAYB_HEAPALLOC_2)
extern void *WifiPlayB_HeapAlloc(unsigned int, unsigned int);
#elif defined(OV015A_V_WIFIPLAYB_HEAPALLOC_3)
extern WifiPlayA_OamMgr_02126B38 *WifiPlayB_HeapAlloc(int, int);
#else
extern void *WifiPlayB_HeapAlloc(int, int);
#endif
#if defined(OV015A_V_WIFIPLAYB_HEAPFREE_1)
extern void WifiPlayB_HeapFree(void *);
#else
extern void WifiPlayB_HeapFree(void **);
#endif
extern int WifiPlayB_InputIsTriggered(unsigned int);
extern int WifiPlayB_InputIsRepeat(unsigned int);
extern int WifiPlayB_InputIsHeld(unsigned int);
extern int WifiPlayB_TouchIsHeldInRect(const unsigned short *);
#if defined(OV015A_V_WIFIPLAYB_TOUCHISPRESSEDINRECT_1)
extern int WifiPlayB_TouchIsPressedInRect(const void *);
#else
extern int WifiPlayB_TouchIsPressedInRect(const unsigned short *);
#endif
#if defined(OV015A_V_WIFIPLAYB_TOUCHISRELEASEDINRECT_1)
extern int WifiPlayB_TouchIsReleasedInRect(const unsigned short *);
#else
extern int WifiPlayB_TouchIsReleasedInRect(const void *);
#endif
extern int WifiPlayB_TouchIsHeldInBox(const void *);
extern void WifiPlayB_OamPoolFree(void *);
extern int WifiPlayB_StrNLen(const void *, int);
#if defined(OV015A_V_WIFIPLAYB_ASCIITOUTF16_1)
extern int WifiPlayB_AsciiToUtf16(unsigned short *, char *, int);
#else
extern void WifiPlayB_AsciiToUtf16(unsigned short *, const char *, int);
#endif
#if defined(OV015A_V_WIFIPLAYB_TASKCREATE_1)
extern void *WifiPlayB_TaskCreate(int, void (*)(void *), void *, int);
#elif defined(OV015A_V_WIFIPLAYB_TASKCREATE_2)
extern void *WifiPlayB_TaskCreate(int,void *,void *,int);
#elif defined(OV015A_V_WIFIPLAYB_TASKCREATE_3)
extern void *WifiPlayB_TaskCreate(unsigned int, void (*)(void *, unsigned int), unsigned int, unsigned int);
#elif defined(OV015A_V_WIFIPLAYB_TASKCREATE_4)
extern void *WifiPlayB_TaskCreate(int,unsigned int,void *,unsigned int);
#elif defined(OV015A_V_WIFIPLAYB_TASKCREATE_5)
extern void *WifiPlayB_TaskCreate(int,void (*)(void *,void *),void *,int);
#elif defined(OV015A_V_WIFIPLAYB_TASKCREATE_6)
extern void *WifiPlayB_TaskCreate(int, void (*)(void *, void *), void *, int);
#else
extern void *WifiPlayB_TaskCreate(int, void (*)(void), int, int);
#endif
#if defined(OV015A_V_WIFIPLAYB_TASKSETCALLBACK_1)
extern void WifiPlayB_TaskSetCallback(void *,void *);
#elif defined(OV015A_V_WIFIPLAYB_TASKSETCALLBACK_2)
extern void WifiPlayB_TaskSetCallback(void *, void (*)(void *, unsigned));
#elif defined(OV015A_V_WIFIPLAYB_TASKSETCALLBACK_3)
extern void WifiPlayB_TaskSetCallback(void *, void *);
#else
extern void WifiPlayB_TaskSetCallback(void *, void (*)(void *));
#endif
#if defined(OV015A_V_WIFIPLAYB_TASKDESTROYSELF_1)
extern void WifiPlayB_TaskDestroySelf(int,void *);
#elif defined(OV015A_V_WIFIPLAYB_TASKDESTROYSELF_2)
extern void WifiPlayB_TaskDestroySelf(unsigned int, unsigned int);
#elif defined(OV015A_V_WIFIPLAYB_TASKDESTROYSELF_3)
extern void WifiPlayB_TaskDestroySelf(unsigned, unsigned);
#elif defined(OV015A_V_WIFIPLAYB_TASKDESTROYSELF_4)
extern void WifiPlayB_TaskDestroySelf(int,unsigned);
#else
extern void WifiPlayB_TaskDestroySelf(unsigned int,void *);
#endif
extern void WifiPlayB_TaskDestroy(unsigned int, void *);
extern int WifiPlayA_WcmAlarmCb(int);

/* ---- Global variable declarations ---- */
extern unsigned char g_WifiPlayA_WcmScanParamA[];
extern unsigned char g_WifiPlayA_WcmScanParamB[];
extern volatile int g_WifiPlayA_SocStartupConfig;
extern void *g_WifiPlayA_BusyIconPtrAddr;
extern unsigned char g_WifiPlayA_FooterBarPtrAddr[];
extern void *g_WifiPlayA_SpinnerPtrAddr;
extern void **g_WifiPlayA_NumKbdPtrAddr;
extern unsigned char g_WifiPlayA_WcmCallbackThumb[];
extern unsigned char g_WifiPlayA_FooterBarInputThumb[];
extern unsigned char g_WifiPlayA_NumKbdInputThumb[];
extern unsigned char g_WifiPlayA_SysInfoReturnScene[];
extern unsigned char g_WifiPlayA_EraseNoticeReturnScene[];
extern unsigned char g_WifiPlayA_TimedNoticeReturnScene[];
extern unsigned char g_WifiPlayA_TransferDoneScene[];
extern unsigned char g_WifiPlayA_TextInputSceneA[];
extern unsigned char g_WifiPlayA_TextInputSceneB[];
extern unsigned char g_WifiPlayA_ErrorDefaultReturnScene[];
extern const WifiPlayA_ShortPair_0211E750 g_WifiPlayA_AossRetryConfig;
#if defined(OV015A_V_G_WIFIPLAYA_BUSYICONANIMTABLE_1)
extern const unsigned char g_WifiPlayA_BusyIconAnimTable[];
#else
extern unsigned char g_WifiPlayA_BusyIconAnimTable[];
#endif
extern WifiPlayA_Entry_02124F28 g_WifiPlayA_FooterBarBtnOffsets[];
extern unsigned char g_WifiPlayA_FooterBarCellIds[];
extern unsigned char g_WifiPlayA_FooterBarBtnCoords[][2];
extern unsigned char g_WifiPlayA_FooterBarBtnCounts[];
extern unsigned int g_WifiPlayA_BackButtonRect[];
extern const struct WifiPlayA_Pair_021253B4 g_WifiPlayA_LabeledMsgCoords[];
extern const unsigned char g_WifiPlayA_LangPrefixChars[];
extern const unsigned char g_WifiPlayA_BracketCellIds[][2];
extern const unsigned char g_WifiPlayA_SpinnerCellIds[][4];
extern const unsigned char g_WifiPlayA_AlphaKbdKeyPalNormal[];
extern const unsigned char g_WifiPlayA_AlphaKbdKeyPalPressed[];
extern const unsigned char g_WifiPlayA_AlphaKbdKeyRectSize[];
extern const unsigned char g_WifiPlayA_AlphaKbdBankKeyCodes[];
extern const unsigned char g_WifiPlayA_AlphaKbdSpecialSize[];
extern struct { unsigned char prefix[12]; WifiPlayA_Counts_02126314 last, first, middle; } g_WifiPlayA_AlphaKbdGroupCounts;
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDMIDSIZE_1)
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdMidSize[];
#else
extern const unsigned short g_WifiPlayA_AlphaKbdMidSize[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDCHARSIZE_1)
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdCharSize[];
#else
extern const unsigned short g_WifiPlayA_AlphaKbdCharSize[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDMIDCOORDS_1)
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdMidCoords[];
#else
extern const unsigned short g_WifiPlayA_AlphaKbdMidCoords[][2];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDACTIONCOORDS_1)
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdActionCoords[];
#else
extern const unsigned short g_WifiPlayA_AlphaKbdActionCoords[][2];
#endif
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdActionSizeA[];
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDEXTRACOORDS_1)
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdExtraCoords[];
#else
extern const unsigned short g_WifiPlayA_AlphaKbdExtraCoords[][2];
#endif
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdExtraSize[];
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDKEYCOORDS_1)
extern const WifiPlayA_Pt_02125DDC g_WifiPlayA_AlphaKbdKeyCoords[];
#else
extern const unsigned short g_WifiPlayA_AlphaKbdKeyCoords[][2];
#endif
extern const unsigned short g_WifiPlayA_AlphaKbdCursorX[];
extern const unsigned short g_WifiPlayA_AlphaKbdCursorY[];
extern const signed char g_WifiPlayA_AlphaKbdNavTable[][4];
extern const unsigned char g_WifiPlayA_AlphaKbdSpecialCodes[];
extern const unsigned char g_WifiPlayA_NumKbdKeyPalNormal[];
extern const unsigned char g_WifiPlayA_NumKbdDigitLabels[];
extern const unsigned char g_WifiPlayA_NumKbdSpecialSize[];
extern const unsigned char g_WifiPlayA_NumKbdKeyPalPressed[];
extern const unsigned char g_WifiPlayA_NumKbdDigitCodes[];
extern const unsigned char g_WifiPlayA_NumKbdActionCodes[];
#if defined(OV015A_V_G_WIFIPLAYA_NUMKBDLAYOUTINFO_1)
extern const struct {
    unsigned char pad[0x20];
    WifiPlayA_Rect_02126B38 rect;
} g_WifiPlayA_NumKbdLayoutInfo;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDLAYOUTINFO_2)
extern struct { unsigned char prefix[16]; WifiPlayA_Counts_02127468 last, first, middle; } g_WifiPlayA_NumKbdLayoutInfo;
#else
extern const unsigned short g_WifiPlayA_NumKbdLayoutInfo[];
#endif
extern const unsigned short g_WifiPlayA_NumKbdMidSize[];
extern const unsigned short g_WifiPlayA_NumKbdExtraSize[];
extern const unsigned short g_WifiPlayA_NumKbdMidCoords[][2];
extern const unsigned short g_WifiPlayA_NumKbdExtraCoords[][2];
extern const unsigned short g_WifiPlayA_NumKbdKeySizes[];
extern const unsigned short g_WifiPlayA_NumKbdKeyCoords[][2];
extern WifiPlayA_Pos_02127674 g_WifiPlayA_NumKbdCursorCoords[];
extern const signed char g_WifiPlayA_NumKbdNavTable[][4];
extern const unsigned char g_WifiPlayA_NumKbdExtraCodes[];
extern const unsigned char g_WifiPlayA_OptionsPalSlots[];
extern const WifiPlayA_S22_021290EC g_WifiPlayA_OptionsBgPathA;
extern const WifiPlayA_S23_021290EC g_WifiPlayA_OptionsBgPathB;
extern const unsigned short g_WifiPlayA_OptionsTouchRects[];
#if defined(OV015A_V_G_WIFIPLAYA_OPTIONSCURSORBOX_1)
extern unsigned short g_WifiPlayA_OptionsCursorBox[];
#elif defined(OV015A_V_G_WIFIPLAYA_OPTIONSCURSORBOX_2)
extern WifiPlayA_Row_0212949C g_WifiPlayA_OptionsCursorBox[];
#else
extern const struct WifiPlayA_T_0212905c_0212905C g_WifiPlayA_OptionsCursorBox[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_OPTIONSCURSORRIGHT_1)
extern unsigned short g_WifiPlayA_OptionsCursorRight[];
#else
extern const struct WifiPlayA_T_0212905c_0212905C g_WifiPlayA_OptionsCursorRight[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_OPTIONSCURSORTOP_1)
extern unsigned short g_WifiPlayA_OptionsCursorTop[];
#else
extern const struct WifiPlayA_T_0212905c_0212905C g_WifiPlayA_OptionsCursorTop[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_OPTIONSCURSORBOTTOM_1)
extern unsigned short g_WifiPlayA_OptionsCursorBottom[];
#else
extern const struct WifiPlayA_T_0212905c_0212905C g_WifiPlayA_OptionsCursorBottom[];
#endif
extern unsigned char g_WifiPlayA_ApListBackRectX[];
extern unsigned char g_WifiPlayA_ApListBackRectY[];
extern unsigned char g_WifiPlayA_ApListBackRectW[];
#if defined(OV015A_V_G_WIFIPLAYA_TEXTINPUTCONFIG_1)
extern struct WifiPlayA_Data0213a318_0212BE2C g_WifiPlayA_TextInputConfig;
#else
extern const WifiPlayA_Pair2_0212B864 g_WifiPlayA_TextInputConfig;
#endif
extern unsigned char g_WifiPlayA_TextInputMaxLen[];
extern unsigned char g_WifiPlayA_TextInputTitleIds[];
#if defined(OV015A_V_G_WIFIPLAYA_IPINPUTLIMITS_1)
extern const struct WifiPlayA_Tbl_0212C55C g_WifiPlayA_IpInputLimits;
#elif defined(OV015A_V_G_WIFIPLAYA_IPINPUTLIMITS_2)
extern const WifiPlayA_Str4_0212C708 g_WifiPlayA_IpInputLimits;
#else
extern const struct WifiPlayA_MsgSrc_0212BFC4 g_WifiPlayA_IpInputLimits;
#endif
extern const struct WifiPlayA_LoaderTable_0212BFC4 g_WifiPlayA_IpInputLoaders;
#if defined(OV015A_V_G_WIFIPLAYA_ERRORCODETABLE_1)
extern unsigned char g_WifiPlayA_ErrorCodeTable[];
#else
extern const unsigned char g_WifiPlayA_ErrorCodeTable[];
#endif
extern const unsigned char g_WifiPlayA_ErrorMsgTable[];
extern const unsigned short g_WifiPlayA_ErrorLayoutX[];
extern const unsigned short g_WifiPlayA_ErrorLayoutY[];
extern unsigned char g_WifiPlayA_ManualActionIcons[];
#if defined(OV015A_V_G_WIFIPLAYA_MANUALCHOICEDATA_1)
extern const struct WifiPlayA_C4_0212e314_0212E314 g_WifiPlayA_ManualChoiceData;
#else
extern const struct {
    int pad0;
    WifiPlayA_Rect_0212DCF0 r0;
    WifiPlayA_Rect_0212DCF0 r1;
    WifiPlayA_Rect_0212DCF0 r2;
} g_WifiPlayA_ManualChoiceData;
#endif
extern const struct WifiPlayA_Map14_0212dfe0_0212DFE0 g_WifiPlayA_ManualActionMap;
extern const unsigned char g_WifiPlayA_ManualActionRects[][3];
extern const unsigned short g_WifiPlayA_ManualRowLabelIds[];
extern WifiPlayA_Rect_0212DCF0 g_WifiPlayA_ManualScrollTable[];
extern const struct WifiPlayA_Rect4_0212dfe0_0212DFE0 g_WifiPlayA_ManualActionLeft[];
extern const struct WifiPlayA_Rect4_0212dfe0_0212DFE0 g_WifiPlayA_ManualActionTop[];
extern const struct WifiPlayA_Rect4_0212dfe0_0212DFE0 g_WifiPlayA_ManualActionRight[];
#if defined(OV015A_V_G_WIFIPLAYA_MANUALTOGGLETILES_1)
extern const unsigned char g_WifiPlayA_ManualToggleTiles[];
#else
extern unsigned char g_WifiPlayA_ManualToggleTiles[];
#endif
extern unsigned char g_WifiPlayA_ManualTogglePals[];
extern unsigned char g_WifiPlayA_ManualToggleOffsets[];
#if defined(OV015A_V_G_WIFIPLAYA_FULLSCREENRECT_1)
extern char g_WifiPlayA_FullScreenRect[];
#else
extern const unsigned short g_WifiPlayA_FullScreenRect[];
#endif
extern unsigned char g_WifiPlayA_AossPacketTypeIds[];
#if defined(OV015A_V_G_WIFIPLAYA_AOSSSESSIONVARS_1)
extern int g_WifiPlayA_AossSessionVars;
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSSESSIONVARS_2)
extern unsigned int g_WifiPlayA_AossSessionVars[];
#else
extern int g_WifiPlayA_AossSessionVars[];
#endif
extern unsigned char g_WifiPlayA_AossBroadcastMac[];
#if defined(OV015A_V_G_WIFIPLAYA_AOSSDEFAULTSSID_1)
extern char g_WifiPlayA_AossDefaultSsid[];
#else
extern const char g_WifiPlayA_AossDefaultSsid[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_AOSSSCRAMBLEKEY_1)
extern const unsigned char g_WifiPlayA_AossScrambleKey[];
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSSCRAMBLEKEY_2)
extern char g_WifiPlayA_AossScrambleKey[];
#else
extern unsigned char g_WifiPlayA_AossScrambleKey[];
#endif
extern const WifiPlayA_Flag_088c_0212088C g_WifiPlayA_WcmSecurityFlags[];
extern unsigned char g_WifiPlayA_DialogAssetPath[];
extern char * g_WifiPlayA_SubBgScreenPaths[];
extern const unsigned char *g_WifiPlayA_AlphaKbdCharTables[];
extern const unsigned short *g_WifiPlayA_AlphaKbdGlyphTable[];
extern const int g_WifiPlayA_AlphaKbdTouchMeta[];
extern const char g_WifiPlayA_OptionsStrA[];
extern const char g_WifiPlayA_OptionsStrB[];
extern unsigned char g_WifiPlayA_UserInfoBgPath[];
extern unsigned char g_WifiPlayA_EraseConfirmBgPath[];
extern unsigned char g_WifiPlayA_TimedNoticeBgPath[];
extern unsigned char g_WifiPlayA_TransferConfirmBgPath[];
extern unsigned char g_WifiPlayA_TransferWaitBgPath[];
extern unsigned char g_WifiPlayA_TextInputBgPathA[];
extern unsigned char g_WifiPlayA_TextInputBgPathB[];
extern unsigned char g_WifiPlayA_TextInputBgPathC[];
extern unsigned char g_WifiPlayA_TextInputBgPathD[];
extern const char g_WifiPlayA_IpInputDefaultFmt[];
extern unsigned char g_WifiPlayA_IpInputBgPathA[];
extern unsigned char g_WifiPlayA_IpInputBgPathB[];
extern unsigned char g_WifiPlayA_IpInputBgPathC[];
extern unsigned char g_WifiPlayA_IpInputBgPathD[];
extern unsigned char g_WifiPlayA_ErrorScreenBgPath[];
extern const char g_WifiPlayA_ErrorCodeFmt[];
extern const char g_WifiPlayA_IpAddrFmt[];
#if defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_1)
extern unsigned int g_WifiPlayA_AossContext[];
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_2)
extern void *g_WifiPlayA_AossContext[];
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_3)
extern unsigned char g_WifiPlayA_AossContext[];
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_4)
extern struct WifiPlayA_CfgG_0213c2c0_0211F21C g_WifiPlayA_AossContext;
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_5)
extern unsigned int g_WifiPlayA_AossContext;
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_6)
extern struct WifiPlayA_S0213c2c0_0211F6D0 g_WifiPlayA_AossContext;
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_7)
extern struct WifiPlayA_S0213c2c0_0211F9D0 g_WifiPlayA_AossContext;
#else
extern int g_WifiPlayA_AossContext[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_AOSSPACKETMETA_1)
extern signed char g_WifiPlayA_AossPacketMeta[];
#else
extern unsigned char g_WifiPlayA_AossPacketMeta[];
#endif
extern unsigned char g_WifiPlayA_AossPeerNonce[];
extern unsigned char g_WifiPlayA_AossWorkBufA[];
extern unsigned char g_WifiPlayA_Crc32Table[];
extern unsigned char g_WifiPlayA_AossSessionKey[];
extern unsigned char g_WifiPlayA_AossDecodedBlockA[];
extern unsigned char g_WifiPlayA_AossDecodedBlockB[];
extern unsigned char g_WifiPlayA_AossDecodedBlockC[];
extern unsigned char g_WifiPlayA_AossDecodedBlockD[];
extern unsigned char g_WifiPlayA_AossPeerMac[];
extern unsigned char g_WifiPlayA_AossRc4SaltA[];
extern unsigned char g_WifiPlayA_AossRc4SaltB[];
#if defined(OV015A_V_G_WIFIPLAYA_AOSSCALLBACKS_1)
extern void *g_WifiPlayA_AossCallbacks;
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCALLBACKS_2)
extern struct {
    void *(*allocate)(unsigned int);
    void *event;
    void *reserved;
    void (*release)(void *);
} g_WifiPlayA_AossCallbacks;
#elif defined(OV015A_V_G_WIFIPLAYA_AOSSCALLBACKS_3)
extern void (*g_WifiPlayA_AossCallbacks[])(unsigned);
#else
extern unsigned char g_WifiPlayA_AossCallbacks[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_AOSSFREECALLBACK_1)
extern void *g_WifiPlayA_AossFreeCallback;
#else
extern unsigned char g_WifiPlayA_AossFreeCallback[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_WCMMSGQUEUE_1)
extern unsigned int g_WifiPlayA_WcmMsgQueue[];
#else
extern int g_WifiPlayA_WcmMsgQueue;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_WCMDRIVERSTATE_1)
extern unsigned int g_WifiPlayA_WcmDriverState[];
#else
extern int g_WifiPlayA_WcmDriverState[];
#endif
extern unsigned char g_WifiPlayA_WcmScanBssid[];
extern unsigned char g_WifiPlayA_WcmScanSsid[];
extern void *g_WifiPlayA_WfcAllocHooks[];
extern unsigned char g_WifiPlayA_WfcAllocMutex[];
#if defined(OV015A_V_G_WIFIPLAYA_BUSYICONSTATE_1)
extern void **g_WifiPlayA_BusyIconState;
#elif defined(OV015A_V_G_WIFIPLAYA_BUSYICONSTATE_2)
extern unsigned char *g_WifiPlayA_BusyIconState;
#else
extern struct WifiPlayA_S0213e784_02124CB0 *g_WifiPlayA_BusyIconState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_1)
extern char *g_WifiPlayA_FooterBarState;
#elif defined(OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_2)
extern signed char *g_WifiPlayA_FooterBarState;
#elif defined(OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_3)
extern void ** g_WifiPlayA_FooterBarState;
#elif defined(OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_4)
extern struct WifiPlayA_S0213e788_02124DF4 *g_WifiPlayA_FooterBarState;
#elif defined(OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_5)
extern WifiPlayA_State_02124F28 *g_WifiPlayA_FooterBarState;
#elif defined(OV015A_V_G_WIFIPLAYA_FOOTERBARSTATE_6)
extern unsigned char g_WifiPlayA_FooterBarState[];
#else
extern unsigned char * g_WifiPlayA_FooterBarState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_DIALOGSTATE_1)
extern struct { unsigned char f[256]; } g_WifiPlayA_DialogState;
#else
extern unsigned char g_WifiPlayA_DialogState;
#endif
extern unsigned char g_WifiPlayA_PathScratchBuf[];
#if defined(OV015A_V_G_WIFIPLAYA_CURSORSPRITES_1)
extern void ** g_WifiPlayA_CursorSprites[];
#else
extern void **g_WifiPlayA_CursorSprites;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_SUBBGSCREENBUF_1)
extern void * g_WifiPlayA_SubBgScreenBuf[];
#else
extern void * g_WifiPlayA_SubBgScreenBuf;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_SPINNERSTATE_1)
extern void **g_WifiPlayA_SpinnerState;
#else
extern WifiPlayA_State_02125688_02125688 *g_WifiPlayA_SpinnerState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_1)
extern char * g_WifiPlayA_AlphaKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_2)
extern signed char * g_WifiPlayA_AlphaKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_3)
extern WifiPlayA_State_021257A8 *g_WifiPlayA_AlphaKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_4)
extern void ** g_WifiPlayA_AlphaKbdState[];
#elif defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_5)
extern unsigned int g_WifiPlayA_AlphaKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_6)
extern WifiPlayA_KbdState_02126314 *g_WifiPlayA_AlphaKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_ALPHAKBDSTATE_7)
extern unsigned char * g_WifiPlayA_AlphaKbdState[];
#else
extern unsigned char *g_WifiPlayA_AlphaKbdState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_1)
extern unsigned char *g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_2)
extern char * g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_3)
extern void **g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_4)
extern WifiPlayA_OamMgr_02126B38 *g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_5)
extern unsigned int * g_WifiPlayA_NumKbdState[];
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_6)
extern unsigned int g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_7)
extern int * g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_8)
extern signed char * g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_9)
extern WifiPlayA_OamMgr_02127468 *g_WifiPlayA_NumKbdState;
#elif defined(OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_10)
extern WifiPlayA_State_02127674 *g_WifiPlayA_NumKbdState;
#else
extern unsigned int **g_WifiPlayA_NumKbdState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_SCENESTATE_1)
extern char g_WifiPlayA_SceneState[];
#elif defined(OV015A_V_G_WIFIPLAYA_SCENESTATE_2)
extern int g_WifiPlayA_SceneState[];
#elif defined(OV015A_V_G_WIFIPLAYA_SCENESTATE_3)
extern unsigned char g_WifiPlayA_SceneState[];
#elif defined(OV015A_V_G_WIFIPLAYA_SCENESTATE_4)
extern struct WifiPlayA_S_02127E4C g_WifiPlayA_SceneState;
#else
extern unsigned int g_WifiPlayA_SceneState[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_CONNTESTSTATE_1)
extern unsigned char * g_WifiPlayA_ConnTestState;
#elif defined(OV015A_V_G_WIFIPLAYA_CONNTESTSTATE_2)
extern unsigned int g_WifiPlayA_ConnTestState;
#else
extern char * g_WifiPlayA_ConnTestState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_MSGARCHIVE_1)
extern void ** g_WifiPlayA_MsgArchive;
#else
extern void * g_WifiPlayA_MsgArchive;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_1)
extern char *g_WifiPlayA_OptionsState[];
#elif defined(OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_2)
extern unsigned char g_WifiPlayA_OptionsState[];
#elif defined(OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_3)
extern unsigned char g_WifiPlayA_OptionsState[2];
#elif defined(OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_4)
extern unsigned char g_WifiPlayA_OptionsState;
#elif defined(OV015A_V_G_WIFIPLAYA_OPTIONSSTATE_5)
extern struct { unsigned char idx; unsigned char pad[3]; void *pal; } g_WifiPlayA_OptionsState;
#else
extern struct {
    unsigned char idx;
    unsigned char flag;
    unsigned char pad[6];
    unsigned int *sprite;
} g_WifiPlayA_OptionsState;
#endif
extern unsigned char g_WifiPlayA_EraseConfirmState;
extern unsigned char g_WifiPlayA_TimedNoticeTimer[];
extern unsigned char g_WifiPlayA_TransferConfirmState[];
extern unsigned char g_WifiPlayA_TransferStatus[];
#if defined(OV015A_V_G_WIFIPLAYA_APLISTSTATE_1)
extern unsigned char *g_WifiPlayA_ApListState[];
#elif defined(OV015A_V_G_WIFIPLAYA_APLISTSTATE_2)
extern struct WifiPlayA_G_b454_0212B454 g_WifiPlayA_ApListState;
#elif defined(OV015A_V_G_WIFIPLAYA_APLISTSTATE_3)
extern struct WifiPlayA_G_b4b0_0212B4B0 g_WifiPlayA_ApListState;
#elif defined(OV015A_V_G_WIFIPLAYA_APLISTSTATE_4)
extern struct {
    unsigned short pad;
    unsigned short pos;
    char *state;
} g_WifiPlayA_ApListState;
#elif defined(OV015A_V_G_WIFIPLAYA_APLISTSTATE_5)
extern unsigned char g_WifiPlayA_ApListState[];
#else
extern char g_WifiPlayA_ApListState[];
#endif
#if defined(OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_1)
extern unsigned char *g_WifiPlayA_TextInputState;
#elif defined(OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_2)
extern struct { unsigned char * field_0; } g_WifiPlayA_TextInputState;
#elif defined(OV015A_V_G_WIFIPLAYA_TEXTINPUTSTATE_3)
extern struct WifiPlayA_S_0212bda0_0212BDA0 *g_WifiPlayA_TextInputState;
#else
extern char *g_WifiPlayA_TextInputState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_IPINPUTSTATE_1)
extern struct { unsigned char * field_0; } g_WifiPlayA_IpInputState;
#elif defined(OV015A_V_G_WIFIPLAYA_IPINPUTSTATE_2)
extern struct WifiPlayA_Obj_0212C5DC *g_WifiPlayA_IpInputState;
#else
extern unsigned char *g_WifiPlayA_IpInputState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_ERRORSCREENSTATE_1)
extern int g_WifiPlayA_ErrorScreenState[];
#else
extern int g_WifiPlayA_ErrorScreenState;
#endif
#if defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_1)
extern char *g_WifiPlayA_ManualSettingsState[3];
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_2)
extern struct { unsigned char f[256]; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_3)
extern struct { unsigned char field_0; unsigned char pad_1[3]; unsigned short field_4; unsigned char pad_6[2]; unsigned char * field_8; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_4)
extern unsigned char *g_WifiPlayA_ManualSettingsState[];
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_5)
extern struct { int a, b; unsigned char *p; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_6)
extern struct {
    int pad0;
    unsigned short scroll;
    unsigned short pad6;
    unsigned char *owner;
} g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_7)
extern struct {
    int pad;
    unsigned short pos;
    unsigned short pad2;
    char *owner;
} g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_8)
extern WifiPlayA_Global0213e86c_0212D87C g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_9)
extern char *g_WifiPlayA_ManualSettingsState[];
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_10)
extern struct WifiPlayA_G_0212DB3C g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_11)
extern WifiPlayA_Global_0212DB94 g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_12)
extern struct {
    int pad0;
    unsigned short scroll;
} g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_13)
extern struct { unsigned short pad[2]; unsigned short val; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_14)
extern struct { int a; unsigned short scroll; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_15)
extern struct { unsigned char pad_0[4]; unsigned short field_4; unsigned char pad_6[2]; char * field_8; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_16)
extern WifiPlayA_State_0212DF88 g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_17)
extern struct { unsigned char mode; unsigned char pad; unsigned char sub; } g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_18)
extern struct {
    unsigned char mode;
    unsigned char pad1;
    unsigned char sub;
    unsigned char pad2;
    unsigned short pos;
} g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_19)
extern struct WifiPlayA_State6c_0212E0F8 g_WifiPlayA_ManualSettingsState;
#elif defined(OV015A_V_G_WIFIPLAYA_MANUALSETTINGSSTATE_20)
extern struct {
    unsigned char idx;
    unsigned char pad[7];
    struct WifiPlayA_Arr_0212e314_0212E314 *arr;
} g_WifiPlayA_ManualSettingsState;
#else
extern unsigned char g_WifiPlayA_ManualSettingsState[];
#endif
extern unsigned short g_WifiPlayA_WcmConnectCfgU16[];
extern unsigned char g_WifiPlayA_WcmMsgQueueRaw[];
extern unsigned char g_WifiPlayA_WcmConnectCfg[];
extern unsigned char g_WifiPlayA_WcmConnectKey[];

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV015_A_H */
