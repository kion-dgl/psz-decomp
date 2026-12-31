/* Readable-layer structs, MMIO helpers, symbol bridges, and per-TU extern views
 * for overlay ov015 upper half (WifiPlayB -- WFC Connection Setup Utility,
 * NVRAM profile manager, WM/Multiboot download-play, 2D canvas, input & task core).
 */
#ifndef PSZ_OV015_B_H
#define PSZ_OV015_B_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral pointer, symbol-address, and MMIO register helpers ---- */
typedef int  (*WifiPlayBWmFilterFn)(void *);
typedef void (*WifiPlayBApScanCbFn)(int);
typedef void (*WifiPlayBVoidPtrFn)(void *);

#define OV_S8PTR(p)                ((signed char *)(p))
#define OV_U16PTR(p)               ((unsigned short *)(p))
#define OV_S16PTR(p)               ((short *)(p))
#define OV_U32PTR(p)               ((unsigned int *)(p))
#define OV_S32PTR(p)               ((int *)(p))
#define OV_U64PTR(p)               ((unsigned long long *)(p))
#define OV015B_VPPTR(p)            ((void **)(p))
#define OV015B_VPPPTR(p)           ((void ***)(p))
#define OV015B_U32PPTR(p)          ((unsigned int **)(p))
#define OV015B_U8PPTR(p)           ((unsigned char **)(p))
#define OV015B_S8PPTR(p)           ((signed char **)(p))
#define OV015B_U16PPTR(p)          ((unsigned short **)(p))
#define OV015B_CPPPTR(p)           ((char **)(p))
#define OV015B_CPPPPTR(p)          ((char ***)(p))
#define OV015B_CU16PTR(p)          ((const unsigned short *)(p))
#define OV015B_SYM_VPTR(sym)       ((void *)((unsigned int)(sym)))
#define OV015B_SYM_VPTR0(sym)      ((void *)((unsigned int)(sym) + 0u))
#define OV015B_SYM_U32_0(sym)      ((unsigned int)(sym) + 0u)
#define OV015B_WM_FILTER_AT(expr)  (*(WifiPlayBWmFilterFn *)(expr))
#define OV015B_SCAN_CB_AT(p, off)  (*(WifiPlayBApScanCbFn *)((char *)(p) + (off)))
#define OV015B_VOL_WORK_PTR(p)     (*(struct WifiPlayB_02132918_Work * volatile *)&(p))
#define OV015B_VOL_VPTR(p)         (*(void * volatile *)&(p))

#define OV015B_CALL_VOID_PTR_THUMB(sym, arg) (((WifiPlayBVoidPtrFn)OV015B_SYM_U32_0(sym))(arg))
#define OV015B_AP_SCAN_STOPPING(ctx) (*(OvVu8 *)((ctx) + 7060) != 2)

#define OV015B_REG_DISPCNT_SUB     OV_REG_U32(0x04001000u)
#define OV015B_REG_MAIN_BG0CNT_PTR OV_REG_U16_PTR(0x04000008u)
#define OV015B_REG_MAIN_BG1CNT_PTR OV_REG_U16_PTR(0x0400000au)
#define OV015B_REG_SUB_BG0CNT_PTR  OV_REG_U16_PTR(0x04001008u)
#define OV015B_REG_MAIN_WIN0H_PTR  OV_REG_U16_PTR(0x04000040u)
#define OV015B_REG_MAIN_WIN1H_PTR  OV_REG_U16_PTR(0x04000042u)
#define OV015B_REG_SUB_WIN0H_PTR   OV_REG_U16_PTR(0x04001040u)
#define OV015B_REG_SUB_WIN1H_PTR   OV_REG_U16_PTR(0x04001042u)
#define OV015B_REG_MAIN_WININ_PTR  OV_REG_U16_PTR(0x04000048u)
#define OV015B_REG_MAIN_WINOUT_PTR OV_REG_U16_PTR(0x0400004au)
#define OV015B_REG_SUB_WININ_PTR   OV_REG_U16_PTR(0x04001048u)
#define OV015B_REG_SUB_WINOUT_PTR  OV_REG_U16_PTR(0x0400104au)
#define OV015B_REG_KEYINPUT_PTR    OV_REG_U16_PTR(0x04000130u)
#define OV015B_REG_EXTKEYIN_PTR    OV_REG_U16_PTR(0x027fffa8u)
#define OV015B_EXTKEYIN_U16        (*(unsigned short *)0x027fffa8u)
#define OV015B_REG_VBLANK_TICK     OV_REG_U32(0x027ffc3cu)
#define OV015B_MAIN_BLDCNT_VPTR    ((void *)0x04000050u)
#define OV015B_SUB_BLDCNT_VPTR     ((void *)0x04001050u)
#define OV015B_MAIN_BG_PLTT_VPTR   ((void *)0x05000000u)

/* ---- ARM9 function symbol bridges ---- */
#define CRT_MemCmp                           FUN_020015ac
#define G10_StrLen                           FUN_02003c70
#define G10_Atoi                             FUN_02005898
#define SndHandle_Stop                       FUN_0200d74c
#define SndHandle_SetVolume                  FUN_0200d7d8
#define NNS_SndPlayerSetTrackVolume          FUN_0200d84c
#define SndArcPlayer_StartSeqEx              FUN_0200fef0
#define NNS_FndAllocFromExpHeapEx            FUN_020121ac
#define NNS_FndFreeToExpHeap                 FUN_020121dc
#define Font_LookupGlyphIndex                FUN_02016cec
#define NNS_G2dFontGetCharWidthsFromIndex    FUN_02016d34
#define NNS_G2dCharCanvasDrawChar            FUN_02017bf0
#define G10_G2dCharCanvasInit                FUN_02017d14
#define NNS_G2dCharCanvasInitForOBJ1D        FUN_02017d40
#define G10_G2dMapScrToCharText              FUN_02017dc8
#define NNS_G2dCharCanvasCalcRequiredOBJ1D   FUN_02017ed4
#define NNS_G2dCharCanvasMakeOBJ1D           FUN_02017f30
#define TextPrinter_DrawString               FUN_02018444
#define NNSi_G2dTextCanvasDrawAlignedText    FUN_02018568
#define WM_ReadStatus                        FUN_020535e0
#define WM_GetAllowedChannel                 FUN_02053840
#define WM_GetDispersionBeaconPeriod         FUN_020538f0
#define WM_GetDispersionScanPeriod           FUN_02053980
#define WM_GetNextTgid                       FUN_02053b6c
#define WM_Initialize                        FUN_02053d14
#define WM_Disable                           FUN_02053d84
#define WM_PowerOff                          FUN_02053dbc
#define WM_SetParentParameter                FUN_02053dfc
#define WM_PowerOn                           FUN_02053f84
#define WM_EndParent                         FUN_02053f94
#define WM_StartScanEx                       FUN_020540c0
#define WM_Disconnect                        FUN_0205431c
#define WM_StartMP                           FUN_02054618
#define WM_EndMP                             FUN_020547b0
#define WM_StepDataSharing                   FUN_02054c94
#define WM_GetSharedDataAddress              FUN_020554f4
#define WM_StartKeySharing                   FUN_02055578
#define WM_EndDataSharing                    FUN_02055594
#define WM_SetWEPKey                         FUN_020555a0
#define WM_SetLifeTime                       FUN_020557f8
#define CARD_ReadRomAsyncCore                FUN_02056990
#define AT1_FS_InitFile                      FUN_02059cd4
#define FS_OpenFile                          FUN_02059fb4
#define AT1_FS_CloseFile                     FUN_02059ffc
#define AT1_FS_ReadFile                      FUN_0205a150
#define FX_DivS32                            FUN_0205c700
#define FX_ModS32                            FUN_0205c73c
#define G10_GxMainBg0ScrPtr                  FUN_0205e03c
#define G10_GxSubBg0ScrPtr                   FUN_0205e070
#define G10_GxMainBg0CharPtr                 FUN_0205e2d4
#define G2x_ChangeBlendBrightness            FUN_0205e4c8
#define G2x_ChangeBlendBrightness_           FUN_0205e4f0
#define GX_LoadBGPltt                        FUN_0205eb64
#define GX_LoadOBJPltt                       FUN_0205ec10
#define GXS_LoadBG1Scr                       FUN_0205ef3c
#define GX_LoadBG2Scr                        FUN_0205ef9c
#define GX_LoadBG0Char                       FUN_0205f11c
#define GXS_LoadBG0Char                      FUN_0205f17c
#define GX_LoadBG2Char                       FUN_0205f29c
#define MATH_CalcCRC16                       FUN_0205fe7c
#define MB_CommGetChildUser                  FUN_0205fef8
#define MB_CommIsBootable                    FUN_0205ff7c
#define MB_CommResponseRequest               FUN_0205ffd0
#define MB_GetSegmentLength                  FUN_020612ac
#define MB_ReadSegment                       FUN_0206132c
#define MB_RegisterFile                      FUN_0206181c
#define MB_CommStartSending                  FUN_020640b4
#define MBi_EndWirelessLocked                FUN_020641b0
#define MBi_ClearChildSlot                   FUN_020641ec
#define AT1_MI_CpuFill16                     FUN_020654b4
#define AT1_MI_CpuCopy16                     FUN_020654dc
#define AT1_MI_CpuFill32                     FUN_02065510
#define AT1_MI_CpuCopy32                     FUN_0206552c
#define MI_CpuCopyFast                       FUN_020655d8
#define AT1_MI_CpuFill8                      FUN_020656b8
#define AT1_MI_CpuCopy8                      FUN_02065774
#define MI_UncompressLZ8                     FUN_0206590c
#define OS_EnableIrqMask                     FUN_02065e00
#define OS_DisableIrqMask                    FUN_02065e30
#define G10_Sprintf                          FUN_02066274
#define DC_InvalidateRange                   FUN_020673d4
#define AT1_DC_FlushRange                    FUN_0206740c
#define OS_GetTick                           FUN_02067e0c
#define AT1_OS_DisableInterrupts             FUN_020683d4
#define AT1_OS_RestoreInterrupts             FUN_020683e8
#define OS_GetMacAddress                     FUN_020684f4
#define OS_GetOwnerInfo                      FUN_02068510
#define OS_Terminate                         FUN_02068728
#define TP_GetSamplingState                  FUN_0206af60
#define TP_GetCalibratedPoint                FUN_0206b15c
#define Upper6_Wcm_InitAndStart              FUN_020da80c
#define DwcAc_CopyApConfigSlot               FUN_020dab44
#define DwcNvram_WriteModifiedBlocks         FUN_020ea048
#define DwcNet_CountMaskBits                 FUN_020ea140
#define DwcNet_PrefixLenToMask               FUN_020ea16c
#define DwcNet_HasNonZeroHostBits            FUN_020ea1ac
#define DwcNet_IsValidUnicastOctet           FUN_020ea1ec
#define DwcNvram_PackUserId                  FUN_020ea648
#define Upper4_DwcNvram_LoadConfigInfo       FUN_020eab5c

/* ---- External ov015 function symbol bridges ---- */
#define WifiPlayB_ResetMenuChoice            FUN_overlay_15__02124cb0
#define WifiPlayB_GetMenuDecision            FUN_overlay_15__02124eb4
#define WifiPlayB_SetMenuDecision            FUN_overlay_15__02124ec4
#define WifiPlayB_ClearMenuDecision          FUN_overlay_15__02124edc
#define WifiPlayB_HideMenuCursor             FUN_overlay_15__02124f18
#define WifiPlayB_DrawHeaderBanner           FUN_overlay_15__02125214
#define WifiPlayB_FormatAssetPath            FUN_overlay_15__021252bc
#define WifiPlayB_LoadBgAsset                FUN_overlay_15__021252f8
#define WifiPlayB_SetFooterGuide             FUN_overlay_15__02125320
#define WifiPlayB_DrawSubStatusMsg           FUN_overlay_15__0212536c
#define WifiPlayB_DrawLabeledStatusMsg       FUN_overlay_15__021253b4
#define WifiPlayB_GetMessageTable            FUN_overlay_15__02125430
#define WifiPlayB_SetSmallCursorRect         FUN_overlay_15__0212546c
#define WifiPlayB_SetHighlightBox            FUN_overlay_15__021254e0
#define WifiPlayB_SetTopTitleId              FUN_overlay_15__021255f8
#define WifiPlayB_ClearTopTitle              FUN_overlay_15__02125638
#define WifiPlayB_SetConnMeterMode           FUN_overlay_15__02125688
#define WifiPlayB_SetNextSceneProc           FUN_overlay_15__02127de4
#define WifiPlayB_GetUtilityMode             FUN_overlay_15__02127e24
#define WifiPlayB_GetUtilityRegion           FUN_overlay_15__02127e40
#define WifiPlayB_GetUtilityReturnCode       FUN_overlay_15__02127e4c
#define WifiPlayB_TestUtilityFlag            FUN_overlay_15__02127e5c
#define WifiPlayB_FormatDialogText           FUN_overlay_15__02127f40
#define WifiPlayB_MainMenuSceneEntry         FUN_overlay_15__0212830c
#define WifiPlayB_SaveConfirmWaitProc        FUN_overlay_15__0212e4d4
#define WifiPlayB_SlotMenuExitProc           FUN_overlay_15__0212f724
#define WifiPlayB_SlotEraseDialogProc        FUN_overlay_15__0212fab4
#define WifiPlayB_DetailMenuLoopProc         FUN_overlay_15__0212fd98
#define WifiPlayB_DetailMenuExitProc         FUN_overlay_15__0212ff68
#define WifiPlayB_ConnTestLoopProc           FUN_overlay_15__021302b4
#define WifiPlayB_ConnTestPollTask           FUN_overlay_15__021303e0
#define WifiPlayB_SetupResultDialogProc      FUN_overlay_15__02130700
#define WifiPlayB_ResetConfirmExitProc       FUN_overlay_15__02130a7c
#define WifiPlayB_TransferScanLoopProc       FUN_overlay_15__02130c48
#define WifiPlayB_TransferScanCallback       FUN_overlay_15__02130e1c
#define WifiPlayB_ScrollBarUpdateTask        FUN_overlay_15__021311dc
#define WifiPlayB_BannerHoldTask             FUN_overlay_15__0213253c
#define WifiPlayB_ApScanWmCallback           FUN_overlay_15__02132af8
#define WifiPlayB_MbParentInit               FUN_overlay_15__02133564
#define WifiPlayB_WmSetWepKeyCallback        FUN_overlay_15__02133e50
#define WifiPlayB_WmStartMpCallback          FUN_overlay_15__02134000
#define WifiPlayB_WmMeasureChannelCb         FUN_overlay_15__021343e8
#define WifiPlayB_WmInitCallback             FUN_overlay_15__021345fc
#define WifiPlayB_RomReadAsyncCallback       FUN_overlay_15__0213552c
#define WifiPlayB_FadeStepTask               FUN_overlay_15__02135ce4

/* ---- ov015 upper-half function symbol bridges (0212e380..02137460) ---- */
#define WifiPlayB_ValidateActiveProfile      FUN_overlay_15__0212e380
#define WifiPlayB_ConfirmSaveSettings        FUN_overlay_15__0212e3fc
#define WifiPlayB_SetSaveScreenStep          FUN_overlay_15__0212e444
#define WifiPlayB_BeginSaveProfile           FUN_overlay_15__0212e450
#define WifiPlayB_LoadSaveScreenBg           FUN_overlay_15__0212e46c
#define WifiPlayB_SaveScreenNoopA            FUN_overlay_15__0212e560
#define WifiPlayB_SaveScreenNoopB            FUN_overlay_15__0212e564
#define WifiPlayB_EnterSlotSelectScene       FUN_overlay_15__0212f384
#define WifiPlayB_LoadSlotSelectBg           FUN_overlay_15__0212f3cc
#define WifiPlayB_CreateSlotStatusIcons      FUN_overlay_15__0212f47c
#define WifiPlayB_PollSlotSelectInput        FUN_overlay_15__0212f5c4
#define WifiPlayB_SlotSelectIdleHook         FUN_overlay_15__0212f660
#define WifiPlayB_HandleSlotSelectChoice     FUN_overlay_15__0212f664
#define WifiPlayB_UpdateSlotCursorRect       FUN_overlay_15__0212f8c8
#define WifiPlayB_MoveSlotSelectCursor       FUN_overlay_15__0212f914
#define WifiPlayB_HighlightSlotEraseBtn      FUN_overlay_15__0212fa58
#define WifiPlayB_HighlightSelectedSlot      FUN_overlay_15__0212fbb8
#define WifiPlayB_EnterDetailMenuScene       FUN_overlay_15__0212fc30
#define WifiPlayB_LoadDetailMenuBg           FUN_overlay_15__0212fd00
#define WifiPlayB_PollDetailMenuInput        FUN_overlay_15__0212fe28
#define WifiPlayB_DetailMenuIdleHook         FUN_overlay_15__0212ff2c
#define WifiPlayB_HandleDetailMenuChoice     FUN_overlay_15__0212ff30
#define WifiPlayB_MoveDetailMenuCursor       FUN_overlay_15__02130094
#define WifiPlayB_FlashDetailMenuItem        FUN_overlay_15__02130140
#define WifiPlayB_EnterConnTestScene         FUN_overlay_15__02130174
#define WifiPlayB_LoadConnTestBg             FUN_overlay_15__021301d8
#define WifiPlayB_StartWcmConnTest           FUN_overlay_15__02130248
#define WifiPlayB_ConnTestNoopA              FUN_overlay_15__0213032c
#define WifiPlayB_ConnTestNoopB              FUN_overlay_15__02130330
#define WifiPlayB_ConnTestNoopC              FUN_overlay_15__02130334
#define WifiPlayB_LoadAossIntroBg            FUN_overlay_15__02130468
#define WifiPlayB_AossIntroIdleHook          FUN_overlay_15__021304f8
#define WifiPlayB_TickAossIntroTimer         FUN_overlay_15__021305a4
#define WifiPlayB_LoadSetupResultBg          FUN_overlay_15__0213062c
#define WifiPlayB_ShowSetupResultDialog      FUN_overlay_15__021306ac
#define WifiPlayB_SetupResultNoopA           FUN_overlay_15__02130730
#define WifiPlayB_SetupResultNoopB           FUN_overlay_15__02130734
#define WifiPlayB_LoadErrorNoticeBg          FUN_overlay_15__021307b4
#define WifiPlayB_ErrorNoticeIdleHook        FUN_overlay_15__0213084c
#define WifiPlayB_TickErrorNoticeTimer       FUN_overlay_15__021308c4
#define WifiPlayB_LoadResetConfirmBg         FUN_overlay_15__02130920
#define WifiPlayB_PollResetConfirmInput      FUN_overlay_15__02130a20
#define WifiPlayB_ResetConfirmIdleHook       FUN_overlay_15__02130a44
#define WifiPlayB_HandleResetConfirmChoice   FUN_overlay_15__02130a48
#define WifiPlayB_IsLidClosed                FUN_overlay_15__02130b50
#define WifiPlayB_EnterTransferScanScene     FUN_overlay_15__02130b6c
#define WifiPlayB_LoadTransferScanBg         FUN_overlay_15__02130bd8
#define WifiPlayB_PollTransferScanInput      FUN_overlay_15__02130cbc
#define WifiPlayB_TransferScanIdleHook       FUN_overlay_15__02130ce0
#define WifiPlayB_HandleTransferScanCancel   FUN_overlay_15__02130ce4
#define WifiPlayB_InitPalBuffer              FUN_overlay_15__02130f80
#define WifiPlayB_FreePalBuffer              FUN_overlay_15__02130fc0
#define WifiPlayB_MarkPalBufferDirty         FUN_overlay_15__02130fe0
#define WifiPlayB_CopyPalRect                FUN_overlay_15__02130ff4
#define WifiPlayB_QueuePalSlotTransfer       FUN_overlay_15__02131064
#define WifiPlayB_PalSlotTransferTask        FUN_overlay_15__02131090
#define WifiPlayB_QueueFullPalTransfer       FUN_overlay_15__021310b0
#define WifiPlayB_FullPalTransferTask        FUN_overlay_15__021310cc
#define WifiPlayB_CreateScrollBar            FUN_overlay_15__021310f0
#define WifiPlayB_DestroyScrollBar           FUN_overlay_15__02131174
#define WifiPlayB_GetScrollBarPos            FUN_overlay_15__0213119c
#define WifiPlayB_GetScrollBarState          FUN_overlay_15__021311a8
#define WifiPlayB_SetScrollBarPos            FUN_overlay_15__021311b4
#define WifiPlayB_EnableScrollBar            FUN_overlay_15__021311bc
#define WifiPlayB_DisableScrollBar           FUN_overlay_15__021311cc
#define WifiPlayB_UpdateScrollBarDrag        FUN_overlay_15__021312d0
#define WifiPlayB_UpdateScrollDragAudio      FUN_overlay_15__02131350
#define WifiPlayB_SetScrollArrowState        FUN_overlay_15__021313b4
#define WifiPlayB_JumpScrollBarToTouch       FUN_overlay_15__021313d0
#define WifiPlayB_HitTestScrollBar           FUN_overlay_15__02131414
#define WifiPlayB_HitTestScrollArrows        FUN_overlay_15__02131470
#define WifiPlayB_GetScrollRegionRect        FUN_overlay_15__0213149c
#define WifiPlayB_MoveScrollThumb            FUN_overlay_15__02131518
#define WifiPlayB_WaitAndFreeWmWork          FUN_overlay_15__0213155c
#define WifiPlayB_GetActiveProfile           FUN_overlay_15__021318ac
#define WifiPlayB_SetAutoIpFlag              FUN_overlay_15__021318bc
#define WifiPlayB_SetAutoDnsFlag             FUN_overlay_15__021318d0
#define WifiPlayB_SetProfileSsid             FUN_overlay_15__021318e4
#define WifiPlayB_SetProfileWepKey           FUN_overlay_15__0213190c
#define WifiPlayB_SetProfileIpStr            FUN_overlay_15__02131a24
#define WifiPlayB_SetProfileSubnetStr        FUN_overlay_15__02131a3c
#define WifiPlayB_SetProfileGatewayStr       FUN_overlay_15__02131a54
#define WifiPlayB_SetProfileDns1Str          FUN_overlay_15__02131a6c
#define WifiPlayB_SetProfileDns2Str          FUN_overlay_15__02131a84
#define WifiPlayB_GetProfileSsid             FUN_overlay_15__02131a9c
#define WifiPlayB_FormatProfileIpStr         FUN_overlay_15__02131ab8
#define WifiPlayB_FormatProfileSubnetStr     FUN_overlay_15__02131ae4
#define WifiPlayB_FormatProfileGatewayStr    FUN_overlay_15__02131b10
#define WifiPlayB_FormatProfileDns1Str       FUN_overlay_15__02131b40
#define WifiPlayB_FormatProfileDns2Str       FUN_overlay_15__02131b70
#define WifiPlayB_GetProfileSlotStatus       FUN_overlay_15__02131ba0
#define WifiPlayB_LoadProfileSlot            FUN_overlay_15__02131bb4
#define WifiPlayB_CommitActiveProfile        FUN_overlay_15__02131c58
#define WifiPlayB_GetNvramContext            FUN_overlay_15__02131f18
#define WifiPlayB_EraseProfileSlot           FUN_overlay_15__02131f24
#define WifiPlayB_ResetAllProfiles           FUN_overlay_15__02131f4c
#define WifiPlayB_FlushNvramSlot             FUN_overlay_15__02131fbc
#define WifiPlayB_ParseIpv4Octets            FUN_overlay_15__021320a8
#define WifiPlayB_HexCharToNibble            FUN_overlay_15__021320f8
#define WifiPlayB_PlaySfx                    FUN_overlay_15__02132190
#define WifiPlayB_SetSfxVolume               FUN_overlay_15__021321a8
#define WifiPlayB_SetSfxTrackVolume          FUN_overlay_15__021321bc
#define WifiPlayB_StopSfx                    FUN_overlay_15__021321d4
#define WifiPlayB_StartBannerSlideIn         FUN_overlay_15__021321f0
#define WifiPlayB_BannerSlideInStep0         FUN_overlay_15__021322a8
#define WifiPlayB_BannerSlideInStep1         FUN_overlay_15__02132334
#define WifiPlayB_BannerSlideInStep2         FUN_overlay_15__021323c0
#define WifiPlayB_BannerSlideInStep3         FUN_overlay_15__0213244c
#define WifiPlayB_BannerSlideInStep4         FUN_overlay_15__021324d8
#define WifiPlayB_StartBannerSlideOut        FUN_overlay_15__02132554
#define WifiPlayB_SwapBannerSprites          FUN_overlay_15__0213257c
#define WifiPlayB_IsBannerAnimating          FUN_overlay_15__0213260c
#define WifiPlayB_BannerSlideOutStep0        FUN_overlay_15__02132624
#define WifiPlayB_BannerSlideOutStep1        FUN_overlay_15__02132680
#define WifiPlayB_BannerSlideOutStep2        FUN_overlay_15__02132704
#define WifiPlayB_BannerSlideOutStep3        FUN_overlay_15__02132788
#define WifiPlayB_BannerSlideOutFinish       FUN_overlay_15__0213280c
#define WifiPlayB_IsBannerReady              FUN_overlay_15__02132890
#define WifiPlayB_LoadBannerBgScr            FUN_overlay_15__021328b0
#define WifiPlayB_UploadBannerBgTask         FUN_overlay_15__021328e4
#define WifiPlayB_StartApScan                FUN_overlay_15__02132918
#define WifiPlayB_BeginWmScanEx              FUN_overlay_15__02132a28
#define WifiPlayB_StopApScan                 FUN_overlay_15__02132a50
#define WifiPlayB_SetApScanCallback          FUN_overlay_15__02132ae4
#define WifiPlayB_ProcessScanBeacons         FUN_overlay_15__02132b54
#define WifiPlayB_CheckScanPeerUpdate        FUN_overlay_15__02132c50
#define WifiPlayB_ApScanTimeoutTask          FUN_overlay_15__02132d28
#define WifiPlayB_OpenPopupDialog            FUN_overlay_15__02132e00
#define WifiPlayB_ClosePopupDialog           FUN_overlay_15__02133004
#define WifiPlayB_GetPopupDialogResult       FUN_overlay_15__02133030
#define WifiPlayB_IsPopupDialogOpen          FUN_overlay_15__02133040
#define WifiPlayB_PopupDimInTask             FUN_overlay_15__02133054
#define WifiPlayB_PopupSlideUpTask           FUN_overlay_15__02133094
#define WifiPlayB_LayoutPopupAtY             FUN_overlay_15__0213322c
#define WifiPlayB_ClipPopupSpriteY           FUN_overlay_15__02133344
#define WifiPlayB_HighlightPopupButton       FUN_overlay_15__0213338c
#define WifiPlayB_PopupSlideDownTask         FUN_overlay_15__02133430
#define WifiPlayB_PopupDimOutTask            FUN_overlay_15__02133484
#define WifiPlayB_MbStartSendAndRegister     FUN_overlay_15__02133614
#define WifiPlayB_MbLoadAndRegisterFile      FUN_overlay_15__02133644
#define WifiPlayB_MbAcceptChildEntry         FUN_overlay_15__021336c8
#define WifiPlayB_MbRejectChildEntry         FUN_overlay_15__02133728
#define WifiPlayB_MbAllowChildDownload       FUN_overlay_15__021337a8
#define WifiPlayB_MbBeginAllDownloads        FUN_overlay_15__02133828
#define WifiPlayB_MbAreAllChildrenBootable   FUN_overlay_15__021338ac
#define WifiPlayB_MbRequestBootAll           FUN_overlay_15__021338ec
#define WifiPlayB_MbAbortSession             FUN_overlay_15__02133980
#define WifiPlayB_MbFinishIfAllBooted        FUN_overlay_15__02133990
#define WifiPlayB_MbParentEventCallback      FUN_overlay_15__021339b0
#define WifiPlayB_MbSetState                 FUN_overlay_15__02133b9c
#define WifiPlayB_MbGetState                 FUN_overlay_15__02133ba8
#define WifiPlayB_MbGetChildMask             FUN_overlay_15__02133bb4
#define WifiPlayB_MbGetChildStatus           FUN_overlay_15__02133bec
#define WifiPlayB_MbGetChildUserRecord       FUN_overlay_15__02133c6c
#define WifiPlayB_MbFindChildByMac           FUN_overlay_15__02133c90
#define WifiPlayB_WmSetState                 FUN_overlay_15__02133d2c
#define WifiPlayB_WmRecordError              FUN_overlay_15__02133d7c
#define WifiPlayB_WmStartSetParentParam      FUN_overlay_15__02133d90
#define WifiPlayB_WmStartSetWepKey           FUN_overlay_15__02133e08
#define WifiPlayB_WmStartParent              FUN_overlay_15__02133e74
#define WifiPlayB_WmParentCallback           FUN_overlay_15__02133eb4
#define WifiPlayB_WmStartMp                  FUN_overlay_15__02133f98
#define WifiPlayB_WmStartDataSharing         FUN_overlay_15__021340c4
#define WifiPlayB_WmEndDataSharingNow        FUN_overlay_15__021340f0
#define WifiPlayB_WmEndMpMode0               FUN_overlay_15__02134114
#define WifiPlayB_WmEndParentNow             FUN_overlay_15__02134170
#define WifiPlayB_WmStopDataSharing          FUN_overlay_15__021341a4
#define WifiPlayB_WmEndMpMode1               FUN_overlay_15__021341dc
#define WifiPlayB_WmDisconnectChild          FUN_overlay_15__02134224
#define WifiPlayB_WmDisableAsync             FUN_overlay_15__02134264
#define WifiPlayB_WmDisableCallback          FUN_overlay_15__02134288
#define WifiPlayB_WmPowerOffCallback         FUN_overlay_15__021342a8
#define WifiPlayB_WmSetWorkPtr               FUN_overlay_15__021342c0
#define WifiPlayB_WmGetConnectedAidMask      FUN_overlay_15__021342cc
#define WifiPlayB_WmGetState                 FUN_overlay_15__021342dc
#define WifiPlayB_WmStartChannelSearch       FUN_overlay_15__021342e8
#define WifiPlayB_WmMeasureNextChannel       FUN_overlay_15__02134378
#define WifiPlayB_WmStartMeasureChannel      FUN_overlay_15__02134478
#define WifiPlayB_WmSelectBestChannel        FUN_overlay_15__0213448c
#define WifiPlayB_WmPickRandomChannelBit     FUN_overlay_15__021344dc
#define WifiPlayB_WmResetAndInit             FUN_overlay_15__02134568
#define WifiPlayB_WmInitAsync                FUN_overlay_15__021345c8
#define WifiPlayB_WmConfigureParent          FUN_overlay_15__02134634
#define WifiPlayB_WmSetConnectFilter         FUN_overlay_15__02134714
#define WifiPlayB_WmGetSharedDataPtr         FUN_overlay_15__02134720
#define WifiPlayB_WmStepDataSharing          FUN_overlay_15__02134740
#define WifiPlayB_WmDisableOrFatal           FUN_overlay_15__021347b0
#define WifiPlayB_WmShutdownSession          FUN_overlay_15__021347c4
#define WifiPlayB_WmPowerOffAsync            FUN_overlay_15__02134878
#define WifiPlayB_SessionRequestCancel       FUN_overlay_15__02134970
#define WifiPlayB_SessionPrepareParams       FUN_overlay_15__02134a10
#define WifiPlayB_SessionStart               FUN_overlay_15__02134a78
#define WifiPlayB_SessionStartDownload       FUN_overlay_15__02134ab0
#define WifiPlayB_SessionUpdateTick          FUN_overlay_15__02134ad4
#define WifiPlayB_SessionPollState           FUN_overlay_15__02134d68
#define WifiPlayB_SessionGetChildUser1       FUN_overlay_15__02134da0
#define WifiPlayB_SessionStepChannelScan     FUN_overlay_15__02134dac
#define WifiPlayB_SessionInitMbParent        FUN_overlay_15__02134e28
#define WifiPlayB_SessionStepMultiboot       FUN_overlay_15__02134e48
#define WifiPlayB_SessionBeginDataLink       FUN_overlay_15__02134f7c
#define WifiPlayB_SessionStepDataLink        FUN_overlay_15__02134fa0
#define WifiPlayB_SessionMarkTransferDone    FUN_overlay_15__02135100
#define WifiPlayB_SessionFinishShutdown      FUN_overlay_15__02135114
#define WifiPlayB_SessionClearPacketBufs     FUN_overlay_15__02135164
#define WifiPlayB_SessionExchangePacket      FUN_overlay_15__02135194
#define WifiPlayB_SessionProcessRxFrames     FUN_overlay_15__02135298
#define WifiPlayB_SessionGetRemoteStatus     FUN_overlay_15__02135340
#define WifiPlayB_ReadRomAsync               FUN_overlay_15__02135504
#define WifiPlayB_LoadAssetFile              FUN_overlay_15__0213553c
#define WifiPlayB_FreeAssetFile              FUN_overlay_15__021355e0
#define WifiPlayB_HasFileSuffix              FUN_overlay_15__02135604
#define WifiPlayB_AllocOamSprite             FUN_overlay_15__02135718
#define WifiPlayB_FreeOamSprite              FUN_overlay_15__02135820
#define WifiPlayB_GetSpriteOamEntry          FUN_overlay_15__0213587c
#define WifiPlayB_GetSpriteOamCount          FUN_overlay_15__02135884
#define WifiPlayB_SetSpriteObjMode           FUN_overlay_15__02135888
#define WifiPlayB_SetSpriteBlendAndPal       FUN_overlay_15__0213590c
#define WifiPlayB_SetSpritePos               FUN_overlay_15__0213596c
#define WifiPlayB_SetSpritePriority          FUN_overlay_15__02135a10
#define WifiPlayB_GetSpriteOamPos            FUN_overlay_15__02135a54
#define WifiPlayB_CopyCellToOam              FUN_overlay_15__02135aac
#define WifiPlayB_AllocSingleCellOam         FUN_overlay_15__02135af8
#define WifiPlayB_CreateCellSprite           FUN_overlay_15__02135b14
#define WifiPlayB_CreateRingQueue            FUN_overlay_15__02135b44
#define WifiPlayB_CreatePoolQueue            FUN_overlay_15__02135b60
#define WifiPlayB_RingQueuePush              FUN_overlay_15__02135b98
#define WifiPlayB_RingQueuePop               FUN_overlay_15__02135bd0
#define WifiPlayB_IsScreenFading             FUN_overlay_15__02135c44
#define WifiPlayB_StartScreenFade            FUN_overlay_15__02135c5c
#define WifiPlayB_StartFadeWait              FUN_overlay_15__02135d9c
#define WifiPlayB_CreateObjTextCanvas        FUN_overlay_15__02135ee8
#define WifiPlayB_DestroyObjTextCanvas       FUN_overlay_15__02135f78
#define WifiPlayB_CreateBgTextCanvas         FUN_overlay_15__02135f98
#define WifiPlayB_FlushBgTextCanvasTask      FUN_overlay_15__02136094
#define WifiPlayB_DestroyBgTextCanvas        FUN_overlay_15__02136100
#define WifiPlayB_DestroyBgTextCanvasByIdx   FUN_overlay_15__0213614c
#define WifiPlayB_DrawCanvasString           FUN_overlay_15__02136168
#define WifiPlayB_DrawCanvasGlyph            FUN_overlay_15__021361dc
#define WifiPlayB_DrawFixedWidthWideStr      FUN_overlay_15__02136208
#define WifiPlayB_DrawAlignedCanvasText      FUN_overlay_15__0213627c
#define WifiPlayB_ClearTextCanvas            FUN_overlay_15__021362f8
#define WifiPlayB_AttachCanvasToSprite       FUN_overlay_15__02136304
#define WifiPlayB_MarkBgCanvasDirty          FUN_overlay_15__02136368
#define WifiPlayB_PackPoint16                FUN_overlay_15__0213638c
#define WifiPlayB_PackRect16                 FUN_overlay_15__02136394
#define WifiPlayB_MakeRectFromOriginSize     FUN_overlay_15__021363a4
#define WifiPlayB_EnableVisiblePlanes        FUN_overlay_15__021363c4
#define WifiPlayB_DisableVisiblePlanes       FUN_overlay_15__02136410
#define WifiPlayB_SetGxWindowRect            FUN_overlay_15__02136460
#define WifiPlayB_SetGxWindowMask            FUN_overlay_15__0213653c
#define WifiPlayB_HeapAlloc                  FUN_overlay_15__02136694
#define WifiPlayB_HeapCalloc                 FUN_overlay_15__021366c4
#define WifiPlayB_HeapFreeSlot               FUN_overlay_15__021366dc
#define WifiPlayB_PollAllInput               FUN_overlay_15__021367ac
#define WifiPlayB_PollKeypadState            FUN_overlay_15__021367b8
#define WifiPlayB_PollTouchState             FUN_overlay_15__02136850
#define WifiPlayB_IsKeyTriggered             FUN_overlay_15__02136978
#define WifiPlayB_IsKeyRepeated              FUN_overlay_15__021369a8
#define WifiPlayB_IsKeyReleased              FUN_overlay_15__021369d8
#define WifiPlayB_IsTouchHeldInRect          FUN_overlay_15__02136a08
#define WifiPlayB_IsTouchTrigInRect          FUN_overlay_15__02136a68
#define WifiPlayB_IsTouchRepInRect           FUN_overlay_15__02136ac8
#define WifiPlayB_IsTouchRelInRect           FUN_overlay_15__02136b28
#define WifiPlayB_IsTouchTrigInBox           FUN_overlay_15__02136b88
#define WifiPlayB_GetTouchPos                FUN_overlay_15__02136bc8
#define WifiPlayB_ListUnlinkNode             FUN_overlay_15__02136d24
#define WifiPlayB_ListInsertBefore           FUN_overlay_15__02136d48
#define WifiPlayB_AllocOamSlot               FUN_overlay_15__02136e44
#define WifiPlayB_FreeOamSlot                FUN_overlay_15__02136e60
#define WifiPlayB_AllocObjVramBlock          FUN_overlay_15__02136f40
#define WifiPlayB_FreeObjVramBlock           FUN_overlay_15__02137050
#define WifiPlayB_StrnlenU8                  FUN_overlay_15__02137084
#define WifiPlayB_AsciiToUtf16               FUN_overlay_15__0213709c
#define WifiPlayB_RunTaskGroup               FUN_overlay_15__02137374
#define WifiPlayB_SpawnTask                  FUN_overlay_15__021373d8
#define WifiPlayB_SpawnTaskEx                FUN_overlay_15__021373e8
#define WifiPlayB_SetTaskCallback            FUN_overlay_15__0213743c
#define WifiPlayB_QueueTaskRemoval           FUN_overlay_15__02137440
#define WifiPlayB_DestroyTaskImmediate       FUN_overlay_15__02137458
#define WifiPlayB_FreeTaskNode               FUN_overlay_15__02137460

/* ---- ov015 global data symbol bridges ---- */
#define g_Arm9_ExtKeyInput                   DAT_027fffa8
#define g_WifiPlayB_MbChildMaskPtrsAlias     DAT_a_0213b710
#define g_WifiPlayB_PalMgrSlot               DAT_a_0213e8b0
#define g_WifiPlayB_ScrollBarSlot            DAT_a_0213e8bc
#define g_WifiPlayB_WmTempWorkSlot           DAT_a_0213e8c0
#define g_WifiPlayB_ApScanCtxSlot            DAT_a_0213e8d4
#define g_WifiPlayB_MainMenuThumbAddr        DAT_overlay_15__0212830d
#define g_WifiPlayB_SaveFinishThumbAddr      DAT_overlay_15__0212e42d
#define g_WifiPlayB_SlotMenuLoopThumbAddr    DAT_overlay_15__0212f52d
#define g_WifiPlayB_AossNextThumbAddr        DAT_overlay_15__021304fd
#define g_WifiPlayB_ErrorExitThumbAddr       DAT_overlay_15__02130851
#define g_WifiPlayB_TransferExitThumbAddr    DAT_overlay_15__02130d19
#define g_WifiPlayB_PalUploadThumbAddr       DAT_overlay_15__02131029
#define g_WifiPlayB_PalSlotCopyThumbAddr     DAT_overlay_15__02131091
#define g_WifiPlayB_PalFullCopyThumbAddr     DAT_overlay_15__021310cd
#define g_WifiPlayB_ApScanCbThumbAddr        DAT_overlay_15__02132af9
#define g_WifiPlayB_PopupInputThumbAddr      DAT_overlay_15__02133119
#define g_WifiPlayB_PopupInputAltThumbAddr   DAT_overlay_15__021331ed
#define g_WifiPlayB_PopupCloseThumbAddr      DAT_overlay_15__0213340d
#define g_WifiPlayB_PopupCleanupThumbAddr    DAT_overlay_15__021334c1
#define g_WifiPlayB_WmParentParamThumbAddr   DAT_overlay_15__02133dc1
#define g_WifiPlayB_WmEndMp0ThumbAddr        DAT_overlay_15__02134139
#define g_WifiPlayB_WmEndParentThumbAddr     DAT_overlay_15__0213418d
#define g_WifiPlayB_WmEndMp1ThumbAddr        DAT_overlay_15__02134201
#define g_WifiPlayB_WmDisconnectThumbAddr    DAT_overlay_15__0213424d
#define g_WifiPlayB_SessionFilterThumbAddr   DAT_overlay_15__02135139
#define g_WifiPlayB_FadeWaitThumbAddr        DAT_overlay_15__02135dd1
#define g_WifiPlayB_BgCanvasFreeThumbAddr    DAT_overlay_15__02136101
#define g_WifiPlayB_SlotStatusCellIds        DAT_overlay_15__0213a4c4
#define g_WifiPlayB_SlotSelectPalName        DAT_overlay_15__0213a4d0
#define g_WifiPlayB_SlotIconCoords           DAT_overlay_15__0213a4e6
#define g_WifiPlayB_SlotIconCoordsY          DAT_overlay_15__0213a4e8
#define g_WifiPlayB_SlotHitRects             DAT_overlay_15__0213a4fe
#define g_WifiPlayB_SlotCursorRects          DAT_overlay_15__0213a536
#define g_WifiPlayB_SlotEraseMsgIds          DAT_overlay_15__0213a570
#define g_WifiPlayB_DetailPalIndices         DAT_overlay_15__0213a578
#define g_WifiPlayB_DetailPalName            DAT_overlay_15__0213a57c
#define g_WifiPlayB_DetailNavTable           DAT_overlay_15__0213a592
#define g_WifiPlayB_DetailHitRects           DAT_overlay_15__0213a5b2
#define g_WifiPlayB_DetailBoxLeft            DAT_overlay_15__0213a5f2
#define g_WifiPlayB_DetailBoxTop             DAT_overlay_15__0213a5f4
#define g_WifiPlayB_DetailBoxRight           DAT_overlay_15__0213a5f6
#define g_WifiPlayB_DetailBoxBottom          DAT_overlay_15__0213a5f8
#define g_WifiPlayB_DetailBannerIds          DAT_overlay_15__0213a634
#define g_WifiPlayB_WcmInitTemplate          DAT_overlay_15__0213a63c
#define g_WifiPlayB_SetupResultMsgIds        DAT_overlay_15__0213a648
#define g_WifiPlayB_ScrollThumbCellIds       DAT_overlay_15__0213a654
#define g_WifiPlayB_ScrollThumbHeights       DAT_overlay_15__0213a658
#define g_WifiPlayB_ZeroIpv4Bytes            DAT_overlay_15__0213a6ac
#define g_WifiPlayB_BannerCellIds            DAT_overlay_15__0213a6b0
#define g_WifiPlayB_BannerPalIds             DAT_overlay_15__0213a6bf
#define g_WifiPlayB_BannerSpritePos          DAT_overlay_15__0213a6ce
#define g_WifiPlayB_ZeroMacAddr              DAT_overlay_15__0213a6e4
#define g_WifiPlayB_ScanServiceMagic         DAT_overlay_15__0213a6ec
#define g_WifiPlayB_WmScanParamTemplate      DAT_overlay_15__0213a6f8
#define g_WifiPlayB_PopupWinEffectFlags      DAT_overlay_15__0213a73c
#define g_WifiPlayB_PopupOuterWinRect        DAT_overlay_15__0213a746
#define g_WifiPlayB_PopupBtnPosIdx           DAT_overlay_15__0213a74e
#define g_WifiPlayB_PopupBtnCellIds          DAT_overlay_15__0213a762
#define g_WifiPlayB_PopupTextBounds          DAT_overlay_15__0213a780
#define g_WifiPlayB_PopupFrameOrigin         DAT_overlay_15__0213a798
#define g_WifiPlayB_PopupTargetY             DAT_overlay_15__0213a79a
#define g_WifiPlayB_PopupFrameWidth          DAT_overlay_15__0213a7b0
#define g_WifiPlayB_PopupFrameHeight         DAT_overlay_15__0213a7b2
#define g_WifiPlayB_PopupBtnCoords           DAT_overlay_15__0213a7c8
#define g_WifiPlayB_PopupFrameCellIds        DAT_overlay_15__0213a7f0
#define g_WifiPlayB_PopupBtnCounts           DAT_overlay_15__0213a7f8
#define g_WifiPlayB_FadeModeTable            DAT_overlay_15__0213a804
#define g_WifiPlayB_BgCanvasBaseTiles        DAT_overlay_15__0213a810
#define g_WifiPlayB_BgCanvasWidths           DAT_overlay_15__0213a814
#define g_WifiPlayB_BgCanvasHeights          DAT_overlay_15__0213a816
#define g_WifiPlayB_FullScreenTouchRect      DAT_overlay_15__0213a81c
#define g_WifiPlayB_SaveBgCharPath           DAT_overlay_15__0213b33c
#define g_WifiPlayB_SaveBgPalPath            DAT_overlay_15__0213b354
#define g_WifiPlayB_SaveBgScrPath            DAT_overlay_15__0213b36c
#define g_WifiPlayB_SlotObjPalPath           DAT_overlay_15__0213b444
#define g_WifiPlayB_SlotBgCharPath           DAT_overlay_15__0213b458
#define g_WifiPlayB_SlotBgPalPath            DAT_overlay_15__0213b470
#define g_WifiPlayB_SlotBgScrPath            DAT_overlay_15__0213b488
#define g_WifiPlayB_DetailBgCharPath         DAT_overlay_15__0213b4b4
#define g_WifiPlayB_DetailBgPalPath          DAT_overlay_15__0213b4cc
#define g_WifiPlayB_DetailBgScrPath          DAT_overlay_15__0213b4e4
#define g_WifiPlayB_ConnTestBgCharPath       DAT_overlay_15__0213b4f8
#define g_WifiPlayB_ConnTestBgPalPath        DAT_overlay_15__0213b510
#define g_WifiPlayB_ConnTestBgScrPath        DAT_overlay_15__0213b528
#define g_WifiPlayB_AossIntroBgScrPath       DAT_overlay_15__0213b53c
#define g_WifiPlayB_SetupResultBgScrPath     DAT_overlay_15__0213b550
#define g_WifiPlayB_ErrorNoticeBgScrPath     DAT_overlay_15__0213b564
#define g_WifiPlayB_ResetBgCharPath          DAT_overlay_15__0213b578
#define g_WifiPlayB_ResetBgPalPath           DAT_overlay_15__0213b590
#define g_WifiPlayB_ResetBgScrPath           DAT_overlay_15__0213b5a8
#define g_WifiPlayB_TransferBgCharPath       DAT_overlay_15__0213b5bc
#define g_WifiPlayB_TransferBgPalPath        DAT_overlay_15__0213b5d4
#define g_WifiPlayB_TransferBgScrPath        DAT_overlay_15__0213b5ec
#define g_WifiPlayB_Ipv4FmtStr               DAT_overlay_15__0213b600
#define g_WifiPlayB_BannerBgScrNames         DAT_overlay_15__0213b68c
#define g_WifiPlayB_MbChildMaskPtrs          DAT_overlay_15__0213b710
#define g_WifiPlayB_WmStateNames             DAT_overlay_15__0213bf58
#define g_WifiPlayB_WmLogStateFrom           DAT_overlay_15__0213c038
#define g_WifiPlayB_WmLogStateTo             DAT_overlay_15__0213c040
#define g_WifiPlayB_WmLogChildJoin           DAT_overlay_15__0213c044
#define g_WifiPlayB_WmLogChildLeave          DAT_overlay_15__0213c070
#define g_WifiPlayB_WmLogUnknownEvt          DAT_overlay_15__0213c09c
#define g_WifiPlayB_WmLogParentRecvSize      DAT_overlay_15__0213c114
#define g_WifiPlayB_WmLogParentSendSize      DAT_overlay_15__0213c12c
#define g_WifiPlayB_WmLogChosenChan          DAT_overlay_15__0213c15c
#define g_WifiPlayB_WmLogBadMode             DAT_overlay_15__0213c174
#define g_WifiPlayB_WmLogDsBusy              DAT_overlay_15__0213c190
#define g_WifiPlayB_WmLogDsFailed            DAT_overlay_15__0213c1c0
#define g_WifiPlayB_WmLogAlreadyIdle         DAT_overlay_15__0213c1f4
#define g_WifiPlayB_WmLogShutdownState       DAT_overlay_15__0213c218
#define g_WifiPlayB_CompressedSuffix         DAT_overlay_15__0213c264
#define g_WifiPlayB_DialogTextPool           DAT_overlay_15__0213e818
#define g_WifiPlayB_SaveScreenCtx            DAT_overlay_15__0213e86c
#define g_WifiPlayB_SlotMenuCtx              DAT_overlay_15__0213e88c
#define g_WifiPlayB_DetailMenuCtx            DAT_overlay_15__0213e894
#define g_WifiPlayB_ConnTestState            DAT_overlay_15__0213e89c
#define g_WifiPlayB_AossIntroTimer           DAT_overlay_15__0213e8a0
#define g_WifiPlayB_ErrorNoticeTimer         DAT_overlay_15__0213e8a4
#define g_WifiPlayB_ResetConfirmed           DAT_overlay_15__0213e8a8
#define g_WifiPlayB_TransferScanState        DAT_overlay_15__0213e8ac
#define g_WifiPlayB_PalMgr                   DAT_overlay_15__0213e8b0
#define g_WifiPlayB_ScrollBar                DAT_overlay_15__0213e8bc
#define g_WifiPlayB_WmTempWork               DAT_overlay_15__0213e8c0
#define g_WifiPlayB_NvramCtx                 DAT_overlay_15__0213e8c4
#define g_WifiPlayB_SndCtx                   DAT_overlay_15__0213e8c8
#define g_WifiPlayB_BannerCtx                DAT_overlay_15__0213e8cc
#define g_WifiPlayB_ApScanCtx                DAT_overlay_15__0213e8d4
#define g_WifiPlayB_DialogCtx                DAT_overlay_15__0213e8d8
#define g_WifiPlayB_MbParentCtx              DAT_overlay_15__0213e8dc
#define g_WifiPlayB_WmMgrCtx                 DAT_overlay_15__0213e8e0
#define g_WifiPlayB_SessionCtx               DAT_overlay_15__0213e8e8
#define g_WifiPlayB_AssetLoaderCtx           DAT_overlay_15__0213e8ec
#define g_WifiPlayB_SpriteBanks              DAT_overlay_15__0213e8f0
#define g_WifiPlayB_CellBanks                DAT_overlay_15__0213e8f4
#define g_WifiPlayB_FadeCtx                  DAT_overlay_15__0213e8fc
#define g_WifiPlayB_TextCanvasMgr            DAT_overlay_15__0213e900
#define g_WifiPlayB_ExpHeap                  DAT_overlay_15__0213e904
#define g_WifiPlayB_InputMgr                 DAT_overlay_15__0213e908
#define g_WifiPlayB_KeyRepeatTimers          DAT_overlay_15__0213e910
#define g_WifiPlayB_OamSlotPool              DAT_overlay_15__0213e928
#define g_WifiPlayB_ObjVramBanks             DAT_overlay_15__0213e92c
#define g_WifiPlayB_TaskGroups               DAT_overlay_15__0213e964
#define g_WifiPlayB_MainBlendRegSym          G_04000050

/* ---- Per-translation-unit struct layouts, inline helpers, and extern views ---- */
#ifdef OV_SELF_0212E380
extern unsigned char *WifiPlayB_GetActiveProfile(void);
extern int DwcNet_IsValidUnicastOctet(const void *);
extern int DwcNet_HasNonZeroHostBits(const void *, const void *);
#endif /* OV_SELF_0212E380 */
#ifdef OV_SELF_0212E3FC
extern unsigned char g_WifiPlayB_SaveFinishThumbAddr[];
extern unsigned char g_WifiPlayB_SaveScreenCtx[];



extern int WifiPlayB_GetPopupDialogResult(void);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_ClosePopupDialog(void);
extern void WifiPlayB_QueueFullPalTransfer(unsigned int);
extern void WifiPlayB_SetNextSceneProc(unsigned int);
#endif /* OV_SELF_0212E3FC */
#ifdef OV_SELF_0212E444
extern char g_WifiPlayB_SaveScreenCtx[];
#endif /* OV_SELF_0212E444 */
#ifdef OV_SELF_0212E450
extern void WifiPlayB_LoadSaveScreenBg(void),WifiPlayB_ClearTopTitle(void),WifiPlayB_CommitActiveProfile(void),WifiPlayB_SaveConfirmWaitProc(void),WifiPlayB_SetNextSceneProc(void (*)(void));
#endif /* OV_SELF_0212E450 */
#ifdef OV_SELF_0212E46C
extern unsigned char g_WifiPlayB_SaveBgCharPath[];
extern void GX_LoadBG2Char(void);
extern unsigned char g_WifiPlayB_SaveBgPalPath[];
extern void GX_LoadBGPltt(void);
extern unsigned char g_WifiPlayB_SaveBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_0212E46C_Copy)(void *,int,int);
extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_0212E46C_Copy);
#endif /* OV_SELF_0212E46C */
#ifdef OV_SELF_0212F384
extern unsigned char g_WifiPlayB_SlotMenuLoopThumbAddr[];
extern unsigned char *g_WifiPlayB_SlotMenuCtx[];
extern void *WifiPlayB_HeapCalloc(unsigned,int);
extern void WifiPlayB_LoadSlotSelectBg(void),WifiPlayB_SetTopTitleId(int),WifiPlayB_DrawHeaderBanner(int,int,int),WifiPlayB_SetFooterGuide(int),WifiPlayB_CreateSlotStatusIcons(void),WifiPlayB_UpdateSlotCursorRect(void),WifiPlayB_SetNextSceneProc(void *);
#endif /* OV_SELF_0212F384 */
#ifdef OV_SELF_0212F3CC
extern unsigned char g_WifiPlayB_SlotSelectPalName[];
extern unsigned char g_WifiPlayB_SlotObjPalPath[];
extern void GX_LoadOBJPltt(void);
extern unsigned char g_WifiPlayB_SlotBgCharPath[];
extern void GX_LoadBG2Char(void);
extern unsigned char g_WifiPlayB_SlotBgPalPath[];
extern void GX_LoadBGPltt(void);
extern unsigned char g_WifiPlayB_SlotBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_0212F3CC_Copy)(void *, unsigned int, unsigned int);
struct WifiPlayB_0212F3CC_Pal22 { unsigned char b[22]; };
struct WifiPlayB_0212F3CC_Owner8c {
    void *a;
    void *b[3];
    void *c[3];
};
struct WifiPlayB_0212F3CC_State8c {
    unsigned char sel;
    struct WifiPlayB_0212F3CC_Owner8c *owner;
};
extern struct WifiPlayB_0212F3CC_State8c g_WifiPlayB_SlotMenuCtx;

extern void WifiPlayB_LoadBgAsset(void *, WifiPlayB_0212F3CC_Copy);
extern int WifiPlayB_FormatAssetPath(const void *);
extern void *WifiPlayB_LoadAssetFile(int, int, int);
extern void WifiPlayB_EnableVisiblePlanes(int, int);
#endif /* OV_SELF_0212F3CC */
#ifdef OV_SELF_0212F47C
typedef struct { unsigned short x, y; } WifiPlayB_0212F47C_Coord_15;
typedef struct { int pad; void *a[3]; void *b[3]; } WifiPlayB_0212F47C_State_15_f47c;
typedef struct { int pad; WifiPlayB_0212F47C_State_15_f47c *state; } WifiPlayB_0212F47C_Global_15_f47c;
extern WifiPlayB_0212F47C_Global_15_f47c g_WifiPlayB_SlotMenuCtx;
extern const WifiPlayB_0212F47C_Coord_15 g_WifiPlayB_SlotIconCoords[];
extern const unsigned char g_WifiPlayB_SlotStatusCellIds[];
extern int WifiPlayB_GetProfileSlotStatus(int);
extern void *WifiPlayB_CreateCellSprite(int, int, int);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpritePriority(void *, int, int);
#endif /* OV_SELF_0212F47C */
#ifdef OV_SELF_0212F5C4
extern unsigned char g_WifiPlayB_SlotMenuCtx;
extern const char g_WifiPlayB_SlotHitRects[];
extern int WifiPlayB_IsTouchTrigInRect(const void *);
extern void WifiPlayB_SetMenuDecision(int);
extern void WifiPlayB_UpdateSlotCursorRect(void);
extern int WifiPlayB_IsKeyTriggered(int);
extern int WifiPlayB_IsKeyRepeated(int);
extern void WifiPlayB_MoveSlotSelectCursor(int);
#endif /* OV_SELF_0212F5C4 */
#ifdef OV_SELF_0212F664
struct WifiPlayB_0212F664_State8c {
    unsigned char sel;
    unsigned char *owner;
};
extern struct WifiPlayB_0212F664_State8c g_WifiPlayB_SlotMenuCtx;
extern const signed char g_WifiPlayB_SlotEraseMsgIds[];
extern int WifiPlayB_GetMenuDecision(void);
extern int WifiPlayB_GetUtilityReturnCode(void);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_HideMenuCursor(void);
extern void WifiPlayB_SetNextSceneProc(void (*)(void));
extern void WifiPlayB_MainMenuSceneEntry(void);
extern int WifiPlayB_GetProfileSlotStatus(int);
extern void WifiPlayB_ClearMenuDecision(int);
extern int WifiPlayB_GetUtilityRegion(void);
extern void WifiPlayB_OpenPopupDialog(int, int, int, int, int);
extern void WifiPlayB_HighlightSlotEraseBtn(void);
extern void WifiPlayB_SlotEraseDialogProc(void);
extern void WifiPlayB_LoadProfileSlot(unsigned);
extern void WifiPlayB_HighlightSelectedSlot(void);
extern void WifiPlayB_SlotMenuExitProc(void);
#endif /* OV_SELF_0212F664 */
#ifdef OV_SELF_0212F8C8
struct WifiPlayB_0212F8C8_Rect {
    unsigned short x, y, w, h;
};
extern unsigned char g_WifiPlayB_SlotMenuCtx;
extern struct WifiPlayB_0212F8C8_Rect g_WifiPlayB_SlotCursorRects[];
extern void WifiPlayB_SetHighlightBox(unsigned int, unsigned int, unsigned int, unsigned int);
extern void WifiPlayB_SetSmallCursorRect(unsigned int, unsigned int, unsigned int, unsigned int);
#endif /* OV_SELF_0212F8C8 */
#ifdef OV_SELF_0212F914
typedef struct {
    unsigned char cur;
    unsigned char pad[3];
    unsigned char *sub;
} WifiPlayB_0212F914_Cursor_0212f914;
extern WifiPlayB_0212F914_Cursor_0212f914 g_WifiPlayB_SlotMenuCtx;
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_UpdateSlotCursorRect(void);
#endif /* OV_SELF_0212F914 */
#ifdef OV_SELF_0212FA58
struct WifiPlayB_0212FA58_Owner8c {
    void *a;
    void *b[3];
    void *c[3];
};
struct WifiPlayB_0212FA58_State8c {
    unsigned char sel;
    struct WifiPlayB_0212FA58_Owner8c *owner;
};
extern struct WifiPlayB_0212FA58_State8c g_WifiPlayB_SlotMenuCtx;
extern const unsigned short g_WifiPlayB_SlotIconCoords[];
extern const unsigned short g_WifiPlayB_SlotIconCoordsY[];
extern int WifiPlayB_GetSpriteOamEntry(void *, int);
extern void WifiPlayB_CopyCellToOam(int, int, int);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpritePriority(void *, int, int);
#endif /* OV_SELF_0212FA58 */
#ifdef OV_SELF_0212FBB8
typedef struct {
    unsigned char sel;
    unsigned char pad[3];
    unsigned char *ptr;
} WifiPlayB_0212FBB8_PanelState_0212fbb8;
extern WifiPlayB_0212FBB8_PanelState_0212fbb8 g_WifiPlayB_SlotMenuCtx;
extern void WifiPlayB_QueuePalSlotTransfer(void *, int, int);
extern void WifiPlayB_SetSpriteBlendAndPal(void *, int, int, int);
extern int WifiPlayB_GetProfileSlotStatus(int);
#endif /* OV_SELF_0212FBB8 */
#ifdef OV_SELF_0212FC30
struct WifiPlayB_0212FC30_State94 {
    signed char a;
    signed char b;
    unsigned char c;
    void *owner;
};
extern struct WifiPlayB_0212FC30_State94 g_WifiPlayB_DetailMenuCtx;
extern const signed char g_WifiPlayB_DetailBannerIds[];
extern const unsigned short g_WifiPlayB_DetailBoxLeft[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxTop[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxRight[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxBottom[][4][4];
extern unsigned char *WifiPlayB_GetActiveProfile(void);
extern int WifiPlayB_GetUtilityRegion(void);
extern void WifiPlayB_LoadDetailMenuBg(void);
extern void WifiPlayB_ClearTopTitle(void);
extern void WifiPlayB_DrawHeaderBanner(int, int, int);
extern void WifiPlayB_SetFooterGuide(int);
extern int WifiPlayB_TestUtilityFlag(int);
extern void WifiPlayB_SetHighlightBox(int, int, int, int);
extern void WifiPlayB_SetNextSceneProc(void (*)(void));
extern void WifiPlayB_DetailMenuLoopProc(void);
#endif /* OV_SELF_0212FC30 */
#ifdef OV_SELF_0212FD00
extern unsigned char g_WifiPlayB_DetailPalName[];
extern unsigned char g_WifiPlayB_DetailBgCharPath[];
extern void GX_LoadBG2Char(void);
extern unsigned char g_WifiPlayB_DetailBgPalPath[];
extern void GX_LoadBGPltt(void);
extern unsigned char g_WifiPlayB_DetailBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_0212FD00_Copy)(void *, unsigned int, unsigned int);
struct WifiPlayB_0212FD00_Pal22 { unsigned char b[22]; };
struct WifiPlayB_0212FD00_State94 {
    signed char a;
    signed char b;
    unsigned char c;
    void *owner;
};
extern struct WifiPlayB_0212FD00_State94 g_WifiPlayB_DetailMenuCtx;

extern void WifiPlayB_LoadBgAsset(void *, WifiPlayB_0212FD00_Copy);
extern int WifiPlayB_FormatAssetPath(const void *);
extern void *WifiPlayB_LoadAssetFile(int, int, int);
#endif /* OV_SELF_0212FD00 */
#ifdef OV_SELF_0212FE28
struct WifiPlayB_0212FE28_State94 {
    signed char a;
    signed char b;
    unsigned char c;
    void *owner;
};
extern struct WifiPlayB_0212FE28_State94 g_WifiPlayB_DetailMenuCtx;
extern const unsigned char g_WifiPlayB_DetailHitRects[][4][8];
extern const unsigned short g_WifiPlayB_DetailBoxLeft[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxTop[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxRight[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxBottom[][4][4];
extern int WifiPlayB_TestUtilityFlag(int);
extern int WifiPlayB_IsTouchTrigInRect(const void *);
extern void WifiPlayB_SetMenuDecision(int);
extern void WifiPlayB_SetHighlightBox(int, int, int, int);
extern int WifiPlayB_IsKeyTriggered(int);
extern int WifiPlayB_IsKeyRepeated(int);
extern void WifiPlayB_MoveDetailMenuCursor(int);
#endif /* OV_SELF_0212FE28 */
#ifdef OV_SELF_0212FF30
extern unsigned char g_WifiPlayB_DetailMenuCtx[];
extern int WifiPlayB_GetMenuDecision(void);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_FlashDetailMenuItem(void);
extern void WifiPlayB_DetailMenuExitProc(void);
extern void WifiPlayB_SetNextSceneProc(void (*)(void));
#endif /* OV_SELF_0212FF30 */
#ifdef OV_SELF_02130094
struct WifiPlayB_02130094_State94 {
    signed char a;
    signed char b;
    unsigned char c;
    void *owner;
};
extern struct WifiPlayB_02130094_State94 g_WifiPlayB_DetailMenuCtx;
extern const signed char g_WifiPlayB_DetailNavTable[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxLeft[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxTop[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxRight[][4][4];
extern const unsigned short g_WifiPlayB_DetailBoxBottom[][4][4];
extern int WifiPlayB_TestUtilityFlag(int);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_SetHighlightBox(int, int, int, int);
#endif /* OV_SELF_02130094 */
#ifdef OV_SELF_02130140
struct WifiPlayB_02130140_B4 {
    unsigned char b[4];
};
struct WifiPlayB_02130140_State {
    signed char word0;
    signed char idx;
    unsigned short pad;
    void *ptr;
};
extern const struct WifiPlayB_02130140_B4 g_WifiPlayB_DetailPalIndices;
extern struct WifiPlayB_02130140_State g_WifiPlayB_DetailMenuCtx;
extern void WifiPlayB_QueuePalSlotTransfer(void *, int, int);
#endif /* OV_SELF_02130140 */
#ifdef OV_SELF_02130174
extern unsigned char g_WifiPlayB_ConnTestState;
extern void WifiPlayB_LoadConnTestBg(void),WifiPlayB_GetUtilityMode(unsigned *,unsigned *),WifiPlayB_SetFooterGuide(unsigned),WifiPlayB_ClearTopTitle(void),WifiPlayB_DrawSubStatusMsg(unsigned),WifiPlayB_ResetMenuChoice(unsigned),WifiPlayB_StartWcmConnTest(void),WifiPlayB_SetConnMeterMode(unsigned),WifiPlayB_ConnTestLoopProc(void),WifiPlayB_SetNextSceneProc(void (*)(void));
extern int WifiPlayB_DrawHeaderBanner(unsigned,int,unsigned),WifiPlayB_PlaySfx(unsigned);
#endif /* OV_SELF_02130174 */
#ifdef OV_SELF_021301D8
extern unsigned char g_WifiPlayB_ConnTestBgCharPath[];
extern void GX_LoadBG2Char(void);
extern unsigned char g_WifiPlayB_ConnTestBgPalPath[];
extern void GX_LoadBGPltt(void);
extern unsigned char g_WifiPlayB_ConnTestBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_021301D8_Copy)(void *,unsigned int,unsigned int);extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_021301D8_Copy);
#endif /* OV_SELF_021301D8 */
#ifdef OV_SELF_02130248
extern unsigned char g_WifiPlayB_WcmInitTemplate[];
typedef struct WifiPlayB_02130248_Config{void *(*WifiPlayB_02130248_allocate)(unsigned,unsigned);void (*release)(unsigned,void *,unsigned);unsigned char p[4];} WifiPlayB_02130248_Config;
extern unsigned char *WifiPlayB_GetActiveProfile(void);
extern void WifiPlayB_GetUtilityMode(unsigned *,unsigned *),DwcAc_CopyApConfigSlot(unsigned,const void *),WifiPlayB_ConnTestPollTask(void *,unsigned);
extern int Upper6_Wcm_InitAndStart(const WifiPlayB_02130248_Config *);
extern void *WifiPlayB_SpawnTask(unsigned,void (*)(void *,unsigned),unsigned,unsigned);
#pragma thumb off
extern void AT1_MI_CpuCopy32(const void *,void *,unsigned),OS_Terminate(void);
#pragma thumb on
#endif /* OV_SELF_02130248 */
#ifdef OV_SELF_02130468
extern unsigned char g_WifiPlayB_AossIntroBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_02130468_Copy)(void *,unsigned int,unsigned int);extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_02130468_Copy);
#endif /* OV_SELF_02130468 */
#ifdef OV_SELF_021305A4
extern unsigned char g_WifiPlayB_AossIntroTimer;
extern char g_WifiPlayB_MainMenuThumbAddr;
extern char g_WifiPlayB_AossNextThumbAddr;
extern void WifiPlayB_GetUtilityMode(int *, int *);
extern int WifiPlayB_GetUtilityReturnCode(void);
extern void WifiPlayB_SetNextSceneProc(void *);
#endif /* OV_SELF_021305A4 */
#ifdef OV_SELF_0213062C
extern unsigned char g_WifiPlayB_SetupResultBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_0213062C_Copy)(void *,unsigned int,unsigned int);extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_0213062C_Copy);
#endif /* OV_SELF_0213062C */
#ifdef OV_SELF_021306AC
extern unsigned char g_WifiPlayB_SetupResultMsgIds[];
typedef struct {unsigned entries[3];} WifiPlayB_021306AC_Messages;
extern int WifiPlayB_IsScreenFading(unsigned);
extern void WifiPlayB_GetUtilityMode(unsigned *,unsigned *);
extern void WifiPlayB_OpenPopupDialog(unsigned,unsigned,unsigned,int,unsigned);
extern void WifiPlayB_SetNextSceneProc(void (*)(void));
extern void WifiPlayB_SetupResultDialogProc(void);
#endif /* OV_SELF_021306AC */
#ifdef OV_SELF_021307B4
extern unsigned char g_WifiPlayB_ErrorNoticeBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_021307B4_Copy)(void *,unsigned int,unsigned int);
extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_021307B4_Copy);
#endif /* OV_SELF_021307B4 */
#ifdef OV_SELF_021308C4
extern unsigned char g_WifiPlayB_ErrorExitThumbAddr[];
extern unsigned char g_WifiPlayB_ErrorNoticeTimer[];
extern void WifiPlayB_SetNextSceneProc(void *);
#endif /* OV_SELF_021308C4 */
#ifdef OV_SELF_02130920
extern unsigned char g_WifiPlayB_ResetBgCharPath[];
extern void GX_LoadBG2Char(void);
extern unsigned char g_WifiPlayB_ResetBgPalPath[];
extern void GX_LoadBGPltt(void);
extern unsigned char g_WifiPlayB_ResetBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_02130920_Copy)(void *,unsigned int,unsigned int);extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_02130920_Copy);
#endif /* OV_SELF_02130920 */
#ifdef OV_SELF_02130A20
extern int WifiPlayB_IsKeyTriggered(unsigned int);
extern void WifiPlayB_SetMenuDecision(unsigned int);
#endif /* OV_SELF_02130A20 */
#ifdef OV_SELF_02130A48
extern unsigned char g_WifiPlayB_ResetConfirmed;
extern int WifiPlayB_GetMenuDecision(void);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_SetNextSceneProc(void (*)(void));
extern void WifiPlayB_ResetConfirmExitProc(void);
#endif /* OV_SELF_02130A48 */
#ifdef OV_SELF_02130B6C
extern unsigned char g_WifiPlayB_TransferScanState;
extern void WifiPlayB_LoadTransferScanBg(void);
extern void WifiPlayB_SetTopTitleId(int);
extern void WifiPlayB_SetFooterGuide(int);
extern void OS_GetOwnerInfo(void *);
extern void AT1_MI_CpuFill16(int, void *, int);
extern void AT1_MI_CpuCopy16(void *, const void *, int);
extern void WifiPlayB_DrawLabeledStatusMsg(void *, int);
extern void WifiPlayB_ResetMenuChoice(int);
extern void WifiPlayB_StartApScan(void (*)(void));
extern void WifiPlayB_TransferScanCallback(void);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_SetNextSceneProc(void (*)(void));
extern void WifiPlayB_TransferScanLoopProc(void);
#endif /* OV_SELF_02130B6C */
#ifdef OV_SELF_02130BD8
extern unsigned char g_WifiPlayB_TransferBgCharPath[];
extern void GX_LoadBG2Char(void);
extern unsigned char g_WifiPlayB_TransferBgPalPath[];
extern void GX_LoadBGPltt(void);
extern unsigned char g_WifiPlayB_TransferBgScrPath[];
extern void GX_LoadBG2Scr(void);
typedef void (*WifiPlayB_02130BD8_Copy)(void *,unsigned int,unsigned int);extern void WifiPlayB_LoadBgAsset(void *,WifiPlayB_02130BD8_Copy);
#endif /* OV_SELF_02130BD8 */
#ifdef OV_SELF_02130CBC
extern int WifiPlayB_IsKeyTriggered(unsigned int);
extern int WifiPlayB_IsLidClosed(void);
extern void WifiPlayB_SetMenuDecision(unsigned int);
#endif /* OV_SELF_02130CBC */
#ifdef OV_SELF_02130CE4
extern unsigned char g_WifiPlayB_TransferScanState;
extern unsigned char g_WifiPlayB_TransferExitThumbAddr[];
extern int WifiPlayB_GetMenuDecision(void);
extern void WifiPlayB_StopSfx(void);
extern void WifiPlayB_PlaySfx(int);
extern void WifiPlayB_SetNextSceneProc(unsigned int);
#endif /* OV_SELF_02130CE4 */
#ifdef OV_SELF_02130F80
extern unsigned char g_WifiPlayB_PalMgr[];
extern unsigned char g_WifiPlayB_PalUploadThumbAddr[];
extern void *WifiPlayB_HeapCalloc(int,int);
extern void MI_CpuCopyFast(const void *,void *,unsigned int);
extern void *WifiPlayB_SpawnTask(int,void *,void *,int);
#endif /* OV_SELF_02130F80 */
#ifdef OV_SELF_02130FC0
extern void WifiPlayB_DestroyTaskImmediate(unsigned int, void *);
extern void WifiPlayB_HeapFreeSlot(void **);
extern void **g_WifiPlayB_PalMgr;
extern void *g_WifiPlayB_PalMgrSlot;
#endif /* OV_SELF_02130FC0 */
#ifdef OV_SELF_02130FE0
extern char * g_WifiPlayB_PalMgr;
#endif /* OV_SELF_02130FE0 */
#ifdef OV_SELF_02130FF4
extern unsigned char * g_WifiPlayB_PalMgr;
extern void AT1_MI_CpuCopy16(const void *,void *,unsigned int);
#endif /* OV_SELF_02130FF4 */
#ifdef OV_SELF_02131064
extern unsigned char g_WifiPlayB_PalSlotCopyThumbAddr[];
extern unsigned int g_WifiPlayB_PalMgr[];
extern void *WifiPlayB_SpawnTask(unsigned int,void *,void *,unsigned int);
#endif /* OV_SELF_02131064 */
#ifdef OV_SELF_02131090
extern void * g_WifiPlayB_PalMgr[];
extern void AT1_MI_CpuCopy16(const void *,void *,unsigned int);
extern void WifiPlayB_QueueTaskRemoval(unsigned int,void *);
#endif /* OV_SELF_02131090 */
#ifdef OV_SELF_021310B0
extern unsigned char g_WifiPlayB_PalFullCopyThumbAddr[];
extern unsigned char g_WifiPlayB_PalMgr[];



extern void *WifiPlayB_SpawnTask(unsigned int,void *,void *,unsigned int);
#endif /* OV_SELF_021310B0 */
#ifdef OV_SELF_021310CC
extern void * g_WifiPlayB_PalMgr[];
extern void AT1_MI_CpuCopy16(const void *,void *,unsigned int);
extern void WifiPlayB_QueueTaskRemoval(unsigned int,void *);
#endif /* OV_SELF_021310CC */
#ifdef OV_SELF_021310F0
struct WifiPlayB_021310F0_ScrollBar {
    void *spr;
    void *pad4;
    void *pad8;
    void *task;
    unsigned short u10;
    unsigned short u12;
    unsigned short u14;
    unsigned short ov_u16;
    unsigned char b18;
    unsigned char b19;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char b1c;
    unsigned char b1d;
};
extern struct WifiPlayB_021310F0_ScrollBar *g_WifiPlayB_ScrollBar;
extern const unsigned char g_WifiPlayB_ScrollThumbCellIds[];
extern void *WifiPlayB_HeapCalloc(unsigned int, int);
extern void WifiPlayB_PackPoint16(int, int, void *);
extern void *WifiPlayB_CreateCellSprite(int, int, int);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpritePriority(void *, int, int);
extern void *WifiPlayB_SpawnTask(int, void (*)(void), int, int);
extern void WifiPlayB_ScrollBarUpdateTask(void);
#endif /* OV_SELF_021310F0 */
#ifdef OV_SELF_02131174
extern void WifiPlayB_DestroyTaskImmediate(unsigned int, void *);
extern void WifiPlayB_FreeOamSprite(void *);
extern void WifiPlayB_HeapFreeSlot(void **);
extern void **g_WifiPlayB_ScrollBar;
extern void *g_WifiPlayB_ScrollBarSlot;
#endif /* OV_SELF_02131174 */
#ifdef OV_SELF_0213119C
extern unsigned char * g_WifiPlayB_ScrollBar;
#endif /* OV_SELF_0213119C */
#ifdef OV_SELF_021311A8
extern unsigned char * g_WifiPlayB_ScrollBar;
#endif /* OV_SELF_021311A8 */
#ifdef OV_SELF_021311B4
extern void WifiPlayB_MoveScrollThumb(void *);
#endif /* OV_SELF_021311B4 */
#ifdef OV_SELF_021311BC
extern unsigned char * g_WifiPlayB_ScrollBar;
#endif /* OV_SELF_021311BC */
#ifdef OV_SELF_021311CC
extern unsigned char * g_WifiPlayB_ScrollBar;
#endif /* OV_SELF_021311CC */
#ifdef OV_SELF_021312D0
struct WifiPlayB_021312D0_ScrollBar {
    void *spr;
    void *pad4;
    void *pad8;
    void *task;
    unsigned short u10;
    unsigned short u12;
    unsigned short u14;
    unsigned short ov_u16;
    unsigned char b18;
    unsigned char b19;
    unsigned char b1a;
    unsigned char b1b;
    unsigned char b1c;
    unsigned char b1d;
};
extern struct WifiPlayB_021312D0_ScrollBar *g_WifiPlayB_ScrollBar;
extern const unsigned char g_WifiPlayB_FullScreenTouchRect[];
extern const unsigned char g_WifiPlayB_ScrollThumbHeights[];
extern int WifiPlayB_IsTouchHeldInRect(const void *);
extern void WifiPlayB_GetTouchPos(unsigned short *);
extern void WifiPlayB_UpdateScrollDragAudio(int);
extern void WifiPlayB_MoveScrollThumb(int);
extern void WifiPlayB_StopSfx(void);
#endif /* OV_SELF_021312D0 */
#ifdef OV_SELF_02131350
extern unsigned char * g_WifiPlayB_ScrollBar;
extern void WifiPlayB_SetSfxVolume(int),WifiPlayB_SetSfxTrackVolume(unsigned,int);
#pragma thumb off
extern int FX_DivS32(int,int);
#pragma thumb on
#endif /* OV_SELF_02131350 */
#ifdef OV_SELF_021313B4
extern unsigned char * g_WifiPlayB_ScrollBar;
#endif /* OV_SELF_021313B4 */
#ifdef OV_SELF_021313D0
struct WifiPlayB_021313D0_Tbl { unsigned char a[32]; };
extern unsigned char *g_WifiPlayB_ScrollBar;
extern struct WifiPlayB_021313D0_Tbl g_WifiPlayB_ScrollThumbHeights;
extern int WifiPlayB_GetTouchPos(unsigned short *);
extern void WifiPlayB_MoveScrollThumb(int);
#endif /* OV_SELF_021313D0 */
#ifdef OV_SELF_02131414
extern void WifiPlayB_GetScrollRegionRect(int,unsigned short *);extern int WifiPlayB_IsTouchRepInRect(const unsigned short *),WifiPlayB_IsTouchTrigInRect(const unsigned short *);
#endif /* OV_SELF_02131414 */
#ifdef OV_SELF_02131470
extern void WifiPlayB_GetScrollRegionRect(int,unsigned short *);
extern int WifiPlayB_IsTouchHeldInRect(const unsigned short *);
#endif /* OV_SELF_02131470 */
#ifdef OV_SELF_0213149C
extern unsigned char g_WifiPlayB_ScrollThumbHeights[];
extern unsigned char * g_WifiPlayB_ScrollBar[];
#endif /* OV_SELF_0213149C */
#ifdef OV_SELF_02131518
extern char *g_WifiPlayB_ScrollBar;
extern void WifiPlayB_SetSpritePos(void *, int, unsigned int, unsigned int);
#endif /* OV_SELF_02131518 */
#ifdef OV_SELF_0213155C
extern unsigned int WM_GetAllowedChannel(void);
extern void WifiPlayB_HeapFreeSlot(void **);
extern void *g_WifiPlayB_WmTempWork;
extern void *g_WifiPlayB_WmTempWorkSlot;
#endif /* OV_SELF_0213155C */
#ifdef OV_SELF_021318AC
extern char * g_WifiPlayB_NvramCtx;
#endif /* OV_SELF_021318AC */
#ifdef OV_SELF_021318BC
extern char * g_WifiPlayB_NvramCtx;
#endif /* OV_SELF_021318BC */
#ifdef OV_SELF_021318D0
extern char * g_WifiPlayB_NvramCtx;
#endif /* OV_SELF_021318D0 */
#ifdef OV_SELF_021318E4
extern char * g_WifiPlayB_NvramCtx[];
extern void AT1_MI_CpuCopy8(const void *,void *,unsigned int);
#endif /* OV_SELF_021318E4 */
#ifdef OV_SELF_0213190C
extern unsigned char *g_WifiPlayB_NvramCtx;
extern void AT1_MI_CpuFill8(void *, int, int);
extern int WifiPlayB_StrnlenU8(const unsigned char *, int);
extern int WifiPlayB_HexCharToNibble(unsigned char);
extern void AT1_MI_CpuCopy8(const void *, void *, int);
#endif /* OV_SELF_0213190C */
#ifdef OV_SELF_02131A24
extern char * g_WifiPlayB_NvramCtx;
extern void WifiPlayB_ParseIpv4Octets(void *,void *);
#endif /* OV_SELF_02131A24 */
#ifdef OV_SELF_02131A3C
extern char * g_WifiPlayB_NvramCtx;
extern void WifiPlayB_ParseIpv4Octets(void *,void *);
#endif /* OV_SELF_02131A3C */
#ifdef OV_SELF_02131A54
extern char * g_WifiPlayB_NvramCtx;
extern void WifiPlayB_ParseIpv4Octets(void *,void *);
#endif /* OV_SELF_02131A54 */
#ifdef OV_SELF_02131A6C
extern char * g_WifiPlayB_NvramCtx;
extern void WifiPlayB_ParseIpv4Octets(void *,void *);
#endif /* OV_SELF_02131A6C */
#ifdef OV_SELF_02131A84
extern char * g_WifiPlayB_NvramCtx;
extern void WifiPlayB_ParseIpv4Octets(void *,void *);
#endif /* OV_SELF_02131A84 */
#ifdef OV_SELF_02131A9C
#pragma thumb off
extern char * g_WifiPlayB_NvramCtx;
extern void AT1_MI_CpuCopy8(const void *,void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_02131A9C */
#ifdef OV_SELF_02131AB8
extern unsigned char * g_WifiPlayB_NvramCtx;
extern const char g_WifiPlayB_Ipv4FmtStr[];
extern int G10_Sprintf(char *,const char *,...);
#endif /* OV_SELF_02131AB8 */
#ifdef OV_SELF_02131AE4
extern unsigned char * g_WifiPlayB_NvramCtx;
extern const char g_WifiPlayB_Ipv4FmtStr[];
extern int G10_Sprintf(char *,const char *,...);
#endif /* OV_SELF_02131AE4 */
#ifdef OV_SELF_02131B10
extern unsigned char * g_WifiPlayB_NvramCtx;
extern const char g_WifiPlayB_Ipv4FmtStr[];
extern int G10_Sprintf(char *,const char *,...);
#endif /* OV_SELF_02131B10 */
#ifdef OV_SELF_02131B40
extern unsigned char * g_WifiPlayB_NvramCtx;
extern const char g_WifiPlayB_Ipv4FmtStr[];
extern int G10_Sprintf(char *,const char *,...);
#endif /* OV_SELF_02131B40 */
#ifdef OV_SELF_02131B70
extern unsigned char * g_WifiPlayB_NvramCtx;
extern const char g_WifiPlayB_Ipv4FmtStr[];
extern int G10_Sprintf(char *,const char *,...);
#endif /* OV_SELF_02131B70 */
#ifdef OV_SELF_02131BA0
extern char * g_WifiPlayB_NvramCtx;
#endif /* OV_SELF_02131BA0 */
#ifdef OV_SELF_02131BB4
#pragma thumb off
extern int CRT_MemCmp(const void *, const void *, unsigned);
#pragma thumb on
extern void DwcNet_PrefixLenToMask(unsigned, void *);

typedef struct {
    unsigned char raw[240];
} WifiPlayB_02131BB4_Entry;

typedef struct {
    WifiPlayB_02131BB4_Entry e;
    unsigned char pad[16];
} WifiPlayB_02131BB4_Slot;

struct WifiPlayB_02131BB4_Global {
    WifiPlayB_02131BB4_Slot slots[4];
    WifiPlayB_02131BB4_Entry active;
    unsigned char field_4f0[4];
    unsigned char profile;
    unsigned char flag1;
    unsigned char flag2;
};

extern struct WifiPlayB_02131BB4_Global *g_WifiPlayB_NvramCtx;
extern const char g_WifiPlayB_ZeroIpv4Bytes[];
#endif /* OV_SELF_02131BB4 */
#ifdef OV_SELF_02131C58
extern unsigned char * g_WifiPlayB_NvramCtx;
typedef struct {unsigned char data[240];} WifiPlayB_02131C58_Copy_overlay_15__02131c58_1_240;


extern unsigned DwcNet_CountMaskBits(const void *);
extern void WifiPlayB_FlushNvramSlot(unsigned);
#pragma thumb off
extern void AT1_MI_CpuFill8(void *,unsigned,unsigned),AT1_MI_CpuCopy8(const void *,void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_02131C58 */
#ifdef OV_SELF_02131F18
extern int g_WifiPlayB_NvramCtx[];
#endif /* OV_SELF_02131F18 */
#ifdef OV_SELF_02131F24
extern unsigned char *g_WifiPlayB_NvramCtx;
#pragma thumb off
extern void AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
#pragma thumb reset
extern void WifiPlayB_FlushNvramSlot(unsigned int);
#endif /* OV_SELF_02131F24 */
#ifdef OV_SELF_02131F4C
#pragma thumb off
extern void AT1_MI_CpuFill16(int, void *, unsigned int);
extern void AT1_MI_CpuCopy8(void *, void *, unsigned int);
#pragma thumb on
extern int Upper4_DwcNvram_LoadConfigInfo(void *);
extern void *DwcNvram_PackUserId(void *);
extern void WifiPlayB_FlushNvramSlot(int);

typedef struct {
    unsigned char pad0[0xe7];
    unsigned char f_e7;
    unsigned char pad1[0x8];
    unsigned char f_f0[0x10];
} WifiPlayB_02131F4C_Slot;

extern WifiPlayB_02131F4C_Slot *g_WifiPlayB_NvramCtx;
#endif /* OV_SELF_02131F4C */
#ifdef OV_SELF_02131FBC
typedef struct {
    unsigned char pad0[0xe7];
    unsigned char st;
    unsigned char pad1[7];
    unsigned char flag_ef;
    unsigned char pad2[14];
    unsigned short crc;
} WifiPlayB_02131FBC_Slot256;

typedef struct {
    WifiPlayB_02131FBC_Slot256 slots[4];
    unsigned char pad400[0xf8];
    unsigned char crc_table[1];
} WifiPlayB_02131FBC_SaveData;

extern WifiPlayB_02131FBC_SaveData *g_WifiPlayB_NvramCtx;
#pragma thumb off
extern void AT1_MI_CpuFill8(void *, int, int);
extern unsigned short MATH_CalcCRC16(const void *, const void *, int);
#pragma thumb on
extern void *WifiPlayB_HeapCalloc(unsigned int, int);
extern void DwcNvram_WriteModifiedBlocks(void *, const int *, void *);
extern void WifiPlayB_HeapFreeSlot(void **);
#endif /* OV_SELF_02131FBC */
#ifdef OV_SELF_021320A8
#pragma thumb off
extern void AT1_MI_CpuFill8(void *, int, int);
extern void AT1_MI_CpuCopy8(const void *, void *, int);
extern int G10_Atoi(const void *);
#pragma thumb on
#endif /* OV_SELF_021320A8 */
#ifdef OV_SELF_02132190
#pragma thumb off
extern char * g_WifiPlayB_SndCtx;
extern int SndArcPlayer_StartSeqEx(void *,unsigned,unsigned);
#pragma thumb on
#endif /* OV_SELF_02132190 */
#ifdef OV_SELF_021321A8
extern char * g_WifiPlayB_SndCtx;
extern void SndHandle_SetVolume(void *,unsigned int);
#endif /* OV_SELF_021321A8 */
#ifdef OV_SELF_021321BC
#pragma thumb off
extern char * g_WifiPlayB_SndCtx;
extern void NNS_SndPlayerSetTrackVolume(void *,unsigned,unsigned);
#pragma thumb on
#endif /* OV_SELF_021321BC */
#ifdef OV_SELF_021321D4
#pragma thumb off
extern char * g_WifiPlayB_SndCtx;
extern void SndHandle_Stop(void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_021321D4 */
#ifdef OV_SELF_021321F0
typedef struct WifiPlayB_021321F0_State { void *sprite[5]; void *task; unsigned tail; } WifiPlayB_021321F0_State;
typedef struct { int pad; WifiPlayB_021321F0_State *state; } WifiPlayB_021321F0_Global_15;
extern WifiPlayB_021321F0_Global_15 g_WifiPlayB_BannerCtx;
extern const unsigned short g_WifiPlayB_BannerSpritePos[][2];
extern const unsigned char g_WifiPlayB_BannerCellIds[][5];
extern const unsigned char g_WifiPlayB_BannerPalIds[][5];
extern void WifiPlayB_SetSpritePriority(void *, int, unsigned);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpriteBlendAndPal(void *, int, unsigned, unsigned);
extern void WifiPlayB_LoadBannerBgScr(unsigned);
extern void *WifiPlayB_HeapCalloc(unsigned, unsigned);
extern void *WifiPlayB_CreateCellSprite(unsigned, unsigned, unsigned);
extern void *WifiPlayB_SpawnTask(unsigned, void (*)(void *, unsigned), unsigned, unsigned);
extern void WifiPlayB_BannerSlideInStep0(void *, unsigned);
extern int WifiPlayB_PlaySfx(unsigned);
#endif /* OV_SELF_021321F0 */
#ifdef OV_SELF_021322A8
struct WifiPlayB_021322A8_G_22a8 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_021322A8_Pos_22a8 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_021322A8_G_22a8 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_021322A8_Pos_22a8 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideInStep1(void *);
#endif /* OV_SELF_021322A8 */
#ifdef OV_SELF_02132334
struct WifiPlayB_02132334_G_22a8 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_02132334_Pos_22a8 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_02132334_G_22a8 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_02132334_Pos_22a8 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideInStep2(void *);
#endif /* OV_SELF_02132334 */
#ifdef OV_SELF_021323C0
struct WifiPlayB_021323C0_G_22a8 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_021323C0_Pos_22a8 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_021323C0_G_22a8 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_021323C0_Pos_22a8 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideInStep3(void *);
#endif /* OV_SELF_021323C0 */
#ifdef OV_SELF_0213244C
struct WifiPlayB_0213244C_G_22a8 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_0213244C_Pos_22a8 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_0213244C_G_22a8 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_0213244C_Pos_22a8 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideInStep4(void *);
#endif /* OV_SELF_0213244C */
#ifdef OV_SELF_021324D8
extern unsigned char g_WifiPlayB_BannerCtx[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerHoldTask(void *);
#endif /* OV_SELF_021324D8 */
#ifdef OV_SELF_02132554
extern unsigned int * g_WifiPlayB_BannerCtx[];
extern void WifiPlayB_BannerSlideOutStep0(void);
extern void *WifiPlayB_SpawnTask(unsigned int,void *,void *,unsigned int);
#endif /* OV_SELF_02132554 */
#ifdef OV_SELF_0213257C
struct WifiPlayB_0213257C_G_257c {
    void *unk;
    void **sprites;
};
struct WifiPlayB_0213257C_Pos_257c {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_0213257C_G_257c g_WifiPlayB_BannerCtx;
extern const unsigned char g_WifiPlayB_BannerCellIds[][5];
extern const unsigned char g_WifiPlayB_BannerPalIds[][5];
extern const struct WifiPlayB_0213257C_Pos_257c g_WifiPlayB_BannerSpritePos[];
extern void *WifiPlayB_GetSpriteOamEntry(void *, unsigned int);
extern void WifiPlayB_CopyCellToOam(unsigned int, unsigned int, void *);
extern void WifiPlayB_SetSpritePriority(void *, int, unsigned int);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpriteBlendAndPal(void *, int, unsigned int, unsigned int);
extern void WifiPlayB_LoadBannerBgScr(unsigned int);
#endif /* OV_SELF_0213257C */
#ifdef OV_SELF_0213260C
extern unsigned char g_WifiPlayB_BannerCtx[];
#endif /* OV_SELF_0213260C */
#ifdef OV_SELF_02132624
extern unsigned char g_WifiPlayB_BannerCtx[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_BannerSlideOutStep1(void *);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
#endif /* OV_SELF_02132624 */
#ifdef OV_SELF_02132680
struct WifiPlayB_02132680_G_2680 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_02132680_Pos_2680 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_02132680_G_2680 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_02132680_Pos_2680 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideOutStep2(void *);
#endif /* OV_SELF_02132680 */
#ifdef OV_SELF_02132704
struct WifiPlayB_02132704_G_2680 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_02132704_Pos_2680 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_02132704_G_2680 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_02132704_Pos_2680 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideOutStep3(void *);
#endif /* OV_SELF_02132704 */
#ifdef OV_SELF_02132788
struct WifiPlayB_02132788_G_2680 {
    void *unk;
    void **sprites;
};
struct WifiPlayB_02132788_Pos_2680 {
    unsigned short x;
    unsigned short y;
};
extern struct WifiPlayB_02132788_G_2680 g_WifiPlayB_BannerCtx;
extern const struct WifiPlayB_02132788_Pos_2680 g_WifiPlayB_BannerSpritePos[];
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetTaskCallback(void *, void (*)(void *));
extern void WifiPlayB_BannerSlideOutFinish(void *);
#endif /* OV_SELF_02132788 */
#ifdef OV_SELF_0213280C
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_QueueTaskRemoval(int, void *);
extern void WifiPlayB_FreeOamSprite(void *);
extern void WifiPlayB_HeapFreeSlot(void *);

extern struct {
    int unk0;
    void **arr;
} g_WifiPlayB_BannerCtx;

extern struct {
    unsigned short a;
    unsigned short b;
} g_WifiPlayB_BannerSpritePos[];
#endif /* OV_SELF_0213280C */
#ifdef OV_SELF_02132890
extern unsigned char g_WifiPlayB_BannerCtx[];
#endif /* OV_SELF_02132890 */
#ifdef OV_SELF_021328B0
extern void * g_WifiPlayB_BannerCtx;
extern void WifiPlayB_UploadBannerBgTask(void);
extern void * g_WifiPlayB_BannerBgScrNames[];
extern void *WifiPlayB_FormatAssetPath(const void *);
extern void *WifiPlayB_LoadAssetFile(const void *,unsigned int *,int);
extern void *WifiPlayB_SpawnTask(int,unsigned int,unsigned int,int);
#endif /* OV_SELF_021328B0 */
#ifdef OV_SELF_021328E4
#pragma thumb off
extern void * g_WifiPlayB_BannerCtx[];
extern void AT1_DC_FlushRange(const void *,unsigned),GXS_LoadBG1Scr(const void *,unsigned,unsigned);
#pragma thumb on
extern void WifiPlayB_FreeAssetFile(void *),WifiPlayB_QueueTaskRemoval(unsigned,unsigned);
#endif /* OV_SELF_021328E4 */
#ifdef OV_SELF_02132918
struct WifiPlayB_02132918_WlanCfg36 {
    void *buf;
    int unk4;
    unsigned short tgid;
    unsigned short unkA;
    unsigned char unkC[8];
    unsigned char name[8];
    unsigned char unk1C;
    unsigned char flag;
    unsigned char unk1E[2];
    unsigned char user[36];
};

struct WifiPlayB_02132918_Work {
    unsigned char pad0[0xf00];
    unsigned char buf[0x470];
    void *cb;
    struct WifiPlayB_02132918_WlanCfg36 cfg;
    unsigned short state;
    unsigned char pad1[0x7ce];
    unsigned long long tick;
    void *task;
};

extern struct WifiPlayB_02132918_Work *g_WifiPlayB_ApScanCtx;
extern struct WifiPlayB_02132918_Work *g_WifiPlayB_ApScanCtxSlot;
extern const struct WifiPlayB_02132918_WlanCfg36 g_WifiPlayB_WmScanParamTemplate;
extern const unsigned char g_WifiPlayB_ScanServiceMagic[];
extern void *WifiPlayB_HeapCalloc(unsigned int, int);
extern void WifiPlayB_ApScanWmCallback(void *);
extern int WifiPlayB_BeginWmScanEx(void);
extern void *WifiPlayB_SpawnTask(int, void (*)(void *), int, int);
extern void WifiPlayB_ApScanTimeoutTask(void *);
extern void WifiPlayB_HeapFreeSlot(void *);

#pragma thumb off
extern unsigned long long OS_GetTick(void);
extern int WM_Initialize(void *, void (*)(void *), int);
extern void WM_ReadStatus(void *);
extern unsigned short WM_GetDispersionScanPeriod(void);
extern void OS_GetOwnerInfo(void *);
extern void AT1_MI_CpuCopy8(const void *, void *, int);
#pragma thumb on
#endif /* OV_SELF_02132918 */
#ifdef OV_SELF_02132A28
extern char * g_WifiPlayB_ApScanCtx;
extern unsigned char g_WifiPlayB_ApScanCbThumbAddr[];
extern int WM_StartScanEx(void *,void *);
#endif /* OV_SELF_02132A28 */
#ifdef OV_SELF_02132A50
extern unsigned char *g_WifiPlayB_ApScanCtx;
extern unsigned char *g_WifiPlayB_ApScanCtxSlot;
extern void WM_ReadStatus(void *);
extern int WM_Disable(void (*)(void *));
extern void WifiPlayB_ApScanWmCallback(void *);
extern int WM_PowerOff(void (*)(void *));
extern void WifiPlayB_DestroyTaskImmediate(int, void *);
extern void WifiPlayB_HeapFreeSlot(void *);
#endif /* OV_SELF_02132A50 */
#ifdef OV_SELF_02132AE4
extern char * g_WifiPlayB_ApScanCtx;
#endif /* OV_SELF_02132AE4 */
#ifdef OV_SELF_02132B54
struct WifiPlayB_02132B54_ScanHdr {
    unsigned char pad[14];
    unsigned short count;
    unsigned char *entries[1];
};
struct WifiPlayB_02132B54_Slot {
    unsigned char mac[6];
    unsigned char flag;
};
struct WifiPlayB_02132B54_Cfg {
    unsigned char pad[0x1300];
    struct WifiPlayB_02132B54_Slot slots[16];
    void (*cb)(int);
};
extern const unsigned char g_WifiPlayB_ScanServiceMagic[];
extern const unsigned char g_WifiPlayB_ZeroMacAddr[];
extern struct WifiPlayB_02132B54_Cfg *g_WifiPlayB_ApScanCtx;
extern void DC_InvalidateRange(void *, int);
extern int CRT_MemCmp(const void *, const void *, int);
extern void AT1_MI_CpuCopy8(const void *, void *, int);
#endif /* OV_SELF_02132B54 */
#ifdef OV_SELF_02132C50
struct WifiPlayB_02132C50_Peer {
    unsigned char mac[6];
    unsigned char flag;
};

struct WifiPlayB_02132C50_Cfg {
    unsigned char pad0[0xf00];
    unsigned char buf[0x400];
    struct WifiPlayB_02132C50_Peer peers[16];
    void (*cb)(int);
    unsigned char pad1[0x1b95 - 0x1374];
    unsigned char flag_1b95;
};

struct WifiPlayB_02132C50_ScanHdr {
    unsigned char pad[14];
    unsigned short count;
    unsigned char *entries[1];
};

extern struct WifiPlayB_02132C50_Cfg *g_WifiPlayB_ApScanCtx;
extern const unsigned char g_WifiPlayB_ScanServiceMagic[];
extern void DC_InvalidateRange(void *, int);
extern int CRT_MemCmp(const void *, const void *, int);
#endif /* OV_SELF_02132C50 */
#ifdef OV_SELF_02132D28
extern unsigned char *g_WifiPlayB_ApScanCtx;
extern const unsigned char g_WifiPlayB_ZeroMacAddr[];
extern unsigned long long OS_GetTick(void);
extern int CRT_MemCmp(const void *, const void *, int);
extern void WifiPlayB_QueueTaskRemoval(int, void *);
#endif /* OV_SELF_02132D28 */
#ifdef OV_SELF_02132E00
typedef struct {
    ov_u32 obj_count;
    ov_u8 b[6];
} WifiPlayB_02132E00_LocalCfg;

typedef struct {
    ov_u16 w0;
    ov_u16 w2;
} WifiPlayB_02132E00_Pair16;

extern const WifiPlayB_02132E00_LocalCfg g_WifiPlayB_PopupWinEffectFlags;
extern void *g_WifiPlayB_DialogTextPool;
extern ov_u8 *g_WifiPlayB_DialogCtx;
extern const ov_u8 g_WifiPlayB_PopupFrameCellIds[];
extern const ov_u8 g_WifiPlayB_PopupBtnCounts[];
extern const ov_u8 g_WifiPlayB_PopupBtnCellIds[];
extern const WifiPlayB_02132E00_Pair16 g_WifiPlayB_PopupTextBounds[];
extern const ov_u8 g_WifiPlayB_PopupOuterWinRect[];

extern int WifiPlayB_FormatDialogText(void *, int, int, int);
extern void *WifiPlayB_HeapCalloc(ov_u32, int);
extern void G2x_ChangeBlendBrightness(void *, int, int);
extern void *WifiPlayB_CreateCellSprite(int, int, int);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpritePriority(void *, int, int);
extern void *WifiPlayB_CreateObjTextCanvas(int, int, int, int, void *, int);
extern void *WifiPlayB_AllocOamSprite(int, ov_u32, int);
extern int WifiPlayB_GetMessageTable(void);
extern void WifiPlayB_DrawAlignedCanvasText(void *, int, int, int, int, int, int, int);
extern void WifiPlayB_AttachCanvasToSprite(void *, int, int, void *, int);
extern void WifiPlayB_SetGxWindowMask(int, int, int, int);
extern void WifiPlayB_SetGxWindowRect(int, int, const void *);
extern void WifiPlayB_LayoutPopupAtY(int);
extern void *WifiPlayB_SpawnTask(int, void (*)(void), int, int);
extern void WifiPlayB_PopupDimInTask(void);
extern void WifiPlayB_PopupSlideUpTask(void);
#endif /* OV_SELF_02132E00 */
#ifdef OV_SELF_02133004
extern void ** g_WifiPlayB_DialogCtx[];
extern unsigned char g_WifiPlayB_PopupCloseThumbAddr[];
extern void WifiPlayB_QueueTaskRemoval(unsigned int,void *);
extern void *WifiPlayB_SpawnTask(unsigned int,void *,void *,unsigned int);
#endif /* OV_SELF_02133004 */
#ifdef OV_SELF_02133030
extern signed char *g_WifiPlayB_DialogCtx;
#endif /* OV_SELF_02133030 */
#ifdef OV_SELF_02133040
extern unsigned int g_WifiPlayB_DialogCtx;
#endif /* OV_SELF_02133040 */
#ifdef OV_SELF_02133054
extern void WifiPlayB_PopupSlideUpTask(void);
extern signed char * g_WifiPlayB_DialogCtx;
extern void G2x_ChangeBlendBrightness_(void *,int);
extern void WifiPlayB_SetTaskCallback(void *,void *);
#endif /* OV_SELF_02133054 */
#ifdef OV_SELF_02133094
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_LayoutPopupAtY(int);
extern void *WifiPlayB_SpawnTask(int, void *, int, int);
extern void WifiPlayB_QueueTaskRemoval(int, void *);
struct WifiPlayB_02133094_State {
    void *obj_count;
    unsigned char pad[0x10];
    void *task_ptr;
    unsigned char pad2[4];
    unsigned char font_ptr;
};
extern struct WifiPlayB_02133094_State *g_WifiPlayB_DialogCtx;
extern unsigned short g_WifiPlayB_PopupTargetY[][2];
extern unsigned char g_WifiPlayB_PopupInputAltThumbAddr[];
extern unsigned char g_WifiPlayB_PopupInputThumbAddr[];
#endif /* OV_SELF_02133094 */
#ifdef OV_SELF_0213322C
extern unsigned char * volatile g_WifiPlayB_DialogCtx;
extern const unsigned short g_WifiPlayB_PopupFrameOrigin[][2];
extern const unsigned char g_WifiPlayB_PopupBtnCounts[];
extern const unsigned short g_WifiPlayB_PopupBtnCoords[][2][2];
extern const unsigned char g_WifiPlayB_PopupBtnPosIdx[][2];
extern const unsigned short g_WifiPlayB_PopupFrameHeight[][2];
extern const unsigned short g_WifiPlayB_PopupFrameWidth[][2];
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_ClipPopupSpriteY(void *, int);
extern void WifiPlayB_PackRect16(int, int, int, int, void *);
extern void WifiPlayB_SetGxWindowRect(int, int, const void *);
#endif /* OV_SELF_0213322C */
#ifdef OV_SELF_02133344
extern int WifiPlayB_GetSpriteOamCount(void *);
extern void WifiPlayB_GetSpriteOamPos(void *, int, int *, int *);
extern void WifiPlayB_SetSpriteObjMode(void *, int, int, int);
#endif /* OV_SELF_02133344 */
#ifdef OV_SELF_0213338C
struct WifiPlayB_0213338C_S0213e8d8 {
    int word0;
    int attr2;
    void *arr[5];
    unsigned char idx;
};

struct WifiPlayB_0213338C_Pair {
    unsigned short x;
    unsigned short y;
};

extern int WifiPlayB_GetSpriteOamEntry(void *, int);
extern void WifiPlayB_CopyCellToOam(int, int, int);
extern void WifiPlayB_SetSpritePos(void *, int, int, int);
extern void WifiPlayB_SetSpritePriority(void *, int, int);

extern struct WifiPlayB_0213338C_S0213e8d8 *g_WifiPlayB_DialogCtx;
extern unsigned char g_WifiPlayB_PopupBtnCellIds[][2];
extern unsigned char g_WifiPlayB_PopupBtnPosIdx[][2];
extern struct WifiPlayB_0213338C_Pair g_WifiPlayB_PopupBtnCoords[][2];
#endif /* OV_SELF_0213338C */
#ifdef OV_SELF_02133430
extern unsigned char g_WifiPlayB_DialogCtx[];
extern void WifiPlayB_PopupDimOutTask(void);
extern unsigned char g_WifiPlayB_PopupCleanupThumbAddr[];
extern void WifiPlayB_GetSpriteOamPos(void *,int,int *,int *);
extern void WifiPlayB_LayoutPopupAtY(int);
extern void WifiPlayB_SetTaskCallback(void *,void *);
#endif /* OV_SELF_02133430 */
#ifdef OV_SELF_02133484
extern char g_WifiPlayB_PopupCleanupThumbAddr[]; extern char g_WifiPlayB_DialogCtx[]; extern char g_WifiPlayB_MainBlendRegSym[];
extern void G2x_ChangeBlendBrightness_(void *,int);
extern void WifiPlayB_SetTaskCallback(void *,void *);
#endif /* OV_SELF_02133484 */
#ifdef OV_SELF_02133614
extern void WifiPlayB_MbSetState(unsigned),OS_Terminate(void);
extern int MB_CommStartSending(unsigned),WifiPlayB_MbLoadAndRegisterFile(void *);
#endif /* OV_SELF_02133614 */
#ifdef OV_SELF_02133644
extern void AT1_FS_InitFile(void *);
extern int FS_OpenFile(void *, const void *);
extern int AT1_FS_CloseFile(void *);
extern int MB_GetSegmentLength(void *);
extern int MB_ReadSegment(void *, void *, int);
extern int MB_RegisterFile(void *, void *);

extern unsigned char *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133644 */
#ifdef OV_SELF_021336C8
int MB_CommResponseRequest(int, int);
int AT1_OS_DisableInterrupts(void);
void AT1_OS_RestoreInterrupts(int);
void MBi_ClearChildSlot(int);

extern unsigned short *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_021336C8 */
#ifdef OV_SELF_02133728
int MB_CommResponseRequest(int, int);
int AT1_OS_DisableInterrupts(void);
void AT1_OS_RestoreInterrupts(int);
void MBi_ClearChildSlot(int);

extern unsigned short *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133728 */
#ifdef OV_SELF_021337A8
int MB_CommResponseRequest(int, int);
int AT1_OS_DisableInterrupts(void);
void AT1_OS_RestoreInterrupts(int);
void MBi_ClearChildSlot(int);

extern unsigned short *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_021337A8 */
#ifdef OV_SELF_02133828
void WifiPlayB_MbSetState(int);
int AT1_OS_DisableInterrupts(void);
void AT1_OS_RestoreInterrupts(int);
void MBi_ClearChildSlot(int);
void WifiPlayB_MbAllowChildDownload(int);

extern unsigned short *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133828 */
#ifdef OV_SELF_021338AC
extern unsigned short * g_WifiPlayB_MbParentCtx[];
extern int MB_CommIsBootable(int);
#endif /* OV_SELF_021338AC */
#ifdef OV_SELF_021338EC
extern int MB_CommResponseRequest(int, int);
extern int AT1_OS_DisableInterrupts(void);
extern int AT1_OS_RestoreInterrupts(int);
extern void MBi_ClearChildSlot(int);
extern void WifiPlayB_MbSetState(int);

extern unsigned short *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_021338EC */
#ifdef OV_SELF_02133980
extern void WifiPlayB_MbSetState(unsigned int);
extern void MBi_EndWirelessLocked(void);
#endif /* OV_SELF_02133980 */
#ifdef OV_SELF_02133990
extern unsigned short * g_WifiPlayB_MbParentCtx;
extern void MBi_EndWirelessLocked(void);
#endif /* OV_SELF_02133990 */
#ifdef OV_SELF_021339B0
extern unsigned char *g_WifiPlayB_MbParentCtx;
extern int WifiPlayB_MbGetState(void), WifiPlayB_MbGetChildStatus(int);
extern void WifiPlayB_MbFinishIfAllBooted(void), WifiPlayB_MbRejectChildEntry(int), WifiPlayB_MbAcceptChildEntry(int), WifiPlayB_MbAllowChildDownload(int), WifiPlayB_MbSetState(int);
#pragma thumb off
extern int AT1_OS_DisableInterrupts(void);
extern void AT1_OS_RestoreInterrupts(int), OS_Terminate(void);
extern void *MB_CommGetChildUser(int);
extern void AT1_MI_CpuCopy8(const void *, void *, unsigned int);
#pragma thumb on
#endif /* OV_SELF_021339B0 */
#ifdef OV_SELF_02133B9C
extern unsigned short * g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133B9C */
#ifdef OV_SELF_02133BA8
extern unsigned short * g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133BA8 */
#ifdef OV_SELF_02133BB4
extern char *g_WifiPlayB_MbParentCtx;
extern unsigned short *g_WifiPlayB_MbChildMaskPtrs[];
extern unsigned short *g_WifiPlayB_MbChildMaskPtrsAlias[];
#endif /* OV_SELF_02133BB4 */
#ifdef OV_SELF_02133BEC
int AT1_OS_DisableInterrupts(void);
void AT1_OS_RestoreInterrupts(int);
void AT1_MI_CpuCopy8(const void *, void *, int);

extern unsigned short *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133BEC */
#ifdef OV_SELF_02133C6C
extern char *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133C6C */
#ifdef OV_SELF_02133C90
typedef struct {
    unsigned char id[6];
    unsigned short val;
    unsigned char pad[22];
} WifiPlayB_02133C90_Rec;

typedef struct {
    unsigned short pad0;
    unsigned short mask;
    unsigned char pad1[32];
    WifiPlayB_02133C90_Rec recs[2];
} WifiPlayB_02133C90_Table;

extern WifiPlayB_02133C90_Table *g_WifiPlayB_MbParentCtx;
#endif /* OV_SELF_02133C90 */
#ifdef OV_SELF_02133D2C
extern unsigned char g_WifiPlayB_WmLogStateFrom[];
extern unsigned char g_WifiPlayB_WmLogStateTo[];
typedef void (*WifiPlayB_02133D2C_LogFn)(int, const void *, const void *);

struct WifiPlayB_02133D2C_LogCtx {
    WifiPlayB_02133D2C_LogFn log;
    char *state;
};

extern struct WifiPlayB_02133D2C_LogCtx g_WifiPlayB_WmMgrCtx;
extern const void *g_WifiPlayB_WmStateNames[];
#endif /* OV_SELF_02133D2C */
#ifdef OV_SELF_02133D7C
extern unsigned char g_WifiPlayB_WmMgrCtx[];
#endif /* OV_SELF_02133D7C */
#ifdef OV_SELF_02133D90
extern unsigned char g_WifiPlayB_WmParentParamThumbAddr[];
extern void * g_WifiPlayB_WmMgrCtx[];
extern void WifiPlayB_WmSetState(int);
extern int WM_SetParentParameter(unsigned int,void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_02133D90 */
#ifdef OV_SELF_02133E08
typedef void (*WifiPlayB_02133E08_Callback)(void *);
extern struct { void *log; char *state; } g_WifiPlayB_WmMgrCtx;
extern void WifiPlayB_WmSetState(int);
extern void WifiPlayB_WmRecordError(int);
extern void WifiPlayB_WmSetWepKeyCallback(void *);
extern int WM_SetWEPKey(WifiPlayB_02133E08_Callback, int, void *);
#endif /* OV_SELF_02133E08 */
#ifdef OV_SELF_02133E74
extern void WifiPlayB_WmParentCallback(void);
extern char * volatile g_WifiPlayB_WmMgrCtx[];
extern int WM_PowerOn(void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_02133E74 */
#ifdef OV_SELF_02133EB4
typedef void (*WifiPlayB_02133EB4_Log)(unsigned int, const char *, ...);
extern struct { WifiPlayB_02133EB4_Log log; char *state; } g_WifiPlayB_WmMgrCtx;
extern const char g_WifiPlayB_WmLogChildJoin[], g_WifiPlayB_WmLogChildLeave[], g_WifiPlayB_WmLogUnknownEvt[];
extern void WifiPlayB_WmRecordError(int), WifiPlayB_WmSetState(int);
extern int WifiPlayB_WmStartMp(void);
extern int WM_Disconnect(void *, unsigned short);
#endif /* OV_SELF_02133EB4 */
#ifdef OV_SELF_02133F98
typedef void (*WifiPlayB_02133F98_Callback)(void *);
extern struct { void *log; char *state; } g_WifiPlayB_WmMgrCtx;
extern void WifiPlayB_WmSetState(int);
extern void WifiPlayB_WmRecordError(int);
extern void WifiPlayB_WmStartMpCallback(void *);
extern int WM_StartMP(WifiPlayB_02133F98_Callback, void *, unsigned short, void *, unsigned short, int);
#endif /* OV_SELF_02133F98 */
#ifdef OV_SELF_021340C4
extern void * g_WifiPlayB_WmMgrCtx[];
extern void WifiPlayB_WmSetState(int);
extern int WM_StartKeySharing(void *,int);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_021340C4 */
#ifdef OV_SELF_021340F0
extern char * g_WifiPlayB_WmMgrCtx[];
extern int WM_EndDataSharing(void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_021340F0 */
#ifdef OV_SELF_02134114
extern unsigned char g_WifiPlayB_WmEndMp0ThumbAddr[];
extern void WifiPlayB_WmSetState(unsigned int);
extern int WM_EndMP(void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_02134114 */
#ifdef OV_SELF_02134170
extern unsigned char g_WifiPlayB_WmEndParentThumbAddr[];
extern void WifiPlayB_WmSetState(unsigned int);
extern int WM_EndParent(void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_02134170 */
#ifdef OV_SELF_021341A4
extern struct { unsigned char pad_0[4]; char * field_4; } g_WifiPlayB_WmMgrCtx;



extern void WifiPlayB_WmSetState(int);extern void WifiPlayB_WmRecordError(int);extern int WM_EndDataSharing(void *);
#endif /* OV_SELF_021341A4 */
#ifdef OV_SELF_021341DC
extern unsigned char g_WifiPlayB_WmEndMp1ThumbAddr[];
extern void WifiPlayB_WmSetState(unsigned int);
extern int WM_EndMP(void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_021341DC */
#ifdef OV_SELF_02134224
extern unsigned char g_WifiPlayB_WmDisconnectThumbAddr[];
extern void WifiPlayB_WmSetState(unsigned int);
extern int WM_Disconnect(void *,unsigned int);
extern void WifiPlayB_WmRecordError(int);
extern void WifiPlayB_WmDisableOrFatal(void);
#endif /* OV_SELF_02134224 */
#ifdef OV_SELF_02134264
extern void WifiPlayB_WmDisableCallback(void);
extern void WifiPlayB_WmSetState(unsigned int);
extern int WM_Disable(void *);
extern void WifiPlayB_WmRecordError(int);
#endif /* OV_SELF_02134264 */
#ifdef OV_SELF_02134288
extern void WifiPlayB_WmSetState(unsigned int);
extern void WifiPlayB_WmRecordError(unsigned int);
#endif /* OV_SELF_02134288 */
#ifdef OV_SELF_021342A8
extern void WifiPlayB_WmSetState(unsigned int);
#endif /* OV_SELF_021342A8 */
#ifdef OV_SELF_021342C0
extern unsigned int * g_WifiPlayB_WmMgrCtx[];
#endif /* OV_SELF_021342C0 */
#ifdef OV_SELF_021342CC
extern char g_WifiPlayB_WmMgrCtx[];
#endif /* OV_SELF_021342CC */
#ifdef OV_SELF_021342DC
extern unsigned int * g_WifiPlayB_WmMgrCtx[];
#endif /* OV_SELF_021342DC */
#ifdef OV_SELF_021342E8
extern struct { void *log; char *state; } g_WifiPlayB_WmMgrCtx;
extern void OS_GetMacAddress(void *);
extern void WifiPlayB_WmSetState(int);
extern void WifiPlayB_WmRecordError(int);
extern unsigned short WifiPlayB_WmMeasureNextChannel(unsigned short);
#endif /* OV_SELF_021342E8 */
#ifdef OV_SELF_02134378
extern unsigned int WM_GetAllowedChannel(void);
extern void WifiPlayB_WmRecordError(int);
extern void WifiPlayB_WmSetState(int);
extern void WifiPlayB_WmMeasureChannelCb(void *);
extern int WifiPlayB_WmStartMeasureChannel(void (*)(void *), unsigned short);
#endif /* OV_SELF_02134378 */
#ifdef OV_SELF_02134478
#pragma thumb off
extern int WM_SetLifeTime(unsigned,unsigned short,unsigned short,unsigned short,unsigned short);
#pragma thumb on
#endif /* OV_SELF_02134478 */
#ifdef OV_SELF_0213448C
extern unsigned char g_WifiPlayB_WmLogChosenChan[];
void OS_Terminate(void);
void WifiPlayB_WmSetState(int);
unsigned short WifiPlayB_WmPickRandomChannelBit(unsigned short);

typedef void (*WifiPlayB_0213448C_LogFn)(int, const void *, int);

struct WifiPlayB_0213448C_LogCtx {
    WifiPlayB_0213448C_LogFn log;
    char *state;
};

extern struct WifiPlayB_0213448C_LogCtx g_WifiPlayB_WmMgrCtx;
#endif /* OV_SELF_0213448C */
#ifdef OV_SELF_021344DC
typedef struct {
    unsigned char pad[0x58];
    unsigned int seed;
} WifiPlayB_021344DC_Rng;
typedef struct {
    void *unk0;
    WifiPlayB_021344DC_Rng *rng;
} WifiPlayB_021344DC_Global;
extern WifiPlayB_021344DC_Global g_WifiPlayB_WmMgrCtx;
#endif /* OV_SELF_021344DC */
#ifdef OV_SELF_02134568
typedef struct { int pad; char *ptr; } WifiPlayB_02134568_Holder_02134568;
extern WifiPlayB_02134568_Holder_02134568 g_WifiPlayB_WmMgrCtx;
extern int WifiPlayB_WmInitAsync(void);
#endif /* OV_SELF_02134568 */
#ifdef OV_SELF_021345C8
extern unsigned char g_WifiPlayB_WmMgrCtx[];



extern void WifiPlayB_WmSetState(int);extern void WifiPlayB_WmRecordError(int);extern void WifiPlayB_WmInitCallback(void *);extern int WM_Initialize(void *,void (*)(void *),int);
#endif /* OV_SELF_021345C8 */
#ifdef OV_SELF_02134634
typedef void (*WifiPlayB_02134634_Log)(unsigned int, const char *, ...);
extern struct { WifiPlayB_02134634_Log log; char *state; } g_WifiPlayB_WmMgrCtx;
extern const char g_WifiPlayB_WmLogParentRecvSize[], g_WifiPlayB_WmLogParentSendSize[], g_WifiPlayB_WmLogBadMode[];
#pragma thumb off
extern void OS_Terminate(void);
extern unsigned short WM_GetDispersionBeaconPeriod(void);
#pragma thumb on
extern void WifiPlayB_WmSetState(int);
extern int WifiPlayB_WmStartSetParentParam(void);
#endif /* OV_SELF_02134634 */
#ifdef OV_SELF_02134714
extern char g_WifiPlayB_WmMgrCtx[];
#endif /* OV_SELF_02134714 */
#ifdef OV_SELF_02134720
extern unsigned char g_WifiPlayB_WmMgrCtx[];


#pragma thumb off
extern int WM_GetSharedDataAddress(void *,const void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_02134720 */
#ifdef OV_SELF_02134740
extern unsigned char g_WifiPlayB_WmLogDsBusy[];
extern unsigned char g_WifiPlayB_WmLogDsFailed[];
int WM_StepDataSharing(void *, void *, void *);
void WifiPlayB_WmRecordError(int);

typedef void (*WifiPlayB_02134740_LogFn2)(int, const void *);

struct WifiPlayB_02134740_LogCtx2 {
    WifiPlayB_02134740_LogFn2 log;
    char *state;
};

extern struct WifiPlayB_02134740_LogCtx2 g_WifiPlayB_WmMgrCtx;
#endif /* OV_SELF_02134740 */
#ifdef OV_SELF_021347B0
extern int WifiPlayB_WmDisableAsync(void);
extern void WifiPlayB_WmSetState(int);
#endif /* OV_SELF_021347B0 */
#ifdef OV_SELF_021347C4
typedef void (*WifiPlayB_021347C4_Log)(unsigned int, const char *, ...);
extern struct { WifiPlayB_021347C4_Log log; char *state; } g_WifiPlayB_WmMgrCtx;
extern const char g_WifiPlayB_WmLogAlreadyIdle[], g_WifiPlayB_WmLogShutdownState[];
extern void WifiPlayB_WmSetState(int);
extern void WifiPlayB_WmDisableOrFatal(void);
extern int WifiPlayB_WmStopDataSharing(void), WifiPlayB_WmEndMpMode1(void);
extern int WifiPlayB_WmEndDataSharingNow(void), WifiPlayB_WmEndMpMode0(void);
#endif /* OV_SELF_021347C4 */
#ifdef OV_SELF_02134878
extern void WifiPlayB_WmPowerOffCallback(void);
extern int *g_WifiPlayB_WmMgrCtx[];
extern void OS_Terminate(void);
extern void WifiPlayB_WmSetState(int);
extern int WM_PowerOff(void *);
#endif /* OV_SELF_02134878 */
#ifdef OV_SELF_02134970
extern void MBi_EndWirelessLocked(void);
extern unsigned char *g_WifiPlayB_SessionCtx;
#endif /* OV_SELF_02134970 */
#ifdef OV_SELF_02134A10
extern struct { char * field_0; } g_WifiPlayB_SessionCtx;



extern void WifiPlayB_WmSetWorkPtr(unsigned);
#pragma thumb off
extern unsigned short WM_GetNextTgid(void);extern void AT1_MI_CpuCopy8(const void *,void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_02134A10 */
#ifdef OV_SELF_02134A78
extern unsigned char * g_WifiPlayB_SessionCtx;
extern void WifiPlayB_SessionPrepareParams(void);extern void WifiPlayB_WmResetAndInit(void);
#endif /* OV_SELF_02134A78 */
#ifdef OV_SELF_02134AB0
extern unsigned char * g_WifiPlayB_SessionCtx;
extern void WifiPlayB_MbBeginAllDownloads(void);
#endif /* OV_SELF_02134AB0 */
#ifdef OV_SELF_02134AD4
extern unsigned char *g_WifiPlayB_SessionCtx;
extern void WifiPlayB_SessionStart(void), WifiPlayB_SessionStepChannelScan(void), WifiPlayB_SessionInitMbParent(void), WifiPlayB_SessionStepMultiboot(void), WifiPlayB_SessionBeginDataLink(void), WifiPlayB_SessionStepDataLink(void), WifiPlayB_SessionMarkTransferDone(void), WifiPlayB_SessionFinishShutdown(void), WifiPlayB_WmPowerOffAsync(void), WifiPlayB_WmShutdownSession(void);
#pragma thumb off
extern void MBi_EndWirelessLocked(void);
#pragma thumb on
extern int WifiPlayB_WmGetState(void);
#endif /* OV_SELF_02134AD4 */
#ifdef OV_SELF_02134D68
extern unsigned char *g_WifiPlayB_SessionCtx;
#endif /* OV_SELF_02134D68 */
#ifdef OV_SELF_02134DA0
extern void MB_CommGetChildUser(int);
#endif /* OV_SELF_02134DA0 */
#ifdef OV_SELF_02134DAC
extern char * g_WifiPlayB_SessionCtx;
extern unsigned WifiPlayB_WmGetState(void);extern int WifiPlayB_WmStartChannelSearch(void);extern unsigned short WifiPlayB_WmSelectBestChannel(void);extern void WifiPlayB_WmDisableOrFatal(void);
#pragma thumb off
extern void OS_Terminate(void);
#pragma thumb on
#endif /* OV_SELF_02134DAC */
#ifdef OV_SELF_02134E28
extern char * g_WifiPlayB_SessionCtx;
extern void WifiPlayB_MbParentInit(void *,unsigned);
#endif /* OV_SELF_02134E28 */
#ifdef OV_SELF_02134E48
extern unsigned char *g_WifiPlayB_SessionCtx;
extern unsigned int WifiPlayB_MbGetState(void);
extern int WifiPlayB_MbGetChildMask(int);
extern void WifiPlayB_MbStartSendAndRegister(void *, unsigned short);
extern int WifiPlayB_MbAreAllChildrenBootable(void);
extern void WifiPlayB_MbRequestBootAll(void), WifiPlayB_MbAbortSession(void);
extern int WifiPlayB_WmGetState(void);
extern void WifiPlayB_WmPowerOffAsync(void);
#endif /* OV_SELF_02134E48 */
#ifdef OV_SELF_02134F7C
extern unsigned char * g_WifiPlayB_SessionCtx;
extern unsigned char g_WifiPlayB_SessionFilterThumbAddr[];
extern void WifiPlayB_SessionClearPacketBufs(void);
extern void WifiPlayB_WmSetConnectFilter(void *);
#endif /* OV_SELF_02134F7C */
#ifdef OV_SELF_02134FA0
extern unsigned char *g_WifiPlayB_SessionCtx;
extern unsigned int WifiPlayB_WmGetState(void);
extern int WifiPlayB_WmConfigureParent(int, unsigned short, unsigned short);
extern void WifiPlayB_SessionExchangePacket(unsigned short, unsigned short, const void *);
extern void WifiPlayB_SessionProcessRxFrames(void);
extern int WifiPlayB_SessionGetRemoteStatus(void);
#endif /* OV_SELF_02134FA0 */
#ifdef OV_SELF_02135100
extern char * g_WifiPlayB_SessionCtx;
#endif /* OV_SELF_02135100 */
#ifdef OV_SELF_02135114
extern unsigned char * g_WifiPlayB_SessionCtx;
extern unsigned int WifiPlayB_WmGetState(void);
extern int WifiPlayB_WmPowerOffAsync(void);
#endif /* OV_SELF_02135114 */
#ifdef OV_SELF_02135164
extern unsigned char g_WifiPlayB_SessionCtx[];
extern void AT1_MI_CpuFill8(void *,int,unsigned int);
#endif /* OV_SELF_02135164 */
#ifdef OV_SELF_02135194
extern unsigned char *g_WifiPlayB_SessionCtx;
extern void AT1_MI_CpuCopy8(const void *, void *, unsigned int);
extern int WifiPlayB_WmGetState(void), WifiPlayB_WmGetConnectedAidMask(void);
extern int WifiPlayB_WmStepDataSharing(void *);
extern const void *WifiPlayB_WmGetSharedDataPtr(unsigned short);
#endif /* OV_SELF_02135194 */
#ifdef OV_SELF_02135298
extern unsigned char *g_WifiPlayB_SessionCtx;
#endif /* OV_SELF_02135298 */
#ifdef OV_SELF_02135340
extern char * g_WifiPlayB_SessionCtx;
#endif /* OV_SELF_02135340 */
#ifdef OV_SELF_02135504
extern void CARD_ReadRomAsyncCore(int, unsigned int, void *, unsigned int, void *, void *, int);
extern void WifiPlayB_RomReadAsyncCallback(void);
#endif /* OV_SELF_02135504 */
#ifdef OV_SELF_0213553C
extern char *g_WifiPlayB_AssetLoaderCtx;
extern const char g_WifiPlayB_CompressedSuffix[];
extern void *WifiPlayB_RingQueuePop(void *);
extern void AT1_FS_InitFile(void *);
extern int FS_OpenFile(void *, const char *);
extern void OS_Terminate(void);
extern int WifiPlayB_HasFileSuffix(const char *, const char *, int);
extern void *WifiPlayB_HeapCalloc(unsigned int, int);
extern void AT1_FS_ReadFile(void *, void *, unsigned int);
extern void AT1_FS_CloseFile(void *);
extern void MI_UncompressLZ8(const void *, void *);
extern void WifiPlayB_HeapFreeSlot(void **);
#endif /* OV_SELF_0213553C */
#ifdef OV_SELF_021355E0
extern char * g_WifiPlayB_AssetLoaderCtx;
extern void WifiPlayB_HeapFreeSlot(void **),WifiPlayB_RingQueuePush(void *,unsigned);
#endif /* OV_SELF_021355E0 */
#ifdef OV_SELF_02135604
extern unsigned int G10_StrLen(char *);
extern int CRT_MemCmp(void *,void *,unsigned int);
#endif /* OV_SELF_02135604 */
#ifdef OV_SELF_02135718
typedef struct WifiPlayB_02135718_Node { struct WifiPlayB_02135718_Node *prev, *next; unsigned int start; unsigned char count; } WifiPlayB_02135718_Node;
typedef struct {
    unsigned char pad[0x200];
    WifiPlayB_02135718_Node head;
    WifiPlayB_02135718_Node tail;
    void *pad2;
    void *pool;
} WifiPlayB_02135718_Bank;
extern WifiPlayB_02135718_Bank *g_WifiPlayB_SpriteBanks;
extern WifiPlayB_02135718_Node *WifiPlayB_RingQueuePop(void *);
#pragma thumb off
extern unsigned int OS_DisableIrqMask(unsigned int);
extern void OS_EnableIrqMask(unsigned int);
extern void OS_Terminate(void);
#pragma thumb on
extern void WifiPlayB_ListInsertBefore(WifiPlayB_02135718_Node *, WifiPlayB_02135718_Node *);
#endif /* OV_SELF_02135718 */
#ifdef OV_SELF_02135820
extern void WifiPlayB_ListUnlinkNode(void *);
extern void WifiPlayB_RingQueuePush(void *, void *);
typedef struct {
    char pad[548];
    void *pool;
} WifiPlayB_02135820_Bank;
extern WifiPlayB_02135820_Bank *g_WifiPlayB_SpriteBanks;
typedef struct {
    int pad[2];
    unsigned *p;
    unsigned char count;
} WifiPlayB_02135820_Obj;
#endif /* OV_SELF_02135820 */
#ifdef OV_SELF_02135888
typedef struct {
    unsigned int a;
    unsigned int b;
} WifiPlayB_02135888_Rec;

typedef struct {
    unsigned int pad0;
    unsigned int pad4;
    WifiPlayB_02135888_Rec *records;
    unsigned char count;
} WifiPlayB_02135888_Obj;
#endif /* OV_SELF_02135888 */
#ifdef OV_SELF_0213590C
typedef struct {
    unsigned int a;
    unsigned short b;
    unsigned short c;
} WifiPlayB_0213590C_SpriteRec;
typedef struct {
    unsigned int pad0;
    unsigned int pad4;
    WifiPlayB_0213590C_SpriteRec *records;
    unsigned char count;
} WifiPlayB_0213590C_Obj;
static inline void WifiPlayB_0213590C_set_one(WifiPlayB_0213590C_SpriteRec *r, unsigned int a, unsigned int b) {
    r->a = (r->a & 0xfffff3ff) | (a << 10);
    r->b = (r->b & 0xffff0fff) | (b << 12);
}
#endif /* OV_SELF_0213590C */
#ifdef OV_SELF_0213596C
typedef struct {
    unsigned int a;
    unsigned int b;
} WifiPlayB_0213596C_Rec;

typedef struct {
    unsigned int pad0;
    unsigned int pad4;
    WifiPlayB_0213596C_Rec *records;
    unsigned char count;
} WifiPlayB_0213596C_Obj;

static inline void WifiPlayB_0213596C_G2_SetOBJPosition(WifiPlayB_0213596C_Rec *oam, int x, int y) {
    oam->a = (oam->a & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void WifiPlayB_0213596C_G2_GetOBJPosition(const WifiPlayB_0213596C_Rec *oam, unsigned int *x, unsigned int *y) {
    *x = (oam->a & 0x01ff0000) >> 16;
    *y = oam->a & 0xff;
}
#endif /* OV_SELF_0213596C */
#ifdef OV_SELF_02135A10
typedef struct { unsigned short word0, word2, attr2, word6; } WifiPlayB_02135A10_Rec;
typedef struct { unsigned char pad[8]; WifiPlayB_02135A10_Rec *recs; unsigned char count; } WifiPlayB_02135A10_Obj;
#endif /* OV_SELF_02135A10 */
#ifdef OV_SELF_02135AAC
#pragma thumb off
extern void AT1_MI_CpuFill32(int, void *, int);
extern void AT1_MI_CpuCopy16(void *, void *, int);
extern void AT1_MI_CpuCopy32(void *, void *, int);
#pragma thumb on
extern char *g_WifiPlayB_CellBanks[];
#endif /* OV_SELF_02135AAC */
#ifdef OV_SELF_02135AF8
extern void *WifiPlayB_AllocOamSlot(unsigned int);
extern void WifiPlayB_CopyCellToOam(unsigned int,unsigned int,void *);
#endif /* OV_SELF_02135AF8 */
#ifdef OV_SELF_02135B14
extern unsigned char g_WifiPlayB_CellBanks[];



extern void *WifiPlayB_AllocOamSprite(int,int,unsigned int);
extern void *WifiPlayB_GetSpriteOamEntry(void *,int);
extern void WifiPlayB_CopyCellToOam(int,int,void *);
#endif /* OV_SELF_02135B14 */
#ifdef OV_SELF_02135B44
extern void *WifiPlayB_HeapCalloc(unsigned int,int);
#endif /* OV_SELF_02135B44 */
#ifdef OV_SELF_02135B60
extern unsigned int *WifiPlayB_CreateRingQueue(int);
#endif /* OV_SELF_02135B60 */
#ifdef OV_SELF_02135B98
extern unsigned int OS_DisableIrqMask(unsigned int);
extern unsigned int OS_EnableIrqMask(unsigned int);
extern int FX_ModS32(int,int);
extern void OS_Terminate(void);
struct WifiPlayB_02135B98_Q_ov15_35b98 { unsigned short cap; unsigned char head; unsigned char tail; void *buf[1]; };
#endif /* OV_SELF_02135B98 */
#ifdef OV_SELF_02135BD0
extern unsigned int OS_DisableIrqMask(unsigned int);
extern unsigned int OS_EnableIrqMask(unsigned int);
extern int FX_ModS32(int,int);
struct WifiPlayB_02135BD0_Q_ov15_35bd0 { unsigned short cap; unsigned char head; unsigned char tail; void *buf[1]; };
#endif /* OV_SELF_02135BD0 */
#ifdef OV_SELF_02135C44
extern char * g_WifiPlayB_FadeCtx[];
#endif /* OV_SELF_02135C44 */
#ifdef OV_SELF_02135C5C
typedef struct { void *task; unsigned short elapsed, duration; unsigned char mode, active; } WifiPlayB_02135C5C_Fade;
typedef struct { signed char value[4]; } WifiPlayB_02135C5C_Modes;
extern const struct { unsigned char prefix[8]; WifiPlayB_02135C5C_Modes modes; } g_WifiPlayB_FadeModeTable;
extern char *g_WifiPlayB_FadeCtx;
extern void G2x_ChangeBlendBrightness(void *, int, int);
extern void WifiPlayB_FadeStepTask(void *, void *);
extern void *WifiPlayB_SpawnTask(int, void (*)(void *, void *), void *, unsigned int);
#endif /* OV_SELF_02135C5C */
#ifdef OV_SELF_02135D9C
extern unsigned char * g_WifiPlayB_FadeCtx;
extern unsigned char g_WifiPlayB_FadeWaitThumbAddr[];
extern void *WifiPlayB_SpawnTask(int,unsigned int,void *,int);
#endif /* OV_SELF_02135D9C */
#ifdef OV_SELF_02135EE8
typedef struct WifiPlayB_02135EE8_Self WifiPlayB_02135EE8_Self;
struct WifiPlayB_02135EE8_Vtbl {
    void *a;
    void (*fn)(WifiPlayB_02135EE8_Self *, int);
};
struct WifiPlayB_02135EE8_Self {
    int pad[5];
    struct WifiPlayB_02135EE8_Vtbl *vtbl;
    void *canvas_self;
    void *font_ptr;
    int char_space;
    int line_space;
    void *vram_node;
    unsigned short base_tile;
    unsigned char tile_w;
    unsigned char tile_h;
};
extern unsigned char *g_WifiPlayB_TextCanvasMgr;
extern WifiPlayB_02135EE8_Self *WifiPlayB_RingQueuePop(void *);
extern void *WifiPlayB_AllocObjVramBlock(int, int, int, int *);
#pragma thumb off
extern unsigned int NNS_G2dCharCanvasCalcRequiredOBJ1D(int, int);
extern void NNS_G2dCharCanvasInitForOBJ1D(void *, void *, int, int, int);
#pragma thumb reset
#endif /* OV_SELF_02135EE8 */
#ifdef OV_SELF_02135F78
extern unsigned int * g_WifiPlayB_TextCanvasMgr;
extern void WifiPlayB_FreeObjVramBlock(void *);
extern void WifiPlayB_RingQueuePush(void *,void *);
#endif /* OV_SELF_02135F78 */
#ifdef OV_SELF_02135F98
extern unsigned char *g_WifiPlayB_TextCanvasMgr;
extern unsigned short g_WifiPlayB_BgCanvasWidths[], g_WifiPlayB_BgCanvasHeights[], g_WifiPlayB_BgCanvasBaseTiles[];
extern void *WifiPlayB_HeapCalloc(int, int);
#pragma thumb off
extern void G10_G2dCharCanvasInit(void *, void *, int, int, int);
extern void *G10_GxSubBg0ScrPtr(void), *G10_GxMainBg0ScrPtr(void);
extern void G10_G2dMapScrToCharText(void *, int, int, int, int, int, int, int);
#pragma thumb reset
extern void WifiPlayB_ClearTextCanvas(void *, int);
extern void WifiPlayB_FlushBgTextCanvasTask(void *);
extern void *WifiPlayB_SpawnTask(int, void (*)(void *), void *, int);
#endif /* OV_SELF_02135F98 */
#ifdef OV_SELF_02136094
#pragma thumb off
extern char * g_WifiPlayB_TextCanvasMgr;
extern void AT1_DC_FlushRange(void *,unsigned),GX_LoadBG0Char(void *,unsigned,unsigned),GXS_LoadBG0Char(void *,unsigned,unsigned);
#pragma thumb on
#endif /* OV_SELF_02136094 */
#ifdef OV_SELF_02136100
extern char * g_WifiPlayB_TextCanvasMgr;
extern void WifiPlayB_DestroyTaskImmediate(int,void *);
extern void *G10_GxMainBg0CharPtr(void);
extern void AT1_MI_CpuFill16(int,void *,int);
extern void WifiPlayB_HeapFreeSlot(void *);
#endif /* OV_SELF_02136100 */
#ifdef OV_SELF_0213614C
extern unsigned char g_WifiPlayB_BgCanvasFreeThumbAddr[];
extern unsigned char g_WifiPlayB_TextCanvasMgr[];
#endif /* OV_SELF_0213614C */
#ifdef OV_SELF_02136168
typedef struct {signed char x,y;} WifiPlayB_02136168_Direction;
#pragma thumb off
extern void TextPrinter_DrawString(void *,int,int,void *,unsigned int,unsigned int,WifiPlayB_02136168_Direction);
#pragma thumb on
#endif /* OV_SELF_02136168 */
#ifdef OV_SELF_021361DC
extern void * g_WifiPlayB_TextCanvasMgr;
extern int NNS_G2dCharCanvasDrawChar(void *,void *,int,int,unsigned int,unsigned short);
#endif /* OV_SELF_021361DC */
#ifdef OV_SELF_02136208
#pragma thumb off
extern char * g_WifiPlayB_TextCanvasMgr;
extern unsigned Font_LookupGlyphIndex(void *,unsigned);extern signed char *NNS_G2dFontGetCharWidthsFromIndex(void *,unsigned);
#pragma thumb on
extern void WifiPlayB_DrawCanvasGlyph(void *,int,int,int,unsigned short,int);
#endif /* OV_SELF_02136208 */
#ifdef OV_SELF_0213627C
typedef struct { signed char x, y; } WifiPlayB_0213627C_Direction;
#pragma thumb off
extern void NNSi_G2dTextCanvasDrawAlignedText(void *, int, int, int, int, int, int, int, WifiPlayB_0213627C_Direction);
#pragma thumb on
#endif /* OV_SELF_0213627C */
#ifdef OV_SELF_02136304
extern void *WifiPlayB_GetSpriteOamEntry(void *,unsigned);
extern void WifiPlayB_SetSpriteObjMode(void *,int,unsigned,unsigned),WifiPlayB_SetSpriteBlendAndPal(void *,int,unsigned,unsigned),WifiPlayB_SetSpritePriority(void *,int,unsigned);
#pragma thumb off
extern int NNS_G2dCharCanvasMakeOBJ1D(void *,int,int,int,int,unsigned,unsigned,unsigned);
#pragma thumb on
#endif /* OV_SELF_02136304 */
#ifdef OV_SELF_02136368
extern char * g_WifiPlayB_TextCanvasMgr;
#endif /* OV_SELF_02136368 */
#ifdef OV_SELF_021363C4
static inline int WifiPlayB_021363C4_GXS_GetVisiblePlane() {
    return (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
}
static inline void WifiPlayB_021363C4_GXS_SetVisiblePlane(int plane) {
    *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | (plane << 8);
}
static inline int WifiPlayB_021363C4_GX_GetVisiblePlane() {
    return (*(volatile unsigned int *)0x04000000 & 0x1f00) >> 8;
}
static inline void WifiPlayB_021363C4_GX_SetVisiblePlane(int plane) {
    *(volatile unsigned int *)0x04000000 = (*(volatile unsigned int *)0x04000000 & ~0x1f00) | (plane << 8);
}
#endif /* OV_SELF_021363C4 */
#ifdef OV_SELF_02136410
static inline int WifiPlayB_02136410_GXS_GetVisiblePlane() {
    return (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
}
static inline void WifiPlayB_02136410_GXS_SetVisiblePlane(int plane) {
    *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | (plane << 8);
}
static inline int WifiPlayB_02136410_GX_GetVisiblePlane() {
    return (*(volatile unsigned int *)0x04000000 & 0x1f00) >> 8;
}
static inline void WifiPlayB_02136410_GX_SetVisiblePlane(int plane) {
    *(volatile unsigned int *)0x04000000 = (*(volatile unsigned int *)0x04000000 & ~0x1f00) | (plane << 8);
}
#endif /* OV_SELF_02136410 */
#ifdef OV_SELF_02136460
static inline void WifiPlayB_02136460_set_wnd(volatile unsigned short *reg, int x1, int y1, int x2, int y2)
{
    reg[0] = (unsigned short)(((x1 << 8) & 0xff00) | (x2 & 0xff));
    reg[2] = (unsigned short)(((y1 << 8) & 0xff00) | (y2 & 0xff));
}
#endif /* OV_SELF_02136460 */
#ifdef OV_SELF_02136694
extern void * g_WifiPlayB_ExpHeap;
extern unsigned int OS_DisableIrqMask(unsigned int);
extern unsigned int OS_EnableIrqMask(unsigned int);
extern void *NNS_FndAllocFromExpHeapEx(void *,unsigned int,int);
extern void OS_Terminate(void);
#endif /* OV_SELF_02136694 */
#ifdef OV_SELF_021366C4
extern void *WifiPlayB_HeapAlloc(unsigned int,int);
extern void AT1_MI_CpuFill8(void *,unsigned int,unsigned int);
#endif /* OV_SELF_021366C4 */
#ifdef OV_SELF_021366DC
extern void * g_WifiPlayB_ExpHeap;
extern unsigned int OS_DisableIrqMask(unsigned int);
extern unsigned int OS_EnableIrqMask(unsigned int);
extern void NNS_FndFreeToExpHeap(void *,void *);
#endif /* OV_SELF_021366DC */
#ifdef OV_SELF_021367AC
extern void WifiPlayB_PollKeypadState(void);extern void WifiPlayB_PollTouchState(void);
#endif /* OV_SELF_021367AC */
#ifdef OV_SELF_021367B8
typedef struct {
    unsigned char pad[0x30];
    unsigned short held, trig, rep, rel;
} WifiPlayB_021367B8_PadState;
typedef struct { void *obj_count; WifiPlayB_021367B8_PadState *pad; } WifiPlayB_021367B8_Global;
extern WifiPlayB_021367B8_Global g_WifiPlayB_InputMgr;
extern unsigned char g_WifiPlayB_KeyRepeatTimers[];
#endif /* OV_SELF_021367B8 */
#ifdef OV_SELF_02136850
typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short touch;
    unsigned short validity;
} WifiPlayB_02136850_TPData;

typedef struct {
    WifiPlayB_02136850_TPData samples[5];
    unsigned short x;
    unsigned short y;
    unsigned short prev_x;
    unsigned short prev_y;
    unsigned char pad[8];
    unsigned char down : 1;
    unsigned char trig : 1;
    unsigned char rep : 1;
    unsigned char rel : 1;
} WifiPlayB_02136850_TouchState;

typedef struct {
    unsigned char pad0;
    unsigned char counter;
    unsigned char pad2[2];
    WifiPlayB_02136850_TouchState *state;
} WifiPlayB_02136850_TouchMgr;

extern WifiPlayB_02136850_TouchMgr g_WifiPlayB_InputMgr;
extern int TP_GetSamplingState(void);
extern void TP_GetCalibratedPoint(WifiPlayB_02136850_TPData *, const WifiPlayB_02136850_TPData *);
extern int FX_ModS32(int, int);
extern void WifiPlayB_PackPoint16(unsigned short, unsigned short, unsigned short *);
#endif /* OV_SELF_02136850 */
#ifdef OV_SELF_02136978
extern unsigned char g_WifiPlayB_InputMgr[];
#endif /* OV_SELF_02136978 */
#ifdef OV_SELF_021369A8
extern unsigned short * g_WifiPlayB_InputMgr[];
#endif /* OV_SELF_021369A8 */
#ifdef OV_SELF_021369D8
extern unsigned short * g_WifiPlayB_InputMgr[];
#endif /* OV_SELF_021369D8 */
#ifdef OV_SELF_02136A08
typedef struct {
    unsigned char pad1[40];
    unsigned short x;
    unsigned short y;
    unsigned char pad2[12];
    unsigned char active : 1;
} WifiPlayB_02136A08_Touch_02136a08;
extern WifiPlayB_02136A08_Touch_02136a08 *g_WifiPlayB_InputMgr[];
#endif /* OV_SELF_02136A08 */
#ifdef OV_SELF_02136A68
struct WifiPlayB_02136A68_Input { unsigned short w[28]; unsigned char b0:1, b1:1, b2:1, b3:1, rest:4; };
struct WifiPlayB_02136A68_Mgr { void *word0; struct WifiPlayB_02136A68_Input *input; };
extern struct WifiPlayB_02136A68_Mgr g_WifiPlayB_InputMgr;
#endif /* OV_SELF_02136A68 */
#ifdef OV_SELF_02136AC8
struct WifiPlayB_02136AC8_Input { unsigned short w[28]; unsigned char b0:1, b1:1, b2:1, b3:1, rest:4; };
struct WifiPlayB_02136AC8_Mgr { void *word0; struct WifiPlayB_02136AC8_Input *input; };
extern struct WifiPlayB_02136AC8_Mgr g_WifiPlayB_InputMgr;
#endif /* OV_SELF_02136AC8 */
#ifdef OV_SELF_02136B28
struct WifiPlayB_02136B28_Input { unsigned short w[28]; unsigned char b0:1, b1:1, b2:1, b3:1, rest:4; };
struct WifiPlayB_02136B28_Mgr { void *word0; struct WifiPlayB_02136B28_Input *input; };
extern struct WifiPlayB_02136B28_Mgr g_WifiPlayB_InputMgr;
#endif /* OV_SELF_02136B28 */
#ifdef OV_SELF_02136B88
extern volatile unsigned short g_Arm9_ExtKeyInput;
extern int WifiPlayB_IsTouchTrigInRect(unsigned short *);
#endif /* OV_SELF_02136B88 */
#ifdef OV_SELF_02136BC8
typedef struct {
    unsigned short w[28];
    unsigned char flag : 1;
} WifiPlayB_02136BC8_TouchData;
extern WifiPlayB_02136BC8_TouchData *g_WifiPlayB_InputMgr[];
#endif /* OV_SELF_02136BC8 */
#ifdef OV_SELF_02136D24
extern unsigned int OS_DisableIrqMask(unsigned int);
extern unsigned int OS_EnableIrqMask(unsigned int);
#endif /* OV_SELF_02136D24 */
#ifdef OV_SELF_02136D48
extern unsigned int OS_DisableIrqMask(unsigned int);
extern unsigned int OS_EnableIrqMask(unsigned int);
#endif /* OV_SELF_02136D48 */
#ifdef OV_SELF_02136E44
extern char * g_WifiPlayB_OamSlotPool;
extern void *WifiPlayB_RingQueuePop(void *);
#endif /* OV_SELF_02136E44 */
#ifdef OV_SELF_02136E60
extern char * g_WifiPlayB_OamSlotPool;
extern void WifiPlayB_RingQueuePush(void *,unsigned);
#endif /* OV_SELF_02136E60 */
#ifdef OV_SELF_02136F40
typedef struct WifiPlayB_02136F40_Node {
    struct WifiPlayB_02136F40_Node *prev;
    struct WifiPlayB_02136F40_Node *next;
    unsigned short start;
    unsigned short count;
} WifiPlayB_02136F40_Node;

typedef struct WifiPlayB_02136F40_Bank {
    unsigned char pad[0x180];
    WifiPlayB_02136F40_Node head;
    WifiPlayB_02136F40_Node tail;
    unsigned int pad2;
    void *pool;
} WifiPlayB_02136F40_Bank;

extern WifiPlayB_02136F40_Bank *g_WifiPlayB_ObjVramBanks;
extern WifiPlayB_02136F40_Node *WifiPlayB_RingQueuePop(void *);
extern unsigned int OS_DisableIrqMask(unsigned int);
extern void OS_EnableIrqMask(unsigned int);
extern void OS_Terminate(void);
extern void WifiPlayB_ListInsertBefore(WifiPlayB_02136F40_Node *, WifiPlayB_02136F40_Node *);
#endif /* OV_SELF_02136F40 */
#ifdef OV_SELF_02137050
extern unsigned char * g_WifiPlayB_ObjVramBanks;
extern void WifiPlayB_ListUnlinkNode(void *);
extern void WifiPlayB_RingQueuePush(void *,void *);
#endif /* OV_SELF_02137050 */
#ifdef OV_SELF_02137374
typedef struct WifiPlayB_02137374_Task WifiPlayB_02137374_Task;
struct WifiPlayB_02137374_Task {
    WifiPlayB_02137374_Task *prev;
    WifiPlayB_02137374_Task *next;
    void (*callback)(WifiPlayB_02137374_Task *, unsigned);
    unsigned data;
    unsigned char priority;
    unsigned char flag;
};

typedef struct WifiPlayB_02137374_Group {
    int unk00;
    void *unk04;
    int unk08;
    int unk0c;
    WifiPlayB_02137374_Task *first;
    int unk14;
    int unk18;
    int unk1c;
    WifiPlayB_02137374_Task sentinel;
    int count;
    unsigned char enabled;
    unsigned char pad[7];
} WifiPlayB_02137374_Group;

extern WifiPlayB_02137374_Group *g_WifiPlayB_TaskGroups;
extern WifiPlayB_02137374_Task *WifiPlayB_RingQueuePop(void *);
extern void WifiPlayB_FreeTaskNode(unsigned, WifiPlayB_02137374_Task *);
#endif /* OV_SELF_02137374 */
#ifdef OV_SELF_021373D8
extern void *WifiPlayB_SpawnTaskEx(int,unsigned int,void *,unsigned int,unsigned char);
#endif /* OV_SELF_021373D8 */
#ifdef OV_SELF_021373E8
typedef struct WifiPlayB_021373E8_Task WifiPlayB_021373E8_Task;
typedef void (*WifiPlayB_021373E8_Callback)(WifiPlayB_021373E8_Task *, unsigned);
struct WifiPlayB_021373E8_Task { WifiPlayB_021373E8_Task *prev, *next; WifiPlayB_021373E8_Callback callback; unsigned data; unsigned char priority, flag; };
typedef struct { void *pool; int pad[3]; WifiPlayB_021373E8_Task *head; char pad2[0x2c]; } WifiPlayB_021373E8_Group;
extern WifiPlayB_021373E8_Group *g_WifiPlayB_TaskGroups;
extern WifiPlayB_021373E8_Task *WifiPlayB_RingQueuePop(void *);
extern void WifiPlayB_ListInsertBefore(WifiPlayB_021373E8_Task *, WifiPlayB_021373E8_Task *);
#pragma thumb off
extern unsigned OS_DisableIrqMask(unsigned);
extern void OS_EnableIrqMask(unsigned);
#pragma thumb on
#endif /* OV_SELF_021373E8 */
#ifdef OV_SELF_02137440
extern char * g_WifiPlayB_TaskGroups;
extern void WifiPlayB_RingQueuePush(void *,unsigned int);
#endif /* OV_SELF_02137440 */
#ifdef OV_SELF_02137458
extern void WifiPlayB_FreeTaskNode(int,void *);
#endif /* OV_SELF_02137458 */
#ifdef OV_SELF_02137460
extern void **g_WifiPlayB_TaskGroups;
extern void WifiPlayB_HeapFreeSlot(void **);
extern void WifiPlayB_ListUnlinkNode(void *);
extern void WifiPlayB_RingQueuePush(void *, void *);
#endif /* OV_SELF_02137460 */

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV015_B_H */
