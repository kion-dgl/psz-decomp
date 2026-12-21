/* Readable-layer structs, constants, hardware register helpers, and symbol
 * bridges for overlay ov018 (WirelessMenu: character/profile creation flow,
 * option customization, soft keyboard, 2D keyframe animation renderer,
 * class/race selection, confirmation dialog, and 3D preview stage).
 */
#ifndef PSZ_OV018_H
#define PSZ_OV018_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Hardware MMIO registers & codegen-neutral helpers ---- */
#define OV018_REG_DISPCNT_MAIN      OV_REG_U32(0x04000000u)
#define OV018_REG_DISPCNT_MAIN_PTR  OV_REG_U32_PTR(0x04000000u)
#define OV018_REG_BG0CNT_MAIN       OV_REG_U16(0x04000008u)
#define OV018_REG_BG0CNT_MAIN_PTR   OV_REG_U16_PTR(0x04000008u)
#define OV018_REG_BG3CNT_MAIN       OV_REG_U16(0x0400000eu)
#define OV018_REG_DISPCNT_SUB       OV_REG_U32(0x04001000u)
#define OV018_REG_BG3CNT_SUB        OV_REG_U16(0x0400100eu)
#define OV018_REG_GX_MTX_BASE       OV_REG_U32_PTR(0x04000440u)
#define OV018_REG_GX_MTX_RAW        ((unsigned int *)0x04000440u)

#define OV018_BG_CHAR_SIZE(ctx)     (*(OvVs32 *)((char *)(ctx) + 0x50))
#define OV018_BG_SCR_SIZE(ctx)      (*(OvVs32 *)((char *)(ctx) + 0x54))
#define OV018_BG_CHAR_SIZE_U(ctx)   (((OvVu32 *)(ctx))[20])
#define OV018_BG_SCR_SIZE_U(ctx)    (((OvVu32 *)(ctx))[21])

typedef void  (*WirelessMenuVoidFn)(void);
typedef void  (*WirelessMenuObjFn)(void *);
typedef void *(*WirelessMenuVcallFn)(void *);
typedef void  (*WirelessMenuVramFn)(const void *, unsigned int, unsigned int);
typedef void  (*WirelessMenuCopyFastFn)(const void *, void *, unsigned int);
typedef char *volatile Ov018VCharPtr;

typedef enum WirelessMenuBoolEnum {
    OV018_BOOL_FALSE = 0,
    OV018_BOOL_TRUE  = 1
} WirelessMenuBoolEnum;

#define OV018_IS_ZERO_ENUM(v)       ((((v) != 0) ? OV018_BOOL_TRUE : OV018_BOOL_FALSE) == 0)
#define OV018_VCALL_SLOT(obj, idx)  ((*(WirelessMenuVcallFn **)(obj))[(idx)](obj))
#define OV018_VOLATILE_U32_DEREF(p) (*(OvVu32 *)(p))
#define OV018_VOLATILE_VPTR_AT(p, off) (*(void *volatile *)((char *)(p) + (off)))
#define OV018_CALL_THUMB_ADDR(sym, arg) (((WirelessMenuVcallFn)((unsigned int)(sym) + 0u))(arg))
#define OV018_CALL_THUMB_VOID(sym, arg) (((WirelessMenuObjFn)((unsigned int)(sym) + 0u))(arg))
#define OV018_CALL_COPY_FAST(src, dst, sz) (((WirelessMenuCopyFastFn)((unsigned int)g_WirelessMenu_CopyFastSym + 0u))((src), (dst), (sz)))

/* ---- Keyboard & menu constants ---- */
#define WIRELESSMENU_KB_WIDE_MODE_MASK  11u  /* modes 0, 1, 3 are wide (UTF-16); mode 2 is ASCII */
#define WIRELESSMENU_KB_KEY_NONE        0xffffu
#define WIRELESSMENU_KB_KEY_SPACE       50
#define WIRELESSMENU_KB_KEY_BACKSPACE   51
#define WIRELESSMENU_KB_KEY_DAKUTEN     52
#define WIRELESSMENU_KB_KEY_HANDAKUTEN  53
#define WIRELESSMENU_KB_KEY_SHIFT       54
#define WIRELESSMENU_KB_KEY_CONFIRM     55
#define WIRELESSMENU_KB_KEY_CANCEL      56
#define WIRELESSMENU_KB_ACTION_WRAP     0xffc9u

#define WIRELESSMENU_KB_IS_WIDE(mode) \
    ((OV_U32(mode) <= 3u) && (((1u << OV_U32(mode)) & WIRELESSMENU_KB_WIDE_MODE_MASK) != 0u))

#define WIRELESSMENU_ANIM_POOL_COUNT    32u
#define WIRELESSMENU_VRAM_CHUNK_BYTES   0xa000u

/* ---- Established ARM9 / ITCM symbol bridges ---- */
#define MI_SendGXCommand                FUN_01ff8138
#define Mem_FillZeroBytes               FUN_02001540
#define G10_HeapAllocArray              FUN_0200c2dc
#define crt_construct_array             FUN_0200c394
#define crt_destroy_array               FUN_0200c4d4
#define crt_register_atexit             FUN_0200c594
#define FbMem_ZeroBytes                 FUN_0200c938
#define NNS_G2dPushMtx                  FUN_020144f0
#define NNS_G2dPopMtx                   FUN_02014714
#define NNS_G3dGeFlushBuffer            FUN_0201c8a0
#define EntityObj_ResetAndSeedTemplate  FUN_020381d0
#define G10_ModelGetJointTransform      FUN_0204260c
#define MagParamDB_GetAttachOffset      FUN_020461f8
#define AuraFxBase_Create               FUN_0204ad84
#define G10_GxSubBg1ScrPtr              FUN_0205e0c4
#define G2_GetBG3ScrPtr                 FUN_0205e1dc
#define G2_GetBG0CharPtr                FUN_0205e260
#define G10_GxMainBg3CharPtr            FUN_0205e40c
#define G2_GetBG0ScrPtr                 FUN_0205e464
#define G3_LoadMtx44                    FUN_0205e534
#define AT1_MI_CpuFill16                FUN_020654b4
#define AT1_MI_CpuFillFast              FUN_0206557c
#define MI_CpuCopyFast                  FUN_020655d8
#define AT1_MI_CpuFill8                 FUN_020656b8
#define OS_SetIrqMask                   FUN_02065dd4
#define DC_FlushAll                     FUN_020673a0
#define DC_StoreRange                   FUN_020673f0
#define OS_GetTick                      FUN_02067e0c
#define OS_WaitVBlankIntr               FUN_02068450
#define vec16_zero                      FUN_02071d0c
#define QuestActorFx_Spawn              FUN_02078dac
#define QuestActorFx_SetSlotModel       FUN_02078f48
#define FieldNpcObj_SelectModelVariant  FUN_02078f88
#define QuestCamCtrl_ResetPresets       FUN_0207944c
#define QuestCamera_ResetAndRefresh     FUN_020794d4
#define QuestHud_SetScaledParam         FUN_02079504
#define GameConfig_GetMode              FUN_02084bd4
#define EquipBag_GetInstance            FUN_02086e3c
#define Gp3_SaveMgrIsBusy               FUN_020872c4
#define G10_IconApplyDefaults           FUN_02090b44
#define SubHud_GetGlobalContext         FUN_02090c20
#define UiMenuTable_GetEntry            FUN_02091028
#define MsgTable_LookupPair             FUN_02093b2c
#define MsgTableMgr_GetSlot             FUN_02093c00
#define MsgTableMgr_LookupEntry         FUN_02093c1c
#define FieldHud_SubtractTierBase       FUN_0209e390
#define FieldHud_GetAdjustedTierHalf    FUN_0209e3ac
#define G2_SetVisiblePlaneMask          FUN_020a45a4
#define G8Item_InitBaseParams           FUN_020a7800
#define ShopRangeCursor_Ctor            FUN_020af01c
#define ShopStateArray_Get              FUN_020afe98
#define SubBgMenu_Ctor                  FUN_020b1fd8
#define SubBgMenu_DtorB                 FUN_020b2194
#define G8PairSlot_Copy8                FUN_020b2234
#define SubMapHud_RenderStatusIcons     FUN_020b2298
#define SubMapText_DrawCentered         FUN_020b2330
#define PairSlotTable_CopyEntry         FUN_020b236c
#define G8SoundSubHandler_Init          FUN_020b3044
#define SpriteMgr_AttachObject          FUN_020b3074
#define UiV6_PromptSpriteSetVisible     FUN_020b3088
#define File_LoadSync                   FUN_020ba374
#define psz_new                         FUN_020ba894
#define psz_new_array                   FUN_020ba8a0
#define psz_delete                      FUN_020ba8ac
#define psz_delete_buf                  FUN_020ba8b4
#define psz_delete_array                FUN_020ba8c4
#define Pad_IsRepeatPressed             FUN_020bbf6c
#define SoundMgr_PopMainHeapLevel       FUN_020c183c
#define StageAudio_PlayCue              FUN_020c193c
#define G2dResMgr_GetInstance           FUN_020c1fc8
#define SpriteBank_PurgeKey             FUN_020c212c
#define Res2d_LoadIndexedPalette        FUN_020c23bc
#define G10_GfxLoadSubAsset             FUN_020c2438
#define G2dResMgr_ReleaseHandle         FUN_020c2624
#define G2dBgLayer_Ctor                 FUN_020c2b50
#define UiV6_TouchMenuBaseDtor          FUN_020c2b68
#define G2dBgLayer_LoadSync             FUN_020c2b84
#define ScreenFade_Start                FUN_020c2d94
#define ScreenFade_IsChannelIdle        FUN_020c2e14
#define ScreenFade_IsAnyActive          FUN_020c2e38
#define SubHudSprite_Submit             FUN_020c32b4
#define PaletteFade_Ctor                FUN_020c3564
#define PaletteFade_NullCallback        FUN_020c3578
#define PaletteFade_Reset               FUN_020c3588
#define TextCanvas_InitFromDesc         FUN_020c35d4
#define TextLayer_DrawControlStr        FUN_020c3788
#define TextLayer_DrawWideStr           FUN_020c3864
#define TextBoxCanvas_ClearSurface      FUN_020c38f0
#define PSZ_Str16_Init                  FUN_020c4434
#define TaggedName_InitAscii            FUN_020c4470
#define TaggedName_InitUtf16            FUN_020c44a8
#define TaggedName_Copy                 FUN_020c44e4
#define TaskSlot_IsRecordEmpty          FUN_020c4578

/* ---- ARM9 global symbol bridges ---- */
#define g_WirelessMenu_CopyFastSym          DAT_020655d8
#define g_WirelessMenu_SinCosTable          data_020ed83c
#define g_WirelessMenu_RaceClassBase        DAT_020f4b04
#define g_WirelessMenu_RaceClassCount       DAT_020f4b10
#define g_WirelessMenu_RaceClassCountData   data_020f4b10
#define g_WirelessMenu_MagFxAssetTag        DAT_020f9220
#define g_WirelessMenu_GxDmaChannel         data_020f96e4
#define g_WirelessMenu_CameraMgr            DAT_02108c84
#define g_WirelessMenu_OptionsFlags         DAT_0211a208
#define g_WirelessMenu_OptionsFlagsData     data_0211a208
#define g_WirelessMenu_OptionsFlagsRaw      G_0211A208
#define g_WirelessMenu_GameConfig           DAT_0211a51c
#define g_WirelessMenu_ClassModelTable      DAT_0211a9c4

/* ---- ov018 function bridges: Option List & Customize Panel ---- */
#define WirelessMenu_OptionRangeInit        FUN_overlay_18__0211e648
#define WirelessMenu_OptionRangeNext        FUN_overlay_18__0211e658
#define WirelessMenu_OptionRangePrev        FUN_overlay_18__0211e66c
#define WirelessMenu_OptionListCtor         FUN_overlay_18__0211e680
#define WirelessMenu_OptionListDtor         FUN_overlay_18__0211e68c
#define WirelessMenu_OptionListResize       FUN_overlay_18__0211e6a4
#define WirelessMenu_OptionListGet          FUN_overlay_18__0211e6f4
#define WirelessMenu_OptionListNextRow      FUN_overlay_18__0211e70c
#define WirelessMenu_OptionListPrevRow      FUN_overlay_18__0211e738
#define WirelessMenu_CustomizeOnMove        FUN_overlay_18__0211e764
#define WirelessMenu_CustomizeOnConfirm     FUN_overlay_18__0211e7f0
#define WirelessMenu_CustomizeOnCancel      FUN_overlay_18__0211e808
#define WirelessMenu_CustomizeUpdate        FUN_overlay_18__0211e830
#define WirelessMenu_CustomizeCtor          FUN_overlay_18__0211e878
#define WirelessMenu_CustomizeDtor          FUN_overlay_18__0211e93c
#define WirelessMenu_CustomizeDeletingDtor  FUN_overlay_18__0211e97c
#define WirelessMenu_CustomizeApplyProfile  FUN_overlay_18__0211e9c0
#define WirelessMenu_CustomizeRender        FUN_overlay_18__0211ea40
#define WirelessMenu_CustomizeDrawArrows    FUN_overlay_18__0211eb04
#define WirelessMenu_CustomizeDrawLabels    FUN_overlay_18__0211ebbc
#define WirelessMenu_CustomizeDrawRowIcon   FUN_overlay_18__0211ec44
#define WirelessMenu_CustomizeSetupOptions  FUN_overlay_18__0211eca0
#define WirelessMenu_CustomizeLoadRes       FUN_overlay_18__0211ed64
#define WirelessMenu_CustomizeUnloadRes     FUN_overlay_18__0211ede0
#define WirelessMenu_CustomizeInitCanvas    FUN_overlay_18__0211ee2c
#define WirelessMenu_CustomizePlayVoice     FUN_overlay_18__0211ee80
#define WirelessMenu_ProfileResetAppearance FUN_overlay_18__0211eee4
#define WirelessMenu_ProfileSyncClass       FUN_overlay_18__0211ef14
#define WirelessMenu_ProfileLookupVoiceId   FUN_overlay_18__0211ef40
#define WirelessMenu_ProfileLookupVoiceCue  FUN_overlay_18__0211ef68
#define WirelessMenu_ProfilePreloadVoices   FUN_overlay_18__0211ef90

/* ---- ov018 function bridges: Name Entry Panel & Scene Flow ---- */
#define WirelessMenu_NamePanelCtor          FUN_overlay_18__0211efd0
#define WirelessMenu_NamePanelDtor          FUN_overlay_18__0211f014
#define WirelessMenu_NamePanelDeletingDtor  FUN_overlay_18__0211f028
#define WirelessMenu_NamePanelOnMove        FUN_overlay_18__0211f044
#define WirelessMenu_NamePanelOnConfirm     FUN_overlay_18__0211f060
#define WirelessMenu_NamePanelOnCancel      FUN_overlay_18__0211f078
#define WirelessMenu_NamePanelUpdate        FUN_overlay_18__0211f090
#define WirelessMenu_CreateConfirmPanel     FUN_overlay_18__0211f1d4
#define WirelessMenu_CreateNamePanel        FUN_overlay_18__0211f1e8
#define WirelessMenu_CreateCustomizePanel   FUN_overlay_18__0211f1fc
#define WirelessMenu_CreateClassPanel       FUN_overlay_18__0211f210
#define WirelessMenu_DispatchStageCleanup   FUN_overlay_18__0211f25c
#define WirelessMenu_SceneReset             FUN_overlay_18__0211f41c
#define WirelessMenu_SceneCtor              FUN_overlay_18__0211f7f4
#define WirelessMenu_SceneDtor              FUN_overlay_18__0211f818

/* ---- ov018 function bridges: 2D Keyframe Animation Renderer ---- */
#define WirelessMenu_AnimCreate             FUN_overlay_18__0211f824
#define WirelessMenu_AnimDestroy            FUN_overlay_18__0211f8fc
#define WirelessMenu_AnimGet                FUN_overlay_18__0211f920
#define WirelessMenu_AnimPlayerCtor         FUN_overlay_18__0211f934
#define WirelessMenu_AnimPlayerDtor         FUN_overlay_18__0211f954
#define WirelessMenu_AnimPlayerDeletingDtor FUN_overlay_18__0211f97c
#define WirelessMenu_AnimLoadFile           FUN_overlay_18__0211f9a8
#define WirelessMenu_AnimFreeBuffer         FUN_overlay_18__0211f9c4
#define WirelessMenu_AnimSelectScene        FUN_overlay_18__0211f9dc
#define WirelessMenu_AnimSelectClip         FUN_overlay_18__0211fa28
#define WirelessMenu_AnimLoadIdentity       FUN_overlay_18__0211fa5c
#define WirelessMenu_AnimPushMatrix         FUN_overlay_18__0211faa0
#define WirelessMenu_AnimTranslate          FUN_overlay_18__0211fabc
#define WirelessMenu_AnimRotate             FUN_overlay_18__0211fb34
#define WirelessMenu_AnimScale              FUN_overlay_18__0211fd08
#define WirelessMenu_AnimMulRgba            FUN_overlay_18__0211fe14
#define WirelessMenu_AnimLerpRgb555         FUN_overlay_18__0211fe5c
#define WirelessMenu_AnimEvalScalarKey      FUN_overlay_18__0211fed0
#define WirelessMenu_AnimEvalRgb555Key      FUN_overlay_18__0211ff74
#define WirelessMenu_AnimEvalRgbaKey        FUN_overlay_18__02120014
#define WirelessMenu_AnimWriteUvQuad        FUN_overlay_18__02120144
#define WirelessMenu_AnimEvalUvKey          FUN_overlay_18__02120178
#define WirelessMenu_AnimEvalNodeTree       FUN_overlay_18__021202dc
#define WirelessMenu_AnimEvalScene          FUN_overlay_18__02120720
#define WirelessMenu_AnimCopyLayerCmds      FUN_overlay_18__02120774
#define WirelessMenu_AnimCopySceneCmds      FUN_overlay_18__0212079c
#define WirelessMenu_AnimInitQuadCmds       FUN_overlay_18__021207bc
#define WirelessMenu_AnimRelocateNodeTree   FUN_overlay_18__021207e8
#define WirelessMenu_AnimRelocateLayer      FUN_overlay_18__02120824
#define WirelessMenu_AnimRelocateTrack      FUN_overlay_18__021208b4
#define WirelessMenu_AnimRelocateScene      FUN_overlay_18__02120900
#define WirelessMenu_AnimRelocateArchive    FUN_overlay_18__02120950
#define WirelessMenu_AnimBeginG3dPass       FUN_overlay_18__02120970
#define WirelessMenu_AnimBeginVramTransfer  FUN_overlay_18__021209ac
#define WirelessMenu_AnimEndVramTransfer    FUN_overlay_18__021209c0
#define WirelessMenu_AnimExecVramTransfer   FUN_overlay_18__021209d4
#define WirelessMenu_AnimUploadVramChunked  FUN_overlay_18__021209f4
#define WirelessMenu_AnimUploadTexture      FUN_overlay_18__02120a88
#define WirelessMenu_AnimUploadPalette      FUN_overlay_18__02120ac0
#define WirelessMenu_AnimBaseCtor           FUN_overlay_18__02120af8
#define WirelessMenu_AnimBaseDeletingDtor   FUN_overlay_18__02120b9c
#define WirelessMenu_AnimBindArchive        FUN_overlay_18__02120ba8
#define WirelessMenu_AnimRender             FUN_overlay_18__02120bf8
#define WirelessMenu_AnimAdvanceFrame       FUN_overlay_18__02120cb0

/* ---- ov018 function bridges: Soft Keyboard ---- */
#define WirelessMenu_KbKeyBankCtor          FUN_overlay_18__02120ccc
#define WirelessMenu_KbKeyBankDtor          FUN_overlay_18__02120dc0
#define WirelessMenu_KbKeyBankCopyPage      FUN_overlay_18__02120e10
#define WirelessMenu_KbCursorCtor           FUN_overlay_18__02120e40
#define WirelessMenu_KbCursorDtor           FUN_overlay_18__02120e54
#define WirelessMenu_KbCursorDeletingDtor   FUN_overlay_18__02120e58
#define WirelessMenu_KbCursorSetBounds      FUN_overlay_18__02120e64
#define WirelessMenu_KbCursorMoveUp         FUN_overlay_18__02120e70
#define WirelessMenu_KbCursorMoveDown       FUN_overlay_18__02120e80
#define WirelessMenu_KbCursorMoveLeft       FUN_overlay_18__02120e94
#define WirelessMenu_KbCursorMoveRight      FUN_overlay_18__02120ea4
#define WirelessMenu_KbGridCtor             FUN_overlay_18__02120eb8
#define WirelessMenu_KbGridDtor             FUN_overlay_18__02120ef4
#define WirelessMenu_KbGridSetCell          FUN_overlay_18__02120f0c
#define WirelessMenu_KbGridGetCell          FUN_overlay_18__02120f38
#define WirelessMenu_KbCharTableDtor        FUN_overlay_18__02120f70
#define WirelessMenu_KbCharTableGet         FUN_overlay_18__02120f74
#define WirelessMenu_KbCharTableGetGlyph    FUN_overlay_18__02120f90
#define WirelessMenu_KbCharTableFind        FUN_overlay_18__02120fa0
#define WirelessMenu_KbCreate               FUN_overlay_18__02120fc8
#define WirelessMenu_KbDestroy              FUN_overlay_18__02120ff0
#define WirelessMenu_KbPageEntryCtor        FUN_overlay_18__02121014
#define WirelessMenu_KbPageEntryDtor        FUN_overlay_18__0212103c
#define WirelessMenu_KbCtor                 FUN_overlay_18__02121040
#define WirelessMenu_KbCursorDefaultCtor    FUN_overlay_18__02121218
#define WirelessMenu_KbDtor                 FUN_overlay_18__02121224
#define WirelessMenu_KbGetInstance          FUN_overlay_18__021212f0
#define WirelessMenu_KbResetInput           FUN_overlay_18__02121318
#define WirelessMenu_KbSetWideText          FUN_overlay_18__021213a8
#define WirelessMenu_KbSetAsciiText         FUN_overlay_18__02121430
#define WirelessMenu_KbSetTaggedName        FUN_overlay_18__021214b8
#define WirelessMenu_KbGetWideText          FUN_overlay_18__021214f0
#define WirelessMenu_KbGetAsciiText         FUN_overlay_18__02121574
#define WirelessMenu_KbExportTaggedName     FUN_overlay_18__021215f4
#define WirelessMenu_KbUpdate               FUN_overlay_18__02121658
#define WirelessMenu_KbGetCloseStatus       FUN_overlay_18__02121740
#define WirelessMenu_KbGetActiveGrid        FUN_overlay_18__02121748
#define WirelessMenu_KbGetActiveCharTable   FUN_overlay_18__02121778
#define WirelessMenu_KbGetActiveCursor      FUN_overlay_18__02121808
#define WirelessMenu_KbGetSelectedKeyCode   FUN_overlay_18__0212185c
#define WirelessMenu_KbGetActiveSprite      FUN_overlay_18__02121884
#define WirelessMenu_KbPressSelectedKey     FUN_overlay_18__021218f4
#define WirelessMenu_KbBackspaceOrCancel    FUN_overlay_18__02121ab8
#define WirelessMenu_KbSwitchPage           FUN_overlay_18__02121ae4
#define WirelessMenu_KbMoveCursor           FUN_overlay_18__02121b58
#define WirelessMenu_KbJumpToConfirm        FUN_overlay_18__02121bf4
#define WirelessMenu_KbCursorSetCol         FUN_overlay_18__02121c18
#define WirelessMenu_KbCursorSetRow         FUN_overlay_18__02121c28
#define WirelessMenu_KbIsValidKeyCode       FUN_overlay_18__02121c38
#define WirelessMenu_KbGetLayoutId          FUN_overlay_18__02121c6c
#define WirelessMenu_KbTransformChar        FUN_overlay_18__02121c9c
#define WirelessMenu_KbGetTextXOffset       FUN_overlay_18__02121ce0
#define WirelessMenu_KbHandleUpEdge         FUN_overlay_18__02121d00
#define WirelessMenu_KbHandleDownEdge       FUN_overlay_18__02121dd8
#define WirelessMenu_KbHasNonSpaceChar      FUN_overlay_18__02121eb0
#define WirelessMenu_KbInitGraphics         FUN_overlay_18__02121f3c
#define WirelessMenu_KbSwapPageSprite       FUN_overlay_18__02122054
#define WirelessMenu_KbReleaseGraphics      FUN_overlay_18__021220a8
#define WirelessMenu_KbRender               FUN_overlay_18__02122118

/* ---- ov018 function bridges: 2D Backdrop, Class Panel, Confirm Panel, 3D Stage ---- */
#define WirelessMenu_BackdropGetInstanceA   FUN_overlay_18__021224b8
#define WirelessMenu_BackdropGetInstanceB   FUN_overlay_18__021224c4
#define WirelessMenu_BackdropCreate         FUN_overlay_18__021224d0
#define WirelessMenu_BackdropDestroy        FUN_overlay_18__021224f4
#define WirelessMenu_BackdropCtor           FUN_overlay_18__02122514
#define WirelessMenu_BackdropDtor           FUN_overlay_18__02122540
#define WirelessMenu_BackdropDeletingDtor   FUN_overlay_18__02122574
#define WirelessMenu_BackdropSetupDisplay   FUN_overlay_18__021225ac
#define WirelessMenu_BackdropLoadBgAnim     FUN_overlay_18__021225dc
#define WirelessMenu_BackdropLoadPortrait   FUN_overlay_18__0212262c
#define WirelessMenu_BackdropSetPortraitFrm FUN_overlay_18__021226c8
#define WirelessMenu_BackdropSetIdle        FUN_overlay_18__021226e4
#define WirelessMenu_BackdropUpdate         FUN_overlay_18__021226ec
#define WirelessMenu_BackdropResolveClass   FUN_overlay_18__021227dc
#define WirelessMenu_ClassPanelOnConfirm    FUN_overlay_18__02122820
#define WirelessMenu_ClassPanelOnCancel     FUN_overlay_18__02122864
#define WirelessMenu_ClassPanelUpdate       FUN_overlay_18__021228a4
#define WirelessMenu_ClassPanelCtor         FUN_overlay_18__021228c0
#define WirelessMenu_ClassPanelDtor         FUN_overlay_18__02122954
#define WirelessMenu_ClassPanelDeletingDtor FUN_overlay_18__021229c0
#define WirelessMenu_ClassPanelSyncProfile  FUN_overlay_18__02122a30
#define WirelessMenu_ClassPanelRender       FUN_overlay_18__02122a70
#define WirelessMenu_ClassPanelLoadRes      FUN_overlay_18__02122b68
#define WirelessMenu_ConfirmPanelCtor       FUN_overlay_18__02122bec
#define WirelessMenu_ConfirmPanelDtor       FUN_overlay_18__02122c6c
#define WirelessMenu_ConfirmPanelDelDtor    FUN_overlay_18__02122c78
#define WirelessMenu_ConfirmPanelOnConfirm  FUN_overlay_18__02122c8c
#define WirelessMenu_ConfirmPanelOnCancel   FUN_overlay_18__02122cd4
#define WirelessMenu_StageGetInstanceA      FUN_overlay_18__02122ce8
#define WirelessMenu_StageGetInstanceB      FUN_overlay_18__02122cf4
#define WirelessMenu_StageCreate            FUN_overlay_18__02122d00
#define WirelessMenu_StageDestroy           FUN_overlay_18__02122d24
#define WirelessMenu_StageEnterNameView     FUN_overlay_18__02122d44
#define WirelessMenu_StageEnterCustomView   FUN_overlay_18__02122d88
#define WirelessMenu_AppearanceMatches      FUN_overlay_18__02122dbc
#define WirelessMenu_AppearanceCopyWithMag  FUN_overlay_18__02122e0c
#define WirelessMenu_AppearanceCopyFields   FUN_overlay_18__02122e20
#define WirelessMenu_StageCtor              FUN_overlay_18__02122e44
#define WirelessMenu_StageLoadBg3           FUN_overlay_18__02122f5c
#define WirelessMenu_StageReleaseVram       FUN_overlay_18__02122fdc
#define WirelessMenu_StageSpawnActor        FUN_overlay_18__0212301c
#define WirelessMenu_StageAttachMag         FUN_overlay_18__021230f0
#define WirelessMenu_StageUpdateHudScale    FUN_overlay_18__021231fc
#define WirelessMenu_InitAppearanceStatic   FUN_overlay_18__021239a0
#define WirelessMenu_SceneStaticInit        FUN_overlay_18__021239b0

/* ---- ov018 global data bridges ---- */
#define g_WirelessMenu_OptionRangeCtorThumb DAT_overlay_18__0211e641
#define g_WirelessMenu_ProfileSyncThumb     DAT_overlay_18__0211ef15
#define g_WirelessMenu_ProfileInitThumb     DAT_overlay_18__0211efbd
#define g_WirelessMenu_SceneDtorThumb       DAT_overlay_18__0211f819
#define g_WirelessMenu_KbCursorDtorThumb    DAT_overlay_18__02120e55
#define g_WirelessMenu_CustomizeAssets      DAT_overlay_18__02123290
#define g_WirelessMenu_CustomizeFmtTemplate DAT_overlay_18__0212329c
#define g_WirelessMenu_CustomizeRowMaxTable DAT_overlay_18__021232a4
#define g_WirelessMenu_CustomizeCanvasDesc  DAT_overlay_18__021232bc
#define g_WirelessMenu_VoiceIdTable         DAT_overlay_18__021232dc
#define g_WirelessMenu_VoiceCueTable        DAT_overlay_18__021232e0
#define g_WirelessMenu_StageCleanupTable    DAT_overlay_18__0212365c
#define g_WirelessMenu_DefaultScenePair     DAT_overlay_18__0212369c
#define g_WirelessMenu_AnimIdentityMtx      DAT_overlay_18__021236c0
#define g_WirelessMenu_AnimOrthoProjMtx     DAT_overlay_18__021236f8
#define g_WirelessMenu_VramBeginTable       DAT_overlay_18__02123738
#define g_WirelessMenu_VramEndTable         DAT_overlay_18__0212377c
#define g_WirelessMenu_VramExecTable        DAT_overlay_18__021237c0
#define g_WirelessMenu_KbSharedAsset        DAT_overlay_18__02123804
#define g_WirelessMenu_KbActionBarCells     DAT_overlay_18__02123810
#define g_WirelessMenu_KbSpritePathsMain    DAT_overlay_18__02123824
#define g_WirelessMenu_KbSpritePathsAlt     DAT_overlay_18__02123864
#define g_WirelessMenu_KbPageGlyphCounts    DAT_overlay_18__02123884
#define g_WirelessMenu_KbPageCharTables     DAT_overlay_18__0212389c
#define g_WirelessMenu_KbTextCanvasDesc     DAT_overlay_18__021238b4
#define g_WirelessMenu_KbPageSpecialCols    DAT_overlay_18__021238d4
#define g_WirelessMenu_BackdropResTable     DAT_overlay_18__02123910
#define g_WirelessMenu_PortraitResTable     DAT_overlay_18__0212391c
#define g_WirelessMenu_ClassBgPath          DAT_overlay_18__02123958
#define g_WirelessMenu_ClassRowStrideY      DAT_overlay_18__0212395c
#define g_WirelessMenu_ClassRowBaseY        DAT_overlay_18__02123968
#define g_WirelessMenu_RaceToSlotIndex      DAT_overlay_18__02123974
#define g_WirelessMenu_ClassSpritePaths     DAT_overlay_18__02123980
#define g_WirelessMenu_StageBg3Paths        DAT_overlay_18__02123990
#define g_WirelessMenu_LastClassId          DAT_overlay_18__021239e0
#define g_WirelessMenu_CustomizeVtable      DAT_overlay_18__02123a4c
#define g_WirelessMenu_NamePanelVtable      DAT_overlay_18__02123a6c
#define g_WirelessMenu_AnimPlayerVtable     DAT_overlay_18__02123a8c
#define g_WirelessMenu_AnimBaseVtable       DAT_overlay_18__02123a9c
#define g_WirelessMenu_KbFallbackHeader     DAT_overlay_18__02123aa4
#define g_WirelessMenu_KbFallbackCharTbl    DAT_overlay_18__02123aa8
#define g_WirelessMenu_KbFallbackCursor     DAT_overlay_18__02123ac0
#define g_WirelessMenu_KbModeConfigTable    DAT_overlay_18__02123ad4
#define g_WirelessMenu_KbModeLayoutTable    DAT_overlay_18__02123ad8
#define g_WirelessMenu_KbCursorVtable       DAT_overlay_18__02123b0c
#define g_WirelessMenu_BackdropVtable       DAT_overlay_18__02124154
#define g_WirelessMenu_ClassResTable        DAT_overlay_18__021243b8
#define g_WirelessMenu_ClassPanelVtable     DAT_overlay_18__0212446c
#define g_WirelessMenu_ConfirmPanelVtable   DAT_overlay_18__0212448c
#define g_WirelessMenu_StageVtable          DAT_overlay_18__021244ac
#define g_WirelessMenu_VoiceChannelIdx      DAT_overlay_18__02124540
#define g_WirelessMenu_DraftProfile         DAT_overlay_18__02124544
#define g_WirelessMenu_DraftRace            DAT_overlay_18__02124564
#define g_WirelessMenu_SceneAtExitNode      DAT_overlay_18__02124578
#define g_WirelessMenu_SceneInstance        DAT_overlay_18__02124584
#define g_WirelessMenu_AnimRenderState      DAT_overlay_18__02156598
#define g_WirelessMenu_AnimPool             DAT_overlay_18__021565a0
#define g_WirelessMenu_KbGlobals            DAT_overlay_18__02156620
#define g_WirelessMenu_KbCharTblAtExitNode  DAT_overlay_18__0215662c
#define g_WirelessMenu_KbCursorAtExitNode   DAT_overlay_18__02156638
#define g_WirelessMenu_BackdropSlot         DAT_overlay_18__02156644
#define g_WirelessMenu_StageSlot            DAT_overlay_18__02156648

/* ---- Data structures ---- */
typedef struct WirelessMenuVec3 {
    int x;
    int y;
    int z;
} WirelessMenuVec3;

typedef struct WirelessMenuPair {
    unsigned int first;
    unsigned int second;
} WirelessMenuPair;

typedef struct WirelessMenuSignedPair {
    int first;
    int second;
} WirelessMenuSignedPair;

typedef struct WirelessMenuTaggedName {
    unsigned short words[8];
} WirelessMenuTaggedName;

typedef struct WirelessMenuEvent {
    short action;
    short target;
    int   extra;
} WirelessMenuEvent;

typedef struct WirelessMenuSpriteDraw {
    unsigned short glyph;
    unsigned short attr_a;
    unsigned short attr_b;
    unsigned short pad;
    int            x;
    int            y;
} WirelessMenuSpriteDraw;

typedef struct WirelessMenuSpriteDrawCompact {
    unsigned short index;
    unsigned short attr_a;
    unsigned short attr_b;
    int            x;
    int            y;
} WirelessMenuSpriteDrawCompact;

typedef struct WirelessMenuTextCanvasDesc {
    int words[8];
} WirelessMenuTextCanvasDesc;

typedef struct WirelessMenuTextCanvasDescU {
    unsigned int words[8];
} WirelessMenuTextCanvasDescU;

typedef struct WirelessMenuRow4Fmt {
    unsigned short words[4];
} WirelessMenuRow4Fmt;

typedef struct WirelessMenuOptionRange {
    unsigned int value;
    unsigned int max_value;
} WirelessMenuOptionRange;

typedef struct WirelessMenuOptionList {
    unsigned int             cursor;
    unsigned int             count;
    WirelessMenuOptionRange *entries;
} WirelessMenuOptionList;

typedef struct WirelessMenuCameraMgr {
    unsigned int  pad[16];
    void         *children[9];
    unsigned int  index;
} WirelessMenuCameraMgr;

typedef struct WirelessMenuProfile {
    WirelessMenuTaggedName primary_name;   /* 0x00 */
    WirelessMenuTaggedName secondary_name; /* 0x10 */
    signed char            race;           /* 0x20 */
    unsigned char          gender;         /* 0x21 */
    unsigned char          class_tier;     /* 0x22 */
    unsigned char          pad_23;         /* 0x23 */
    unsigned char          class_id;       /* 0x24 */
    unsigned char          head_type;      /* 0x25 */
    unsigned char          hair_color;     /* 0x26 */
    unsigned char          skin_tone;      /* 0x27 */
    unsigned char          costume_color;  /* 0x28 */
    unsigned char          voice_id;       /* 0x29 */
    unsigned char          pad_2a[2];      /* 0x2a */
    unsigned char          mag_color;      /* 0x2c */
    unsigned char          pad_2d[3];      /* 0x2d */
    int                    voice_bank_id;  /* 0x30 */
} WirelessMenuProfile;

typedef volatile WirelessMenuProfile WirelessMenuVProfile;

typedef struct WirelessMenuProfileSpawnDesc {
    WirelessMenuTaggedName primary_name;
    WirelessMenuTaggedName secondary_name;
    signed char            flags[4];
    unsigned char          select[8];
    unsigned char          tail[56];
} WirelessMenuProfileSpawnDesc;

typedef struct WirelessMenuCustomizePanel {
    void          *vtable;         /* 0x00 */
    unsigned char *bg_ctx;         /* 0x04 */
    unsigned char  text_box[0x3c]; /* 0x08..0x43 */
    int            sprite_handle;  /* 0x44 */
    unsigned int   list_cursor;    /* 0x48 */
    unsigned int   list_count;     /* 0x4c */
    void          *list_entries;   /* 0x50 */
    int            arrow_nudge;    /* 0x54 */
    int            text_dirty;     /* 0x58 */
    int            visible_rows;   /* 0x5c */
} WirelessMenuCustomizePanel;

typedef struct WirelessMenuAnimMtx24 {
    int vals[6];
} WirelessMenuAnimMtx24;

typedef struct WirelessMenuAnimMtx16 {
    int vals[4];
} WirelessMenuAnimMtx16;

typedef struct WirelessMenuAnimMatrix {
    WirelessMenuAnimMtx24 affine;
    WirelessMenuAnimMtx16 rot_basis;
    WirelessMenuAnimMtx16 scale_basis;
} WirelessMenuAnimMatrix;

typedef struct WirelessMenuAnimScalarKey {
    unsigned short interp : 1;
    unsigned short frame  : 15;
    short          value;
} WirelessMenuAnimScalarKey;

typedef struct WirelessMenuAnimRgbKey {
    unsigned short interp : 1;
    unsigned short frame  : 15;
    unsigned short value;
} WirelessMenuAnimRgbKey;

typedef struct WirelessMenuAnimRgbaKey {
    unsigned short interp : 1;
    unsigned short frame  : 15;
    unsigned short pad;
    unsigned int   value;
} WirelessMenuAnimRgbaKey;

typedef struct WirelessMenuAnimUvKey {
    unsigned short interp : 1;
    unsigned short time   : 15;
    unsigned short pad;
    int            tex_param;
    int            pltt_base;
    short          u0;
    short          v0;
    short          u1;
    short          v1;
} WirelessMenuAnimUvKey;

typedef struct WirelessMenuAnimNode WirelessMenuAnimNode;
struct WirelessMenuAnimNode {
    WirelessMenuAnimNode *child;
    WirelessMenuAnimNode *next;
    int                   x;
    int                   y;
    unsigned short        angle;
    unsigned short        pad;
    int                   sx;
    int                   sy;
    int                   px;
    int                   py;
    unsigned int          color;
    unsigned int          flags;
};

typedef struct WirelessMenuAnimQuadCmd {
    unsigned int words[40];
} WirelessMenuAnimQuadCmd;

typedef struct WirelessMenuAnimLayerHeader {
    unsigned int  count;
    char         *tree;
    char         *entries;
} WirelessMenuAnimLayerHeader;

typedef struct WirelessMenuAnimVramState {
    unsigned char pad[11224];
    unsigned int  tex_vram_off;
    unsigned int  pltt_vram_off;
} WirelessMenuAnimVramState;

typedef struct WirelessMenuVramTransferRec {
    unsigned int kind;
    unsigned int destination;
    unsigned int source;
    unsigned int count;
    unsigned int extra;
} WirelessMenuVramTransferRec;

typedef struct WirelessMenuAnimPoolTable {
    void *slots[32];
} WirelessMenuAnimPoolTable;

typedef struct WirelessMenuKbTableSet {
    unsigned int *pages[6];
} WirelessMenuKbTableSet;

typedef struct WirelessMenuKbKeyBank {
    void *grids[6];
    void *char_tables[6][4];
} WirelessMenuKbKeyBank;

typedef struct WirelessMenuKbGrid {
    unsigned short *cells;
    int             width;
    int             height;
} WirelessMenuKbGrid;

typedef struct WirelessMenuKbCharTable {
    unsigned short *glyphs;
    int             count;
} WirelessMenuKbCharTable;

typedef struct WirelessMenuKbCursor {
    void *vtable;
    int   max_col;
    int   max_row;
    int   col;
    int   row;
} WirelessMenuKbCursor;

typedef struct WirelessMenuKbPageEntry {
    void *grid;
    void *char_tables[4];
    int   variant_index;
} WirelessMenuKbPageEntry;

typedef struct WirelessMenuKbGlobals {
    unsigned int  cursor_init_guard;
    void         *instance;
    unsigned int  chartbl_init_guard;
} WirelessMenuKbGlobals;

typedef struct WirelessMenuKbFallbackHeader {
    void *bg_path;
    int   fallback_data;
    int   fallback_count;
} WirelessMenuKbFallbackHeader;

typedef struct WirelessMenuKbWideView {
    unsigned int    mode;
    unsigned char   pad1[0x84];
    unsigned short *wbuf;
    signed char    *nbuf;
    int             max_len;
    unsigned char   pad2[0xe];
    short           cur_len;
    unsigned char   pad3[0xc];
    unsigned char   text_box[4];
} WirelessMenuKbWideView;

typedef struct WirelessMenuKbAsciiView {
    unsigned int    mode;
    unsigned char   pad1[0x88];
    signed char    *nbuf;
    int             max_len;
    unsigned char   pad2[0xe];
    short           cur_len;
    unsigned char   pad3[0xc];
    unsigned char   text_box[4];
} WirelessMenuKbAsciiView;

typedef struct WirelessMenuKbLookupView {
    int                     pad0[3];
    WirelessMenuKbPageEntry pages[2];
    unsigned char           pad1[0x58];
    int                     region_id;
    int                     page_idx;
} WirelessMenuKbLookupView;

typedef struct WirelessMenuKbGfxView {
    unsigned char  pad0[0xac];
    unsigned char *bg_ctx;
    unsigned char  text_box[0x3c];
    int            sprite_handles[4];
} WirelessMenuKbGfxView;

typedef struct WirelessMenuPortraitRes {
    const void *anim_path;
    const void *tex_path;
    const void *pltt_path;
} WirelessMenuPortraitRes;

typedef struct WirelessMenuBackdropResTable {
    int   race_frames[15];
    void *bg_anim_path;
    void *bg_tex_path;
    void *bg_pltt_path;
} WirelessMenuBackdropResTable;

typedef struct WirelessMenuClassResTable {
    void *shared_asset;
    int  *race_map;
} WirelessMenuClassResTable;

typedef struct WirelessMenuClassPanel {
    void         *vtable;
    unsigned int  cursor;
    unsigned int  option_count;
    unsigned int  scroll_flags;
    unsigned int  bg_ctx;
    int           sprite_handles[4];
    unsigned int  sub_stage;
} WirelessMenuClassPanel;

typedef struct WirelessMenuClassPanelSprites {
    int pad[5];
    int sprite_handles[4];
} WirelessMenuClassPanelSprites;

typedef struct WirelessMenuConfirmPanel {
    int   vtable;
    int   selected_index;
    char  pad[0x58];
    short confirm_action;
    short confirm_target;
    int   confirm_param;
    int   cursor_visible;
    int   locked;
} WirelessMenuConfirmPanel;

typedef struct WirelessMenuOptionsFlagsBuf {
    signed char flags[256];
} WirelessMenuOptionsFlagsBuf;

/* ---- ARM9 extern declarations (with per-file ARM-mode pragma guards) ---- */
#ifdef OV018_ARM_G2D_MTX
#pragma thumb off
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#pragma thumb on
#else
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#endif

#ifdef OV018_ARM_CRT_MEM
#pragma thumb off
extern void  crt_construct_array(void *, unsigned int, unsigned int, WirelessMenuObjFn, WirelessMenuObjFn);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
#pragma thumb on
#elif defined(OV018_ARM_ZERO_BYTES)
#pragma thumb off
extern void  FbMem_ZeroBytes(void *, unsigned int);
#pragma thumb on
extern void  crt_construct_array(void *, unsigned int, unsigned int, WirelessMenuObjFn, WirelessMenuObjFn);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
#else
extern void  crt_construct_array(void *, unsigned int, unsigned int, WirelessMenuObjFn, WirelessMenuObjFn);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
#endif

#ifdef OV018_ARM_ATEXIT
#pragma thumb off
extern void  crt_register_atexit(void *, WirelessMenuObjFn, void *);
#pragma thumb on
#else
extern void  crt_register_atexit(void *, void *, void *);
#endif

#ifdef OV018_ARM_BG0_FILL
#pragma thumb off
extern void *G2_GetBG0CharPtr(void *);
extern void *G2_GetBG0ScrPtr(void *);
extern void  AT1_MI_CpuFillFast(int, void *, int);
#pragma thumb on
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
#elif defined(OV018_ARM_SUBBG1_FILL)
#pragma thumb off
extern void *G10_GxSubBg1ScrPtr(void);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#pragma thumb on
extern void *G2_GetBG0CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
#elif defined(OV018_ARM_BG3_FILL)
#pragma thumb off
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#pragma thumb on
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G2_GetBG0CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
#else
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G2_GetBG0CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
extern void  AT1_MI_CpuFillFast(int, void *, unsigned int);
#endif

extern void  MI_SendGXCommand(unsigned int, const void *, unsigned int);
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
extern void *G10_HeapAllocArray(unsigned int, unsigned int, unsigned int, WirelessMenuObjFn, WirelessMenuObjFn);
extern void  crt_destroy_array(void *, unsigned int, unsigned int, WirelessMenuObjFn);
extern void  NNS_G3dGeFlushBuffer(void);
extern void  EntityObj_ResetAndSeedTemplate(void *, void *);
extern int   G10_ModelGetJointTransform(void *, int, int *, int *);
extern void  MagParamDB_GetAttachOffset(WirelessMenuVec3 *, int);
extern int  *AuraFxBase_Create(void *, void *);
extern void  G3_LoadMtx44(const void *);
extern void  MI_CpuCopyFast(const void *, void *, unsigned int);
extern unsigned int OS_SetIrqMask(unsigned int);
extern void  DC_FlushAll(void);
extern void  DC_StoreRange(unsigned int, unsigned int);
extern ov_u64 OS_GetTick(void);
extern void  OS_WaitVBlankIntr(void);
extern void  vec16_zero(void *);
extern void *QuestActorFx_Spawn(void *, int, int);
extern void  QuestActorFx_SetSlotModel(void *, int, void *);
extern void  FieldNpcObj_SelectModelVariant(void *, int);
extern void  QuestCamCtrl_ResetPresets(void *);
extern void  QuestCamera_ResetAndRefresh(void *);
extern void  QuestHud_SetScaledParam(void *, int);
extern unsigned int GameConfig_GetMode(void *);
extern void *EquipBag_GetInstance(void);
extern int   Gp3_SaveMgrIsBusy(void *);
extern void  G10_IconApplyDefaults(void *);
extern void *SubHud_GetGlobalContext(void);
extern void  UiMenuTable_GetEntry(void *, unsigned int);
extern void *MsgTable_LookupPair(void *, int, int);
extern void *MsgTableMgr_GetSlot(int);
extern void *MsgTableMgr_LookupEntry(int, int, int);
extern int   FieldHud_SubtractTierBase(int, int);
extern int   FieldHud_GetAdjustedTierHalf(int, int);
extern void  G2_SetVisiblePlaneMask(unsigned int);
extern int   G8Item_InitBaseParams(void *, int, int);
extern void *ShopRangeCursor_Ctor(void *, int, int);
extern void *ShopStateArray_Get(void *, int);
extern void *SubBgMenu_Ctor(void *, int);
extern void  SubBgMenu_DtorB(void *);
extern void  G8PairSlot_Copy8(void *, const void *);
extern int   SubMapHud_RenderStatusIcons(void *, int);
extern void  SubMapText_DrawCentered(void *, void *);
extern void  PairSlotTable_CopyEntry(void *, int, void *);
extern void *G8SoundSubHandler_Init(void *);
extern void *SpriteMgr_AttachObject(void *);
extern void  UiV6_PromptSpriteSetVisible(void *, unsigned int);
extern void *File_LoadSync(const void *, void *, unsigned int);
extern void *psz_new(unsigned int);
extern void *psz_new_array(unsigned int);
extern void  psz_delete(void *);
extern void  psz_delete_buf(void *);
extern void  psz_delete_array(void *);
extern int   Pad_IsRepeatPressed(unsigned int);
extern void  SoundMgr_PopMainHeapLevel(int);
extern void  StageAudio_PlayCue(int, int, int, int, int);
extern void *G2dResMgr_GetInstance(void);
extern void  SpriteBank_PurgeKey(void *, int);
extern void  Res2d_LoadIndexedPalette(void *, void *, int);
extern int   G10_GfxLoadSubAsset(void *, const void *, const void *, int);
extern void  G2dResMgr_ReleaseHandle(void *, void *);
extern void *G2dBgLayer_Ctor(void *);
extern void *UiV6_TouchMenuBaseDtor(void *);
extern void  G2dBgLayer_LoadSync(void *, const void *, unsigned int, unsigned int, unsigned int);
extern void  ScreenFade_Start(int, int, int);
extern int   ScreenFade_IsChannelIdle(int);
extern int   ScreenFade_IsAnyActive(void);
extern void  SubHudSprite_Submit(void *, int);
extern void *PaletteFade_Ctor(void *);
extern void  PaletteFade_NullCallback(void *);
extern void  PaletteFade_Reset(void *);
extern void  TextCanvas_InitFromDesc(void *, const void *);
extern void  TextLayer_DrawControlStr(void *, void *, int, int, int);
extern void  TextLayer_DrawWideStr(void *, void *, int, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
extern void *PSZ_Str16_Init(void *);
extern void *TaggedName_InitAscii(WirelessMenuTaggedName *, const char *);
extern void *TaggedName_InitUtf16(WirelessMenuTaggedName *, const unsigned short *);
extern void  TaggedName_Copy(void *, const void *);
extern int   TaskSlot_IsRecordEmpty(void *);

/* ---- Global extern declarations ---- */
extern unsigned char g_WirelessMenu_CopyFastSym[];
extern const short g_WirelessMenu_SinCosTable[];
extern unsigned int g_WirelessMenu_RaceClassBase[];
extern unsigned int g_WirelessMenu_RaceClassCount[];
extern int g_WirelessMenu_RaceClassCountData[];
extern unsigned char g_WirelessMenu_MagFxAssetTag[];
extern unsigned int g_WirelessMenu_GxDmaChannel[];
extern WirelessMenuCameraMgr *g_WirelessMenu_CameraMgr;
extern WirelessMenuOptionsFlagsBuf g_WirelessMenu_OptionsFlags;
extern signed char g_WirelessMenu_OptionsFlagsData[];
extern signed char g_WirelessMenu_OptionsFlagsRaw[];
extern char g_WirelessMenu_GameConfig[];
extern unsigned char g_WirelessMenu_ClassModelTable[];

extern unsigned char g_WirelessMenu_OptionRangeCtorThumb[];
extern unsigned char g_WirelessMenu_ProfileSyncThumb[];
extern unsigned char g_WirelessMenu_ProfileInitThumb[];
extern unsigned char g_WirelessMenu_SceneDtorThumb[];
extern unsigned char g_WirelessMenu_KbCursorDtorThumb[];
extern void *g_WirelessMenu_CustomizeAssets[3];
extern const WirelessMenuRow4Fmt g_WirelessMenu_CustomizeFmtTemplate;
extern const int g_WirelessMenu_CustomizeRowMaxTable[];
extern const WirelessMenuTextCanvasDesc g_WirelessMenu_CustomizeCanvasDesc;
extern WirelessMenuSignedPair g_WirelessMenu_VoiceIdTable[14][8];
extern WirelessMenuSignedPair g_WirelessMenu_VoiceCueTable[14][8];
extern WirelessMenuVoidFn g_WirelessMenu_StageCleanupTable[];
extern const WirelessMenuPair g_WirelessMenu_DefaultScenePair;
extern const WirelessMenuAnimMatrix g_WirelessMenu_AnimIdentityMtx;
extern unsigned char g_WirelessMenu_AnimOrthoProjMtx[];
extern WirelessMenuVoidFn g_WirelessMenu_VramBeginTable[];
extern WirelessMenuVoidFn g_WirelessMenu_VramEndTable[];
extern WirelessMenuVramFn g_WirelessMenu_VramExecTable[];
extern void *g_WirelessMenu_KbSharedAsset[];
extern unsigned short g_WirelessMenu_KbActionBarCells[];
extern void *g_WirelessMenu_KbSpritePathsMain[];
extern void *g_WirelessMenu_KbSpritePathsAlt[];
extern int g_WirelessMenu_KbPageGlyphCounts[6];
extern WirelessMenuKbTableSet g_WirelessMenu_KbPageCharTables;
extern WirelessMenuTextCanvasDescU g_WirelessMenu_KbTextCanvasDesc;
extern unsigned short g_WirelessMenu_KbPageSpecialCols[6][5];
extern const WirelessMenuBackdropResTable g_WirelessMenu_BackdropResTable;
extern const WirelessMenuPortraitRes g_WirelessMenu_PortraitResTable[];
extern void *const g_WirelessMenu_ClassBgPath[];
extern int g_WirelessMenu_ClassRowStrideY[];
extern int g_WirelessMenu_ClassRowBaseY[];
extern int g_WirelessMenu_RaceToSlotIndex[];
extern void *const g_WirelessMenu_ClassSpritePaths[];
extern void *g_WirelessMenu_StageBg3Paths[];
extern unsigned int g_WirelessMenu_LastClassId;
extern unsigned char g_WirelessMenu_CustomizeVtable[];
extern unsigned char g_WirelessMenu_NamePanelVtable[];
extern unsigned char g_WirelessMenu_AnimPlayerVtable[];
extern unsigned char g_WirelessMenu_AnimBaseVtable[];
extern WirelessMenuKbFallbackHeader g_WirelessMenu_KbFallbackHeader;
extern char g_WirelessMenu_KbFallbackCharTbl[];
extern unsigned char g_WirelessMenu_KbFallbackCursor[];
extern int g_WirelessMenu_KbModeConfigTable[][3];
extern int g_WirelessMenu_KbModeLayoutTable[4][3];
extern unsigned char g_WirelessMenu_KbCursorVtable[];
extern unsigned char g_WirelessMenu_BackdropVtable[];
extern WirelessMenuClassResTable g_WirelessMenu_ClassResTable;
extern unsigned int g_WirelessMenu_ClassPanelVtable[];
extern unsigned char g_WirelessMenu_ConfirmPanelVtable[];
extern unsigned char g_WirelessMenu_StageVtable[];
extern int g_WirelessMenu_VoiceChannelIdx;
extern WirelessMenuProfile g_WirelessMenu_DraftProfile;
extern signed char g_WirelessMenu_DraftRace[];
extern unsigned char g_WirelessMenu_SceneAtExitNode[];
extern unsigned char g_WirelessMenu_SceneInstance[];
extern unsigned int g_WirelessMenu_AnimRenderState[];
extern WirelessMenuAnimPoolTable g_WirelessMenu_AnimPool;
extern WirelessMenuKbGlobals g_WirelessMenu_KbGlobals;
extern char g_WirelessMenu_KbCharTblAtExitNode[];
extern unsigned char g_WirelessMenu_KbCursorAtExitNode[];
extern void *g_WirelessMenu_BackdropSlot[];
extern void *g_WirelessMenu_StageSlot[];

/* ---- ov018 internal function prototypes (OV_SELF_-guarded) ---- */
#ifndef OV_SELF_0211E648
extern void WirelessMenu_OptionRangeInit(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211E658
extern unsigned int WirelessMenu_OptionRangeNext(void *);
#endif
#ifndef OV_SELF_0211E66C
extern unsigned int WirelessMenu_OptionRangePrev(void *);
#endif
#ifndef OV_SELF_0211E680
extern void WirelessMenu_OptionListCtor(void *);
#endif
#ifndef OV_SELF_0211E68C
extern void *WirelessMenu_OptionListDtor(void *);
#endif
#ifndef OV_SELF_0211E6A4
extern void WirelessMenu_OptionListResize(void *, int, unsigned int);
#endif
#ifndef OV_SELF_0211E6F4
extern unsigned int *WirelessMenu_OptionListGet(void *, int);
#endif
#ifndef OV_SELF_0211E70C
extern void WirelessMenu_OptionListNextRow(void *);
#endif
#ifndef OV_SELF_0211E738
extern void WirelessMenu_OptionListPrevRow(void *);
#endif
#ifndef OV_SELF_0211E764
extern int WirelessMenu_CustomizeOnMove(void *, void *, unsigned int);
#endif
#ifndef OV_SELF_0211E7F0
extern int WirelessMenu_CustomizeOnConfirm(void *, unsigned short *);
#endif
#ifndef OV_SELF_0211E808
extern int WirelessMenu_CustomizeOnCancel(void *, unsigned short *);
#endif
#ifndef OV_SELF_0211E830
extern int WirelessMenu_CustomizeUpdate(void *);
#endif
#ifndef OV_SELF_0211E878
extern void *WirelessMenu_CustomizeCtor(void *);
#endif
#ifndef OV_SELF_0211E93C
extern void *WirelessMenu_CustomizeDtor(void *);
#endif
#ifndef OV_SELF_0211E97C
extern void *WirelessMenu_CustomizeDeletingDtor(void *);
#endif
#ifndef OV_SELF_0211E9C0
extern void WirelessMenu_CustomizeApplyProfile(void *, void *);
#endif
#ifndef OV_SELF_0211EA40
extern void WirelessMenu_CustomizeRender(void *, void *);
#endif
#ifndef OV_SELF_0211EB04
extern void WirelessMenu_CustomizeDrawArrows(void *);
#endif
#ifndef OV_SELF_0211EBBC
extern void WirelessMenu_CustomizeDrawLabels(void *, void *);
#endif
#ifndef OV_SELF_0211EC44
extern void WirelessMenu_CustomizeDrawRowIcon(void *, int, int);
#endif
#ifndef OV_SELF_0211ECA0
extern void WirelessMenu_CustomizeSetupOptions(void *, void *);
#endif
#ifndef OV_SELF_0211ED64
extern void WirelessMenu_CustomizeLoadRes(void *, void *);
#endif
#ifndef OV_SELF_0211EDE0
extern void WirelessMenu_CustomizeUnloadRes(void *);
#endif
#ifndef OV_SELF_0211EE2C
extern void WirelessMenu_CustomizeInitCanvas(void *, int, int, int, int);
#endif
#ifndef OV_SELF_0211EE80
extern void WirelessMenu_CustomizePlayVoice(void *, int);
#endif
#ifndef OV_SELF_0211EEE4
extern void WirelessMenu_ProfileResetAppearance(void *);
#endif
#ifndef OV_SELF_0211EF14
extern void WirelessMenu_ProfileSyncClass(void *);
#endif
#ifndef OV_SELF_0211EF40
extern unsigned char WirelessMenu_ProfileLookupVoiceId(void *, int);
#endif
#ifndef OV_SELF_0211EF68
extern int WirelessMenu_ProfileLookupVoiceCue(void *, int);
#endif
#ifndef OV_SELF_0211EF90
extern void WirelessMenu_ProfilePreloadVoices(void *);
#endif
#ifndef OV_SELF_0211EFD0
extern void *WirelessMenu_NamePanelCtor(void *);
#endif
#ifndef OV_SELF_0211F014
extern void *WirelessMenu_NamePanelDtor(void *);
#endif
#ifndef OV_SELF_0211F028
extern void *WirelessMenu_NamePanelDeletingDtor(void *);
#endif
#ifndef OV_SELF_0211F044
extern int WirelessMenu_NamePanelOnMove(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211F060
extern int WirelessMenu_NamePanelOnConfirm(void *);
#endif
#ifndef OV_SELF_0211F078
extern int WirelessMenu_NamePanelOnCancel(void *);
#endif
#ifndef OV_SELF_0211F090
extern int WirelessMenu_NamePanelUpdate(void *, short *);
#endif
#ifndef OV_SELF_0211F1D4
extern void *WirelessMenu_CreateConfirmPanel(void);
#endif
#ifndef OV_SELF_0211F1E8
extern void *WirelessMenu_CreateNamePanel(void);
#endif
#ifndef OV_SELF_0211F1FC
extern void *WirelessMenu_CreateCustomizePanel(void);
#endif
#ifndef OV_SELF_0211F210
extern void *WirelessMenu_CreateClassPanel(void);
#endif
#ifndef OV_SELF_0211F25C
extern void WirelessMenu_DispatchStageCleanup(void *);
#endif
#ifndef OV_SELF_0211F41C
extern void WirelessMenu_SceneReset(void *);
#endif
#ifndef OV_SELF_0211F7F4
extern void *WirelessMenu_SceneCtor(void *);
#endif
#ifndef OV_SELF_0211F818
extern void *WirelessMenu_SceneDtor(void *);
#endif
#ifndef OV_SELF_0211F824
extern unsigned int WirelessMenu_AnimCreate(unsigned int, unsigned int, const void *, const void *, const void *, unsigned int);
#endif
#ifndef OV_SELF_0211F8FC
extern void WirelessMenu_AnimDestroy(unsigned int);
#endif
#ifndef OV_SELF_0211F920
extern void *WirelessMenu_AnimGet(unsigned int);
#endif
#ifndef OV_SELF_0211F934
extern void *WirelessMenu_AnimPlayerCtor(void *);
#endif
#ifndef OV_SELF_0211F954
extern void *WirelessMenu_AnimPlayerDtor(void *);
#endif
#ifndef OV_SELF_0211F97C
extern void *WirelessMenu_AnimPlayerDeletingDtor(void *);
#endif
#ifndef OV_SELF_0211F9A8
extern void WirelessMenu_AnimLoadFile(void *, const void *, void **, unsigned int *);
#endif
#ifndef OV_SELF_0211F9C4
extern void WirelessMenu_AnimFreeBuffer(void *, void **);
#endif
#ifndef OV_SELF_0211F9DC
extern void WirelessMenu_AnimSelectScene(void *, int);
#endif
#ifndef OV_SELF_0211FA28
extern void WirelessMenu_AnimSelectClip(void *, int, int);
#endif
#ifndef OV_SELF_0211FA5C
extern void WirelessMenu_AnimLoadIdentity(void *, void *);
#endif
#ifndef OV_SELF_0211FAA0
extern void WirelessMenu_AnimPushMatrix(void *);
#endif
#ifndef OV_SELF_0211FABC
extern void WirelessMenu_AnimTranslate(void *, int, int);
#endif
#ifndef OV_SELF_0211FB34
extern void WirelessMenu_AnimRotate(void *, int, int);
#endif
#ifndef OV_SELF_0211FD08
extern void WirelessMenu_AnimScale(void *, int, int);
#endif
#ifndef OV_SELF_0211FE14
extern unsigned int WirelessMenu_AnimMulRgba(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211FE5C
extern unsigned short WirelessMenu_AnimLerpRgb555(void *, int, int, int, int);
#endif
#ifndef OV_SELF_0211FED0
extern int WirelessMenu_AnimEvalScalarKey(void *, const void *, int, int);
#endif
#ifndef OV_SELF_0211FF74
extern unsigned short WirelessMenu_AnimEvalRgb555Key(void *, const void *, int, int);
#endif
#ifndef OV_SELF_02120014
extern unsigned int WirelessMenu_AnimEvalRgbaKey(void *, const void *, int, int);
#endif
#ifndef OV_SELF_02120144
extern void WirelessMenu_AnimWriteUvQuad(void *, void *, const void *);
#endif
#ifndef OV_SELF_02120178
extern void WirelessMenu_AnimEvalUvKey(void *, void *, const void *, int, int);
#endif
#ifndef OV_SELF_021202DC
extern void *WirelessMenu_AnimEvalNodeTree(void *, void *, void *, void *, int, unsigned int, int);
#endif
#ifndef OV_SELF_02120720
extern void *WirelessMenu_AnimEvalScene(void *, void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_02120774
extern char *WirelessMenu_AnimCopyLayerCmds(void *, char *, void *);
#endif
#ifndef OV_SELF_0212079C
extern char *WirelessMenu_AnimCopySceneCmds(void *, void *, void *);
#endif
#ifndef OV_SELF_021207BC
extern void WirelessMenu_AnimInitQuadCmds(void *, void *, unsigned int);
#endif
#ifndef OV_SELF_021207E8
extern void WirelessMenu_AnimRelocateNodeTree(void *, void *);
#endif
#ifndef OV_SELF_02120824
extern void WirelessMenu_AnimRelocateLayer(void *, void *);
#endif
#ifndef OV_SELF_021208B4
extern void WirelessMenu_AnimRelocateTrack(void *, void *);
#endif
#ifndef OV_SELF_02120900
extern void WirelessMenu_AnimRelocateScene(void *, void *);
#endif
#ifndef OV_SELF_02120950
extern void WirelessMenu_AnimRelocateArchive(void *, void *);
#endif
#ifndef OV_SELF_02120970
extern void WirelessMenu_AnimBeginG3dPass(void *);
#endif
#ifndef OV_SELF_021209AC
extern void WirelessMenu_AnimBeginVramTransfer(void *, unsigned int);
#endif
#ifndef OV_SELF_021209C0
extern void WirelessMenu_AnimEndVramTransfer(void *, unsigned int);
#endif
#ifndef OV_SELF_021209D4
extern void WirelessMenu_AnimExecVramTransfer(void *, void *);
#endif
#ifndef OV_SELF_021209F4
extern unsigned int WirelessMenu_AnimUploadVramChunked(void *, const void *);
#endif
#ifndef OV_SELF_02120A88
extern unsigned int WirelessMenu_AnimUploadTexture(void *, void *, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120AC0
extern unsigned int WirelessMenu_AnimUploadPalette(void *, void *, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120AF8
extern void *WirelessMenu_AnimBaseCtor(void *);
#endif
#ifndef OV_SELF_02120B9C
extern void *WirelessMenu_AnimBaseDeletingDtor(void *);
#endif
#ifndef OV_SELF_02120BA8
extern void WirelessMenu_AnimBindArchive(void *);
#endif
#ifndef OV_SELF_02120BF8
extern void WirelessMenu_AnimRender(void *);
#endif
#ifndef OV_SELF_02120CB0
extern void WirelessMenu_AnimAdvanceFrame(void *);
#endif
#ifndef OV_SELF_02120CCC
extern void *WirelessMenu_KbKeyBankCtor(void *);
#endif
#ifndef OV_SELF_02120DC0
extern void *WirelessMenu_KbKeyBankDtor(void *);
#endif
#ifndef OV_SELF_02120E10
extern void WirelessMenu_KbKeyBankCopyPage(void *, void *, int);
#endif
#ifndef OV_SELF_02120E40
extern void *WirelessMenu_KbCursorCtor(void *, unsigned int, unsigned int);
#endif
extern void WirelessMenu_KbCursorDtor(void *);
#ifndef OV_SELF_02120E58
extern void *WirelessMenu_KbCursorDeletingDtor(void *);
#endif
#ifndef OV_SELF_02120E64
extern void WirelessMenu_KbCursorSetBounds(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120E70
extern void WirelessMenu_KbCursorMoveUp(void *);
#endif
#ifndef OV_SELF_02120E80
extern void WirelessMenu_KbCursorMoveDown(void *);
#endif
#ifndef OV_SELF_02120E94
extern void WirelessMenu_KbCursorMoveLeft(void *);
#endif
#ifndef OV_SELF_02120EA4
extern void WirelessMenu_KbCursorMoveRight(void *);
#endif
#ifndef OV_SELF_02120EB8
extern void *WirelessMenu_KbGridCtor(void *, int, int, void *);
#endif
#ifndef OV_SELF_02120EF4
extern void *WirelessMenu_KbGridDtor(void *);
#endif
#ifndef OV_SELF_02120F0C
extern void WirelessMenu_KbGridSetCell(void *, int, int, unsigned int);
#endif
#ifndef OV_SELF_02120F38
extern unsigned short WirelessMenu_KbGridGetCell(void *, int, int);
#endif
extern void WirelessMenu_KbCharTableDtor(void *);
#ifndef OV_SELF_02120F74
extern unsigned int WirelessMenu_KbCharTableGet(void *, int);
#endif
#ifndef OV_SELF_02120F90
extern unsigned int WirelessMenu_KbCharTableGetGlyph(void *, unsigned int);
#endif
#ifndef OV_SELF_02120FA0
extern int WirelessMenu_KbCharTableFind(void *, unsigned short);
#endif
#ifndef OV_SELF_02120FC8
extern void WirelessMenu_KbCreate(const void *);
#endif
#ifndef OV_SELF_02120FF0
extern void WirelessMenu_KbDestroy(void);
#endif
#ifndef OV_SELF_02121014
extern void WirelessMenu_KbPageEntryCtor(void *);
#endif
extern void WirelessMenu_KbPageEntryDtor(void *);
#ifndef OV_SELF_02121040
extern void *WirelessMenu_KbCtor(void *, const void *);
#endif
extern void WirelessMenu_KbCursorDefaultCtor(void *);
#ifndef OV_SELF_02121224
extern void *WirelessMenu_KbDtor(void *);
#endif
#ifndef OV_SELF_021212F0
extern void *WirelessMenu_KbGetInstance(void);
#endif
#ifndef OV_SELF_02121318
extern void WirelessMenu_KbResetInput(void *, int);
#endif
#ifndef OV_SELF_021213A8
extern void WirelessMenu_KbSetWideText(void *, void *, int);
#endif
#ifndef OV_SELF_02121430
extern void WirelessMenu_KbSetAsciiText(void *, void *, int);
#endif
#ifndef OV_SELF_021214B8
extern void WirelessMenu_KbSetTaggedName(void *, void *);
#endif
#ifndef OV_SELF_021214F0
extern int WirelessMenu_KbGetWideText(void *, unsigned short *, int);
#endif
#ifndef OV_SELF_02121574
extern int WirelessMenu_KbGetAsciiText(void *, char *, int);
#endif
#ifndef OV_SELF_021215F4
extern int WirelessMenu_KbExportTaggedName(void *, void *);
#endif
#ifndef OV_SELF_02121658
extern int WirelessMenu_KbUpdate(void *);
#endif
#ifndef OV_SELF_02121740
extern unsigned int WirelessMenu_KbGetCloseStatus(void *);
#endif
#ifndef OV_SELF_02121748
extern void *WirelessMenu_KbGetActiveGrid(void *);
#endif
#ifndef OV_SELF_02121778
extern void *WirelessMenu_KbGetActiveCharTable(void *, int);
#endif
#ifndef OV_SELF_02121808
extern WirelessMenuKbCursor *WirelessMenu_KbGetActiveCursor(void *);
#endif
#ifndef OV_SELF_0212185C
extern unsigned int WirelessMenu_KbGetSelectedKeyCode(void *);
#endif
#ifndef OV_SELF_02121884
extern unsigned int WirelessMenu_KbGetActiveSprite(void *);
#endif
#ifndef OV_SELF_021218F4
extern int WirelessMenu_KbPressSelectedKey(void *);
#endif
#ifndef OV_SELF_02121AB8
extern int WirelessMenu_KbBackspaceOrCancel(void *);
#endif
#ifndef OV_SELF_02121AE4
extern int WirelessMenu_KbSwitchPage(void *, int);
#endif
#ifndef OV_SELF_02121B58
extern int WirelessMenu_KbMoveCursor(void *, unsigned int);
#endif
#ifndef OV_SELF_02121BF4
extern void WirelessMenu_KbJumpToConfirm(void *);
#endif
#ifndef OV_SELF_02121C18
extern void WirelessMenu_KbCursorSetCol(void *, int);
#endif
#ifndef OV_SELF_02121C28
extern void WirelessMenu_KbCursorSetRow(void *, int);
#endif
#ifndef OV_SELF_02121C38
extern int WirelessMenu_KbIsValidKeyCode(void *, unsigned int);
#endif
#ifndef OV_SELF_02121C6C
extern int WirelessMenu_KbGetLayoutId(void *);
#endif
extern unsigned int WirelessMenu_KbTransformChar(void *, unsigned int, int, int);
#ifndef OV_SELF_02121CE0
extern int WirelessMenu_KbGetTextXOffset(void *);
#endif
#ifndef OV_SELF_02121D00
extern int WirelessMenu_KbHandleUpEdge(void *, int, int);
#endif
#ifndef OV_SELF_02121DD8
extern int WirelessMenu_KbHandleDownEdge(void *, int, int);
#endif
#ifndef OV_SELF_02121EB0
extern int WirelessMenu_KbHasNonSpaceChar(void *);
#endif
#ifndef OV_SELF_02121F3C
extern void WirelessMenu_KbInitGraphics(void *);
#endif
#ifndef OV_SELF_02122054
extern void WirelessMenu_KbSwapPageSprite(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021220A8
extern void WirelessMenu_KbReleaseGraphics(void *);
#endif
#ifndef OV_SELF_02122118
extern void WirelessMenu_KbRender(void *);
#endif
#ifndef OV_SELF_021224B8
extern void *WirelessMenu_BackdropGetInstanceA(void);
#endif
#ifndef OV_SELF_021224C4
extern void *WirelessMenu_BackdropGetInstanceB(void);
#endif
#ifndef OV_SELF_021224D0
extern void WirelessMenu_BackdropCreate(void);
#endif
#ifndef OV_SELF_021224F4
extern void WirelessMenu_BackdropDestroy(void);
#endif
#ifndef OV_SELF_02122514
extern void *WirelessMenu_BackdropCtor(void *);
#endif
#ifndef OV_SELF_02122540
extern void *WirelessMenu_BackdropDtor(void *);
#endif
#ifndef OV_SELF_02122574
extern void *WirelessMenu_BackdropDeletingDtor(void *);
#endif
#ifndef OV_SELF_021225AC
extern void WirelessMenu_BackdropSetupDisplay(void *);
#endif
#ifndef OV_SELF_021225DC
extern void WirelessMenu_BackdropLoadBgAnim(void *);
#endif
#ifndef OV_SELF_0212262C
extern void WirelessMenu_BackdropLoadPortrait(void *, void *);
#endif
#ifndef OV_SELF_021226C8
extern void WirelessMenu_BackdropSetPortraitFrm(void *, int);
#endif
#ifndef OV_SELF_021226E4
extern void WirelessMenu_BackdropSetIdle(void *);
#endif
#ifndef OV_SELF_021226EC
extern void WirelessMenu_BackdropUpdate(void *);
#endif
#ifndef OV_SELF_021227DC
extern void WirelessMenu_BackdropResolveClass(void *, int *, int *, const void *);
#endif
#ifndef OV_SELF_02122820
extern int WirelessMenu_ClassPanelOnConfirm(void *, short *);
#endif
#ifndef OV_SELF_02122864
extern int WirelessMenu_ClassPanelOnCancel(void *, short *);
#endif
#ifndef OV_SELF_021228A4
extern int WirelessMenu_ClassPanelUpdate(void *);
#endif
#ifndef OV_SELF_021228C0
extern void *WirelessMenu_ClassPanelCtor(void *);
#endif
#ifndef OV_SELF_02122954
extern void *WirelessMenu_ClassPanelDtor(void *);
#endif
#ifndef OV_SELF_021229C0
extern void *WirelessMenu_ClassPanelDeletingDtor(void *);
#endif
#ifndef OV_SELF_02122A30
extern void WirelessMenu_ClassPanelSyncProfile(void *, void *);
#endif
#ifndef OV_SELF_02122A70
extern void WirelessMenu_ClassPanelRender(void *, const void *);
#endif
#ifndef OV_SELF_02122B68
extern void WirelessMenu_ClassPanelLoadRes(void *);
#endif
#ifndef OV_SELF_02122BEC
extern void *WirelessMenu_ConfirmPanelCtor(void *);
#endif
#ifndef OV_SELF_02122C6C
extern void *WirelessMenu_ConfirmPanelDtor(void *);
#endif
#ifndef OV_SELF_02122C78
extern void *WirelessMenu_ConfirmPanelDelDtor(void *);
#endif
#ifndef OV_SELF_02122C8C
extern int WirelessMenu_ConfirmPanelOnConfirm(void *, void *);
#endif
#ifndef OV_SELF_02122CD4
extern int WirelessMenu_ConfirmPanelOnCancel(void *, int);
#endif
#ifndef OV_SELF_02122CE8
extern void *WirelessMenu_StageGetInstanceA(void);
#endif
#ifndef OV_SELF_02122CF4
extern void *WirelessMenu_StageGetInstanceB(void);
#endif
#ifndef OV_SELF_02122D00
extern void WirelessMenu_StageCreate(void);
#endif
#ifndef OV_SELF_02122D24
extern void WirelessMenu_StageDestroy(void);
#endif
#ifndef OV_SELF_02122D44
extern void WirelessMenu_StageEnterNameView(void *);
#endif
#ifndef OV_SELF_02122D88
extern void WirelessMenu_StageEnterCustomView(void *);
#endif
#ifndef OV_SELF_02122DBC
extern int WirelessMenu_AppearanceMatches(const void *, const void *);
#endif
#ifndef OV_SELF_02122E0C
extern void WirelessMenu_AppearanceCopyWithMag(void *, const void *);
#endif
#ifndef OV_SELF_02122E20
extern void *WirelessMenu_AppearanceCopyFields(void *, const void *);
#endif
#ifndef OV_SELF_02122E44
extern void *WirelessMenu_StageCtor(void *);
#endif
#ifndef OV_SELF_02122F5C
extern void WirelessMenu_StageLoadBg3(void *, int);
#endif
#ifndef OV_SELF_02122FDC
extern void WirelessMenu_StageReleaseVram(void *);
#endif
#ifndef OV_SELF_0212301C
extern void WirelessMenu_StageSpawnActor(void *, void *);
#endif
#ifndef OV_SELF_021230F0
extern void WirelessMenu_StageAttachMag(void *, void *);
#endif
#ifndef OV_SELF_021231FC
extern void WirelessMenu_StageUpdateHudScale(void *);
#endif
#ifndef OV_SELF_021239A0
extern void *WirelessMenu_InitAppearanceStatic(void);
#endif
#ifndef OV_SELF_021239B0
extern void WirelessMenu_SceneStaticInit(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV018_H */
