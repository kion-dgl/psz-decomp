/* Readable-layer structs, constants, helpers, and symbol bridges for overlay ov012
 * lower third (CityFacA — Dairon City Facilities: Blowfish/MD5 Password Machine,
 * Guild Counter, Quest Lists, NPC Party Recruitment, Soft Keyboard, Custom Shop).
 */
#ifndef PSZ_OV012_A_H
#define PSZ_OV012_A_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral overlay-12 helpers (keeps .c bodies E1/E2/W7-free) ---- */
#define OV012A_REG_DISPCNT_SUB        OV_REG_U32(0x04001000u)
#define OV012A_REG_DISPCNT_SUB_PTR    OV_REG_U32_PTR(0x04001000u)
#define OV012A_REG_BG1CNT_MAIN        OV_REG_U16(0x0400000au)
#define OV012A_REG_BG1CNT_MAIN_PTR    OV_REG_U16_PTR(0x0400000au)
#define OV012A_REG_BG3CNT_MAIN_VAL    OV_REG_U16(0x0400000eu)
#define OV012A_REG_BG3CNT_SUB         OV_REG_U16(0x0400100eu)
#define OV012A_REG_BG3CNT_SUB_PTR     OV_REG_U16_PTR(0x0400100eu)

#define OV012A_VOL_PTR(T, p)          ((volatile T *)(p))
#define OV012A_VOL_DEREF_U32(p)       (*(OvVu32 *)(p))
#define OV012A_VOL_DEREF_S32(p)       (*(OvVs32 *)(p))
#define OV012A_VOL_U32_AT(p, off)     (*(OvVu32 *)((char *)(p) + (off)))
#define OV012A_VOL_S32_AT(p, off)     (*(OvVs32 *)((char *)(p) + (off)))

#define OV012A_DEREF_U8(p)            (*(unsigned char *)(p))
#define OV012A_DEREF_S8(p)            (*(signed char *)(p))
#define OV012A_DEREF_U16(p)           (*(unsigned short *)(p))
#define OV012A_DEREF_S16(p)           (*(short *)(p))
#define OV012A_DEREF_U32(p)           (*(unsigned int *)(p))
#define OV012A_DEREF_S32(p)           (*(int *)(p))
#define OV012A_DEREF_VPTR(p)          (*(void **)(p))
#define OV012A_DEREF_T(T, p)          (*(T *)(p))
#define OV012A_DEREF_CONST_T(T, p)    (*(const T *)(p))
#define OV012A_OFF_U8(p, off)         ((unsigned char *)((char *)(p) + (off)))
#define OV012A_OFF_S8(p, off)         ((signed char *)((char *)(p) + (off)))
#define OV012A_OFF_U16(p, off)        ((unsigned short *)((char *)(p) + (off)))
#define OV012A_OFF_S16(p, off)        ((short *)((char *)(p) + (off)))
#define OV012A_OFF_U32(p, off)        ((unsigned int *)((char *)(p) + (off)))
#define OV012A_OFF_S32(p, off)        ((int *)((char *)(p) + (off)))
#define OV012A_OFF_CHAR(p, off)       ((char *)((char *)(p) + (off)))
#define OV012A_OFF_CCHAR(p, off)      ((const char *)((const char *)(p) + (off)))
#define OV012A_U32_ADDR(sym)          ((unsigned int)(sym))
#define OV012A_ADDR_VPTR(sym)         ((void *)((unsigned int)(sym)))
#define OV012A_ADDR_PLUS0(sym)        ((unsigned int)(sym) + 0u)
#define OV012A_IS_NZ(x)               ((x) != 0)
typedef void *(*CityFacA_VdtorFn)(void *);
typedef void  (*CityFacA_Vcall0Fn)(void *);
typedef int   (*CityFacA_Vcall0IntFn)(void *);
#define OV012A_VCALL_DTOR1(obj)       (((CityFacA_VdtorFn)(*(unsigned int **)(obj))[1])(obj))
#define OV012A_VCALL_DTOR1_VPTR(obj)  (((CityFacA_VdtorFn *)(*(void **)(obj)))[1](obj))
#define OV012A_VCALL_DTOR1_U32(obj)   ((*(CityFacA_VdtorFn *)(*(unsigned int *)(obj) + 4))(obj))

/* ---- Cipher & digest macros ---- */
#define CITYFACA_BF_ROUND(A, B, N) \
    ((A).u ^= (self->p[N] ^ ((((self->s[0][(B).b.b0] + self->s[1][(B).b.b1]) ^ self->s[2][(B).b.b2]) + self->s[3][(B).b.b3]))))
#define CITYFACA_MD5_ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define CITYFACA_MD5_F(b, c, d) (((b) & (c)) | (~(b) & (d)))
#define CITYFACA_MD5_G(b, c, d) (((b) & (d)) | ((c) & ~(d)))
#define CITYFACA_MD5_H(b, c, d) ((b) ^ (c) ^ (d))
#define CITYFACA_MD5_I(b, c, d) ((c) ^ ((b) | ~(d)))
#define CITYFACA_MD5_STEP(f, a, b, c, d, x, k, n) \
    a += f(b, c, d) + (x) + (k); \
    a = CITYFACA_MD5_ROL(a, n); \
    a += b

/* ---- Established ARM9 function bridges ---- */
#define MSL_Abort                                FUN_02000cac
#define crt_memcpy                               FUN_020014d4
#define Mem_FillZeroBytes                        FUN_02001540
#define CRT_MemCmp                               FUN_020015ac
#define MSL_FPrintF                              FUN_0200376c
#define G10_StrLen                               FUN_02003c70
#define FixedMath_Div                            FUN_0200a3a0
#define crt_construct_array                      FUN_0200c394
#define crt_destroy_array                        FUN_0200c4d4
#define crt_register_atexit                      FUN_0200c594
#define FbMem_ZeroBytes                          FUN_0200c938
#define GameStateManager_GetInstance             FUN_0200d16c
#define GameStateManager_RequestTransition       FUN_0200d3a4
#define NNS_G2dPushMtx                           FUN_020144f0
#define NNS_G2dPopMtx                            FUN_02014714
#define CombatAudio_GetMgr                       FUN_02031a74
#define G9AreaEventMgr_GetActive                 FUN_02031c74
#define QuestManager_GetActiveTable              FUN_02031c98
#define QuestManager_GetQuestText                FUN_02032208
#define G8FieldMenu_OpenMode                     FUN_02033400
#define StageCmdQueue_EnqueueSyncRoom            FUN_02033448
#define EquipItem_IsEmpty                        FUN_0203a1fc
#define BattleItem_CanSpecialGrind               FUN_0204db60
#define WeaponItem_BoostElementPctV5             FUN_0204dbf0
#define BattleItem_CanSetElementLevel            FUN_0204dd04
#define BattleItem_SetElementLevel               FUN_0204dd2c
#define G10_GxSubBg1ScrPtr                       FUN_0205e0c4
#define G2_GetBG3ScrPtr                          FUN_0205e1dc
#define G2_GetBG0CharPtr                         FUN_0205e260
#define G10_GxMainBg3CharPtr                     FUN_0205e40c
#define G2_GetBG0ScrPtr                          FUN_0205e464
#define AT1_MI_CpuFill16                         FUN_020654b4
#define AT1_MI_CpuFillFast                       FUN_0206557c
#define AT1_MI_CpuFill8                          FUN_020656b8
#define OS_GetMacAddress                         FUN_020684f4
#define vec16_zero                               FUN_02071d0c
#define G8PopupFont_GetBank                      FUN_02077f3c
#define QuestOverlay_EnsureLoaded                FUN_02077fa4
#define QuestSpriteCache_ReleaseSlot0            FUN_02077fcc
#define G9UiTexMgr_GetGaugeCtx                   FUN_02077fec
#define QuestSpriteCache_EnsureBattle            FUN_02077ff0
#define QuestSpriteCache_ReleaseSlot1            FUN_02078018
#define G9UiTexMgr_GetIconCtx                    FUN_02078038
#define QuestSession_ValidateStart               FUN_020788c0
#define QuestSession_CanAbort                    FUN_0207890c
#define QuestSave_GetModeState                   FUN_02078cb8
#define PartyQuestFlags_TestBit                  FUN_02078cec
#define CombatItemDB_GetWeaponGrindRec           FUN_02084568
#define ItemSlot_HasQuantity                     FUN_02084900
#define GameConfig_GetMode                       FUN_02084bd4
#define GameConfig_GetLinkState                  FUN_02084be4
#define G8NetMode_CanRecruitNpc                  FUN_02084be8
#define G8NetMode_IsMultiplayer                  FUN_02084bf8
#define GameConfig_IsLocalMulti                  FUN_02084c0c
#define GameConfig_IsWifiEnabled                 FUN_02084c1c
#define G8NetMode_IsHost                         FUN_02084ce8
#define G9PartySlot_GetState                     FUN_02086150
#define EquipBag_GetInstance                     FUN_02086e3c
#define SaveMgr_PrepareWrite                     FUN_02086ff0
#define SaveMgr_GetActiveRecord                  FUN_020870c4
#define SaveSlot_CopySummaryRecord               FUN_020870e8
#define G8SaveMgr_GetStats                       FUN_0208724c
#define SaveMgr_StartSlotRead                    FUN_02087254
#define Gp3_SaveMgrIsBusy                        FUN_020872c4
#define G8Minimap_CopyBasePos                    FUN_0208971c
#define Weapon_GetElementAdjust                  FUN_02089928
#define MsgMgr_LoadBank                          FUN_0208ef48
#define ResourceTable_LookupEntry                FUN_0208efa8
#define MsgMgr_UnloadBank                        FUN_0208efd4
#define Gp2_MsgMgrGetInstance                    FUN_0208f068
#define G10_IconApplyDefaults                    FUN_02090b44
#define StageObjTarget_Dispatch                  FUN_02091708
#define G8MissionRow_GetReward                   FUN_020942dc
#define G10_AiMgrGetInstance                     FUN_02096488
#define FieldChatMgr_SetTriggerBit               FUN_02096920
#define FieldChatMgr_ResetMasks                  FUN_02096948
#define NpcPartyMgr_CollectPendingIds            FUN_02096958
#define ItemDesc_ApplyExtraMod                   FUN_0209bf08
#define ItemName_FormatFull                      FUN_0209ca8c
#define PlayRecord_GetActive                     FUN_020a0ce8
#define G2_SetVisiblePlaneMask                   FUN_020a45a4
#define G8ActionMgr_LookupEntry                  FUN_020b00ac
#define ItemBag_GetSlot                          FUN_020b00d0
#define ItemBag_HasItem                          FUN_020b025c
#define G8Inventory_AddItem                      FUN_020b028c
#define ItemBag_TryEquipSlot                     FUN_020b03bc
#define Inventory_SetSlotCountV3                 FUN_020b0450
#define G8SoundSubHandler_Init                   FUN_020b3044
#define SpriteMgr_AttachObject                   FUN_020b3074
#define UiV6_PromptSpriteSetVisible              FUN_020b3088
#define psz_new                                  FUN_020ba894
#define psz_new_array                            FUN_020ba8a0
#define psz_delete                               FUN_020ba8ac
#define psz_delete_buf                           FUN_020ba8b4
#define HeapSys_AllocSmall                       FUN_020ba918
#define psz_free_secondary                       FUN_020ba940
#define Pad_IsRepeatPressed                      FUN_020bbf6c
#define Pad_IsHeld                               FUN_020bbf94
#define InputPad_TestHeldMask                    FUN_020bbfa8
#define StageAudio_PlayCue                       FUN_020c193c
#define G2dResMgr_GetInstance                    FUN_020c1fc8
#define SpriteBank_PurgeKey                      FUN_020c212c
#define Res2d_LoadIndexedPalette                 FUN_020c23bc
#define G10_GfxLoadSubAsset                      FUN_020c2438
#define G2dResMgr_ReleaseHandle                  FUN_020c2624
#define G2dBgLayer_Ctor                          FUN_020c2b50
#define UiV6_TouchMenuBaseDtor                   FUN_020c2b68
#define G2dBgLayer_LoadSync                      FUN_020c2b84
#define ScreenFade_Start                         FUN_020c2d94
#define ScreenFade_IsAnyActive                   FUN_020c2e38
#define SubHudSprite_Submit                      FUN_020c32b4
#define PaletteFade_Ctor                         FUN_020c3564
#define PaletteFade_NullCallback                 FUN_020c3578
#define PaletteFade_Reset                        FUN_020c3588
#define PaletteFade_UploadBlackPltt              FUN_020c35ac
#define TextCanvas_InitFromDesc                  FUN_020c35d4
#define TextLayer_DrawControlStr                 FUN_020c3788
#define TextLayer_DrawWideStr                    FUN_020c3864
#define TextBoxCanvas_ClearSurface               FUN_020c38f0
#define TextBoxCanvas_FillSurfaceRect            FUN_020c3900
#define PSZ_StrCopyPadControl1                   FUN_020c3f00
#define PSZ_StrNLen                              FUN_020c3f6c
#define TextFmt_Printf                           FUN_020c3f90
#define PSZ_Str16_Init                           FUN_020c4434
#define TaskSlot_IsRecordEmpty                   FUN_020c4578

/* ---- Established ARM9 data bridges ---- */
#define g_BgHolderCtorThumb                      DAT_020c2b51
#define g_BgHolderDtorThumb                      DAT_020c2b69
#define g_FieldMenuCtrl                          DAT_02108c68
#define g_StoryFlags                             DAT_0211a3b8
#define g_QuestModeState                         DAT_0211a3c4
#define g_GameConfig                             DAT_0211a51c
#define g_StageRngState                          DAT_0211c844

/* ---- ov012 lower-third (CityFacA) function bridges ---- */
#define CityFacA_BlowfishEncryptBlock            FUN_overlay_12__0211e640
#define CityFacA_BlowfishInitKey                 FUN_overlay_12__0211ea40
#define CityFacA_BlowfishEncryptBuffer           FUN_overlay_12__0211eb48
#define CityFacA_BlowfishCtor                    FUN_overlay_12__0211eb70
#define CityFacA_BlowfishDtor                    FUN_overlay_12__0211eb84
#define CityFacA_VoucherEncoderCtor              FUN_overlay_12__0211eb94
#define CityFacA_VoucherEncoderDtor              FUN_overlay_12__0211ebd8
#define CityFacA_VoucherEncryptPayload           FUN_overlay_12__0211ebe4
#define CityFacA_VoucherEncodeBase32             FUN_overlay_12__0211ece8
#define CityFacA_BitVecSlice                     FUN_overlay_12__0211edb8
#define CityFacA_BitVecReadBit                   FUN_overlay_12__0211ee00
#define CityFacA_VoucherCalcCrc32                FUN_overlay_12__0211ee38
#define CityFacA_FillWordRange                   FUN_overlay_12__0211ee60
#define CityFacA_QuestDetailCanvasCtor           FUN_overlay_12__0211ee78
#define CityFacA_QuestDetailCanvasDtor           FUN_overlay_12__0211eeac
#define CityFacA_QuestDetailCanvasInit           FUN_overlay_12__0211eed0
#define CityFacA_QuestDetailCanvasDraw           FUN_overlay_12__0211ef10
#define CityFacA_QuestDetailLoadAssets           FUN_overlay_12__0211f100
#define CityFacA_QuestDetailSetMode              FUN_overlay_12__0211f138
#define CityFacA_QuestListSlotReset              FUN_overlay_12__0211f13c
#define CityFacA_QuestRowItemCtor                FUN_overlay_12__0211f14c
#define CityFacA_QuestScrollViewReset            FUN_overlay_12__0211f17c
#define CityFacA_QuestRowItemClear               FUN_overlay_12__0211f188
#define CityFacA_QuestListMenuCtor               FUN_overlay_12__0211f1b4
#define CityFacA_QuestListMenuDtor               FUN_overlay_12__0211f2bc
#define CityFacA_QuestListSetPage                FUN_overlay_12__0211f2e0
#define CityFacA_QuestListBuildCategories        FUN_overlay_12__0211f434
#define CityFacA_GuildGetActiveSubMenu           FUN_overlay_12__0211f7e0
#define CityFacA_QuestRowSetContent              FUN_overlay_12__0211f7fc
#define CityFacA_QuestListRefreshWindow          FUN_overlay_12__0211f83c
#define CityFacA_ScrollWindowConfigure           FUN_overlay_12__0211f870
#define CityFacA_ScrollWindowClamp               FUN_overlay_12__0211f880
#define CityFacA_QuestListInitViewport           FUN_overlay_12__0211f8c0
#define CityFacA_QuestListPopulateRows           FUN_overlay_12__0211f8f0
#define CityFacA_QuestListPopulateDiffRows       FUN_overlay_12__0211f9f8
#define CityFacA_QuestListInitNpcChild           FUN_overlay_12__0211fb50
#define CityFacA_QuestListUpdatePage             FUN_overlay_12__0211fb68
#define CityFacA_QuestListUpdateMain             FUN_overlay_12__0211fbb4
#define CityFacA_QuestListUpdateQuest            FUN_overlay_12__0211fd08
#define CityFacA_QuestListUpdateMission          FUN_overlay_12__0211fdac
#define CityFacA_QuestListHandleScroll           FUN_overlay_12__0211fef8
#define CityFacA_QuestListDrawScrollArrows       FUN_overlay_12__0211ffac
#define CityFacA_QuestListSetClipRect            FUN_overlay_12__0212006c
#define CityFacA_QuestListDrawRowCursor          FUN_overlay_12__0212007c
#define CityFacA_QuestListDrawNpcChild           FUN_overlay_12__02120104
#define CityFacA_QuestListDrawHeaderIcons        FUN_overlay_12__02120118
#define CityFacA_QuestListHandleRowInput         FUN_overlay_12__021201dc
#define CityFacA_QuestListHandlePageInput        FUN_overlay_12__02120278
#define CityFacA_QuestListFindMatchRow           FUN_overlay_12__02120310
#define CityFacA_QuestListFillPartySummary       FUN_overlay_12__02120364
#define CityFacA_StoryBitIsSet                   FUN_overlay_12__021204e4
#define CityFacA_QuestListLoadIcons              FUN_overlay_12__02120530
#define CityFacA_QuestListSelectCategory         FUN_overlay_12__0212055c
#define CityFacA_QuestListGetSelectedQuestId     FUN_overlay_12__02120570
#define CityFacA_QuestListGetSelectedType        FUN_overlay_12__0212058c
#define CityFacA_QuestListGetSelectedParam       FUN_overlay_12__021205bc
#define CityFacA_QuestListGetCursorIndex         FUN_overlay_12__021205ec
#define CityFacA_QuestIsRestrictedMulti          FUN_overlay_12__02120600
#define CityFacA_QuestListIsNpcPartyFull         FUN_overlay_12__02120634
#define CityFacA_QuestListHasMinNpcCount         FUN_overlay_12__0212064c
#define CityFacA_QuestListCommitNpcParty         FUN_overlay_12__02120664
#define CityFacA_QuestListHasQuests              FUN_overlay_12__02120678
#define CityFacA_QuestListHasMissions            FUN_overlay_12__0212068c
#define CityFacA_QuestListHasAnySelectable       FUN_overlay_12__021206a0
#define CityFacA_QuestListCountSelectable        FUN_overlay_12__021206b4
#define CityFacA_QuestIsDifficultyUnlocked       FUN_overlay_12__021206e0
#define CityFacA_QuestListCleanup                FUN_overlay_12__02120760
#define CityFacA_GuildBgHolderCtor               FUN_overlay_12__0212079c
#define CityFacA_GuildBgHolderDtor               FUN_overlay_12__021207c4
#define CityFacA_GuildBgSetupLayers              FUN_overlay_12__021207e0
#define CityFacA_SetMainBg1Control               FUN_overlay_12__02120870
#define CityFacA_SetSubBg3Control                FUN_overlay_12__0212089c
#define CityFacA_GuildBgClearVram                FUN_overlay_12__021208c0
#define CityFacA_FacilityScreenCtor              FUN_overlay_12__02120938
#define CityFacA_FacilityScreenDtorBase          FUN_overlay_12__0212094c
#define CityFacA_FacilityScreenDtorDel           FUN_overlay_12__02120958
#define CityFacA_ScreenBaseCtor                  FUN_overlay_12__021209d8
#define CityFacA_ScreenBaseDtorDel               FUN_overlay_12__021209e8
#define CityFacA_ScreenBaseNoOpDtor              FUN_overlay_12__021209f4
#define CityFacA_SubFacilityScreenCtor           FUN_overlay_12__021209f8
#define CityFacA_SubFacilityDtorBase             FUN_overlay_12__02120a14
#define CityFacA_SubFacilityDtorDel              FUN_overlay_12__02120a20
#define CityFacA_TitleListScreenEnter            FUN_overlay_12__02120a34
#define CityFacA_TitleListScreenUpdate           FUN_overlay_12__02120a4c
#define CityFacA_StorageScreenDtorDel            FUN_overlay_12__02120b38
#define CityFacA_StorageScreenEnter              FUN_overlay_12__02120b4c
#define CityFacA_StorageScreenUpdate             FUN_overlay_12__02120b64
#define CityFacA_HubMenuScreenDtorBase           FUN_overlay_12__02120cd8
#define CityFacA_HubMenuScreenDtorDel            FUN_overlay_12__02120d14
#define CityFacA_HubBgLoadMain                   FUN_overlay_12__02120d58
#define CityFacA_HubBgSetupSub                   FUN_overlay_12__02120d98
#define CityFacA_HubBgSetupMain                  FUN_overlay_12__02120de8
#define CityFacA_HubSetMainBg1Control            FUN_overlay_12__02120e34
#define CityFacA_HubLoadAssets                   FUN_overlay_12__02120e60
#define CityFacA_HubLookupMessage                FUN_overlay_12__02120f48
#define CityFacA_HubReleaseAssets                FUN_overlay_12__02120f78
#define CityFacA_HubEnsureQuestCache             FUN_overlay_12__02120fe4
#define CityFacA_HubReleaseQuestCache            FUN_overlay_12__02121010
#define CityFacA_HubInitScene                    FUN_overlay_12__0212103c
#define CityFacA_HubHandleInput                  FUN_overlay_12__02121058
#define CityFacA_HubStepSelection                FUN_overlay_12__021210cc
#define CityFacA_HubWrapSelection                FUN_overlay_12__0212111c
#define CityFacA_HubUpdateScene                  FUN_overlay_12__02121134
#define CityFacA_HubSetState                     FUN_overlay_12__0212127c
#define CityFacA_HubIsLowerSelection             FUN_overlay_12__02121298
#define CityFacA_HubTeardownScene                FUN_overlay_12__021212b4
#define CityFacA_HubInitSubPanels                FUN_overlay_12__0212133c
#define CityFacA_HubUpdateSubPanels              FUN_overlay_12__0212139c
#define CityFacA_HubGetCacheFlag                 FUN_overlay_12__0212144c
#define CityFacA_HubDrawMenuSprites              FUN_overlay_12__02121458
#define CityFacA_GuildCloseSingleton             FUN_overlay_12__02121508
#define CityFacA_GuildSceneCtor                  FUN_overlay_12__02121524
#define CityFacA_GuildSceneDtorBase              FUN_overlay_12__021215fc
#define CityFacA_GuildSceneDtorDel               FUN_overlay_12__02121650
#define CityFacA_GuildSceneDraw                  FUN_overlay_12__021216a8
#define CityFacA_GuildSceneUpdate                FUN_overlay_12__021216d4
#define CityFacA_GuildHandleConfirmCancel        FUN_overlay_12__02121744
#define CityFacA_GuildUpdateActivePage           FUN_overlay_12__02121808
#define CityFacA_GuildRequestFieldExit           FUN_overlay_12__02121834
#define CityFacA_GuildProcessAction              FUN_overlay_12__02121860
#define CityFacA_GuildDestroyNpcMenu             FUN_overlay_12__02121c1c
#define CityFacA_GuildProcessSubState            FUN_overlay_12__02121c44
#define CityFacA_GuildOpenPrompt                 FUN_overlay_12__02121cd8
#define CityFacA_GuildStartFadeOut               FUN_overlay_12__02121d30
#define CityFacA_GuildResetPromptState           FUN_overlay_12__02121d58
#define CityFacA_GuildAcceptQuest                FUN_overlay_12__02121d70
#define CityFacA_GuildEnqueueRoomSync            FUN_overlay_12__02121e14
#define CityFacA_GuildApplyPendingState          FUN_overlay_12__02121e84
#define CityFacA_GuildChangeState                FUN_overlay_12__02121ebc
#define CityFacA_GuildShowFormattedDialog        FUN_overlay_12__02121ef8
#define CityFacA_GuildIsDialogActive             FUN_overlay_12__02121f78
#define CityFacA_GuildCloseDialog                FUN_overlay_12__02121fa0
#define CityFacA_GuildLookupMessage              FUN_overlay_12__02121fc8
#define CityFacA_GuildStubNoOp                   FUN_overlay_12__02122000
#define CityFacA_GuildStubReturnZero0            FUN_overlay_12__02122004
#define CityFacA_GuildStubReturnZero1            FUN_overlay_12__02122008
#define CityFacA_GuildStubReturnZero2            FUN_overlay_12__0212200c
#define CityFacA_GuildStubReturnZero3            FUN_overlay_12__02122010
#define CityFacA_GuildStubReturnZero4            FUN_overlay_12__02122014
#define CityFacA_GuildStubReturnZero5            FUN_overlay_12__02122018
#define CityFacA_NpcMenuCtor                     FUN_overlay_12__0212201c
#define CityFacA_NpcMenuDtor                     FUN_overlay_12__02122030
#define CityFacA_NpcMenuInit                     FUN_overlay_12__0212203c
#define CityFacA_NpcMenuDrawSprites              FUN_overlay_12__021220e8
#define CityFacA_NpcMenuUpdate                   FUN_overlay_12__021221b8
#define CityFacA_NpcMenuHandleToggle             FUN_overlay_12__02122250
#define CityFacA_NpcMenuHandleRemove             FUN_overlay_12__021222e4
#define CityFacA_NpcMenuDrawRoster               FUN_overlay_12__0212236c
#define CityFacA_NpcMenuStepUp                   FUN_overlay_12__02122440
#define CityFacA_NpcMenuInitVisibleCount         FUN_overlay_12__021224cc
#define CityFacA_NpcMenuStepDown                 FUN_overlay_12__02122518
#define CityFacA_NpcMenuBuildCandidates          FUN_overlay_12__021225b0
#define CityFacA_CopyPoint2I                     FUN_overlay_12__021228c8
#define CityFacA_NpcPartyIsFull                  FUN_overlay_12__021228d4
#define CityFacA_NpcMenuCursorPastMin            FUN_overlay_12__021228ec
#define CityFacA_NpcPartyApplyChatMasks          FUN_overlay_12__02122904
#define CityFacA_NpcPartySyncSelections          FUN_overlay_12__0212293c
#define CityFacA_TouchFacilityScreenCtor         FUN_overlay_12__02122978
#define CityFacA_TouchFacilityDtorBase           FUN_overlay_12__02122998
#define CityFacA_TouchFacilityDtorDel            FUN_overlay_12__021229ac
#define CityFacA_ShopScreenEnter                 FUN_overlay_12__021229c8
#define CityFacA_ShopScreenUpdate                FUN_overlay_12__02122a28
#define CityFacA_BankScreenDtorDel               FUN_overlay_12__02122b3c
#define CityFacA_BankScreenEnter                 FUN_overlay_12__02122b58
#define CityFacA_BankScreenUpdate                FUN_overlay_12__02122ba4
#define CityFacA_SoftKbdLayoutCtor               FUN_overlay_12__02122c8c
#define CityFacA_SoftKbdLayoutDtor               FUN_overlay_12__02122d80
#define CityFacA_SoftKbdGetPageDims              FUN_overlay_12__02122dd0
#define CityFacA_SoftKbdCursorCtor               FUN_overlay_12__02122e00
#define CityFacA_SoftKbdCursorDtor               FUN_overlay_12__02122e18
#define CityFacA_SoftKbdCursorReset              FUN_overlay_12__02122e24
#define CityFacA_SoftKbdCursorUp                 FUN_overlay_12__02122e30
#define CityFacA_SoftKbdCursorDown               FUN_overlay_12__02122e40
#define CityFacA_SoftKbdCursorLeft               FUN_overlay_12__02122e54
#define CityFacA_SoftKbdCursorRight              FUN_overlay_12__02122e64
#define CityFacA_KeyGridAlloc                    FUN_overlay_12__02122e78
#define CityFacA_KeyGridFree                     FUN_overlay_12__02122eb4
#define CityFacA_KeyGridSetCell                  FUN_overlay_12__02122ecc
#define CityFacA_KeyGridGetCell                  FUN_overlay_12__02122ef8
#define CityFacA_KeyGridGetFlat                  FUN_overlay_12__02122f34
#define CityFacA_KeyGridGetCharCode              FUN_overlay_12__02122f50
#define CityFacA_KeyGridFindValue                FUN_overlay_12__02122f60
#define CityFacA_SoftKbdCreate                   FUN_overlay_12__02122f88
#define CityFacA_SoftKbdDestroy                  FUN_overlay_12__02122fb0
#define CityFacA_SoftKbdPageSlotCtor             FUN_overlay_12__02122fd4
#define CityFacA_SoftKbdCtor                     FUN_overlay_12__02123000
#define CityFacA_SoftKbdDtor                     FUN_overlay_12__021231e4
#define CityFacA_SoftKbdGetInstance              FUN_overlay_12__021232b0
#define CityFacA_SoftKbdResetInput               FUN_overlay_12__021232d8
#define CityFacA_SoftKbdCopyWideText             FUN_overlay_12__02123368
#define CityFacA_SoftKbdRenderFrame              FUN_overlay_12__021233ec
#define CityFacA_SoftKbdGetResultState           FUN_overlay_12__021234d4
#define CityFacA_SoftKbdGetActiveGrid            FUN_overlay_12__021234dc
#define CityFacA_SoftKbdGetKeyRect               FUN_overlay_12__0212350c
#define CityFacA_SoftKbdGetCursor                FUN_overlay_12__0212359c
#define CityFacA_SoftKbdGetHoveredKey            FUN_overlay_12__021235f0
#define CityFacA_SoftKbdCanAcceptInput           FUN_overlay_12__02123618
#define CityFacA_SoftKbdProcessInput             FUN_overlay_12__02123688
#define CityFacA_SoftKbdCommitKey                FUN_overlay_12__0212385c
#define CityFacA_SoftKbdBackspace                FUN_overlay_12__02123a20
#define CityFacA_SoftKbdMoveCursor               FUN_overlay_12__02123a4c
#define CityFacA_SoftKbdStepGridCursor           FUN_overlay_12__02123ac0
#define CityFacA_SoftKbdCursorSetX               FUN_overlay_12__02123b5c
#define CityFacA_SoftKbdCursorSetY               FUN_overlay_12__02123b6c
#define CityFacA_SoftKbdIsValidKey               FUN_overlay_12__02123b7c
#define CityFacA_SoftKbdGetLayoutMode            FUN_overlay_12__02123bb0
#define CityFacA_SoftKbdGetCursorOffsetY         FUN_overlay_12__02123c24
#define CityFacA_SoftKbdSeekNearestLeft          FUN_overlay_12__02123c44
#define CityFacA_SoftKbdSeekNearestRight         FUN_overlay_12__02123d1c
#define CityFacA_SoftKbdGetCharCount             FUN_overlay_12__02123df4
#define CityFacA_SoftKbdLoadAssets               FUN_overlay_12__02123e80
#define CityFacA_SoftKbdSwitchPageGfx            FUN_overlay_12__02123f98
#define CityFacA_SoftKbdUnloadAssets             FUN_overlay_12__02123fec
#define CityFacA_SoftKbdDrawKeysAndText          FUN_overlay_12__0212405c
#define CityFacA_Md5Ctor                         FUN_overlay_12__021243fc
#define CityFacA_Md5DtorBase                     FUN_overlay_12__02124430
#define CityFacA_Md5DtorDel                      FUN_overlay_12__02124464
#define CityFacA_Md5Transform                    FUN_overlay_12__0212449c
#define CityFacA_Md5Init                         FUN_overlay_12__02124cc8
#define CityFacA_Md5Update                       FUN_overlay_12__02124cf0
#define CityFacA_Md5Final                        FUN_overlay_12__02124d7c
#define CityFacA_PassMachineGetScreen            FUN_overlay_12__02124e0c
#define CityFacA_PassMachineScreenEnter          FUN_overlay_12__02124e40
#define CityFacA_PassMachineScreenDtorDel        FUN_overlay_12__02124ec0
#define CityFacA_PassMachineScreenDtorBase       FUN_overlay_12__02124ef0
#define CityFacA_PassMachineScreenClose          FUN_overlay_12__02124f18
#define CityFacA_PassMachineScreenUpdate         FUN_overlay_12__02124f4c
#define CityFacA_PassMachineResHolderCtor        FUN_overlay_12__02124f7c
#define CityFacA_PassMachineLoadAssets           FUN_overlay_12__02125040
#define CityFacA_PassMachineUiCtor               FUN_overlay_12__02125110
#define CityFacA_PassMachineUiUpdate             FUN_overlay_12__02125214
#define CityFacA_PassMachinePlayOpenSfx          FUN_overlay_12__02125430
#define CityFacA_PassMachineEnterState           FUN_overlay_12__02125450
#define CityFacA_PassMachineGetResHandle         FUN_overlay_12__02125708
#define CityFacA_PassMachineLookupMsg            FUN_overlay_12__02125720
#define CityFacA_PassMachineExitState            FUN_overlay_12__02125750
#define CityFacA_PassMachineSetState             FUN_overlay_12__0212576c
#define CityFacA_PassMachineDrawFrame            FUN_overlay_12__02125788
#define CityFacA_PassMachineIsKbdCancel          FUN_overlay_12__021257c8
#define CityFacA_PassMachineIsKbdSubmit          FUN_overlay_12__021257e0
#define CityFacA_PassMachineVerifyCode           FUN_overlay_12__021257f8
#define CityFacA_PassMachineIsRedeemed           FUN_overlay_12__02125884
#define CityFacA_PassMachineMarkRedeemed         FUN_overlay_12__021258b4
#define CityFacA_PassMachineHasRewardSpace       FUN_overlay_12__021258dc
#define CityFacA_PassMachineGrantReward          FUN_overlay_12__0212590c
#define CityFacA_PassMachineFormatReward         FUN_overlay_12__02125960
#define CityFacA_PassMachineIsStackReward        FUN_overlay_12__0212599c
#define CityFacA_PassMachineBuildVoucher         FUN_overlay_12__021259d0
#define CityFacA_DialogBoxCtorBasic              FUN_overlay_12__02125c88
#define CityFacA_DialogBoxCtorTwoPal             FUN_overlay_12__02125ce4
#define CityFacA_DialogBoxCtorCustom             FUN_overlay_12__02125d80
#define CityFacA_DialogBoxCtorSimple             FUN_overlay_12__02125e18
#define CityFacA_DialogBoxDtorBase               FUN_overlay_12__02125e8c
#define CityFacA_DialogBoxDtorDel                FUN_overlay_12__02125ec0
#define CityFacA_DialogBoxSetSelection           FUN_overlay_12__02125efc
#define CityFacA_DialogBoxSetText                FUN_overlay_12__02125f0c
#define CityFacA_DialogBoxAddOption              FUN_overlay_12__02125f28
#define CityFacA_DialogBoxUpdate                 FUN_overlay_12__02125f50
#define CityFacA_DialogBoxPollConfirm            FUN_overlay_12__02125fd8
#define CityFacA_DialogBoxDrawSprites            FUN_overlay_12__0212601c
#define CityFacA_DialogBoxDrawText               FUN_overlay_12__021260b4
#define CityFacA_DialogBoxNoOp                   FUN_overlay_12__02126184
#define CityFacA_CustomShopScreenDtorDel         FUN_overlay_12__0212623c
#define CityFacA_CustomShopScreenDtorBase        FUN_overlay_12__0212626c
#define CityFacA_CustomShopScreenClose           FUN_overlay_12__02126294
#define CityFacA_CustomShopScreenUpdate          FUN_overlay_12__021262c8
#define CityFacA_CustomShopRequestRedraw         FUN_overlay_12__021262f8
#define CityFacA_CustomShopLookupMsg             FUN_overlay_12__02126310
#define CityFacA_ElemSynthCtor                   FUN_overlay_12__02126340
#define CityFacA_ElemSynthDtorBase               FUN_overlay_12__021263e8
#define CityFacA_ElemSynthDtorDel                FUN_overlay_12__02126424
#define CityFacA_ElemSynthPlayOpenSfx            FUN_overlay_12__02126728
#define CityFacA_ElemSynthEnterState             FUN_overlay_12__02126748
#define CityFacA_ElemSynthExitState              FUN_overlay_12__02126898
#define CityFacA_ElemSynthSetState               FUN_overlay_12__021268b4
#define CityFacA_ElemSynthPopulateWeapons        FUN_overlay_12__021268fc
#define CityFacA_ElemSynthPopulateElements       FUN_overlay_12__02126a14
#define CityFacA_ElemSynthFormatConfirm          FUN_overlay_12__02126ad0
#define CityFacA_ElemSynthFormatResult           FUN_overlay_12__02126b20
#define CityFacA_ElemSynthFormatWeaponName       FUN_overlay_12__02126b88
#define CityFacA_ElemSynthFormatElemName         FUN_overlay_12__02126bc8
#define CityFacA_ElemSynthDrawStatusBar          FUN_overlay_12__02126c08
#define CityFacA_ElemSynthHasAnyWeapon           FUN_overlay_12__02126c78
#define CityFacA_ElemSynthHasAnyElement          FUN_overlay_12__02126cb8
#define CityFacA_ElemSynthCalcCost               FUN_overlay_12__02126cfc
#define CityFacA_ElemSynthFormatCost             FUN_overlay_12__02126d30
#define CityFacA_ElemSynthCanAfford              FUN_overlay_12__02126d68
#define CityFacA_ElemSynthChargeCost             FUN_overlay_12__02126dac
#define CityFacA_ElemSynthApply                  FUN_overlay_12__02126df8
#define CityFacA_ElemSynthIsWeaponValid          FUN_overlay_12__02126ea8
#define CityFacA_ElemSynthRollElementLevel       FUN_overlay_12__02126ec4
#define CityFacA_ElemSynthCanCombinePair         FUN_overlay_12__02126f38
#define CityFacA_FortifyHelperDtor0              FUN_overlay_12__02126fc0
#define CityFacA_FortifyHelperDtor1              FUN_overlay_12__02126fcc
#define CityFacA_FortifyCtor                     FUN_overlay_12__02126fd8
#define CityFacA_FortifyDtorBase                 FUN_overlay_12__02127094
#define CityFacA_FortifyDtorDel                  FUN_overlay_12__021270d0
#define CityFacA_FortifyPlayOpenSfx              FUN_overlay_12__02127310
#define CityFacA_FortifyEnterState               FUN_overlay_12__02127330
#define CityFacA_FortifyExitState                FUN_overlay_12__02127468
#define CityFacA_FortifySetState                 FUN_overlay_12__02127484
#define CityFacA_FortifyPopulateWeapons          FUN_overlay_12__021274b8
#define CityFacA_FortifyHasAnyWeapon             FUN_overlay_12__021275b0
#define CityFacA_FortifyGetAttrLabel             FUN_overlay_12__021275fc
#define CityFacA_FortifyFormatWeaponName         FUN_overlay_12__0212764c
#define CityFacA_FortifyFormatConfirm            FUN_overlay_12__0212767c
#define CityFacA_FortifyFormatResult             FUN_overlay_12__021276cc
#define CityFacA_FortifyDrawStatusBar            FUN_overlay_12__02127748
#define CityFacA_FortifyCanAfford                FUN_overlay_12__021277b0
#define CityFacA_FortifyCalcCost                 FUN_overlay_12__021277f4
#define CityFacA_FortifyFormatCost               FUN_overlay_12__02127828
#define CityFacA_FortifyChargeCost               FUN_overlay_12__02127860
#define CityFacA_FortifyApply                    FUN_overlay_12__021278ac
#define CityFacA_FortifyIsWeaponValid            FUN_overlay_12__02127948
#define CityFacA_CustomShopResCtor               FUN_overlay_12__0212796c
#define CityFacA_CustomShopResDtor               FUN_overlay_12__021279a8
#define CityFacA_CustomShopResRelease            FUN_overlay_12__021279fc

/* ---- ov012 cross-shard function bridges ---- */
#define CityFacA_GuildExt_SetPendingQuest        FUN_overlay_12__02121e48
#define CityFacA_GuildExt_ClearPendingQuest      FUN_overlay_12__02121e68
#define CityFacA_GuildExt_OnDialogCancel         FUN_overlay_12__02121ea0
#define CityFacA_SoftKbdExt_CursorDtorNoFree     FUN_overlay_12__02122e14
#define CityFacA_SoftKbdExt_RectTblDtor          FUN_overlay_12__02122f30
#define CityFacA_SoftKbdExt_PageSlotDtor         FUN_overlay_12__02122ffc
#define CityFacA_SoftKbdExt_PageSlotDefaultCtor  FUN_overlay_12__021231d8
#define CityFacA_SoftKbdExt_HandleSpecialKey     FUN_overlay_12__02123be0
#define CityFacA_CustomShopExt_UpdateChild       FUN_overlay_12__02127bec
#define CityFacA_CustomShopExt_DrawMesetaBox     FUN_overlay_12__02127f4c
#define CityFacA_CustomShopExt_FormatStatus      FUN_overlay_12__02128108
#define CityFacA_HubExt_PanelCtor                FUN_overlay_12__02128e84
#define CityFacA_HubExt_PanelUpdate              FUN_overlay_12__02128fe4
#define CityFacA_HubExt_EnsureSubMgr             FUN_overlay_12__0212a474
#define CityFacA_OverlayText_Create              FUN_overlay_12__0212c824
#define CityFacA_OverlayText_Destroy             FUN_overlay_12__0212c84c
#define CityFacA_OverlayText_DrawLine            FUN_overlay_12__0212c8f8
#define CityFacA_OverlayText_SetClipRect         FUN_overlay_12__0212c978
#define CityFacA_OverlayText_Clear               FUN_overlay_12__0212c9a0
#define CityFacA_HubExt_EnsureBanner             FUN_overlay_12__0212ca6c
#define CityFacA_QuestExt_IsCompleted            FUN_overlay_12__0212d3b8
#define CityFacA_SharedRes_GetHandle             FUN_overlay_12__02131ad0
#define CityFacA_SharedRes_EnsureSlot            FUN_overlay_12__02131b10
#define CityFacA_SharedRes_Create                FUN_overlay_12__02131b70
#define CityFacA_SharedRes_Destroy               FUN_overlay_12__02131b98
#define CityFacA_OamPatch_ApplyRecords           FUN_overlay_12__02131c80
#define CityFacA_OamPatch_SetupPalette           FUN_overlay_12__02131cf4
#define CityFacA_DialogBase_Ctor                 FUN_overlay_12__02131d80
#define CityFacA_DialogBase_Dtor                 FUN_overlay_12__02131dd4
#define CityFacA_ItemList_SetEntry               FUN_overlay_12__021323b0
#define CityFacA_ItemList_ResetBuckets           FUN_overlay_12__02132410
#define CityFacA_ItemList_ClearBucketMeta        FUN_overlay_12__02132444
#define CityFacA_ItemList_Destroy                FUN_overlay_12__02132478
#define CityFacA_ItemList_Create                 FUN_overlay_12__0213248c
#define CityFacA_EquipPreview_Create             FUN_overlay_12__02133744
#define CityFacA_EquipPreview_Destroy            FUN_overlay_12__02133aa4
#define CityFacA_RewardExt_SetModFlag            FUN_overlay_12__021341d4
#define CityFacA_RewardExt_ApplyMod              FUN_overlay_12__021341f0
#define CityFacA_TouchFacExt_LoadBg              FUN_overlay_12__02134a90
#define CityFacA_ItemCat_MapSubtypeIndex         FUN_overlay_12__02134ae8
#define CityFacA_ShopExt_AttachMenu              FUN_overlay_12__02134bdc
#define CityFacA_ShopExt_UpdateMenu              FUN_overlay_12__02134c60
#define CityFacA_ShopExt_InitSubMenu             FUN_overlay_12__02135140
#define CityFacA_ShopExt_DrawOverlay             FUN_overlay_12__021351fc
#define CityFacA_ShopExt_CreateMgr               FUN_overlay_12__02135430
#define CityFacA_ShopExt_GetMgr                  FUN_overlay_12__02135454
#define CityFacA_StorageExt_ChildCtor            FUN_overlay_12__021354a4
#define CityFacA_StorageExt_ChildUpdate          FUN_overlay_12__021355ec
#define CityFacA_BankExt_UpdateMenu              FUN_overlay_12__02135dd4
#define CityFacA_BankExt_CreateMgr               FUN_overlay_12__02136278
#define CityFacA_NpcExt_GetPortraitHandle        FUN_overlay_12__021362c4
#define CityFacA_QuestExt_CreatePreview          FUN_overlay_12__02136380
#define CityFacA_QuestExt_DestroyPreview         FUN_overlay_12__021363e8
#define CityFacA_QuestExt_IsPreviewBusy          FUN_overlay_12__02136404
#define CityFacA_DialogMgr_IsHandleOpen          FUN_overlay_12__021367f4
#define CityFacA_DialogMgr_CloseHandle           FUN_overlay_12__02136808
#define CityFacA_DialogMgr_OpenHandle            FUN_overlay_12__02136818
#define CityFacA_DialogMgr_SetCallbacks          FUN_overlay_12__0213682c
#define CityFacA_TitleListExt_ChildCtor          FUN_overlay_12__021375b8
#define CityFacA_TitleListExt_ChildUpdate        FUN_overlay_12__021376f0

/* ---- ov012 data & rodata bridges ---- */
#define g_CityFacA_VoucherHexChars               DAT_overlay_12__02137b38
#define g_CityFacA_Base32CharTable               DAT_overlay_12__02137b48
#define g_CityFacA_QuestDetailCoords             DAT_overlay_12__02137b8c
#define g_CityFacA_QuestCanvasDesc               DAT_overlay_12__02137ba4
#define g_CityFacA_HeaderIconPos                 DAT_overlay_12__02137bd8
#define g_CityFacA_MultiRestrictedIds            DAT_overlay_12__02137be0
#define g_CityFacA_RowBasePos                    DAT_overlay_12__02137bec
#define g_CityFacA_DiffRowBasePos                DAT_overlay_12__02137bf8
#define g_CityFacA_ScrollUpArrowPos              DAT_overlay_12__02137c04
#define g_CityFacA_ScrollDownArrowPos            DAT_overlay_12__02137c14
#define g_CityFacA_CategoryMsgIds                DAT_overlay_12__02137c24
#define g_CityFacA_QuestRowColors                DAT_overlay_12__02137c40
#define g_CityFacA_DiffRowColors                 DAT_overlay_12__02137c5c
#define g_CityFacA_HubAssetDescs                 DAT_overlay_12__02137c80
#define g_CityFacA_NpcSpritePositions            DAT_overlay_12__02137ca8
#define g_CityFacA_NpcArrowPositions             DAT_overlay_12__02137cd8
#define g_CityFacA_SoftKbdPagePalTbl             DAT_overlay_12__02137ce0
#define g_CityFacA_SoftKbdCanvasDesc             DAT_overlay_12__02137cec
#define g_CityFacA_SoftKbdAssetIds               DAT_overlay_12__02137d00
#define g_CityFacA_SoftKbdBgNames                DAT_overlay_12__02137d40
#define g_CityFacA_SoftKbdPageSizes              DAT_overlay_12__02137d60
#define g_CityFacA_SoftKbdPage0Keys              DAT_overlay_12__02137d78
#define g_CityFacA_SoftKbdPlttIds                DAT_overlay_12__02137d90
#define g_CityFacA_SoftKbdPage1Keys              DAT_overlay_12__02137db0
#define g_CityFacA_PassCanvasDesc                DAT_overlay_12__02137e00
#define g_CityFacA_PasswordHashes                DAT_overlay_12__02137e20
#define g_CityFacA_PasswordRewards               DAT_overlay_12__02137e74
#define g_CityFacA_PasswordSalt                  DAT_overlay_12__02137fb4
#define g_CityFacA_DialogTwoPalCfg               DAT_overlay_12__02138104
#define g_CityFacA_DialogLayoutCfg               DAT_overlay_12__02138114
#define g_CityFacA_DialogCustomCfg               DAT_overlay_12__02138124
#define g_CityFacA_DialogSimpleCfg               DAT_overlay_12__02138134
#define g_CityFacA_DialogCustomPal               DAT_overlay_12__0213819c
#define g_CityFacA_DialogTwoPalData              DAT_overlay_12__0213829c
#define g_CityFacA_ElemSynthWepCols              DAT_overlay_12__021383b4
#define g_CityFacA_ElemSynthMatCols              DAT_overlay_12__021383cc
#define g_CityFacA_ElemSynthFeeTbl               DAT_overlay_12__021383e4
#define g_CityFacA_ElemSynthListCfg              DAT_overlay_12__02138400
#define g_CityFacA_FortifyWepCols                DAT_overlay_12__02138420
#define g_CityFacA_FortifyFeeTbl                 DAT_overlay_12__02138438
#define g_CityFacA_FortifyListCfg                DAT_overlay_12__02138454
#define g_CityFacA_BlowfishVtbl                  DAT_overlay_12__0213c1c8
#define g_CityFacA_BlowfishInitP                 DAT_overlay_12__0213c1d0
#define g_CityFacA_BlowfishInitS                 DAT_overlay_12__0213c218
#define g_CityFacA_Base32Alphabet                DAT_overlay_12__0213d218
#define g_CityFacA_Base32PadChar                 DAT_overlay_12__0213d21c
#define g_CityFacA_VoucherEncVtbl                DAT_overlay_12__0213d228
#define g_CityFacA_BitVecSliceErrStr             DAT_overlay_12__0213d230
#define g_CityFacA_BitVecReadErrStr              DAT_overlay_12__0213d254
#define g_CityFacA_QuestDetailAsset0             DAT_overlay_12__0213d278
#define g_CityFacA_QuestDetailAsset1             DAT_overlay_12__0213d298
#define g_CityFacA_QuestDetailPath0              DAT_overlay_12__0213d2b8
#define g_CityFacA_QuestDetailPath1              DAT_overlay_12__0213d2dc
#define g_CityFacA_DiffStarGlyphStr              DAT_overlay_12__0213d2fc
#define g_CityFacA_QuestIconAsset0               DAT_overlay_12__0213d300
#define g_CityFacA_QuestIconAsset1               DAT_overlay_12__0213d320
#define g_CityFacA_GuildMainBgPath               DAT_overlay_12__0213d334
#define g_CityFacA_GuildSubBgPath                DAT_overlay_12__0213d354
#define g_CityFacA_FacilityScreenVtbl            DAT_overlay_12__0213d37c
#define g_CityFacA_ScreenBaseVtbl                DAT_overlay_12__0213d398
#define g_CityFacA_SubFacilityVtbl               DAT_overlay_12__0213d3b4
#define g_CityFacA_HubMsgBankPath                DAT_overlay_12__0213d3e4
#define g_CityFacA_HubScreenVtbl                 DAT_overlay_12__0213d404
#define g_CityFacA_HubSubBgPath                  DAT_overlay_12__0213d418
#define g_CityFacA_HubMainBgPath                 DAT_overlay_12__0213d430
#define g_CityFacA_HubIconAsset0                 DAT_overlay_12__0213d450
#define g_CityFacA_HubIconAsset1                 DAT_overlay_12__0213d470
#define g_CityFacA_HubIconAsset2                 DAT_overlay_12__0213d484
#define g_CityFacA_HubIconAsset3                 DAT_overlay_12__0213d49c
#define g_CityFacA_GuildSceneVtbl                DAT_overlay_12__0213d4b8
#define g_CityFacA_GuildMsgBankPath              DAT_overlay_12__0213d4f4
#define g_CityFacA_NpcMenuTitleStr               DAT_overlay_12__0213d51c
#define g_CityFacA_NpcRosterFmtStr               DAT_overlay_12__0213d528
#define g_CityFacA_TouchFacVtbl                  DAT_overlay_12__0213d53c
#define g_CityFacA_SoftKbdRectGuard              DAT_overlay_12__0213d56c
#define g_CityFacA_SoftKbdRectTable              DAT_overlay_12__0213d570
#define g_CityFacA_SoftKbdCursorGuard            DAT_overlay_12__0213d588
#define g_CityFacA_SoftKbdEmptyStr               DAT_overlay_12__0213d59c
#define g_CityFacA_SoftKbdModeTbl                DAT_overlay_12__0213d5a0
#define g_CityFacA_SoftKbdCursorVtbl             DAT_overlay_12__0213d5d4
#define g_CityFacA_Md5Vtbl                       DAT_overlay_12__0213dc1c
#define g_CityFacA_Md5PadBytes                   DAT_overlay_12__0213dc24
#define g_CityFacA_PassScreenVtbl                DAT_overlay_12__0213dc6c
#define g_CityFacA_VoucherFmtStrings             DAT_overlay_12__0213dc88
#define g_CityFacA_PassMsgBankId                 DAT_overlay_12__0213dca0
#define g_CityFacA_PassAssetSlotIds              DAT_overlay_12__0213dca4
#define g_CityFacA_PassUiVtbl                    DAT_overlay_12__0213dcb4
#define g_CityFacA_PassSpriteAsset               DAT_overlay_12__0213dcbc
#define g_CityFacA_PassResHolderVtbl             DAT_overlay_12__0213dd08
#define g_CityFacA_PassSubBgPath                 DAT_overlay_12__0213dd18
#define g_CityFacA_PassMainBgPath                DAT_overlay_12__0213dd50
#define g_CityFacA_DialogBoxVtbl                 DAT_overlay_12__0213dd78
#define g_CityFacA_CustomShopScrVtbl             DAT_overlay_12__0213ddbc
#define g_CityFacA_MesetaIconCoords              DAT_overlay_12__0213ddd8
#define g_CityFacA_StatusPanelCoords             DAT_overlay_12__0213dde8
#define g_CityFacA_ElemSynthVtbl                 DAT_overlay_12__0213ddf8
#define g_CityFacA_ElemSynthFmtStr               DAT_overlay_12__0213de04
#define g_CityFacA_ElemSynthCostFmt              DAT_overlay_12__0213de08
#define g_CityFacA_FortifyVtbl                   DAT_overlay_12__0213de14
#define g_CityFacA_FortifyPctFmt0                DAT_overlay_12__0213de20
#define g_CityFacA_FortifyPctFmt1                DAT_overlay_12__0213de24
#define g_CityFacA_FortifyCostFmt                DAT_overlay_12__0213de28
#define g_CityFacA_CustomShopResVtbl             DAT_overlay_12__0213dea0
#define g_CityFacA_VoucherOutBuf                 DAT_overlay_12__0213ec60
#define g_CityFacA_QuestListInstance             DAT_overlay_12__0213ec84
#define g_CityFacA_HubQuestCacheFlag             DAT_overlay_12__0213ec94
#define g_CityFacA_GuildSceneInstance            DAT_overlay_12__0213ec98
#define g_CityFacA_NpcPartyState                 DAT_overlay_12__0213ec9c
#define g_CityFacA_NpcSelectedIds                DAT_overlay_12__0213eca8
#define g_CityFacA_NpcCandidateTable             DAT_overlay_12__0213ecb4
#define g_CityFacA_SoftKbdSingleton              DAT_overlay_12__0213ecdc
#define g_CityFacA_SoftKbdRectStorage            DAT_overlay_12__0213ece8
#define g_CityFacA_SoftKbdCursorInst             DAT_overlay_12__0213ecf4
#define g_CityFacA_PassScreenInstance            DAT_overlay_12__0213ed00
#define g_CityFacA_PassRewardNameBuf             DAT_overlay_12__0213ed04
#define g_CityFacA_CustomShopScrInst             DAT_overlay_12__0213ed20
#define g_CityFacA_ElemSynthInstance             DAT_overlay_12__0213ed24
#define g_CityFacA_ElemSynthCostBuf              DAT_overlay_12__0213ed28
#define g_CityFacA_ElemSynthWepNameBuf           DAT_overlay_12__0213ed34
#define g_CityFacA_ElemSynthMatNameBuf           DAT_overlay_12__0213ed50
#define g_CityFacA_ElemSynthConfirmBuf           DAT_overlay_12__0213ed6c
#define g_CityFacA_ElemSynthResultBuf            DAT_overlay_12__0213ee6c
#define g_CityFacA_FortifyInstance               DAT_overlay_12__0213ef6c
#define g_CityFacA_FortifyCostBuf                DAT_overlay_12__0213ef70
#define g_CityFacA_FortifyWepNameBuf             DAT_overlay_12__0213ef7c
#define g_CityFacA_FortifyResultBuf              DAT_overlay_12__0213ef98
#define g_CityFacA_FortifyConfirmBuf             DAT_overlay_12__0213f098
#define g_CityFacA_HubPanelSlot0                 DAT_overlay_12__0213f2c0
#define g_CityFacA_HubPanelSlot1                 DAT_overlay_12__0213f2cc
#define g_CityFacA_CustomShopDispObj             DAT_overlay_12__0213f2dc
#define g_CityFacA_SharedFacilityCtx             DAT_overlay_12__0213f2fc
#define g_CityFacA_BankExitPending               DAT_overlay_12__0213f324

/* ---- CityFacA data structures ---- */
typedef union {
    unsigned int u;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } b;
} CityFacA_Word_0211E640;
typedef struct {
    void *vtbl;
    unsigned int p[18];
    unsigned int s[4][256];
} CityFacA_Blowfish_0211E640;
typedef union {
    unsigned int u;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } b;
} CityFacA_Word_0211EA40;
typedef struct {
    const unsigned int *words;
    unsigned int index;
} CityFacA_View_0211ECE8;
typedef struct { const unsigned int *words; unsigned int index; } CityFacA_View_0211EE00;
typedef struct {int a[8];} CityFacA_T_0211EED0;
typedef struct { short glyph, a, b, pad; int x, y; } CityFacA_Draw_0211EF10;
typedef struct { const char *rows; int count; } CityFacA_Table_0211EF10;
typedef struct {
    unsigned char pad00[0x18];
    int idx;
    unsigned char pad1c[0x2a0];
    int items[16];
} CityFacA_Menu_0211EF10;
typedef struct {
    unsigned char pad0[0x118];
    int active;
    unsigned char pad1[4];
} CityFacA_Slot_0211F2E0;
typedef struct {
    int field_0, field_1, field_2, field_3, field_4, field_5, field_6, field_7;
    int field_8, field_9, field_10, field_11, mode;
    unsigned char pad[712 - 13 * 4];
    CityFacA_Slot_0211F2E0 slots[8];
    int child;
    int pad2[6];
    int saved_sel;
} CityFacA_Menu_0211F2E0;
enum { CityFacA_E0_0211F434 = 0, CityFacA_E1_0211F434 = 1, CityFacA_E_BIG_0211F434 = 0x10000 };
typedef struct { int x, y; } CityFacA_Point_0211F434;
typedef struct { int a[7]; } CityFacA_Labels_0211F434;
typedef struct{int x,y;}CityFacA_Pair_0211F7FC;
typedef struct{int x,y;} CityFacA_Pair_0211F8F0;
typedef struct{int v[7];} CityFacA_Seven_0211F8F0;
typedef struct{int v[3];} CityFacA_Three_0211F8F0;
typedef struct { int x, y; } CityFacA_Pair_0211F9F8;
typedef struct { int v[7]; } CityFacA_Seven_0211F9F8;
typedef struct { int v[3]; } CityFacA_Three_0211F9F8;
typedef struct {
    char pad0[0x10];
    char text[0x110];
} CityFacA_Item_0211F9F8;
typedef struct {
    int field_0;
    int field_4;
    int field_8;
    int fc;
    int field_10;
    int field_14;
    char pad18[0x2a4];
    int map[3];
    CityFacA_Item_0211F9F8 items[8];
} CityFacA_Self_0211F9F8;
enum { CityFacA_E0_0211FBB4 = 0, CityFacA_E1_0211FBB4 = 1 };
typedef struct { unsigned short glyph, a, z, pad; unsigned int x, y; } CityFacA_Draw_0211FDAC;
typedef struct { unsigned int field_0, field_4, field_8; } CityFacA_Entry_0211FDAC;
typedef struct {
    unsigned char pad0[0x10];
    int field_10, field_14, field_18;
    unsigned char pad1c[0x18];
    CityFacA_Entry_0211FDAC entries[0x36];
    unsigned int keys[0x244];
    int total, limit, pad_bd4, start_idx, dirty;
} CityFacA_Self_0211FDAC;
typedef struct {
    unsigned x, y;
} CityFacA_Point_0211FFAC;
typedef struct {
    CityFacA_Point_0211FFAC points[2];
} CityFacA_Positions_0211FFAC;
typedef struct {
    unsigned short glyph, a, z, pad;
    CityFacA_Point_0211FFAC pos;
} CityFacA_Draw_0211FFAC;
typedef struct{unsigned short a,b,c,pad;int x,y;}CityFacA_Draw_0212007C;
typedef struct{int x,y;} CityFacA_Coord_02120118;
typedef struct{unsigned short a,b,c,pad;CityFacA_Coord_02120118 pos;} CityFacA_D_02120118;
typedef struct {
    unsigned int a;
    unsigned int b;
    unsigned int c;
} CityFacA_Entry3_02120310;
typedef struct {
    unsigned int a;
    unsigned int c;
} CityFacA_Entry2_02120310;
typedef struct {
    unsigned char pad0[0x34];
    CityFacA_Entry3_02120310 arr1[32];
    int count1;
    CityFacA_Entry2_02120310 arr2[32];
    int count2;
} CityFacA_State_02120310;
typedef struct {
    const char *rows;
    int count;
} CityFacA_List_02120364;
typedef struct {
    CityFacA_List_02120364 lists[3];
} CityFacA_Owner_02120364;
struct CityFacA_S_021204E4 {
    int pad[9];
    unsigned int bits[8];
};
typedef struct CityFacA_S_021204E4 CityFacA_S_021204E4;
struct CityFacA_Tbl3_02120600 { int a[3]; };
typedef struct CityFacA_Tbl3_02120600 CityFacA_Tbl3_02120600;
typedef struct { unsigned int w[72]; } CityFacA_Elem_021206B4;
typedef void *(*CityFacA_Lifecycle_0212079C)(void *);
typedef struct { unsigned words[8]; } CityFacA_Config_02120E60;
struct CityFacA_S_ov12_21058_02121058 { int pad[6]; int idx; int pad2[4]; int disabled[1]; };
typedef struct CityFacA_S_ov12_21058_02121058 CityFacA_S_ov12_21058_02121058;
enum { CityFacA_E0_0212139C = 0, CityFacA_E1_0212139C = 1 };
struct CityFacA_D_1458_02121458 {
    unsigned short a;
    unsigned short b;
    unsigned short c;
    unsigned short pad;
    int x;
    int y;
};
typedef struct CityFacA_D_1458_02121458 CityFacA_D_1458_02121458;
struct CityFacA_S_1458_02121458 {
    int field_00[6];
    int sel;        
    int res1;       
    int res2;       
    int pad[2];     
    int disabled[4];
    int pad2[2];    
    int enabled;    
};
typedef struct CityFacA_S_1458_02121458 CityFacA_S_1458_02121458;
typedef struct CityFacA_Object_02121508 CityFacA_Object_02121508;
typedef struct CityFacA_VTable_02121508{void *unused[2];void (*close)(CityFacA_Object_02121508 *);} CityFacA_VTable_02121508;
struct CityFacA_Object_02121508{CityFacA_VTable_02121508 *vtable;};
struct CityFacA_BigObj_021216A8 {
    unsigned int field_0;
    unsigned int flags;
    unsigned char pad1[0x40];
    unsigned char view1[0x48];
    unsigned char pad2[0xba4];
    unsigned char view2[0x5c];
    int arg;
};
typedef struct CityFacA_BigObj_021216A8 CityFacA_BigObj_021216A8;
enum { CityFacA_E0_02121860 = 0, CityFacA_E1_02121860 = 1 };
struct CityFacA_Obj_02121E14 {
    unsigned char pad1[0x60];
    int count;
    unsigned char pad2[0x2a0];
    int arr[16];
};
typedef struct CityFacA_Obj_02121E14 CityFacA_Obj_02121E14;
typedef struct {short a,b;int c,x,y;} CityFacA_Draw_021220E8;
typedef struct {unsigned short glyph,b,c,pad; unsigned x,y;} CityFacA_Draw_021221B8;
struct CityFacA_State_2250_02122250 {
    int min_cnt;
    int total;
    int count;
};
typedef struct CityFacA_State_2250_02122250 CityFacA_State_2250_02122250;
struct CityFacA_Entry_2250_02122250 {
    int key;
    int avail;
};
typedef struct CityFacA_Entry_2250_02122250 CityFacA_Entry_2250_02122250;
struct CityFacA_Self_2250_02122250 {
    int field_0;
    signed char sel;
    unsigned char pad[7];
    int dirty;
};
typedef struct CityFacA_Self_2250_02122250 CityFacA_Self_2250_02122250;
struct CityFacA_State_22e4_021222E4 {
    int min_cnt;
    int total;
    int count;
};
typedef struct CityFacA_State_22e4_021222E4 CityFacA_State_22e4_021222E4;
struct CityFacA_Entry_22e4_021222E4 {
    int key;
    int avail;
};
typedef struct CityFacA_Entry_22e4_021222E4 CityFacA_Entry_22e4_021222E4;
struct CityFacA_Self_22e4_021222E4 {
    int field_0;
    signed char sel;
    unsigned char pad[7];
    int dirty;
};
typedef struct CityFacA_Self_22e4_021222E4 CityFacA_Self_22e4_021222E4;
typedef struct {
    int id;
    int enabled;
} CityFacA_Entry_0213ecb4_0212236C;
typedef struct {
    int a;
    signed char idx;
} CityFacA_S_021224CC;
typedef struct {
    int x;
    int enabled;
} CityFacA_Slot_021224CC;
typedef struct {
    int lo, hi;
    signed char disabled[2], ids[3], pad[3];
} CityFacA_Rule_021225B0;
typedef struct {
    int id, enabled;
} CityFacA_Entry_021225B0;
struct CityFacA_Pair_0212293C {
    unsigned int a;
    unsigned int b;
};
typedef struct CityFacA_Pair_0212293C CityFacA_Pair_0212293C;
typedef struct {
    unsigned *p[6];
} CityFacA_TableSet_02122C8C;
typedef struct {
    void *maps[6];
    void *subs[6][4];
} CityFacA_Obj_02122C8C;
struct CityFacA_T_02122E78 { unsigned short *data; int width, height; };
typedef struct CityFacA_T_02122E78 CityFacA_T_02122E78;
typedef struct { unsigned short *data; int w; int h; } CityFacA_Grid_02122EF8;
struct CityFacA_T_02122F60 { unsigned short *data; int count; };
typedef struct CityFacA_T_02122F60 CityFacA_T_02122F60;
enum CityFacA_Flag_021231E4 { F0 = 0, F1 = 1 };
enum { CityFacA_E0_021233EC = 0, CityFacA_E1_021233EC = 1 };
typedef struct {unsigned int field[6];} CityFacA_Record_021234dc_021234DC;
typedef struct {
    int pad0;
    void *arr[4];
    int cur;
} CityFacA_Page_0212350C;
typedef struct {
    int pad0[3];
    CityFacA_Page_0212350C pages[2];
    unsigned char pad1[0x58];
    int flag94;
    int page_idx;
} CityFacA_Kb_0212350C;
typedef struct {
    int pad0;
    int a;
    int b;
} CityFacA_Guard_0212350C;
struct CityFacA_Entry_0212385c_0212385C {
    int pad[5];
    int toggle;
};
typedef struct CityFacA_Entry_0212385c_0212385C CityFacA_Entry_0212385c_0212385C;
struct CityFacA_Self_0212385c_0212385C {
    int mode;
    int pad0[2];
    struct CityFacA_Entry_0212385c_0212385C entries[5];
    int pad1[3];
    int max_len;
    int pad2;
    int cur;
    int pad3;
    unsigned short ch;
    short cursor;
    int result;
};
typedef struct CityFacA_Self_0212385c_0212385C CityFacA_Self_0212385c_0212385C;
typedef int CityFacA_ov_s32_02123B5C;
typedef int CityFacA_ov_s32_02123B6C;
struct CityFacA_S_10_02123DF4 {
    unsigned int type;
    unsigned char pad[0x84];
    unsigned short *wstr;
    signed char *nstr;
    int count;
};
typedef struct CityFacA_S_10_02123DF4 CityFacA_S_10_02123DF4;
typedef struct {
    unsigned w[8];
} CityFacA_Config_02123E80;
typedef struct {
    unsigned char pad0[0xac];
    unsigned char *ctx;
    unsigned char obj[0x3c];
    int slots[4];
} CityFacA_State_02123FEC;
typedef struct {unsigned short glyph,b,z,pad;unsigned x,y;} CityFacA_Draw_0212405C;
struct CityFacA_MD5Ctx_02124CF0 {
    unsigned int pad;
    unsigned int count_lo;
    unsigned int count_hi;
    unsigned int state[4];
    unsigned char buf[64];
};
typedef struct CityFacA_MD5Ctx_02124CF0 CityFacA_MD5Ctx_02124CF0;
typedef struct {
    unsigned int unk0;
    unsigned int count[2];
    unsigned int state[4];
    unsigned char buf[64];
} CityFacA_MD5Ctx_02124D7C;
typedef struct CityFacA_Object_02124EC0 CityFacA_Object_02124EC0;
typedef struct CityFacA_VTable_02124EC0 {void *reserved;CityFacA_Object_02124EC0 *(*destroy)(CityFacA_Object_02124EC0 *);} CityFacA_VTable_02124EC0;
struct CityFacA_Object_02124EC0 {CityFacA_VTable_02124EC0 *vtable;};
typedef struct CityFacA_Object_02124EF0 CityFacA_Object_02124EF0;
typedef struct CityFacA_VTable_02124EF0 {void *reserved;CityFacA_Object_02124EF0 *(*destroy)(CityFacA_Object_02124EF0 *);} CityFacA_VTable_02124EF0;
struct CityFacA_Object_02124EF0 {CityFacA_VTable_02124EF0 *vtable;};
typedef struct CityFacA_Object_02124F18 CityFacA_Object_02124F18;
typedef struct CityFacA_VTable_02124F18 {void *reserved;CityFacA_Object_02124F18 *(*destroy)(CityFacA_Object_02124F18 *);} CityFacA_VTable_02124F18;
struct CityFacA_Object_02124F18 {CityFacA_VTable_02124F18 *vtable;};
typedef void *(*CityFacA_Lifecycle_02124F7C)(void *);
struct CityFacA_Desc_02125040 { unsigned w[8]; };
typedef struct CityFacA_Desc_02125040 CityFacA_Desc_02125040;
struct CityFacA_S_ov12_25708_02125708 { unsigned int pad[2]; unsigned int a[2]; };
typedef struct CityFacA_S_ov12_25708_02125708 CityFacA_S_ov12_25708_02125708;
typedef struct CityFacA_Object_02125750 CityFacA_Object_02125750;
typedef struct CityFacA_VTable_02125750 {void *reserved;CityFacA_Object_02125750 *(*destroy)(CityFacA_Object_02125750 *);} CityFacA_VTable_02125750;
struct CityFacA_Object_02125750 {CityFacA_VTable_02125750 *vtable;};
typedef struct{unsigned short a,b,c,pad;int x,y;} CityFacA_R_02125788;
typedef struct { int v[21]; } CityFacA_Enabled_021257F8;
struct CityFacA_Rec_02125884 {
    unsigned char pad[0xb74];
    unsigned int mask;
};
typedef struct CityFacA_Rec_02125884 CityFacA_Rec_02125884;
struct CityFacA_Rec_021258B4 {
    unsigned char pad[0xb74];
    unsigned int mask;
};
typedef struct CityFacA_Rec_021258B4 CityFacA_Rec_021258B4;
typedef struct {int w[4];} CityFacA_Item_0212590C;
struct CityFacA_Packet_021259D0 {
    unsigned word0;
    unsigned field_0 : 7;
    unsigned field_1 : 1;
    unsigned field_2 : 3;
    unsigned field_3 : 3;
    unsigned field_4 : 2;
    unsigned field_5 : 3;
    unsigned field_6 : 3;
    unsigned field_7 : 3;
    unsigned field_8 : 3;
    unsigned field_9 : 4;
    unsigned word2;
    unsigned char name[12];
    unsigned char mac[4];
    unsigned word7;
};
typedef struct CityFacA_Packet_021259D0 CityFacA_Packet_021259D0;
typedef union{unsigned short h[8];unsigned words[4];}CityFacA_Records_02125CE4;
typedef struct {
    int a0;
    unsigned short h2;
    unsigned short h3;
    int a2;
    unsigned short h6;
    unsigned short h7;
} CityFacA_Records_5d80_02125D80;
struct CityFacA_Self_5d80_02125D80 {
    void *vtbl;
    int pad0[15];
    int field_40;
    int arr[4];
    int field_54;
    int field_58;
    void *resource;
    int field_60;
    unsigned char buf[256];
    int handle;
    unsigned short a;
    unsigned short b;
};
typedef struct CityFacA_Self_5d80_02125D80 CityFacA_Self_5d80_02125D80;
typedef struct CityFacA_Resource_02125E8C CityFacA_Resource_02125E8C;
typedef struct CityFacA_Table_02125E8C{void *unused[2];void *(*surface)(CityFacA_Resource_02125E8C *);} CityFacA_Table_02125E8C;
struct CityFacA_Resource_02125E8C{CityFacA_Table_02125E8C *table;};
typedef struct CityFacA_Resource_02125EC0 CityFacA_Resource_02125EC0;
typedef struct CityFacA_Table_02125EC0{void *unused[2];void *(*surface)(CityFacA_Resource_02125EC0 *);} CityFacA_Table_02125EC0;
struct CityFacA_Resource_02125EC0{CityFacA_Table_02125EC0 *table;};
struct CityFacA_List_02125F28 {
    unsigned char pad[0x40];
    int count;
    unsigned int items[4];
    unsigned int pad2;
    unsigned int state;
    unsigned int pad3;
    unsigned int flags;
};
typedef struct CityFacA_List_02125F28 CityFacA_List_02125F28;
struct CityFacA_Draw_0212601C {
    unsigned short a, b, c, pad;
    int x, y;
};
typedef struct CityFacA_Draw_0212601C CityFacA_Draw_0212601C;
typedef struct CityFacA_Resource_021260B4 CityFacA_Resource_021260B4;
typedef struct CityFacA_Table_021260B4 {
    void *unused[2];
    void *(*surface)(CityFacA_Resource_021260B4 *);
    char *(*text)(CityFacA_Resource_021260B4 *, int);
} CityFacA_Table_021260B4;
struct CityFacA_Resource_021260B4 { CityFacA_Table_021260B4 *table; };
typedef struct CityFacA_Object_0212623C CityFacA_Object_0212623C;
typedef struct CityFacA_VTable_0212623C {void *reserved;CityFacA_Object_0212623C *(*destroy)(CityFacA_Object_0212623C *);} CityFacA_VTable_0212623C;
struct CityFacA_Object_0212623C {CityFacA_VTable_0212623C *vtable;};
typedef struct CityFacA_Object_0212626C CityFacA_Object_0212626C;
typedef struct CityFacA_VTable_0212626C {void *reserved;CityFacA_Object_0212626C *(*destroy)(CityFacA_Object_0212626C *);} CityFacA_VTable_0212626C;
struct CityFacA_Object_0212626C {CityFacA_VTable_0212626C *vtable;};
typedef struct CityFacA_Object_02126294 CityFacA_Object_02126294;
typedef struct CityFacA_VTable_02126294 {void *reserved;CityFacA_Object_02126294 *(*destroy)(CityFacA_Object_02126294 *);} CityFacA_VTable_02126294;
struct CityFacA_Object_02126294 {CityFacA_VTable_02126294 *vtable;};
typedef struct CityFacA_Resource_02126340 CityFacA_Resource_02126340;
typedef struct CityFacA_Table_02126340{void *unused[2];void *(*surface)(CityFacA_Resource_02126340 *);char *(*text)(CityFacA_Resource_02126340 *,int);} CityFacA_Table_02126340;
struct CityFacA_Resource_02126340{CityFacA_Table_02126340 *table;};
typedef struct CityFacA_Config_02126340 {unsigned words[7];} CityFacA_Config_02126340;
typedef struct CityFacA_Object_021263E8 CityFacA_Object_021263E8;
typedef struct CityFacA_VTable_021263E8 {void *reserved;CityFacA_Object_021263E8 *(*destroy)(CityFacA_Object_021263E8 *);} CityFacA_VTable_021263E8;
struct CityFacA_Object_021263E8 {CityFacA_VTable_021263E8 *vtable;};
typedef struct CityFacA_Object_02126424 CityFacA_Object_02126424;
typedef struct CityFacA_VTable_02126424 {void *reserved;CityFacA_Object_02126424 *(*destroy)(CityFacA_Object_02126424 *);} CityFacA_VTable_02126424;
struct CityFacA_Object_02126424 {CityFacA_VTable_02126424 *vtable;};
typedef struct CityFacA_Object_02126898 CityFacA_Object_02126898;
typedef struct CityFacA_VTable_02126898 {void *reserved;CityFacA_Object_02126898 *(*destroy)(CityFacA_Object_02126898 *);} CityFacA_VTable_02126898;
struct CityFacA_Object_02126898 {CityFacA_VTable_02126898 *vtable;};
typedef struct CityFacA_Resource_021268FC CityFacA_Resource_021268FC;
typedef struct CityFacA_Table_021268FC {void *unused[2];void *(*surface)(CityFacA_Resource_021268FC *);char *(*text)(CityFacA_Resource_021268FC *,int);} CityFacA_Table_021268FC;
struct CityFacA_Resource_021268FC {CityFacA_Table_021268FC *table;};
typedef struct CityFacA_Config_021268FC {unsigned words[6];} CityFacA_Config_021268FC;
typedef struct CityFacA_Key_021268FC {unsigned char b[4];} CityFacA_Key_021268FC;
typedef struct CityFacA_Resource_02126A14 CityFacA_Resource_02126A14;
typedef struct CityFacA_Table_02126A14 {
    void *unused[2];
    void *(*surface)(CityFacA_Resource_02126A14 *);
    char *(*text)(CityFacA_Resource_02126A14 *, int);
} CityFacA_Table_02126A14;
struct CityFacA_Resource_02126A14 { CityFacA_Table_02126A14 *table; };
typedef struct CityFacA_Config_02126A14 { unsigned words[6]; } CityFacA_Config_02126A14;
typedef struct CityFacA_Resource_02126AD0 CityFacA_Resource_02126AD0;
typedef struct CityFacA_Table_02126AD0 { void *unused[3]; char *(*text)(CityFacA_Resource_02126AD0 *, int); } CityFacA_Table_02126AD0;
struct CityFacA_Resource_02126AD0 { CityFacA_Table_02126AD0 *table; };
typedef struct CityFacA_Resource_02126B20 CityFacA_Resource_02126B20;
typedef struct CityFacA_Table_02126B20 { void *unused[3]; char *(*text)(CityFacA_Resource_02126B20 *, int); } CityFacA_Table_02126B20;
struct CityFacA_Resource_02126B20 { CityFacA_Table_02126B20 *table; };
typedef struct {unsigned short a,b,c,pad;int x,y;} CityFacA_Draw_02126C08;
typedef struct { unsigned char b[4]; } CityFacA_B4_02126CFC;
typedef unsigned long long CityFacA_U64_02126EC4;
typedef struct CityFacA_Resource_02126FD8 CityFacA_Resource_02126FD8;
typedef struct CityFacA_Table_02126FD8{void *unused[2];void *(*surface)(CityFacA_Resource_02126FD8 *);char *(*text)(CityFacA_Resource_02126FD8 *,int);} CityFacA_Table_02126FD8;
struct CityFacA_Resource_02126FD8{CityFacA_Table_02126FD8 *table;};
typedef struct CityFacA_Config_02126FD8 {unsigned words[7];} CityFacA_Config_02126FD8;
typedef struct CityFacA_Object_02127094 CityFacA_Object_02127094;
typedef struct CityFacA_VTable_02127094 {void *reserved;CityFacA_Object_02127094 *(*destroy)(CityFacA_Object_02127094 *);} CityFacA_VTable_02127094;
struct CityFacA_Object_02127094 {CityFacA_VTable_02127094 *vtable;};
typedef struct CityFacA_Object_021270D0 CityFacA_Object_021270D0;
typedef struct CityFacA_VTable_021270D0 {void *reserved;CityFacA_Object_021270D0 *(*destroy)(CityFacA_Object_021270D0 *);} CityFacA_VTable_021270D0;
struct CityFacA_Object_021270D0 {CityFacA_VTable_021270D0 *vtable;};
typedef struct CityFacA_Object_02127468 CityFacA_Object_02127468;
typedef struct CityFacA_VTable_02127468 {void *reserved;CityFacA_Object_02127468 *(*destroy)(CityFacA_Object_02127468 *);} CityFacA_VTable_02127468;
struct CityFacA_Object_02127468 {CityFacA_VTable_02127468 *vtable;};
typedef struct CityFacA_Resource_021274B8 CityFacA_Resource_021274B8;
typedef struct CityFacA_Table_021274B8 {
    void *unused[2];
    void *(*surface)(CityFacA_Resource_021274B8 *);
    char *(*text)(CityFacA_Resource_021274B8 *, int);
} CityFacA_Table_021274B8;
struct CityFacA_Resource_021274B8 { CityFacA_Table_021274B8 *table; };
typedef struct CityFacA_Config_021274B8 { unsigned words[6]; } CityFacA_Config_021274B8;
typedef struct CityFacA_Key_021274B8 { unsigned char b[4]; } CityFacA_Key_021274B8;
typedef struct CityFacA_Resource_021275FC CityFacA_Resource_021275FC;
typedef struct CityFacA_Table_021275FC{void *unused[3];char *(*text)(CityFacA_Resource_021275FC *,int);} CityFacA_Table_021275FC;
struct CityFacA_Resource_021275FC{CityFacA_Table_021275FC *table;};
typedef struct CityFacA_Resource_0212767C CityFacA_Resource_0212767C;
typedef struct CityFacA_Table_0212767C { void *unused[3]; char *(*text)(CityFacA_Resource_0212767C *, int); } CityFacA_Table_0212767C;
struct CityFacA_Resource_0212767C { CityFacA_Table_0212767C *table; };
typedef struct CityFacA_Resource_021276CC CityFacA_Resource_021276CC;
typedef struct CityFacA_Table_021276CC {
    void *unused[3];
    char *(*text)(CityFacA_Resource_021276CC *, int);
} CityFacA_Table_021276CC;
struct CityFacA_Resource_021276CC {
    CityFacA_Table_021276CC *table;
};
typedef struct {unsigned short a,b,c,pad;int x,y;} CityFacA_Draw_02127748;
typedef struct { unsigned char b[4]; } CityFacA_B4_021277F4;
typedef void *(*CityFacA_Lifecycle_0212796C)(void *);
typedef struct CityFacA_Text_021279A8 CityFacA_Text_021279A8;
typedef struct CityFacA_Table_021279A8{void *unused;void *(*destroy)(CityFacA_Text_021279A8 *);} CityFacA_Table_021279A8;
struct CityFacA_Text_021279A8{CityFacA_Table_021279A8 *table;};

/* ---- Function extern prototypes ---- */
#ifdef OV012A_ARM_MSL_ABORT
#pragma thumb off
#endif
extern void MSL_Abort(void);
#ifdef OV012A_ARM_MSL_ABORT
#pragma thumb on
#endif
#ifdef OV012A_ARM_CRT_MEMCPY
#pragma thumb off
#endif
#if defined(OV012A_V_CRT_MEMCPY_1)
extern void crt_memcpy(void *, const void *, unsigned int);
#elif defined(OV012A_V_CRT_MEMCPY_2)
extern void crt_memcpy(void *, const void *, unsigned);
#else
extern void *crt_memcpy(void *, const void *, unsigned);
#endif
#ifdef OV012A_ARM_CRT_MEMCPY
#pragma thumb on
#endif
#ifdef OV012A_ARM_MEM_FILLZEROBYTES
#pragma thumb off
#endif
#if defined(OV012A_V_MEM_FILLZEROBYTES_1)
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
#elif defined(OV012A_V_MEM_FILLZEROBYTES_2)
extern void Mem_FillZeroBytes(void *, int, unsigned int);
#elif defined(OV012A_V_MEM_FILLZEROBYTES_3)
extern void Mem_FillZeroBytes(void *, int, unsigned);
#else
extern void *Mem_FillZeroBytes(void *, int, unsigned);
#endif
#ifdef OV012A_ARM_MEM_FILLZEROBYTES
#pragma thumb on
#endif
#pragma thumb off
extern int CRT_MemCmp(const void *, const void *, unsigned);
#pragma thumb on
#ifdef OV012A_ARM_MSL_FPRINTF
#pragma thumb off
#endif
extern int MSL_FPrintF(const char *, ...);
#ifdef OV012A_ARM_MSL_FPRINTF
#pragma thumb on
#endif
#pragma thumb off
extern unsigned G10_StrLen(const char *);
#pragma thumb on
#pragma thumb off
extern long long FixedMath_Div(int, int);
#pragma thumb on
#ifdef OV012A_ARM_CRT_CONSTRUCT_ARRAY
#pragma thumb off
#endif
#if defined(OV012A_V_CRT_CONSTRUCT_ARRAY_1)
extern void crt_construct_array(void *, int, int, CityFacA_Lifecycle_02124F7C, CityFacA_Lifecycle_02124F7C);
#elif defined(OV012A_V_CRT_CONSTRUCT_ARRAY_2)
extern void crt_construct_array(void *, int, int, CityFacA_Lifecycle_0212796C, CityFacA_Lifecycle_0212796C);
#elif defined(OV012A_V_CRT_CONSTRUCT_ARRAY_3)
extern void crt_construct_array(void *, unsigned int, unsigned int, void (*)(void *), void (*)(void *));
#else
extern void crt_construct_array(void *, int, int, CityFacA_Lifecycle_0212079C, CityFacA_Lifecycle_0212079C);
#endif
#ifdef OV012A_ARM_CRT_CONSTRUCT_ARRAY
#pragma thumb on
#endif
#if defined(OV012A_V_CRT_DESTROY_ARRAY_1)
extern void crt_destroy_array(void *, unsigned int, unsigned int, void *);
#elif defined(OV012A_V_CRT_DESTROY_ARRAY_2)
extern void crt_destroy_array(void *, unsigned, unsigned, void (*)(void *));
#else
extern void crt_destroy_array(void *, unsigned, unsigned, void *(*)(void *));
#endif
#pragma thumb off
#if defined(OV012A_V_CRT_REGISTER_ATEXIT_1)
extern void crt_register_atexit(void *, void (*)(void *, int), void *);
#else
extern void crt_register_atexit(void *, void (*)(void *), void *);
#endif
#pragma thumb on
#ifdef OV012A_ARM_FBMEM_ZEROBYTES
#pragma thumb off
#endif
#if defined(OV012A_V_FBMEM_ZEROBYTES_1)
extern void FbMem_ZeroBytes(void *, unsigned);
#else
extern void FbMem_ZeroBytes(void *, unsigned int);
#endif
#ifdef OV012A_ARM_FBMEM_ZEROBYTES
#pragma thumb on
#endif
extern int *GameStateManager_GetInstance(void);
extern int GameStateManager_RequestTransition(void *, int, int);
#ifdef OV012A_ARM_NNS_G2DPUSHMTX
#pragma thumb off
#endif
extern void NNS_G2dPushMtx(void);
#ifdef OV012A_ARM_NNS_G2DPUSHMTX
#pragma thumb on
#endif
#ifdef OV012A_ARM_NNS_G2DPOPMTX
#pragma thumb off
#endif
extern void NNS_G2dPopMtx(void);
#ifdef OV012A_ARM_NNS_G2DPOPMTX
#pragma thumb on
#endif
extern void *CombatAudio_GetMgr(void);
extern void *G9AreaEventMgr_GetActive(void *);
extern void *QuestManager_GetActiveTable(void *);
#if defined(OV012A_V_QUESTMANAGER_GETQUESTTEXT_1)
extern int QuestManager_GetQuestText(void *, int, int, int, int);
#elif defined(OV012A_V_QUESTMANAGER_GETQUESTTEXT_2)
extern void *QuestManager_GetQuestText(void *, unsigned int, unsigned int, unsigned int, unsigned int);
#elif defined(OV012A_V_QUESTMANAGER_GETQUESTTEXT_3)
extern void *QuestManager_GetQuestText(void *, unsigned, unsigned, unsigned, unsigned);
#else
extern const char *QuestManager_GetQuestText(void *, int, int, int, int);
#endif
#if defined(OV012A_V_G8FIELDMENU_OPENMODE_1)
extern int G8FieldMenu_OpenMode(void *, unsigned);
#elif defined(OV012A_V_G8FIELDMENU_OPENMODE_2)
extern int G8FieldMenu_OpenMode(void *, int);
#elif defined(OV012A_V_G8FIELDMENU_OPENMODE_3)
extern int G8FieldMenu_OpenMode(void *, unsigned int);
#else
extern void G8FieldMenu_OpenMode(void *, int);
#endif
extern void StageCmdQueue_EnqueueSyncRoom(void *, int, int, int, int);
#if defined(OV012A_V_EQUIPITEM_ISEMPTY_1)
extern int EquipItem_IsEmpty(const void *);
#else
extern int EquipItem_IsEmpty(void *);
#endif
extern int BattleItem_CanSpecialGrind(void *);
extern int WeaponItem_BoostElementPctV5(void *, int, int);
extern int BattleItem_CanSetElementLevel(void *);
extern int BattleItem_SetElementLevel(void *, int);
#pragma thumb off
extern void *G10_GxSubBg1ScrPtr(void);
#pragma thumb on
#pragma thumb off
extern void *G2_GetBG3ScrPtr(void);
#pragma thumb on
#pragma thumb off
#if defined(OV012A_V_G2_GETBG0CHARPTR_1)
extern void *G2_GetBG0CharPtr(void *);
#else
extern void *G2_GetBG0CharPtr(void);
#endif
#pragma thumb on
#pragma thumb off
extern void *G10_GxMainBg3CharPtr(void);
#pragma thumb on
#pragma thumb off
#if defined(OV012A_V_G2_GETBG0SCRPTR_1)
extern void *G2_GetBG0ScrPtr(void *);
#else
extern void *G2_GetBG0ScrPtr(void);
#endif
#pragma thumb on
#pragma thumb off
extern void AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
#pragma thumb on
#ifdef OV012A_ARM_AT1_MI_CPUFILLFAST
#pragma thumb off
#endif
#if defined(OV012A_V_AT1_MI_CPUFILLFAST_1)
extern void AT1_MI_CpuFillFast(int, void *, unsigned int);
#elif defined(OV012A_V_AT1_MI_CPUFILLFAST_2)
extern void AT1_MI_CpuFillFast(int, void *, int);
#elif defined(OV012A_V_AT1_MI_CPUFILLFAST_3)
extern void AT1_MI_CpuFillFast(unsigned, void *, unsigned);
#else
extern void AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#endif
#ifdef OV012A_ARM_AT1_MI_CPUFILLFAST
#pragma thumb on
#endif
#pragma thumb off
extern void AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
#pragma thumb on
#pragma thumb off
extern void OS_GetMacAddress(void *);
#pragma thumb on
#if defined(OV012A_V_VEC16_ZERO_1)
extern void vec16_zero(CityFacA_Draw_0211FDAC *);
#elif defined(OV012A_V_VEC16_ZERO_2)
extern void vec16_zero(CityFacA_Draw_0211FFAC *);
#elif defined(OV012A_V_VEC16_ZERO_3)
extern void vec16_zero(CityFacA_Draw_0212007C *);
#elif defined(OV012A_V_VEC16_ZERO_4)
extern void vec16_zero(CityFacA_Draw_021221B8 *);
#else
extern void vec16_zero(void *);
#endif
extern void *G8PopupFont_GetBank(void);
extern void QuestOverlay_EnsureLoaded(void *);
extern void QuestSpriteCache_ReleaseSlot0(void *);
extern int G9UiTexMgr_GetGaugeCtx(void *);
extern void QuestSpriteCache_EnsureBattle(void *);
extern void QuestSpriteCache_ReleaseSlot1(void *);
extern int G9UiTexMgr_GetIconCtx(void *);
extern int QuestSession_ValidateStart(void);
extern int QuestSession_CanAbort(void);
#if defined(OV012A_V_QUESTSAVE_GETMODESTATE_1)
extern char *QuestSave_GetModeState(void);
#else
extern int *QuestSave_GetModeState(void);
#endif
extern int PartyQuestFlags_TestBit(int, int);
#if defined(OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_1)
extern unsigned char *CombatItemDB_GetWeaponGrindRec(CityFacA_B4_021277F4 *);
#elif defined(OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_2)
extern unsigned char *CombatItemDB_GetWeaponGrindRec(void *);
#elif defined(OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_3)
extern unsigned short *CombatItemDB_GetWeaponGrindRec(void *);
#elif defined(OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_4)
extern void *CombatItemDB_GetWeaponGrindRec(void *);
#else
extern unsigned char *CombatItemDB_GetWeaponGrindRec(CityFacA_B4_02126CFC *);
#endif
#if defined(OV012A_V_ITEMSLOT_HASQUANTITY_1)
extern int ItemSlot_HasQuantity(const void *);
#else
extern int ItemSlot_HasQuantity(void *);
#endif
extern unsigned GameConfig_GetMode(void *);
extern int GameConfig_GetLinkState(void *);
extern int G8NetMode_CanRecruitNpc(void *);
#if defined(OV012A_V_G8NETMODE_ISMULTIPLAYER_1)
extern int G8NetMode_IsMultiplayer(const void *);
#else
extern int G8NetMode_IsMultiplayer(void *);
#endif
extern int GameConfig_IsLocalMulti(void *);
extern int GameConfig_IsWifiEnabled(void *);
extern int G8NetMode_IsHost(const void *);
extern char *G9PartySlot_GetState(int);
#if defined(OV012A_V_EQUIPBAG_GETINSTANCE_1)
extern void *EquipBag_GetInstance(void);
#elif defined(OV012A_V_EQUIPBAG_GETINSTANCE_2)
extern unsigned char *EquipBag_GetInstance(void);
#else
extern char *EquipBag_GetInstance(void);
#endif
extern void *SaveMgr_PrepareWrite(void *);
#if defined(OV012A_V_SAVEMGR_GETACTIVERECORD_1)
extern char *SaveMgr_GetActiveRecord(void *);
#elif defined(OV012A_V_SAVEMGR_GETACTIVERECORD_2)
extern void *SaveMgr_GetActiveRecord(void *);
#elif defined(OV012A_V_SAVEMGR_GETACTIVERECORD_3)
extern signed char *SaveMgr_GetActiveRecord(void *);
#else
extern int *SaveMgr_GetActiveRecord(void *);
#endif
extern int SaveSlot_CopySummaryRecord(void *, void *);
#if defined(OV012A_V_G8SAVEMGR_GETSTATS_1)
extern CityFacA_Rec_021258B4 *G8SaveMgr_GetStats(void *);
#elif defined(OV012A_V_G8SAVEMGR_GETSTATS_2)
extern signed char *G8SaveMgr_GetStats(void *);
#else
extern CityFacA_Rec_02125884 *G8SaveMgr_GetStats(void *);
#endif
extern int SaveMgr_StartSlotRead(void *);
extern int Gp3_SaveMgrIsBusy(void *);
#if defined(OV012A_V_G8MINIMAP_COPYBASEPOS_1)
extern void *G8Minimap_CopyBasePos(void *, const void *);
#elif defined(OV012A_V_G8MINIMAP_COPYBASEPOS_2)
extern void G8Minimap_CopyBasePos(CityFacA_Point_0211FFAC *, const CityFacA_Point_0211FFAC *);
#else
extern void G8Minimap_CopyBasePos(void *, const void *);
#endif
extern int Weapon_GetElementAdjust(void *, int);
#if defined(OV012A_V_MSGMGR_LOADBANK_1)
extern int MsgMgr_LoadBank(void *, const void *, int);
#else
extern int MsgMgr_LoadBank(void *, unsigned, unsigned);
#endif
extern void *ResourceTable_LookupEntry(void *, int, int, int);
extern void MsgMgr_UnloadBank(void *, int);
extern void *Gp2_MsgMgrGetInstance(void);
#if defined(OV012A_V_G10_ICONAPPLYDEFAULTS_1)
extern void G10_IconApplyDefaults(CityFacA_Draw_0211FDAC *);
#elif defined(OV012A_V_G10_ICONAPPLYDEFAULTS_2)
extern void G10_IconApplyDefaults(CityFacA_Draw_0211FFAC *);
#elif defined(OV012A_V_G10_ICONAPPLYDEFAULTS_3)
extern void G10_IconApplyDefaults(CityFacA_Draw_0212007C *);
#elif defined(OV012A_V_G10_ICONAPPLYDEFAULTS_4)
extern void G10_IconApplyDefaults(CityFacA_Draw_021221B8 *);
#else
extern void G10_IconApplyDefaults(void *);
#endif
extern void StageObjTarget_Dispatch(void);
extern const unsigned char *G8MissionRow_GetReward(const void *, int);
extern void *G10_AiMgrGetInstance(void);
extern void FieldChatMgr_SetTriggerBit(void *, int);
extern void FieldChatMgr_ResetMasks(void *);
extern int NpcPartyMgr_CollectPendingIds(void *, int *);
extern void ItemDesc_ApplyExtraMod(void *, int);
#if defined(OV012A_V_ITEMNAME_FORMATFULL_1)
extern int ItemName_FormatFull(void *, void *, int);
#else
extern int ItemName_FormatFull(void *, const void *, int);
#endif
#if defined(OV012A_V_PLAYRECORD_GETACTIVE_1)
extern void *PlayRecord_GetActive(void);
#else
extern char *PlayRecord_GetActive(void);
#endif
#if defined(OV012A_V_G2_SETVISIBLEPLANEMASK_1)
extern void G2_SetVisiblePlaneMask(unsigned int);
#else
extern void G2_SetVisiblePlaneMask(int);
#endif
#if defined(OV012A_V_G8ACTIONMGR_LOOKUPENTRY_1)
extern unsigned char *G8ActionMgr_LookupEntry(void *, int);
#else
extern void *G8ActionMgr_LookupEntry(void *, int);
#endif
#if defined(OV012A_V_ITEMBAG_GETSLOT_1)
extern unsigned int *ItemBag_GetSlot(void *, int);
#else
extern void *ItemBag_GetSlot(void *, int);
#endif
extern int ItemBag_HasItem(void *, const void *);
extern int G8Inventory_AddItem(void *, void *, int);
extern int ItemBag_TryEquipSlot(void *, int, int, int);
extern int Inventory_SetSlotCountV3(void *, int, int);
#if defined(OV012A_V_G8SOUNDSUBHANDLER_INIT_1)
extern void G8SoundSubHandler_Init(void *);
#else
extern void *G8SoundSubHandler_Init(void *);
#endif
extern void *SpriteMgr_AttachObject(void *);
#if defined(OV012A_V_UIV6_PROMPTSPRITESETVISIBLE_1)
extern void UiV6_PromptSpriteSetVisible(void *, unsigned);
#else
extern void UiV6_PromptSpriteSetVisible(void *, int);
#endif
#if defined(OV012A_V_PSZ_NEW_1)
extern void *psz_new(unsigned int);
#else
extern void *psz_new(unsigned);
#endif
#if defined(OV012A_V_PSZ_NEW_ARRAY_1)
extern void *psz_new_array(unsigned);
#else
extern void *psz_new_array(unsigned int);
#endif
extern void psz_delete(void *);
extern void psz_delete_buf(void *);
extern void *HeapSys_AllocSmall(unsigned);
extern void psz_free_secondary(void *);
#if defined(OV012A_V_PAD_ISREPEATPRESSED_1)
extern int Pad_IsRepeatPressed(unsigned);
#else
extern int Pad_IsRepeatPressed(int);
#endif
#if defined(OV012A_V_PAD_ISHELD_1)
extern int Pad_IsHeld(int);
#else
extern int Pad_IsHeld(unsigned);
#endif
extern int InputPad_TestHeldMask(int);
#if defined(OV012A_V_STAGEAUDIO_PLAYCUE_1)
extern void StageAudio_PlayCue(unsigned, unsigned, unsigned, unsigned, int);
#else
extern void StageAudio_PlayCue(int, int, int, int, int);
#endif
extern void *G2dResMgr_GetInstance(void);
extern void SpriteBank_PurgeKey(void *, int);
extern void Res2d_LoadIndexedPalette(void *, void *, int);
#if defined(OV012A_V_G10_GFXLOADSUBASSET_1)
extern int G10_GfxLoadSubAsset(void *, unsigned, const void *, unsigned);
#elif defined(OV012A_V_G10_GFXLOADSUBASSET_2)
extern int G10_GfxLoadSubAsset(void *, void *, void *, unsigned);
#else
extern int G10_GfxLoadSubAsset(void *, const void *, const void *, int);
#endif
#if defined(OV012A_V_G2DRESMGR_RELEASEHANDLE_1)
extern void G2dResMgr_ReleaseHandle(void *, int *);
#else
extern void G2dResMgr_ReleaseHandle(void *, void *);
#endif
extern void *G2dBgLayer_Ctor(void *);
#if defined(OV012A_V_UIV6_TOUCHMENUBASEDTOR_1)
extern void UiV6_TouchMenuBaseDtor(void *);
#elif defined(OV012A_V_UIV6_TOUCHMENUBASEDTOR_2)
extern void UiV6_TouchMenuBaseDtor(void);
#else
extern void *UiV6_TouchMenuBaseDtor(void *);
#endif
#if defined(OV012A_V_G2DBGLAYER_LOADSYNC_1)
extern void G2dBgLayer_LoadSync(void *, const void *, unsigned, unsigned, unsigned);
#else
extern void G2dBgLayer_LoadSync(void *, void *, int, int, int);
#endif
#if defined(OV012A_V_SCREENFADE_START_1)
extern void ScreenFade_Start(int, int, int);
#else
extern int ScreenFade_Start(int, int, int);
#endif
extern int ScreenFade_IsAnyActive(void);
#if defined(OV012A_V_SUBHUDSPRITE_SUBMIT_1)
extern void SubHudSprite_Submit(CityFacA_Draw_0211FDAC *, unsigned int);
#elif defined(OV012A_V_SUBHUDSPRITE_SUBMIT_2)
extern void SubHudSprite_Submit(CityFacA_Draw_0211FFAC *, unsigned);
#elif defined(OV012A_V_SUBHUDSPRITE_SUBMIT_3)
extern void SubHudSprite_Submit(CityFacA_Draw_0212007C *, int);
#elif defined(OV012A_V_SUBHUDSPRITE_SUBMIT_4)
extern void SubHudSprite_Submit(CityFacA_Draw_021221B8 *, void *);
#elif defined(OV012A_V_SUBHUDSPRITE_SUBMIT_5)
extern void SubHudSprite_Submit(CityFacA_Draw_02126C08 *, int);
#elif defined(OV012A_V_SUBHUDSPRITE_SUBMIT_6)
extern void SubHudSprite_Submit(CityFacA_Draw_02127748 *, int);
#elif defined(OV012A_V_SUBHUDSPRITE_SUBMIT_7)
extern void SubHudSprite_Submit(void *, unsigned);
#else
extern void SubHudSprite_Submit(void *, int);
#endif
extern void *PaletteFade_Ctor(void *);
extern void PaletteFade_NullCallback(void *);
extern void PaletteFade_Reset(void *);
extern void PaletteFade_UploadBlackPltt(void *, int);
#if defined(OV012A_V_TEXTCANVAS_INITFROMDESC_1)
extern void TextCanvas_InitFromDesc(void *, CityFacA_Config_02120E60 *);
#elif defined(OV012A_V_TEXTCANVAS_INITFROMDESC_2)
extern void TextCanvas_InitFromDesc(void *, void *);
#else
extern void TextCanvas_InitFromDesc(void *, const void *);
#endif
#if defined(OV012A_V_TEXTLAYER_DRAWCONTROLSTR_1)
extern void TextLayer_DrawControlStr(void *, const char *, int, int, int);
#elif defined(OV012A_V_TEXTLAYER_DRAWCONTROLSTR_2)
extern void TextLayer_DrawControlStr(void *, void *, int, int, int);
#elif defined(OV012A_V_TEXTLAYER_DRAWCONTROLSTR_3)
extern void TextLayer_DrawControlStr(void *, void *, int, int, unsigned);
#else
extern void TextLayer_DrawControlStr(void *, const char *, int, int, unsigned);
#endif
extern void TextLayer_DrawWideStr(void *, void *, int, int, int);
#if defined(OV012A_V_TEXTBOXCANVAS_CLEARSURFACE_1)
extern void TextBoxCanvas_ClearSurface(void *, unsigned);
#else
extern void TextBoxCanvas_ClearSurface(void *, int);
#endif
extern void TextBoxCanvas_FillSurfaceRect(void *, unsigned, unsigned, unsigned, unsigned);
#if defined(OV012A_V_PSZ_STRCOPYPADCONTROL1_1)
extern unsigned int PSZ_StrCopyPadControl1(void *, const void *, unsigned int);
#else
extern unsigned int PSZ_StrCopyPadControl1(char *, const char *, unsigned int);
#endif
extern unsigned PSZ_StrNLen(const char *, unsigned);
extern int TextFmt_Printf(char *, unsigned, const char *, ...);
#if defined(OV012A_V_PSZ_STR16_INIT_1)
extern void *PSZ_Str16_Init(void *);
#else
extern void PSZ_Str16_Init(void *);
#endif
#if defined(OV012A_V_TASKSLOT_ISRECORDEMPTY_1)
extern int TaskSlot_IsRecordEmpty(void *);
#else
extern int TaskSlot_IsRecordEmpty(const void *);
#endif
#ifndef OV_SELF_0211E640
#if defined(OV012A_V_CITYFACA_BLOWFISHENCRYPTBLOCK_1)
extern void CityFacA_BlowfishEncryptBlock(void *, void *, void *);
#else
extern void CityFacA_BlowfishEncryptBlock(void *, unsigned int *, unsigned int *);
#endif
#endif
#ifndef OV_SELF_0211EA40
extern void CityFacA_BlowfishInitKey(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211EB48
extern void CityFacA_BlowfishEncryptBuffer(void *, void *, int);
#endif
#ifndef OV_SELF_0211EB70
extern void *CityFacA_BlowfishCtor(void *, const void *, int);
#endif
#ifndef OV_SELF_0211EB94
extern void *CityFacA_VoucherEncoderCtor(void *);
#endif
#ifndef OV_SELF_0211EBE4
extern char *CityFacA_VoucherEncryptPayload(void *, const void *, int);
#endif
#ifndef OV_SELF_0211ECE8
extern char *CityFacA_VoucherEncodeBase32(void *, const void *, int);
#endif
#ifndef OV_SELF_0211EDB8
extern unsigned int *CityFacA_BitVecSlice(unsigned int *, unsigned int, int);
#endif
#ifndef OV_SELF_0211EE00
extern int CityFacA_BitVecReadBit(const CityFacA_View_0211ECE8 *);
#endif
#ifndef OV_SELF_0211EE38
extern unsigned CityFacA_VoucherCalcCrc32(void *, const void *, unsigned);
#endif
#ifndef OV_SELF_0211EE60
extern void CityFacA_FillWordRange(unsigned int *, unsigned int *, const unsigned int *);
#endif
#ifndef OV_SELF_0211EE78
extern void *CityFacA_QuestDetailCanvasCtor(void *);
#endif
#ifndef OV_SELF_0211EEAC
extern void *CityFacA_QuestDetailCanvasDtor(void *);
#endif
#ifndef OV_SELF_0211EED0
extern void CityFacA_QuestDetailCanvasInit(void *);
#endif
#ifndef OV_SELF_0211EF10
extern void CityFacA_QuestDetailCanvasDraw(void *, int);
#endif
#ifndef OV_SELF_0211F100
extern void CityFacA_QuestDetailLoadAssets(void *);
#endif
#ifndef OV_SELF_0211F138
extern void CityFacA_QuestDetailSetMode(void *, void *);
#endif
#ifndef OV_SELF_0211F13C
extern void CityFacA_QuestListSlotReset(void *);
#endif
#ifndef OV_SELF_0211F14C
extern void CityFacA_QuestRowItemCtor(void *);
#endif
#ifndef OV_SELF_0211F17C
extern void CityFacA_QuestScrollViewReset(void *);
#endif
#ifndef OV_SELF_0211F188
extern void CityFacA_QuestRowItemClear(void *);
#endif
#ifndef OV_SELF_0211F1B4
extern void *CityFacA_QuestListMenuCtor(void *);
#endif
#ifndef OV_SELF_0211F2BC
extern void *CityFacA_QuestListMenuDtor(void *);
#endif
#ifndef OV_SELF_0211F2E0
extern void CityFacA_QuestListSetPage(void *, int);
#endif
#ifndef OV_SELF_0211F434
extern void CityFacA_QuestListBuildCategories(void *);
#endif
#ifndef OV_SELF_0211F7E0
extern int CityFacA_GuildGetActiveSubMenu(void);
#endif
#ifndef OV_SELF_0211F7FC
#if defined(OV012A_V_CITYFACA_QUESTROWSETCONTENT_1)
extern void CityFacA_QuestRowSetContent(void *, int, const char *, int, CityFacA_Pair_0211F9F8, int);
#elif defined(OV012A_V_CITYFACA_QUESTROWSETCONTENT_2)
extern void CityFacA_QuestRowSetContent(void *, int, const char *, int, CityFacA_Point_0211F434, int);
#else
extern void CityFacA_QuestRowSetContent(void *, int, const char *, int, CityFacA_Pair_0211F8F0, int);
#endif
#endif
#ifndef OV_SELF_0211F83C
extern void CityFacA_QuestListRefreshWindow(void *);
#endif
#ifndef OV_SELF_0211F870
extern void CityFacA_ScrollWindowConfigure(void *, int, int, int);
#endif
#ifndef OV_SELF_0211F880
extern void CityFacA_ScrollWindowClamp(void *);
#endif
#ifndef OV_SELF_0211F8C0
extern void CityFacA_QuestListInitViewport(void *);
#endif
#ifndef OV_SELF_0211F8F0
extern void CityFacA_QuestListPopulateRows(void *);
#endif
#ifndef OV_SELF_0211F9F8
extern void CityFacA_QuestListPopulateDiffRows(void *, int);
#endif
#ifndef OV_SELF_0211FB50
extern void CityFacA_QuestListInitNpcChild(void *);
#endif
#ifndef OV_SELF_0211FB68
extern void CityFacA_QuestListUpdatePage(void *, int);
#endif
#ifndef OV_SELF_0211FBB4
extern void CityFacA_QuestListUpdateMain(void *);
#endif
#ifndef OV_SELF_0211FD08
extern void CityFacA_QuestListUpdateQuest(void *);
#endif
#ifndef OV_SELF_0211FDAC
extern void CityFacA_QuestListUpdateMission(void *);
#endif
#ifndef OV_SELF_0211FEF8
extern void CityFacA_QuestListHandleScroll(void *);
#endif
#ifndef OV_SELF_0211FFAC
extern void CityFacA_QuestListDrawScrollArrows(void *);
#endif
#ifndef OV_SELF_0212006C
extern void CityFacA_QuestListSetClipRect(void *);
#endif
#ifndef OV_SELF_0212007C
extern void CityFacA_QuestListDrawRowCursor(void *);
#endif
#ifndef OV_SELF_02120104
extern void CityFacA_QuestListDrawNpcChild(void *);
#endif
#ifndef OV_SELF_02120118
extern void CityFacA_QuestListDrawHeaderIcons(void *);
#endif
#ifndef OV_SELF_021201DC
extern void CityFacA_QuestListHandleRowInput(void *);
#endif
#ifndef OV_SELF_02120278
extern void CityFacA_QuestListHandlePageInput(void *);
#endif
#ifndef OV_SELF_02120310
extern int CityFacA_QuestListFindMatchRow(void *, int, int, int);
#endif
#ifndef OV_SELF_02120364
extern void CityFacA_QuestListFillPartySummary(void *, void *);
#endif
#ifndef OV_SELF_021204E4
extern int CityFacA_StoryBitIsSet(void *, int);
#endif
#ifndef OV_SELF_02120530
extern void CityFacA_QuestListLoadIcons(void *);
#endif
#ifndef OV_SELF_0212055C
extern void CityFacA_QuestListSelectCategory(void *, int);
#endif
#ifndef OV_SELF_02120570
extern int CityFacA_QuestListGetSelectedQuestId(void *, int);
#endif
#ifndef OV_SELF_0212058C
extern int CityFacA_QuestListGetSelectedType(void *, int);
#endif
#ifndef OV_SELF_021205BC
extern int CityFacA_QuestListGetSelectedParam(void *, int);
#endif
#ifndef OV_SELF_021205EC
extern int CityFacA_QuestListGetCursorIndex(void *, int);
#endif
#ifndef OV_SELF_02120600
extern int CityFacA_QuestIsRestrictedMulti(void *, int);
#endif
#ifndef OV_SELF_02120634
extern int CityFacA_QuestListIsNpcPartyFull(void *);
#endif
#ifndef OV_SELF_0212064C
extern int CityFacA_QuestListHasMinNpcCount(void *);
#endif
#ifndef OV_SELF_02120664
extern void CityFacA_QuestListCommitNpcParty(void *);
#endif
#ifndef OV_SELF_02120678
extern int CityFacA_QuestListHasQuests(void *);
#endif
#ifndef OV_SELF_0212068C
extern int CityFacA_QuestListHasMissions(void *);
#endif
#ifndef OV_SELF_021206A0
extern int CityFacA_QuestListHasAnySelectable(void *);
#endif
#ifndef OV_SELF_021206B4
extern int CityFacA_QuestListCountSelectable(void *);
#endif
#ifndef OV_SELF_021206E0
extern int CityFacA_QuestIsDifficultyUnlocked(void *, int);
#endif
#ifndef OV_SELF_02120760
extern void CityFacA_QuestListCleanup(void *);
#endif
#ifndef OV_SELF_0212079C
extern void *CityFacA_GuildBgHolderCtor(void *);
#endif
#ifndef OV_SELF_021207C4
extern void *CityFacA_GuildBgHolderDtor(void *);
#endif
#ifndef OV_SELF_021207E0
extern void CityFacA_GuildBgSetupLayers(void *);
#endif
#ifndef OV_SELF_02120870
extern void CityFacA_SetMainBg1Control(int, int, int, int, int);
#endif
#ifndef OV_SELF_0212089C
extern void CityFacA_SetSubBg3Control(int, int, int, int);
#endif
#ifndef OV_SELF_021208C0
extern void CityFacA_GuildBgClearVram(void *);
#endif
#ifndef OV_SELF_021209D8
#if defined(OV012A_V_CITYFACA_SCREENBASECTOR_1)
extern void CityFacA_ScreenBaseCtor(void *);
#else
extern void *CityFacA_ScreenBaseCtor(void *);
#endif
#endif
#ifndef OV_SELF_021209F4
#if defined(OV012A_V_CITYFACA_SCREENBASENOOPDTOR_1)
extern void *CityFacA_ScreenBaseNoOpDtor(void *);
#else
extern void CityFacA_ScreenBaseNoOpDtor(void *);
#endif
#endif
#ifndef OV_SELF_02120D98
extern void CityFacA_HubBgSetupSub(void *);
#endif
#ifndef OV_SELF_02120DE8
extern void CityFacA_HubBgSetupMain(void *);
#endif
#ifndef OV_SELF_02120E34
extern void CityFacA_HubSetMainBg1Control(int, int, int, int, int);
#endif
#ifndef OV_SELF_02120E60
extern void CityFacA_HubLoadAssets(void *);
#endif
#ifndef OV_SELF_02120F48
extern void *CityFacA_HubLookupMessage(void *, int);
#endif
#ifndef OV_SELF_02120F78
extern void CityFacA_HubReleaseAssets(void *);
#endif
#ifndef OV_SELF_02120FE4
extern void CityFacA_HubEnsureQuestCache(void);
#endif
#ifndef OV_SELF_02121058
extern int CityFacA_HubHandleInput(void *);
#endif
#ifndef OV_SELF_021210CC
extern void CityFacA_HubStepSelection(void *, int);
#endif
#ifndef OV_SELF_0212111C
extern void CityFacA_HubWrapSelection(void *);
#endif
#ifndef OV_SELF_0212127C
extern void CityFacA_HubSetState(void *, int);
#endif
#ifndef OV_SELF_02121298
extern int CityFacA_HubIsLowerSelection(void *);
#endif
#ifndef OV_SELF_0212133C
extern void CityFacA_HubInitSubPanels(void *);
#endif
#ifndef OV_SELF_0212139C
extern int CityFacA_HubUpdateSubPanels(void *);
#endif
#ifndef OV_SELF_02121458
extern void CityFacA_HubDrawMenuSprites(void *);
#endif
#ifndef OV_SELF_02121744
extern void CityFacA_GuildHandleConfirmCancel(void *);
#endif
#ifndef OV_SELF_02121808
extern void CityFacA_GuildUpdateActivePage(void *);
#endif
#ifndef OV_SELF_02121834
extern int CityFacA_GuildRequestFieldExit(void *);
#endif
#ifndef OV_SELF_02121860
extern int CityFacA_GuildProcessAction(void *, void *);
#endif
#ifndef OV_SELF_02121C1C
extern void CityFacA_GuildDestroyNpcMenu(void *);
#endif
#ifndef OV_SELF_02121C44
#if defined(OV012A_V_CITYFACA_GUILDPROCESSSUBSTATE_1)
extern void CityFacA_GuildProcessSubState(void *, void *);
#else
extern int CityFacA_GuildProcessSubState(void *, void *);
#endif
#endif
#ifndef OV_SELF_02121CD8
extern void CityFacA_GuildOpenPrompt(void *, int, int, const char *, int, int, int, int, void (*)(void));
#endif
#ifndef OV_SELF_02121D30
extern int CityFacA_GuildStartFadeOut(void *);
#endif
#ifndef OV_SELF_02121D58
#if defined(OV012A_V_CITYFACA_GUILDRESETPROMPTSTATE_1)
extern void *CityFacA_GuildResetPromptState(void *);
#else
extern void CityFacA_GuildResetPromptState(void *);
#endif
#endif
#ifndef OV_SELF_02121D70
extern void CityFacA_GuildAcceptQuest(void *, int);
#endif
#ifndef OV_SELF_02121E14
extern void CityFacA_GuildEnqueueRoomSync(void *, int, int);
#endif
extern void CityFacA_GuildExt_SetPendingQuest(void);
extern void CityFacA_GuildExt_ClearPendingQuest(void);
#ifndef OV_SELF_02121E84
extern void CityFacA_GuildApplyPendingState(void);
#endif
extern void CityFacA_GuildExt_OnDialogCancel(void);
#ifndef OV_SELF_02121EBC
extern void CityFacA_GuildChangeState(void *, int);
#endif
#ifndef OV_SELF_02121EF8
extern void CityFacA_GuildShowFormattedDialog(const char *, int, int, int, int, int, void (*)(void), void (*)(void), int);
#endif
#ifndef OV_SELF_02121F78
extern int CityFacA_GuildIsDialogActive(void);
#endif
#ifndef OV_SELF_02121FA0
extern void CityFacA_GuildCloseDialog(void);
#endif
#ifndef OV_SELF_02121FC8
extern const char *CityFacA_GuildLookupMessage(int, int);
#endif
#ifndef OV_SELF_0212201C
extern void *CityFacA_NpcMenuCtor(void *);
#endif
#ifndef OV_SELF_02122030
extern void *CityFacA_NpcMenuDtor(void *);
#endif
#ifndef OV_SELF_0212203C
extern void CityFacA_NpcMenuInit(void *, unsigned int);
#endif
#ifndef OV_SELF_021220E8
extern void CityFacA_NpcMenuDrawSprites(void *);
#endif
#ifndef OV_SELF_021221B8
extern void CityFacA_NpcMenuUpdate(void *);
#endif
#ifndef OV_SELF_02122250
extern int CityFacA_NpcMenuHandleToggle(void *);
#endif
#ifndef OV_SELF_021222E4
extern void CityFacA_NpcMenuHandleRemove(void *);
#endif
#ifndef OV_SELF_0212236C
extern void CityFacA_NpcMenuDrawRoster(void *);
#endif
#ifndef OV_SELF_02122440
extern void CityFacA_NpcMenuStepUp(void *, int);
#endif
#ifndef OV_SELF_021224CC
extern void CityFacA_NpcMenuInitVisibleCount(void *, int);
#endif
#ifndef OV_SELF_02122518
extern void CityFacA_NpcMenuStepDown(void *, int);
#endif
#ifndef OV_SELF_021225B0
extern void CityFacA_NpcMenuBuildCandidates(void *);
#endif
#ifndef OV_SELF_021228C8
extern void CityFacA_CopyPoint2I(CityFacA_Entry_021225B0 *, CityFacA_Entry_021225B0 *);
#endif
#ifndef OV_SELF_021228D4
extern int CityFacA_NpcPartyIsFull(void);
#endif
#ifndef OV_SELF_021228EC
extern int CityFacA_NpcMenuCursorPastMin(void *);
#endif
#ifndef OV_SELF_02122904
extern void CityFacA_NpcPartyApplyChatMasks(void);
#endif
#ifndef OV_SELF_0212293C
extern void CityFacA_NpcPartySyncSelections(void);
#endif
#ifndef OV_SELF_02122C8C
extern void *CityFacA_SoftKbdLayoutCtor(void *);
#endif
#ifndef OV_SELF_02122D80
extern void *CityFacA_SoftKbdLayoutDtor(void *);
#endif
#ifndef OV_SELF_02122DD0
extern void CityFacA_SoftKbdGetPageDims(void *, void *, int);
#endif
#ifndef OV_SELF_02122E00
extern void *CityFacA_SoftKbdCursorCtor(void *, int, int);
#endif
#if defined(OV012A_V_CITYFACA_SOFTKBDEXT_CURSORDTORNOFREE_1)
extern void CityFacA_SoftKbdExt_CursorDtorNoFree(void *, int);
#else
extern void CityFacA_SoftKbdExt_CursorDtorNoFree(void *);
#endif
#ifndef OV_SELF_02122E24
extern void CityFacA_SoftKbdCursorReset(void *, int, int);
#endif
#ifndef OV_SELF_02122E30
extern void *CityFacA_SoftKbdCursorUp(void *);
#endif
#ifndef OV_SELF_02122E40
extern void *CityFacA_SoftKbdCursorDown(void *);
#endif
#ifndef OV_SELF_02122E54
extern void *CityFacA_SoftKbdCursorLeft(void *);
#endif
#ifndef OV_SELF_02122E64
extern void *CityFacA_SoftKbdCursorRight(void *);
#endif
#ifndef OV_SELF_02122E78
extern void *CityFacA_KeyGridAlloc(void *, int, int, void *);
#endif
#ifndef OV_SELF_02122EB4
#if defined(OV012A_V_CITYFACA_KEYGRIDFREE_1)
extern void CityFacA_KeyGridFree(void *);
#else
extern void *CityFacA_KeyGridFree(void *);
#endif
#endif
#ifndef OV_SELF_02122ECC
extern void CityFacA_KeyGridSetCell(void *, int, int, unsigned);
#endif
#ifndef OV_SELF_02122EF8
extern unsigned int CityFacA_KeyGridGetCell(void *, int, int);
#endif
extern void CityFacA_SoftKbdExt_RectTblDtor(void *);
#ifndef OV_SELF_02122F34
extern unsigned int CityFacA_KeyGridGetFlat(void *, unsigned int);
#endif
#ifndef OV_SELF_02122F50
extern unsigned CityFacA_KeyGridGetCharCode(void *, unsigned);
#endif
#ifndef OV_SELF_02122F88
#if defined(OV012A_V_CITYFACA_SOFTKBDCREATE_1)
extern void CityFacA_SoftKbdCreate(void *);
#else
extern void CityFacA_SoftKbdCreate(const int *);
#endif
#endif
#ifndef OV_SELF_02122FD4
extern void CityFacA_SoftKbdPageSlotCtor(void *);
#endif
extern void CityFacA_SoftKbdExt_PageSlotDtor(void *);
#ifndef OV_SELF_02123000
extern void *CityFacA_SoftKbdCtor(void *, const void *);
#endif
extern void CityFacA_SoftKbdExt_PageSlotDefaultCtor(void *);
#ifndef OV_SELF_021231E4
extern void *CityFacA_SoftKbdDtor(void *);
#endif
#ifndef OV_SELF_021232B0
extern void *CityFacA_SoftKbdGetInstance(void);
#endif
#ifndef OV_SELF_021232D8
extern void CityFacA_SoftKbdResetInput(void *, int);
#endif
#ifndef OV_SELF_02123368
extern int CityFacA_SoftKbdCopyWideText(void *, void *, int);
#endif
#ifndef OV_SELF_021233EC
extern int CityFacA_SoftKbdRenderFrame(void *);
#endif
#ifndef OV_SELF_021234D4
extern int CityFacA_SoftKbdGetResultState(void *);
#endif
#ifndef OV_SELF_021234DC
extern void *CityFacA_SoftKbdGetActiveGrid(void *);
#endif
#ifndef OV_SELF_0212350C
extern void *CityFacA_SoftKbdGetKeyRect(void *, int);
#endif
#ifndef OV_SELF_0212359C
#if defined(OV012A_V_CITYFACA_SOFTKBDGETCURSOR_1)
extern unsigned *CityFacA_SoftKbdGetCursor(void *);
#elif defined(OV012A_V_CITYFACA_SOFTKBDGETCURSOR_2)
extern unsigned int *CityFacA_SoftKbdGetCursor(void *);
#elif defined(OV012A_V_CITYFACA_SOFTKBDGETCURSOR_3)
extern void *CityFacA_SoftKbdGetCursor(void *);
#else
extern int *CityFacA_SoftKbdGetCursor(void *);
#endif
#endif
#ifndef OV_SELF_021235F0
#if defined(OV012A_V_CITYFACA_SOFTKBDGETHOVEREDKEY_1)
extern int CityFacA_SoftKbdGetHoveredKey(void *);
#elif defined(OV012A_V_CITYFACA_SOFTKBDGETHOVEREDKEY_2)
extern unsigned CityFacA_SoftKbdGetHoveredKey(void *);
#else
extern ov_u32 CityFacA_SoftKbdGetHoveredKey(void *);
#endif
#endif
#ifndef OV_SELF_02123618
extern unsigned CityFacA_SoftKbdCanAcceptInput(void *);
#endif
#ifndef OV_SELF_02123688
extern void CityFacA_SoftKbdProcessInput(void *);
#endif
#ifndef OV_SELF_0212385C
extern int CityFacA_SoftKbdCommitKey(void *);
#endif
#ifndef OV_SELF_02123A20
extern int CityFacA_SoftKbdBackspace(void *);
#endif
#ifndef OV_SELF_02123A4C
extern int CityFacA_SoftKbdMoveCursor(void *, int);
#endif
#ifndef OV_SELF_02123AC0
#if defined(OV012A_V_CITYFACA_SOFTKBDSTEPGRIDCURSOR_1)
extern int CityFacA_SoftKbdStepGridCursor(void *, unsigned);
#else
extern int CityFacA_SoftKbdStepGridCursor(void *, int);
#endif
#endif
#ifndef OV_SELF_02123B5C
extern void CityFacA_SoftKbdCursorSetX(void *, int);
#endif
#ifndef OV_SELF_02123B6C
extern void CityFacA_SoftKbdCursorSetY(void *, int);
#endif
#ifndef OV_SELF_02123B7C
extern int CityFacA_SoftKbdIsValidKey(void *, ov_u32);
#endif
#ifndef OV_SELF_02123BB0
#if defined(OV012A_V_CITYFACA_SOFTKBDGETLAYOUTMODE_1)
extern ov_u32 CityFacA_SoftKbdGetLayoutMode(void *);
#else
extern int CityFacA_SoftKbdGetLayoutMode(void *);
#endif
#endif
extern unsigned CityFacA_SoftKbdExt_HandleSpecialKey(void *, unsigned, int, int);
#ifndef OV_SELF_02123C24
#if defined(OV012A_V_CITYFACA_SOFTKBDGETCURSOROFFSETY_1)
extern unsigned CityFacA_SoftKbdGetCursorOffsetY(void *);
#else
extern int CityFacA_SoftKbdGetCursorOffsetY(void *);
#endif
#endif
#ifndef OV_SELF_02123C44
extern int CityFacA_SoftKbdSeekNearestLeft(void *, int, int);
#endif
#ifndef OV_SELF_02123D1C
extern int CityFacA_SoftKbdSeekNearestRight(void *, int, int);
#endif
#ifndef OV_SELF_02123DF4
extern int CityFacA_SoftKbdGetCharCount(void *);
#endif
#ifndef OV_SELF_02123E80
extern void CityFacA_SoftKbdLoadAssets(void *);
#endif
#ifndef OV_SELF_02123F98
extern void CityFacA_SoftKbdSwitchPageGfx(void *, ov_u32, ov_u32);
#endif
#ifndef OV_SELF_02123FEC
extern void CityFacA_SoftKbdUnloadAssets(void *);
#endif
#ifndef OV_SELF_0212405C
extern void CityFacA_SoftKbdDrawKeysAndText(void *);
#endif
#ifndef OV_SELF_021243FC
extern void *CityFacA_Md5Ctor(void *);
#endif
#ifndef OV_SELF_02124430
extern void *CityFacA_Md5DtorBase(void *);
#endif
#ifndef OV_SELF_0212449C
#if defined(OV012A_V_CITYFACA_MD5TRANSFORM_1)
extern void CityFacA_Md5Transform(void *, unsigned int *, unsigned int *);
#else
extern void CityFacA_Md5Transform(CityFacA_MD5Ctx_02124D7C *, unsigned int *, unsigned int *);
#endif
#endif
#ifndef OV_SELF_02124CC8
extern void CityFacA_Md5Init(void *);
#endif
#ifndef OV_SELF_02124CF0
#if defined(OV012A_V_CITYFACA_MD5UPDATE_1)
extern void CityFacA_Md5Update(void *, void *, int);
#else
extern void CityFacA_Md5Update(CityFacA_MD5Ctx_02124D7C *, const unsigned char *, unsigned int);
#endif
#endif
#ifndef OV_SELF_02124D7C
extern void CityFacA_Md5Final(void *, void *);
#endif
#ifndef OV_SELF_02124F7C
extern void *CityFacA_PassMachineResHolderCtor(void *);
#endif
#ifndef OV_SELF_02125040
extern void CityFacA_PassMachineLoadAssets(void *);
#endif
#ifndef OV_SELF_02125110
extern void *CityFacA_PassMachineUiCtor(void *);
#endif
#ifndef OV_SELF_02125214
extern int CityFacA_PassMachineUiUpdate(void *);
#endif
#ifndef OV_SELF_02125430
extern void CityFacA_PassMachinePlayOpenSfx(void *);
#endif
#ifndef OV_SELF_02125450
extern void CityFacA_PassMachineEnterState(void *, unsigned int);
#endif
#ifndef OV_SELF_02125708
extern int CityFacA_PassMachineGetResHandle(void *, int);
#endif
#ifndef OV_SELF_02125750
extern void CityFacA_PassMachineExitState(void *, unsigned int);
#endif
#ifndef OV_SELF_0212576C
extern void CityFacA_PassMachineSetState(void *, int);
#endif
#ifndef OV_SELF_02125788
extern void CityFacA_PassMachineDrawFrame(void *);
#endif
#ifndef OV_SELF_021257C8
extern int CityFacA_PassMachineIsKbdCancel(void *);
#endif
#ifndef OV_SELF_021257E0
extern int CityFacA_PassMachineIsKbdSubmit(void *);
#endif
#ifndef OV_SELF_021257F8
extern int CityFacA_PassMachineVerifyCode(void *);
#endif
#ifndef OV_SELF_02125884
extern int CityFacA_PassMachineIsRedeemed(void *);
#endif
#ifndef OV_SELF_021258B4
extern void CityFacA_PassMachineMarkRedeemed(void *);
#endif
#ifndef OV_SELF_021258DC
extern int CityFacA_PassMachineHasRewardSpace(void *);
#endif
#ifndef OV_SELF_0212590C
extern void CityFacA_PassMachineGrantReward(void *);
#endif
#ifndef OV_SELF_02125960
extern const char *CityFacA_PassMachineFormatReward(void *);
#endif
#ifndef OV_SELF_0212599C
extern int CityFacA_PassMachineIsStackReward(void *);
#endif
#ifndef OV_SELF_021259D0
extern void CityFacA_PassMachineBuildVoucher(void *);
#endif
#ifndef OV_SELF_02125C88
extern void *CityFacA_DialogBoxCtorBasic(void *, void *, int);
#endif
#ifndef OV_SELF_02125E18
extern void *CityFacA_DialogBoxCtorSimple(void *, void *);
#endif
#ifndef OV_SELF_02125EFC
extern void CityFacA_DialogBoxSetSelection(void *, int);
#endif
#ifndef OV_SELF_02125F0C
#if defined(OV012A_V_CITYFACA_DIALOGBOXSETTEXT_1)
extern void CityFacA_DialogBoxSetText(void *, const char *);
#else
extern void CityFacA_DialogBoxSetText(void *, void *);
#endif
#endif
#ifndef OV_SELF_02125F28
#if defined(OV012A_V_CITYFACA_DIALOGBOXADDOPTION_1)
extern int CityFacA_DialogBoxAddOption(void *, int);
#else
extern int CityFacA_DialogBoxAddOption(void *, unsigned);
#endif
#endif
#ifndef OV_SELF_02125FD8
extern int CityFacA_DialogBoxPollConfirm(void *);
#endif
#ifndef OV_SELF_0212601C
extern void CityFacA_DialogBoxDrawSprites(void *);
#endif
#ifndef OV_SELF_021260B4
extern void CityFacA_DialogBoxDrawText(void *);
#endif
#ifndef OV_SELF_021262F8
extern unsigned CityFacA_CustomShopRequestRedraw(void);
#endif
#ifndef OV_SELF_02126748
extern void CityFacA_ElemSynthEnterState(void *, unsigned int);
#endif
#ifndef OV_SELF_02126898
extern void CityFacA_ElemSynthExitState(void *, unsigned int);
#endif
#ifndef OV_SELF_021268B4
extern void CityFacA_ElemSynthSetState(void *, unsigned);
#endif
#ifndef OV_SELF_021268FC
extern void CityFacA_ElemSynthPopulateWeapons(void *);
#endif
#ifndef OV_SELF_02126A14
extern void CityFacA_ElemSynthPopulateElements(void *);
#endif
#ifndef OV_SELF_02126AD0
extern void *CityFacA_ElemSynthFormatConfirm(void *);
#endif
#ifndef OV_SELF_02126B20
extern void *CityFacA_ElemSynthFormatResult(void *);
#endif
#ifndef OV_SELF_02126B88
extern void *CityFacA_ElemSynthFormatWeaponName(void *);
#endif
#ifndef OV_SELF_02126BC8
extern void *CityFacA_ElemSynthFormatElemName(void *);
#endif
#ifndef OV_SELF_02126CFC
#if defined(OV012A_V_CITYFACA_ELEMSYNTHCALCCOST_1)
extern int CityFacA_ElemSynthCalcCost(void *, const void *);
#else
extern int CityFacA_ElemSynthCalcCost(void *, void *);
#endif
#endif
#ifndef OV_SELF_02126D30
extern char *CityFacA_ElemSynthFormatCost(void *);
#endif
#ifndef OV_SELF_02126EA8
extern int CityFacA_ElemSynthIsWeaponValid(void *, void *);
#endif
#ifndef OV_SELF_02126EC4
extern int CityFacA_ElemSynthRollElementLevel(void *, void *, int);
#endif
#ifndef OV_SELF_02127330
extern void CityFacA_FortifyEnterState(void *, unsigned int);
#endif
#ifndef OV_SELF_02127468
extern void CityFacA_FortifyExitState(void *, unsigned int);
#endif
#ifndef OV_SELF_02127484
extern void CityFacA_FortifySetState(void *, unsigned);
#endif
#ifndef OV_SELF_021274B8
extern void CityFacA_FortifyPopulateWeapons(void *);
#endif
#ifndef OV_SELF_021275FC
#if defined(OV012A_V_CITYFACA_FORTIFYGETATTRLABEL_1)
extern void *CityFacA_FortifyGetAttrLabel(void *);
#else
extern char *CityFacA_FortifyGetAttrLabel(void *);
#endif
#endif
#ifndef OV_SELF_0212764C
extern void *CityFacA_FortifyFormatWeaponName(void *);
#endif
#ifndef OV_SELF_0212767C
extern void *CityFacA_FortifyFormatConfirm(void *);
#endif
#ifndef OV_SELF_021276CC
extern void *CityFacA_FortifyFormatResult(void *);
#endif
#ifndef OV_SELF_021277F4
extern int CityFacA_FortifyCalcCost(void *, void *);
#endif
#ifndef OV_SELF_02127828
extern char *CityFacA_FortifyFormatCost(void *);
#endif
#ifndef OV_SELF_02127948
extern int CityFacA_FortifyIsWeaponValid(void *, void *);
#endif
#ifndef OV_SELF_021279FC
extern void CityFacA_CustomShopResRelease(void *);
#endif
extern int CityFacA_CustomShopExt_UpdateChild(void *);
extern void CityFacA_CustomShopExt_DrawMesetaBox(void *, void *, int);
extern void CityFacA_CustomShopExt_FormatStatus(void *, int);
extern void *CityFacA_HubExt_PanelCtor(void *, int);
extern int CityFacA_HubExt_PanelUpdate(void *);
extern void CityFacA_HubExt_EnsureSubMgr(void *);
#if defined(OV012A_V_CITYFACA_OVERLAYTEXT_CREATE_1)
extern void CityFacA_OverlayText_Create(unsigned);
#else
extern void CityFacA_OverlayText_Create(int);
#endif
extern void CityFacA_OverlayText_Destroy(void);
#if defined(OV012A_V_CITYFACA_OVERLAYTEXT_DRAWLINE_1)
extern void CityFacA_OverlayText_DrawLine(void *, int, int, int);
#elif defined(OV012A_V_CITYFACA_OVERLAYTEXT_DRAWLINE_2)
extern void CityFacA_OverlayText_DrawLine(void *, unsigned, unsigned, unsigned);
#else
extern void CityFacA_OverlayText_DrawLine(const char *, int, int, int);
#endif
extern void CityFacA_OverlayText_SetClipRect(int, int, int, int);
#if defined(OV012A_V_CITYFACA_OVERLAYTEXT_CLEAR_1)
extern void CityFacA_OverlayText_Clear(void *);
#else
extern void CityFacA_OverlayText_Clear(void);
#endif
extern void CityFacA_HubExt_EnsureBanner(void *);
#if defined(OV012A_V_CITYFACA_QUESTEXT_ISCOMPLETED_1)
extern int CityFacA_QuestExt_IsCompleted(void *, unsigned int, unsigned int);
#else
extern int CityFacA_QuestExt_IsCompleted(void *, int, int);
#endif
#if defined(OV012A_V_CITYFACA_SHAREDRES_GETHANDLE_1)
extern unsigned CityFacA_SharedRes_GetHandle(unsigned);
#elif defined(OV012A_V_CITYFACA_SHAREDRES_GETHANDLE_2)
extern unsigned int CityFacA_SharedRes_GetHandle(int);
#else
extern int CityFacA_SharedRes_GetHandle(int);
#endif
extern void CityFacA_SharedRes_EnsureSlot(int);
#if defined(OV012A_V_CITYFACA_SHAREDRES_CREATE_1)
extern void CityFacA_SharedRes_Create(int);
#else
extern void CityFacA_SharedRes_Create(unsigned);
#endif
extern void CityFacA_SharedRes_Destroy(void);
#if defined(OV012A_V_CITYFACA_OAMPATCH_APPLYRECORDS_1)
extern void CityFacA_OamPatch_ApplyRecords(const void *, int);
#else
extern void CityFacA_OamPatch_ApplyRecords(void *, int);
#endif
extern void CityFacA_OamPatch_SetupPalette(void *, int, int);
#if defined(OV012A_V_CITYFACA_DIALOGBASE_CTOR_1)
extern void CityFacA_DialogBase_Ctor(void *, void *, int);
#else
extern void *CityFacA_DialogBase_Ctor(void *, void *, int);
#endif
#if defined(OV012A_V_CITYFACA_DIALOGBASE_DTOR_1)
extern void CityFacA_DialogBase_Dtor(void *);
#else
extern void *CityFacA_DialogBase_Dtor(void *);
#endif
#if defined(OV012A_V_CITYFACA_ITEMLIST_SETENTRY_1)
extern int CityFacA_ItemList_SetEntry(void *, CityFacA_Config_02126A14 *);
#elif defined(OV012A_V_CITYFACA_ITEMLIST_SETENTRY_2)
extern int CityFacA_ItemList_SetEntry(void *, CityFacA_Config_021274B8 *);
#else
extern int CityFacA_ItemList_SetEntry(void *, CityFacA_Config_021268FC *);
#endif
extern void CityFacA_ItemList_ResetBuckets(void);
extern void CityFacA_ItemList_ClearBucketMeta(void);
extern void CityFacA_ItemList_Destroy(void);
#if defined(OV012A_V_CITYFACA_ITEMLIST_CREATE_1)
extern void CityFacA_ItemList_Create(void *, const CityFacA_Config_02126FD8 *, unsigned, unsigned, unsigned);
#else
extern void CityFacA_ItemList_Create(void *, const CityFacA_Config_02126340 *, unsigned, unsigned, unsigned);
#endif
extern void CityFacA_EquipPreview_Create(void *, unsigned);
extern void CityFacA_EquipPreview_Destroy(void);
extern void CityFacA_RewardExt_SetModFlag(int, int);
extern void CityFacA_RewardExt_ApplyMod(void);
extern void CityFacA_TouchFacExt_LoadBg(void *, int);
#if defined(OV012A_V_CITYFACA_ITEMCAT_MAPSUBTYPEINDEX_1)
extern int CityFacA_ItemCat_MapSubtypeIndex(unsigned char *);
#else
extern int CityFacA_ItemCat_MapSubtypeIndex(void *);
#endif
extern void CityFacA_ShopExt_AttachMenu(void *, void *, int);
extern int CityFacA_ShopExt_UpdateMenu(void *);
extern void CityFacA_ShopExt_InitSubMenu(void);
extern void CityFacA_ShopExt_DrawOverlay(int);
extern void CityFacA_ShopExt_CreateMgr(void);
extern void *CityFacA_ShopExt_GetMgr(void);
extern void *CityFacA_StorageExt_ChildCtor(void *, unsigned int);
extern int CityFacA_StorageExt_ChildUpdate(void *, int);
extern int CityFacA_BankExt_UpdateMenu(void *);
extern void CityFacA_BankExt_CreateMgr(void *);
extern const char *CityFacA_NpcExt_GetPortraitHandle(int, int);
extern void CityFacA_QuestExt_CreatePreview(void);
extern void CityFacA_QuestExt_DestroyPreview(void);
extern int CityFacA_QuestExt_IsPreviewBusy(void);
extern int CityFacA_DialogMgr_IsHandleOpen(unsigned int, void *);
extern void CityFacA_DialogMgr_CloseHandle(int, void *);
extern void CityFacA_DialogMgr_OpenHandle(int, void *, const void *);
extern int CityFacA_DialogMgr_SetCallbacks(void *, const void *);
extern void *CityFacA_TitleListExt_ChildCtor(void *);
extern int CityFacA_TitleListExt_ChildUpdate(void *);

/* ---- Data extern declarations ---- */
extern unsigned char g_BgHolderCtorThumb[];
extern unsigned char g_BgHolderDtorThumb[];
extern void *g_FieldMenuCtrl;
extern unsigned short g_StoryFlags;
#if defined(OV012A_V_G_QUESTMODESTATE_1)
extern struct { int pad[2]; int field_8; signed char fc; } g_QuestModeState;
#elif defined(OV012A_V_G_QUESTMODESTATE_2)
extern unsigned char g_QuestModeState[];
#else
extern int g_QuestModeState[];
#endif
#if defined(OV012A_V_G_GAMECONFIG_1)
extern char g_GameConfig[];
#elif defined(OV012A_V_G_GAMECONFIG_2)
extern int g_GameConfig;
#else
extern unsigned char g_GameConfig[];
#endif
extern CityFacA_U64_02126EC4 g_StageRngState[3];
extern const unsigned char g_CityFacA_VoucherHexChars[];
extern const signed char g_CityFacA_Base32CharTable[];
extern const int g_CityFacA_QuestDetailCoords[];
extern unsigned char g_CityFacA_QuestCanvasDesc[];
extern unsigned char g_CityFacA_HeaderIconPos[];
extern struct CityFacA_Tbl3_02120600 g_CityFacA_MultiRestrictedIds;
extern const int g_CityFacA_RowBasePos[];
extern const CityFacA_Three_0211F9F8 g_CityFacA_DiffRowBasePos;
extern const CityFacA_Positions_0211FFAC g_CityFacA_ScrollUpArrowPos;
extern const CityFacA_Positions_0211FFAC g_CityFacA_ScrollDownArrowPos;
extern const CityFacA_Labels_0211F434 g_CityFacA_CategoryMsgIds;
extern const int g_CityFacA_QuestRowColors[];
extern const CityFacA_Seven_0211F9F8 g_CityFacA_DiffRowColors;
extern CityFacA_Config_02120E60 g_CityFacA_HubAssetDescs;
extern const int g_CityFacA_NpcSpritePositions[];
extern const int g_CityFacA_NpcArrowPositions[];
#if defined(OV012A_V_G_CITYFACA_SOFTKBDPAGEPALTBL_1)
extern void *g_CityFacA_SoftKbdPagePalTbl[];
#else
extern void *g_CityFacA_SoftKbdPagePalTbl;
#endif
extern char g_CityFacA_SoftKbdCanvasDesc[];
extern void *g_CityFacA_SoftKbdAssetIds[];
extern void *g_CityFacA_SoftKbdBgNames[];
extern int g_CityFacA_SoftKbdPageSizes[6];
extern CityFacA_TableSet_02122C8C g_CityFacA_SoftKbdPage0Keys;
extern CityFacA_Config_02123E80 g_CityFacA_SoftKbdPlttIds;
extern unsigned short g_CityFacA_SoftKbdPage1Keys[6][5];
extern const CityFacA_Desc_02125040 g_CityFacA_PassCanvasDesc;
extern const CityFacA_Enabled_021257F8 g_CityFacA_PasswordHashes;
#if defined(OV012A_V_G_CITYFACA_PASSWORDREWARDS_1)
extern unsigned char g_CityFacA_PasswordRewards[];
#else
extern char g_CityFacA_PasswordRewards[];
#endif
extern const unsigned char g_CityFacA_PasswordSalt[][16];
extern unsigned char g_CityFacA_DialogTwoPalCfg[];
extern const int g_CityFacA_DialogLayoutCfg[];
extern const CityFacA_Records_5d80_02125D80 g_CityFacA_DialogCustomCfg;
extern unsigned char g_CityFacA_DialogSimpleCfg[];
extern const unsigned char g_CityFacA_DialogCustomPal[];
extern unsigned char g_CityFacA_DialogTwoPalData[];
extern const CityFacA_Config_021268FC g_CityFacA_ElemSynthWepCols;
extern const CityFacA_Config_02126A14 g_CityFacA_ElemSynthMatCols;
extern int g_CityFacA_ElemSynthFeeTbl[];
extern unsigned char g_CityFacA_ElemSynthListCfg[];
extern CityFacA_Config_021274B8 g_CityFacA_FortifyWepCols;
#if defined(OV012A_V_G_CITYFACA_FORTIFYFEETBL_1)
extern unsigned g_CityFacA_FortifyFeeTbl[];
#else
extern int g_CityFacA_FortifyFeeTbl[];
#endif
extern unsigned char g_CityFacA_FortifyListCfg[];
extern unsigned char g_CityFacA_BlowfishVtbl[];
extern const unsigned int g_CityFacA_BlowfishInitP[];
extern const unsigned int g_CityFacA_BlowfishInitS[];
extern const unsigned int g_CityFacA_Base32Alphabet;
extern const unsigned int g_CityFacA_Base32PadChar;
extern unsigned char g_CityFacA_VoucherEncVtbl[];
extern const char g_CityFacA_BitVecSliceErrStr[];
extern const char g_CityFacA_BitVecReadErrStr[];
extern unsigned char g_CityFacA_QuestDetailAsset0[];
extern unsigned char g_CityFacA_QuestDetailAsset1[];
extern unsigned char g_CityFacA_QuestDetailPath0[];
extern unsigned char g_CityFacA_QuestDetailPath1[];
extern const char g_CityFacA_DiffStarGlyphStr[];
extern unsigned char g_CityFacA_QuestIconAsset0[];
extern unsigned char g_CityFacA_QuestIconAsset1[];
extern unsigned char g_CityFacA_GuildMainBgPath[];
extern unsigned char g_CityFacA_GuildSubBgPath[];
extern unsigned char g_CityFacA_FacilityScreenVtbl[];
extern int g_CityFacA_ScreenBaseVtbl[];
extern unsigned char g_CityFacA_SubFacilityVtbl[];
extern unsigned g_CityFacA_HubMsgBankPath;
extern const unsigned g_CityFacA_HubScreenVtbl[];
extern unsigned char g_CityFacA_HubSubBgPath[];
extern unsigned char g_CityFacA_HubMainBgPath[];
extern char g_CityFacA_HubIconAsset0[];
extern char g_CityFacA_HubIconAsset1[];
extern char g_CityFacA_HubIconAsset2[];
extern char g_CityFacA_HubIconAsset3[];
extern unsigned char g_CityFacA_GuildSceneVtbl[];
extern unsigned char g_CityFacA_GuildMsgBankPath[];
extern const char g_CityFacA_NpcMenuTitleStr[];
extern const char g_CityFacA_NpcRosterFmtStr[];
extern unsigned char g_CityFacA_TouchFacVtbl[];
#if defined(OV012A_V_G_CITYFACA_SOFTKBDRECTGUARD_1)
extern void *g_CityFacA_SoftKbdRectGuard;
#else
extern int g_CityFacA_SoftKbdRectGuard[3];
#endif
extern char g_CityFacA_SoftKbdRectTable[];
extern unsigned char g_CityFacA_SoftKbdCursorGuard[];
extern int g_CityFacA_SoftKbdEmptyStr[][3];
extern int g_CityFacA_SoftKbdModeTbl[4][3];
extern unsigned char g_CityFacA_SoftKbdCursorVtbl[];
extern unsigned char g_CityFacA_Md5Vtbl[];
extern unsigned char g_CityFacA_Md5PadBytes[];
#if defined(OV012A_V_G_CITYFACA_PASSSCREENVTBL_1)
extern unsigned int g_CityFacA_PassScreenVtbl[];
#else
extern unsigned char g_CityFacA_PassScreenVtbl[];
#endif
extern const char *g_CityFacA_VoucherFmtStrings[];
extern const unsigned g_CityFacA_PassMsgBankId;
extern const unsigned g_CityFacA_PassAssetSlotIds[2];
extern unsigned char g_CityFacA_PassUiVtbl[];
extern const unsigned char g_CityFacA_PassSpriteAsset[];
extern unsigned char g_CityFacA_PassResHolderVtbl[];
extern const unsigned char g_CityFacA_PassSubBgPath[];
extern const unsigned char g_CityFacA_PassMainBgPath[];
#if defined(OV012A_V_G_CITYFACA_DIALOGBOXVTBL_1)
extern unsigned int g_CityFacA_DialogBoxVtbl[];
#else
extern unsigned char g_CityFacA_DialogBoxVtbl[];
#endif
extern unsigned char g_CityFacA_CustomShopScrVtbl[];
extern unsigned char g_CityFacA_MesetaIconCoords[];
extern unsigned char g_CityFacA_StatusPanelCoords[];
extern unsigned char g_CityFacA_ElemSynthVtbl[];
extern const char g_CityFacA_ElemSynthFmtStr[];
extern const char g_CityFacA_ElemSynthCostFmt[];
extern unsigned char g_CityFacA_FortifyVtbl[];
extern const char g_CityFacA_FortifyPctFmt0[];
extern const char g_CityFacA_FortifyPctFmt1[];
extern const char g_CityFacA_FortifyCostFmt[];
extern unsigned char g_CityFacA_CustomShopResVtbl[];
extern char g_CityFacA_VoucherOutBuf[];
extern void *g_CityFacA_QuestListInstance;
#if defined(OV012A_V_G_CITYFACA_HUBQUESTCACHEFLAG_1)
extern int g_CityFacA_HubQuestCacheFlag[];
#elif defined(OV012A_V_G_CITYFACA_HUBQUESTCACHEFLAG_2)
extern void *g_CityFacA_HubQuestCacheFlag;
#else
extern int g_CityFacA_HubQuestCacheFlag;
#endif
#if defined(OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_1)
extern int *g_CityFacA_GuildSceneInstance;
#elif defined(OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_2)
extern unsigned char *g_CityFacA_GuildSceneInstance;
#elif defined(OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_3)
extern unsigned char g_CityFacA_GuildSceneInstance[];
#elif defined(OV012A_V_G_CITYFACA_GUILDSCENEINSTANCE_4)
extern unsigned int *g_CityFacA_GuildSceneInstance;
#else
extern char *g_CityFacA_GuildSceneInstance;
#endif
#if defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_1)
extern char g_CityFacA_NpcPartyState[];
#elif defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_2)
extern int g_CityFacA_NpcPartyState[3];
#elif defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_3)
extern struct CityFacA_State_2250_02122250 g_CityFacA_NpcPartyState;
#elif defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_4)
extern struct CityFacA_State_22e4_021222E4 g_CityFacA_NpcPartyState;
#elif defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_5)
extern unsigned int g_CityFacA_NpcPartyState[3];
#elif defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_6)
extern unsigned int g_CityFacA_NpcPartyState[];
#elif defined(OV012A_V_G_CITYFACA_NPCPARTYSTATE_7)
extern volatile int g_CityFacA_NpcPartyState[];
#else
extern int g_CityFacA_NpcPartyState[];
#endif
#if defined(OV012A_V_G_CITYFACA_NPCSELECTEDIDS_1)
extern int g_CityFacA_NpcSelectedIds[3];
#elif defined(OV012A_V_G_CITYFACA_NPCSELECTEDIDS_2)
extern unsigned int g_CityFacA_NpcSelectedIds[3];
#else
extern int g_CityFacA_NpcSelectedIds[];
#endif
#if defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_1)
extern CityFacA_Entry_0213ecb4_0212236C g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_2)
extern CityFacA_Slot_021224CC g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_3)
extern char g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_4)
extern const int g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_5)
extern int g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_6)
extern struct CityFacA_Entry_2250_02122250 g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_7)
extern struct CityFacA_Entry_22e4_021222E4 g_CityFacA_NpcCandidateTable[];
#elif defined(OV012A_V_G_CITYFACA_NPCCANDIDATETABLE_8)
extern struct CityFacA_Pair_0212293C g_CityFacA_NpcCandidateTable[4];
#else
extern CityFacA_Entry_021225B0 g_CityFacA_NpcCandidateTable[5];
#endif
#if defined(OV012A_V_G_CITYFACA_SOFTKBDSINGLETON_1)
extern CityFacA_Guard_0212350C g_CityFacA_SoftKbdSingleton;
#elif defined(OV012A_V_G_CITYFACA_SOFTKBDSINGLETON_2)
extern unsigned g_CityFacA_SoftKbdSingleton;
#else
extern struct { void *f[256]; } g_CityFacA_SoftKbdSingleton;
#endif
extern char g_CityFacA_SoftKbdRectStorage[];
extern unsigned char g_CityFacA_SoftKbdCursorInst[];
#if defined(OV012A_V_G_CITYFACA_PASSSCREENINSTANCE_1)
extern unsigned int *g_CityFacA_PassScreenInstance;
#else
extern unsigned char g_CityFacA_PassScreenInstance[];
#endif
extern char g_CityFacA_PassRewardNameBuf[];
extern unsigned char g_CityFacA_CustomShopScrInst[];
extern void *g_CityFacA_ElemSynthInstance;
extern char g_CityFacA_ElemSynthCostBuf[];
extern unsigned char g_CityFacA_ElemSynthWepNameBuf[];
extern unsigned char g_CityFacA_ElemSynthMatNameBuf[];
extern char g_CityFacA_ElemSynthConfirmBuf[];
extern char g_CityFacA_ElemSynthResultBuf[];
extern void *g_CityFacA_FortifyInstance;
extern char g_CityFacA_FortifyCostBuf[];
extern unsigned char g_CityFacA_FortifyWepNameBuf[];
extern char g_CityFacA_FortifyResultBuf[];
extern char g_CityFacA_FortifyConfirmBuf[];
extern unsigned int g_CityFacA_HubPanelSlot0;
extern unsigned int g_CityFacA_HubPanelSlot1;
#if defined(OV012A_V_G_CITYFACA_CUSTOMSHOPDISPOBJ_1)
extern void *g_CityFacA_CustomShopDispObj;
#elif defined(OV012A_V_G_CITYFACA_CUSTOMSHOPDISPOBJ_2)
extern unsigned char g_CityFacA_CustomShopDispObj[];
#else
extern char *g_CityFacA_CustomShopDispObj;
#endif
#if defined(OV012A_V_G_CITYFACA_SHAREDFACILITYCTX_1)
extern unsigned char g_CityFacA_SharedFacilityCtx[];
#else
extern void *g_CityFacA_SharedFacilityCtx;
#endif
extern void *g_CityFacA_BankExitPending;

#ifdef __cplusplus
}

/* ---- CityFacA C++ classes ---- */
#ifdef OV_SELF_0211EBE4
struct CityFacA_Cipher_0211EBE4 {
    virtual ~CityFacA_Cipher_0211EBE4();
};
#endif
#ifdef OV_SELF_02122D80
struct CityFacA_Item_02122D80 {
    inline ~CityFacA_Item_02122D80() { CityFacA_KeyGridFree(this); }
    inline void operator delete(void *p) { psz_delete(p); }
};
#endif
#ifdef OV_SELF_02122D80
struct CityFacA_Sub_02122D80 {
    inline ~CityFacA_Sub_02122D80() {}
    inline void operator delete(void *p) { psz_delete(p); }
};
#endif
#ifdef OV_SELF_02122D80
struct CityFacA_Container_02122D80 {
    CityFacA_Item_02122D80 *items[6];
    CityFacA_Sub_02122D80 *subs[6][4];
};
#endif
#ifdef OV_SELF_021231E4
struct CityFacA_Child1_021231E4 {
    inline ~CityFacA_Child1_021231E4() { CityFacA_SoftKbdLayoutDtor(this); }
    inline void operator delete(void *p) { psz_delete(p); }
};
#endif
#ifdef OV_SELF_021231E4
struct CityFacA_Child2_021231E4 {
    inline ~CityFacA_Child2_021231E4() { SpriteMgr_AttachObject(this); }
    inline void operator delete(void *p) { psz_delete(p); }
};
#endif
#ifdef OV_SELF_02125040
struct CityFacA_Child_02125040 {
    virtual ~CityFacA_Child_02125040();
};
#endif
#ifdef OV_SELF_02125040
struct CityFacA_Self_02125040 {
    int pad0;
    int field_4;
    int field_8[2];
    CityFacA_Child_02125040 *child;
    int field_14;
    int field_18;
};
#endif
#ifdef OV_SELF_02125450
class CityFacA_Res_02125450 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual const char *v3(int);
};
#endif
#ifdef OV_SELF_021259D0
struct CityFacA_Crc_021259D0 {
    unsigned char pad[0x400];
    virtual ~CityFacA_Crc_021259D0();
};
#endif
#endif

#endif /* PSZ_OV012_A_H */
