/* Readable-layer symbol bridges, helpers, and per-TU extern views for
 * overlay ov012 upper third (CityFacC -- Dairon City Facilities: Enemy/Item/
 * PlayRecord/Title Encyclopedia, Title/Photon Collectors, Shop UI, Password Machine).
 */
#ifndef PSZ_OV012_C_H
#define PSZ_OV012_C_H

#include "psz_ov_common.h"

/* ---- Codegen-neutral pointer, volatile, vtable, and MMIO helpers ---- */
typedef void (*CityFacC_VoidFn)(void);

#define OV012C_CCPTR(p)           ((const char *)(p))
#define OV012C_CU8PTR(p)          ((const unsigned char *)(p))
#define OV012C_S8PTR(p)           ((signed char *)(p))
#define OV012C_CS8PTR(p)          ((const signed char *)(p))
#define OV012C_S16PTR(p)          ((short *)(p))
#define OV012C_U16PTR(p)          ((unsigned short *)(p))
#define OV012C_CU16PTR(p)         ((const unsigned short *)(p))
#define OV012C_S32PTR(p)          ((int *)(p))
#define OV012C_CS32PTR(p)         ((const int *)(p))
#define OV012C_U32PTR(p)          ((unsigned int *)(p))
#define OV012C_CU32PTR(p)         ((const unsigned int *)(p))
#define OV012C_LPTR(p)            ((long *)(p))
#define OV012C_ULPTR(p)           ((unsigned long *)(p))
#define OV012C_S64PTR(p)          ((long long *)(p))
#define OV012C_U64PTR(p)          ((unsigned long long *)(p))
#define OV012C_VPPTR(p)           ((void **)(p))
#define OV012C_CVPPTR(p)          ((const void **)(p))
#define OV012C_VPPPTR(p)          ((void ***)(p))
#define OV012C_U8PPTR(p)          ((unsigned char **)(p))
#define OV012C_U32PPTR(p)         ((unsigned int **)(p))
#define OV012C_S32PPTR(p)         ((int **)(p))
#define OV012C_CPPPTR(p)          ((char **)(p))
#define OV012C_VS32PTR(p)         ((volatile int *)(p))
#define OV012C_VU8PTR(p)          ((volatile unsigned char *)(p))
#define OV012C_VOL_PTR(T, p)      ((volatile T *)(p))
#define OV012C_VOL_VAR(T, v)      volatile T v
#define OV012C_VDESTROY(obj)      (((void *(*)(void *))(*(void ***)(obj))[1])(obj))
#define OV012C_VCALL2_U32(obj)    (((void (*)(void *))(*(unsigned **)(obj))[2])(obj))
#define OV012C_BOOL_NEZ(expr)     (((expr) ? 1 : 0) != 0)
#define OV012C_REG_MAIN_BG1CNT_PTR OV_REG_U16_PTR(0x0400000au)
#define OV012C_REG_SUB_BG3CNT      OV_REG_U16(0x0400100eu)

/* ---- ARM9 function symbol bridges ---- */
#define crt_memcpy                             FUN_020014d4
#define FixedMath_Div                          FUN_0200a3a0
#define crt_construct_array                    FUN_0200c394
#define FbMem_ZeroBytes                        FUN_0200c938
#define NNSi_G2dGetCellEntryPtr                FUN_02012914
#define CombatAudio_GetMgr                     FUN_02031a74
#define G8MissionDB_FindRow                    FUN_02031cb8
#define G8FieldMenu_OpenMode                   FUN_02033400
#define Camera3D_Create                        FUN_02033b9c
#define Camera3D_Destroy                       FUN_02033be0
#define EnemyActor_Ctor                        FUN_020352dc
#define StageActor_BaseDtorV5                  FUN_02035518
#define Enemy_InitStatsAndSubObj               FUN_02035598
#define FieldEntity_Show                       FUN_020357e8
#define StageActorTable_BindSlotAnim           FUN_02035880
#define StageActor_SetModelSlot                FUN_020358e8
#define StageStateHost_CtorB                   FUN_0203779c
#define G10_ActorSetWorldPos                   FUN_02038000
#define Participant_SetState                   FUN_02038084
#define PlayerBase_StartAnimBankLoad           FUN_02038404
#define PlayerBase_IsAnimBankLoading           FUN_020387ac
#define BattleItemEntry_Copy                   FUN_02039534
#define BattleItemEntry_Clear                  FUN_0203955c
#define CombatItem_HasSubCategory              FUN_0203a1a8
#define CombatItem_HasCategory                 FUN_0203a820
#define PlayerManager_Create                   FUN_0203e6d8
#define PlayerManager_Destroy                  FUN_0203e70c
#define EnemyResourceCache_LoadSync            FUN_0203fb00
#define StageEvent_StartTrack                  FUN_02040c0c
#define ModelPartList_SetPartVisible           FUN_02043ea4
#define AttachedModel3D_AttachToParent         FUN_02044ec4
#define EffectBank_LoadField                   FUN_0204551c
#define EffectBank_UnloadField                 FUN_02045630
#define ItemModelPool_Init                     FUN_020457f0
#define ItemIdKey_Clear                        FUN_02045848
#define ItemModelPool_Reset                    FUN_02045854
#define ItemIdKey_Copy                         FUN_02045990
#define WeaponModelPool_Init                   FUN_020459c8
#define WeaponModelPool_Reset                  FUN_02045a38
#define WeaponArchive_Acquire                  FUN_0204641c
#define WeaponArchive_Reset                    FUN_0204644c
#define AuraFxSlotSet_ApplyPalette             FUN_020485c8
#define BattleItem_IsGrindAtLimit              FUN_0204daec
#define MagMgr_Startup                         FUN_0204f298
#define MagMgr_Shutdown                        FUN_0204f2d4
#define MagMgr_GetInstance                     FUN_0204f3b8
#define MagMgr_UpdateStage                     FUN_0204f3d4
#define G9WeaponMgr_CreateModel                FUN_0204f400
#define MagMgr_ReleaseRender                   FUN_0204f458
#define MagHolder_HasPrimaryRender             FUN_0204fbb4
#define MagHolder_HasSecondaryRender           FUN_0204fbd0
#define G10_GxSubBg1ScrPtr                     FUN_0205e0c4
#define G2_GetBG3ScrPtr                        FUN_0205e1dc
#define G2_GetBG0CharPtr                       FUN_0205e260
#define G10_GxMainBg3CharPtr                   FUN_0205e40c
#define G2_GetBG0ScrPtr                        FUN_0205e464
#define AT1_MI_CpuFillFast                     FUN_0206557c
#define Upper_Snprintf                         FUN_020662b4
#define vec16_zero                             FUN_02071d0c
#define NetSession_IsReadyForField             FUN_02073434
#define G8InteractPrompt_Get                   FUN_02077930
#define QuestTracker_SetActiveId               FUN_02077d90
#define QuestTracker_GetActiveId               FUN_02077d98
#define G8PopupFont_GetBank                    FUN_02077f3c
#define QuestOverlay_EnsureLoaded              FUN_02077fa4
#define QuestSpriteCache_ReleaseSlot0          FUN_02077fcc
#define G9UiTexMgr_GetGaugeCtx                 FUN_02077fec
#define QuestSpriteCache_EnsureBattle          FUN_02077ff0
#define QuestSpriteCache_ReleaseSlot1          FUN_02078018
#define G9UiTexMgr_GetIconCtx                  FUN_02078038
#define G8PopupFont_GetHandle                  FUN_020780b0
#define QuestSave_GetModeState                 FUN_02078cb8
#define QuestActorFx_Spawn                     FUN_02078dac
#define G8TextHud_GetInstance                  FUN_02079114
#define QuestBanner_CreateGlobal               FUN_02079120
#define QuestBanner_DestroyGlobal              FUN_02079144
#define HudNumber_DrawCounter                  FUN_02079160
#define QuestHud_SpawnToast                    FUN_0207920c
#define ItemParamDB_ReleasePlayerEquip         FUN_0208447c
#define CombatItemDB_GetWeaponGrindRec         FUN_02084568
#define CombatItemDB_GetArmorGrindRec          FUN_020845a8
#define G9PaTable_GetEntry                     FUN_02084798
#define G9Char_ResolveClassIndex               FUN_020848d0
#define ItemDB_MapBonusValue                   FUN_020848e0
#define ItemSlot_HasQuantity                   FUN_02084900
#define ItemParam_GetMaxStackCount             FUN_02084944
#define G8Item_GetMesetaValue                  FUN_020849d4
#define G10_ItemSetStackCount                  FUN_02084a1c
#define G10_LocalPlayerGetId                   FUN_0208546c
#define EquipBag_GetInstance                   FUN_02086e3c
#define SaveMgr_GetActiveRecord                FUN_020870c4
#define SaveSlot_CopySummaryRecord             FUN_020870e8
#define SaveMgr_StartSlotRead                  FUN_02087254
#define Gp3_SaveMgrIsBusy                      FUN_020872c4
#define ItemInfoWin_GetInstance                FUN_02088c7c
#define ItemInfoWin_Create                     FUN_02088c88
#define ItemInfoWin_Destroy                    FUN_02088cac
#define ItemDescPanel_Render                   FUN_02088cd0
#define ItemInfoSlot_CopyAndSetMeta            FUN_02088dd8
#define G8Minimap_CopyBasePos                  FUN_0208971c
#define Weapon_GetElementAdjust                FUN_02089928
#define ItemEquip_IsAllowedForActor            FUN_0208b7d0
#define ItemDesc_GetEquipGroup                 FUN_0208bb6c
#define MsgMgr_LoadBank                        FUN_0208ef48
#define ResourceTable_LookupEntry              FUN_0208efa8
#define MsgMgr_UnloadBank                      FUN_0208efd4
#define Gp2_MsgMgrGetInstance                  FUN_0208f068
#define G10_IconApplyDefaults                  FUN_02090b44
#define StageObjTarget_Dispatch                FUN_02091708
#define G8MissionRow_GetReward                 FUN_020942dc
#define ItemRecord_BuildFromPreset             FUN_02094338
#define G8ItemKey_Hash                         FUN_02098d84
#define ItemDesc_ApplyExtraMod                 FUN_0209bf08
#define ItemText_ReadDesc                      FUN_0209ca50
#define ItemName_FormatFull                    FUN_0209ca8c
#define ItemText_ReadCategoryEntry             FUN_0209cbb8
#define ItemText_ReadPrimaryEntry              FUN_0209cbe4
#define ItemDesc_LookupEntry                   FUN_0209e0b0
#define PlayRecord_GetActive                   FUN_020a0ce8
#define SaveStats_SyncInventoryRecs            FUN_020a0d10
#define PlayRecord_ResetTrackerRange           FUN_020a11b4
#define ItemCatalog_CountCategory              FUN_020a1320
#define ItemCatalog_CalcCompletionPct          FUN_020a1368
#define TitleFlag_IsSet                        FUN_020a1580
#define G2_SetVisiblePlaneMask                 FUN_020a45a4
#define G8ActionMgr_LookupEntry                FUN_020b00ac
#define ItemBag_HasItem                        FUN_020b025c
#define G8Inventory_AddItem                    FUN_020b028c
#define ItemBag_TryEquipSlot                   FUN_020b03bc
#define Inventory_SetSlotCountV3               FUN_020b0450
#define ItemBag_CountOccupied                  FUN_020b0494
#define ItemBag_AdjustCapacity                 FUN_020b04d0
#define ItemBag_FindByKey                      FUN_020b04f4
#define TechDisk_CanLearn                      FUN_020b707c
#define TaskNode_Ctor                          FUN_020b9cb0
#define TaskNode_CtorAlt                       FUN_020b9cf4
#define TaskMgrBase_Dtor                       FUN_020b9e28
#define AsyncTask_MatchesId                    FUN_020ba028
#define Rel_ResolveTable                       FUN_020ba440
#define psz_new                                FUN_020ba894
#define psz_new_array                          FUN_020ba8a0
#define psz_delete                             FUN_020ba8ac
#define psz_delete_buf                         FUN_020ba8b4
#define HeapSys_AllocSmall                     FUN_020ba918
#define psz_free_secondary                     FUN_020ba940
#define Pad_IsRepeatPressed                    FUN_020bbf6c
#define Pad_IsHeld                             FUN_020bbf94
#define InputPad_TestHeldMask                  FUN_020bbfa8
#define NARC_Ctor                              FUN_020bc2dc
#define NARC_LoadAsync                         FUN_020bc418
#define NARC_GetFileByIndex                    FUN_020bc508
#define Col2DMgr_Create                        FUN_020be404
#define Col2DMgr_Destroy                       FUN_020be428
#define WifiRoster_GetStatusBlockPtr           FUN_020c0788
#define FriendRoster_FindByFriendId            FUN_020c1190
#define RangeState_Create                      FUN_020c149c
#define RangeState_NullDtor                    FUN_020c14dc
#define StageAudio_PlayCue                     FUN_020c193c
#define G2dResMgr_GetInstance                  FUN_020c1fc8
#define Res2d_LoadIndexedPalette               FUN_020c23bc
#define SpriteSlot_ClearEntry                  FUN_020c242c
#define G10_GfxLoadSubAsset                    FUN_020c2438
#define G2dResMgr_IsSlotReady                  FUN_020c2608
#define G2dResMgr_ReleaseHandle                FUN_020c2624
#define G2dResMgr_FindNode                     FUN_020c2680
#define G2dBgLayer_Ctor                        FUN_020c2b50
#define UiV6_TouchMenuBaseDtor                 FUN_020c2b68
#define G2dBgLayer_LoadSync                    FUN_020c2b84
#define ScreenFade_Start                       FUN_020c2d94
#define ScreenFade_IsChannelIdle               FUN_020c2e14
#define ScreenFade_IsAnyActive                 FUN_020c2e38
#define SubHudSprite_Submit                    FUN_020c32b4
#define G9UiIcon_DrawAt                        FUN_020c331c
#define PaletteFade_Ctor                       FUN_020c3564
#define PaletteFade_NullCallback               FUN_020c3578
#define TextCanvas_InitFromDesc                FUN_020c35d4
#define TextLayer_DrawControlStr               FUN_020c3788
#define TextBoxCanvas_ClearSurface             FUN_020c38f0
#define PSZ_StrCopyPadControl1                 FUN_020c3f00
#define PSZ_StrNLen                            FUN_020c3f6c
#define TextFmt_Printf                         FUN_020c3f90
#define PSZ_Str16_Init                         FUN_020c4434
#define TextTag_CopyNarrow                     FUN_020c4450

/* ---- Overlay 12 external function symbol bridges ---- */
#define CityFacC_ScrollList_Reset              FUN_overlay_12__0211f17c
#define CityFacC_ScrollList_Init               FUN_overlay_12__0211f870
#define CityFacC_ScrollList_ClampSelection     FUN_overlay_12__0211f880
#define CityFacC_MsgPopup_FormatPrintf         FUN_overlay_12__02121ef8
#define CityFacC_MsgPopup_IsBusy               FUN_overlay_12__02121f78
#define CityFacC_MsgPopup_ShowByKey            FUN_overlay_12__02121fc8
#define CityFacC_MissionEntry_Ctor             FUN_overlay_12__021228bc
#define CityFacC_MissionEntry_ResetAll         FUN_overlay_12__0212293c
#define CityFacC_ShopList_IsBusy               FUN_overlay_12__021262f8
#define CityFacC_Text_CalcNarrowWidth          FUN_overlay_12__02129c70
#define CityFacC_BgPanel_LoadSync              FUN_overlay_12__0212c694
#define CityFacC_BgPanel_SetMode               FUN_overlay_12__0212c6b4
#define CityFacC_TextCanvas_Create             FUN_overlay_12__0212c824
#define CityFacC_TextCanvas_Destroy            FUN_overlay_12__0212c84c
#define CityFacC_TextCanvas_DrawControlStr     FUN_overlay_12__0212c8f8
#define CityFacC_TextCanvas_DrawWideStr        FUN_overlay_12__0212c94c
#define CityFacC_TextCanvas_FillRect           FUN_overlay_12__0212c978
#define CityFacC_TextCanvas_Clear              FUN_overlay_12__0212c9a0
#define CityFacC_TextCanvas_ReinitSurface      FUN_overlay_12__0212c9b8
#define CityFacC_TextCanvas_ClearSubBg         FUN_overlay_12__0212ca04
#define CityFacC_CatalogData_GetTitleInfo      FUN_overlay_12__0212cbd0
#define CityFacC_CatalogData_GetEnemyIds       FUN_overlay_12__0212cbe4
#define CityFacC_CatalogData_GetTitleTable     FUN_overlay_12__0212cbf0
#define CityFacC_CatalogData_GetRewardTable    FUN_overlay_12__0212cbfc
#define CityFacC_CatalogText_Lookup            FUN_overlay_12__0212d268
#define CityFacC_RewardTable_GetForClass       FUN_overlay_12__0212d2a8
#define CityFacC_ItemCatalog_CountDiscovered   FUN_overlay_12__0212d2e8
#define CityFacC_ItemCatalog_HasDiscoveredKey  FUN_overlay_12__0212d354
#define CityFacC_TitleFlags_MarkBit            FUN_overlay_12__0212d3fc
#define CityFacC_FriendRecord_ClearEntry       FUN_overlay_12__0212d42c
#define CityFacC_FriendRecord_CountActive      FUN_overlay_12__0212d454
#define CityFacC_ScrollBar_DrawTop             FUN_overlay_12__0212d470
#define CityFacC_ScrollBar_Draw                FUN_overlay_12__0212d488
#define CityFacC_ListCursor_DrawArrow          FUN_overlay_12__0212d51c
#define CityFacC_Completion_DrawPercent        FUN_overlay_12__0212d570
#define CityFacC_CounterBanner_Draw            FUN_overlay_12__0212d598
#define CityFacC_TextCanvas_DrawCentered       FUN_overlay_12__0212d63c
#define CityFacC_WifiStatusIcon_Draw           FUN_overlay_12__0212d710
#define CityFacC_Viewer3D_EnterDisplay         FUN_overlay_12__0212d7b8
#define CityFacC_Viewer3D_ExitDisplay          FUN_overlay_12__0212d844
#define CityFacC_ScrollList_GetPageStep        FUN_overlay_12__0212e340
#define CityFacC_EnemyViewer_UnloadModel       FUN_overlay_12__0212f454
#define CityFacC_TitleReward_OnDialogResult    FUN_overlay_12__021319d8
#define CityFacC_ShopSubobj_Init               FUN_overlay_12__02134a0c
#define CityFacC_ShopBuy_CancelDialog          FUN_overlay_12__02134fc0
#define CityFacC_ShopUi_DrawHeaderAlt          FUN_overlay_12__02135300
#define CityFacC_ShopSell_ConfirmDialog        FUN_overlay_12__02135bc4
#define CityFacC_ShopSell_CancelDialog         FUN_overlay_12__02135bec
#define CityFacC_PhotonColl_CancelDialog       FUN_overlay_12__0213611c
#define CityFacC_PhotonColl_OnResultClose      FUN_overlay_12__02136160
#define CityFacC_FacTask_StartFadeOutCore      func_02131fd8

/* ---- Overlay 12 upper-third (CityFacC) function symbol bridges ---- */
#define CityFacC_EnemyViewer_GetEntryId        FUN_overlay_12__0212f49c
#define CityFacC_EnemyViewer_HostDelDtor       FUN_overlay_12__0212f4a8
#define CityFacC_EnemyViewer_StepState         FUN_overlay_12__0212f4bc
#define CityFacC_EnemyViewer_LoadUiAssets      FUN_overlay_12__0212f5b8
#define CityFacC_EnemyViewer_Init3DScene       FUN_overlay_12__0212f618
#define CityFacC_EnemyViewer_Shutdown3DScene   FUN_overlay_12__0212f698
#define CityFacC_EnemyViewer_SpawnSelectedModel FUN_overlay_12__0212f6e0
#define CityFacC_EnemyViewer_TryOpenBossPreview FUN_overlay_12__0212f888
#define CityFacC_EnemyViewer_CreateStateHost   FUN_overlay_12__0212f8c0
#define CityFacC_EnemyViewer_HostDtor          FUN_overlay_12__0212f8d4
#define CityFacC_ItemCatalog_Spawn             FUN_overlay_12__0212f8e0
#define CityFacC_ItemCatalog_Ctor              FUN_overlay_12__0212f904
#define CityFacC_ItemCatalog_Dtor              FUN_overlay_12__0212f9e0
#define CityFacC_ItemCatalog_DelDtor           FUN_overlay_12__0212fa3c
#define CityFacC_ItemCatalog_EnterCategoryList FUN_overlay_12__0212faa0
#define CityFacC_ItemCatalog_EnterItemList     FUN_overlay_12__0212fb0c
#define CityFacC_ItemCatalog_UpdateInput       FUN_overlay_12__0212fc08
#define CityFacC_ItemCatalog_StepListCursor    FUN_overlay_12__0212fc60
#define CityFacC_ItemCatalog_UpdateModelView   FUN_overlay_12__0212fd1c
#define CityFacC_ItemCatalog_Render            FUN_overlay_12__0212ffc4
#define CityFacC_ItemCatalog_DrawHeaderTab     FUN_overlay_12__02130000
#define CityFacC_ItemCatalog_DrawCategoryList  FUN_overlay_12__02130048
#define CityFacC_ItemCatalog_DrawItemList      FUN_overlay_12__02130150
#define CityFacC_ItemCatalog_OnConfirm         FUN_overlay_12__021302b4
#define CityFacC_ItemCatalog_GetBackFadeChannel FUN_overlay_12__02130314
#define CityFacC_ItemCatalog_OnCancel          FUN_overlay_12__02130324
#define CityFacC_ItemCatalog_OnToggleView      FUN_overlay_12__02130358
#define CityFacC_ItemCatalog_StepState         FUN_overlay_12__02130388
#define CityFacC_ItemCatalog_ReleaseMagPreview FUN_overlay_12__02130468
#define CityFacC_ItemCatalog_Enter3DPreview    FUN_overlay_12__02130494
#define CityFacC_ItemCatalog_Exit3DPreview     FUN_overlay_12__021305d0
#define CityFacC_ItemCatalog_Load2DView        FUN_overlay_12__02130644
#define CityFacC_ItemCatalog_ToggleCamZoom     FUN_overlay_12__02130684
#define CityFacC_ItemCatalog_StepCamZoom       FUN_overlay_12__021306c0
#define CityFacC_PlayRecord_Spawn              FUN_overlay_12__0213079c
#define CityFacC_PlayRecord_Ctor               FUN_overlay_12__021307c0
#define CityFacC_PlayRecord_Dtor               FUN_overlay_12__0213088c
#define CityFacC_PlayRecord_DelDtor            FUN_overlay_12__021308a8
#define CityFacC_PlayRecord_EnterCategoryList  FUN_overlay_12__021308c8
#define CityFacC_PlayRecord_EnterRecordList    FUN_overlay_12__02130928
#define CityFacC_PlayRecord_UpdateInput        FUN_overlay_12__02130964
#define CityFacC_PlayRecord_Render             FUN_overlay_12__02130a4c
#define CityFacC_PlayRecord_DrawHeaderTab      FUN_overlay_12__02130a88
#define CityFacC_PlayRecord_DrawCategoryList   FUN_overlay_12__02130ab8
#define CityFacC_PlayRecord_DrawRecordList     FUN_overlay_12__02130bbc
#define CityFacC_PlayRecord_OnConfirm          FUN_overlay_12__02130da4
#define CityFacC_PlayRecord_OnCancel           FUN_overlay_12__02130ddc
#define CityFacC_PlayRecord_StepState          FUN_overlay_12__02130e04
#define CityFacC_TitleList_Spawn               FUN_overlay_12__02130e60
#define CityFacC_TitleList_Ctor                FUN_overlay_12__02130e84
#define CityFacC_TitleList_Dtor                FUN_overlay_12__02130f50
#define CityFacC_TitleList_DelDtor             FUN_overlay_12__02130f6c
#define CityFacC_TitleList_UpdateInput         FUN_overlay_12__02130f8c
#define CityFacC_TitleList_Render              FUN_overlay_12__0213105c
#define CityFacC_TitleList_HasUnlockedId       FUN_overlay_12__021311f0
#define CityFacC_TitleList_OnCancel            FUN_overlay_12__02131224
#define CityFacC_TitleList_StepState           FUN_overlay_12__02131240
#define CityFacC_TitleReward_Spawn             FUN_overlay_12__0213129c
#define CityFacC_TitleReward_Ctor              FUN_overlay_12__021312d0
#define CityFacC_TitleReward_Dtor              FUN_overlay_12__02131330
#define CityFacC_TitleReward_DelDtor           FUN_overlay_12__02131358
#define CityFacC_TitleReward_RebuildList       FUN_overlay_12__02131388
#define CityFacC_TitleReward_Update            FUN_overlay_12__02131448
#define CityFacC_TitleReward_UpdateInput       FUN_overlay_12__02131464
#define CityFacC_TitleReward_WaitSaveDone      FUN_overlay_12__02131534
#define CityFacC_TitleReward_Render            FUN_overlay_12__0213156c
#define CityFacC_TitleReward_ShowDialog        FUN_overlay_12__02131668
#define CityFacC_TitleReward_OnConfirm         FUN_overlay_12__021316c4
#define CityFacC_TitleReward_ClaimSelected     FUN_overlay_12__02131708
#define CityFacC_TitleReward_CloseDialog       FUN_overlay_12__021319b0
#define CityFacC_TitleReward_OnCancel          FUN_overlay_12__02131a04
#define CityFacC_TitleReward_StepState         FUN_overlay_12__02131a5c
#define CityFacC_TitleReward_MarkDirty         FUN_overlay_12__02131ab0
#define CityFacC_SpriteMgr_UnloadAll           FUN_overlay_12__02131abc
#define CityFacC_SpriteMgr_GetHandle           FUN_overlay_12__02131ad0
#define CityFacC_SpriteMgr_UnloadSlot          FUN_overlay_12__02131aec
#define CityFacC_SpriteMgr_LoadSlot            FUN_overlay_12__02131b10
#define CityFacC_SpriteMgr_LoadPalette         FUN_overlay_12__02131b48
#define CityFacC_SpriteMgr_Create              FUN_overlay_12__02131b70
#define CityFacC_SpriteMgr_Destroy             FUN_overlay_12__02131b98
#define CityFacC_SpriteMgr_Ctor                FUN_overlay_12__02131bbc
#define CityFacC_SpriteMgr_Dtor                FUN_overlay_12__02131bd4
#define CityFacC_SpriteMgr_LoadAsset           FUN_overlay_12__02131c00
#define CityFacC_SpriteMgr_ReleaseHandle       FUN_overlay_12__02131c30
#define CityFacC_SpriteMgr_ApplyCommonCells    FUN_overlay_12__02131c58
#define CityFacC_SpriteMgr_PatchCellList       FUN_overlay_12__02131c80
#define CityFacC_SpriteMgr_PatchCellsForHandle FUN_overlay_12__02131cf4
#define CityFacC_SpriteMgr_MergeCellAttr       FUN_overlay_12__02131d68
#define CityFacC_FacTask_Ctor                  FUN_overlay_12__02131d80
#define CityFacC_FacTask_DtorA                 FUN_overlay_12__02131db4
#define CityFacC_FacTask_DelDtor               FUN_overlay_12__02131dc0
#define CityFacC_FacTask_DtorB                 FUN_overlay_12__02131dd4
#define CityFacC_FacTask_Tick                  FUN_overlay_12__02131de0
#define CityFacC_FacTask_WaitFadeIn            FUN_overlay_12__02131e48
#define CityFacC_FacTask_WaitFadeOut           FUN_overlay_12__02131e64
#define CityFacC_FacTask_PollButtons           FUN_overlay_12__02131e78
#define CityFacC_FacTask_InvokeDestroy         FUN_overlay_12__02131f88
#define CityFacC_FacTask_IsTopMost             FUN_overlay_12__02131f94
#define CityFacC_FacTask_StartFadeOut          FUN_overlay_12__02131fd0
#define CityFacC_FacTask_StartFadeIn           FUN_overlay_12__02131ff8
#define CityFacC_FacTask_RestartFadeIn         FUN_overlay_12__02132014
#define CityFacC_FacTask_FindChildById         FUN_overlay_12__02132020
#define CityFacC_ShopItem_GetIconIndex         FUN_overlay_12__0213205c
#define CityFacC_ShopItem_LookupBaseIcon       FUN_overlay_12__021320d4
#define CityFacC_ShopItem_DrawIconAndBadges    FUN_overlay_12__02132130
#define CityFacC_ShopItem_InitPhotonDropKey    FUN_overlay_12__021321f4
#define CityFacC_ShopItem_GetPhotonDropCount   FUN_overlay_12__0213220c
#define CityFacC_ShopItem_GetInventoryQty      FUN_overlay_12__0213221c
#define CityFacC_ShopItem_CheckEquipReq        FUN_overlay_12__02132254
#define CityFacC_ShopItem_IsTechLearned        FUN_overlay_12__0213233c
#define CityFacC_ShopList_IsActive             FUN_overlay_12__02132390
#define CityFacC_ShopList_AddEntryGlobal       FUN_overlay_12__021323b0
#define CityFacC_ShopList_AddEntry             FUN_overlay_12__021323d0
#define CityFacC_ShopList_ClearAllTabs         FUN_overlay_12__02132410
#define CityFacC_ShopList_ResetTabScrolls      FUN_overlay_12__02132444
#define CityFacC_ShopList_RequestClose         FUN_overlay_12__02132478
#define CityFacC_ShopList_Create               FUN_overlay_12__0213248c
#define CityFacC_ShopList_InitTabBuffer        FUN_overlay_12__021324cc
#define CityFacC_ShopList_Ctor                 FUN_overlay_12__02132500
#define CityFacC_ShopList_Dtor                 FUN_overlay_12__0213265c
#define CityFacC_ShopList_DelDtor              FUN_overlay_12__0213268c
#define CityFacC_ShopList_UpdateInput          FUN_overlay_12__021326c4
#define CityFacC_ShopList_CloseOrFade          FUN_overlay_12__02132818
#define CityFacC_ShopList_Render               FUN_overlay_12__02132838
#define CityFacC_ShopList_DrawScrollBar        FUN_overlay_12__02132aa4
#define CityFacC_ShopList_DrawCursorBar        FUN_overlay_12__02132b50
#define CityFacC_ShopList_DrawTabHeaders       FUN_overlay_12__02132ba0
#define CityFacC_ShopList_DrawTabArrows        FUN_overlay_12__02132c80
#define CityFacC_ShopList_DrawHeldCount        FUN_overlay_12__02132d0c
#define CityFacC_ShopList_OnConfirm            FUN_overlay_12__02132e30
#define CityFacC_ShopList_OnCancel             FUN_overlay_12__02132f70
#define CityFacC_ShopList_ClearTextRect        FUN_overlay_12__02132f94
#define CityFacC_ShopList_StepState            FUN_overlay_12__02132fb4
#define CityFacC_ShopList_MarkDirty            FUN_overlay_12__0213300c
#define CityFacC_ShopList_ResetAuxData         FUN_overlay_12__02133018
#define CityFacC_ShopList_InsertSorted         FUN_overlay_12__0213302c
#define CityFacC_ShopList_CopyAuxData          FUN_overlay_12__02133110
#define CityFacC_ShopList_ClearTab             FUN_overlay_12__0213312c
#define CityFacC_ShopList_CalcSortKey          FUN_overlay_12__02133150
#define CityFacC_ShopList_CompareTechLevel     FUN_overlay_12__021331fc
#define CityFacC_ShopList_SaveTabScroll        FUN_overlay_12__02133228
#define CityFacC_ShopList_LoadTabScroll        FUN_overlay_12__0213323c
#define CityFacC_QtyPopup_Create               FUN_overlay_12__02133264
#define CityFacC_QtyPopup_Ctor                 FUN_overlay_12__02133290
#define CityFacC_QtyPopup_DestroyGlobal        FUN_overlay_12__02133360
#define CityFacC_QtyPopup_Dtor                 FUN_overlay_12__02133374
#define CityFacC_QtyPopup_DelDtor              FUN_overlay_12__02133394
#define CityFacC_QtyPopup_UpdateInput          FUN_overlay_12__021333b8
#define CityFacC_QtyPopup_Render               FUN_overlay_12__021334bc
#define CityFacC_QtyPopup_DrawArrows           FUN_overlay_12__02133580
#define CityFacC_QtyPopup_TriggerArrowAnim     FUN_overlay_12__0213366c
#define CityFacC_QtyPopup_GetDigitStep         FUN_overlay_12__02133684
#define CityFacC_QtyPopup_OnConfirm            FUN_overlay_12__0213369c
#define CityFacC_QtyPopup_OnCancel             FUN_overlay_12__021336ec
#define CityFacC_ShopInfoWin_CreateStandard    FUN_overlay_12__02133744
#define CityFacC_ShopInfoWin_CreateExtended    FUN_overlay_12__02133774
#define CityFacC_ShopInfoWin_InitPlayerProxy   FUN_overlay_12__021337a4
#define CityFacC_ShopInfoWin_Ctor              FUN_overlay_12__0213381c
#define CityFacC_ShopInfoWin_Dtor              FUN_overlay_12__02133918
#define CityFacC_ShopInfoWin_DelDtor           FUN_overlay_12__021339dc
#define CityFacC_ShopInfoWin_DestroyGlobal     FUN_overlay_12__02133aa4
#define CityFacC_ShopInfoWin_ClearSurfaces     FUN_overlay_12__02133ac4
#define CityFacC_ShopInfoWin_StepState         FUN_overlay_12__02133b2c
#define CityFacC_ShopInfoWin_DrawPriceBar      FUN_overlay_12__02133c44
#define CityFacC_ShopInfoWin_DrawDetailText    FUN_overlay_12__02133d48
#define CityFacC_ShopInfoWin_SetItem           FUN_overlay_12__02133ec4
#define CityFacC_ShopInfoWin_DrawFrameSprite   FUN_overlay_12__02133fc0
#define CityFacC_ShopInfoWin_IsReady           FUN_overlay_12__02134000
#define CityFacC_ShopInfoWin_CanEquipItem      FUN_overlay_12__02134020
#define CityFacC_ShopInfoWin_GetEquipGroup     FUN_overlay_12__02134074
#define CityFacC_ShopInfoWin_LoadPanelGfx      FUN_overlay_12__02134090
#define CityFacC_ShopInfoWin_UnloadPanelGfx    FUN_overlay_12__021340d0
#define CityFacC_ShopInfoWin_RenderPanel       FUN_overlay_12__021340fc
#define CityFacC_ShopStock_IsSpecialWeapon     FUN_overlay_12__0213417c
#define CityFacC_ShopStock_ClampPercentA       FUN_overlay_12__0213419c
#define CityFacC_ShopStock_ClampPercentB       FUN_overlay_12__021341a8
#define CityFacC_ShopStock_SetLootOverride     FUN_overlay_12__021341d4
#define CityFacC_ShopStock_ClearLootOverride   FUN_overlay_12__021341f0
#define CityFacC_ShopStock_GetShopKind         FUN_overlay_12__021341fc
#define CityFacC_ShopStock_PollState           FUN_overlay_12__02134214
#define CityFacC_ShopStock_FinishNarcLoad      FUN_overlay_12__02134238
#define CityFacC_ShopStock_GenerateStock       FUN_overlay_12__02134274
#define CityFacC_ShopStock_RollItemMods        FUN_overlay_12__02134428
#define CityFacC_ShopStock_GetStockEntry       FUN_overlay_12__021344bc
#define CityFacC_ShopStock_GetStockCount       FUN_overlay_12__021344e4
#define CityFacC_ShopStock_GetSellPriceGlobal  FUN_overlay_12__021344f8
#define CityFacC_ShopStock_CalcItemPrice       FUN_overlay_12__02134514
#define CityFacC_ShopStock_FindPriceCategory   FUN_overlay_12__02134550
#define CityFacC_ShopStock_FindPriceEntry      FUN_overlay_12__021345c4
#define CityFacC_ShopStock_ApplyPriceModifiers FUN_overlay_12__021345f8
#define CityFacC_ShopStock_ClearEntry          FUN_overlay_12__02134764
#define CityFacC_ShopStock_Create              FUN_overlay_12__02134784
#define CityFacC_ShopStock_Ctor                FUN_overlay_12__021347ac
#define CityFacC_ShopStock_Destroy             FUN_overlay_12__02134810
#define CityFacC_ShopStock_Dtor                FUN_overlay_12__02134834
#define CityFacC_ShopStock_SetShopFlag         FUN_overlay_12__02134868
#define CityFacC_ShopStock_IsNetFieldReady     FUN_overlay_12__02134874
#define CityFacC_ShopStock_CanLeaveShop        FUN_overlay_12__02134888
#define CityFacC_ShopBg_Ctor                   FUN_overlay_12__02134a14
#define CityFacC_ShopBg_Dtor                   FUN_overlay_12__02134a20
#define CityFacC_ShopBg_LoadMainBg             FUN_overlay_12__02134a34
#define CityFacC_ShopBg_ClearMainBg3           FUN_overlay_12__02134a58
#define CityFacC_ShopBg_LoadSubBg              FUN_overlay_12__02134a90
#define CityFacC_ShopCommon_IsPhotonItem       FUN_overlay_12__02134ae8
#define CityFacC_ShopCommon_BuildPhotonKey     FUN_overlay_12__02134b30
#define CityFacC_ShopMsg_LoadBank              FUN_overlay_12__02134b68
#define CityFacC_ShopMsg_UnloadBank            FUN_overlay_12__02134b90
#define CityFacC_ShopBuy_Ctor                  FUN_overlay_12__02134bac
#define CityFacC_ShopBuy_Open                  FUN_overlay_12__02134bdc
#define CityFacC_ShopBuy_Update                FUN_overlay_12__02134c60
#define CityFacC_ShopBuy_PopulateList          FUN_overlay_12__02134ca0
#define CityFacC_ShopBuy_OnSelectItem          FUN_overlay_12__02134d70
#define CityFacC_ShopBuy_ValidatePurchase      FUN_overlay_12__02134f0c
#define CityFacC_ShopBuy_ConfirmPurchase       FUN_overlay_12__02134f8c
#define CityFacC_ShopBuy_ExecutePurchase       FUN_overlay_12__02134fe0
#define CityFacC_ShopUi_DrawHeaderDefault      FUN_overlay_12__02135084
#define CityFacC_ShopUi_DrawFooterText         FUN_overlay_12__02135094
#define CityFacC_ShopUi_DrawCenteredText       FUN_overlay_12__021350a4
#define CityFacC_ShopUi_DrawShopTitleAndHelp   FUN_overlay_12__021350cc
#define CityFacC_ShopMsg_LookupEntry           FUN_overlay_12__02135118
#define CityFacC_ShopUi_InitSprites            FUN_overlay_12__02135140
#define CityFacC_ShopUi_DestroySprites         FUN_overlay_12__02135160
#define CityFacC_ShopUi_OpenDialog             FUN_overlay_12__02135168
#define CityFacC_ShopUi_CloseDialog            FUN_overlay_12__021351e0
#define CityFacC_ShopUi_DrawFacilityIcon       FUN_overlay_12__021351fc
#define CityFacC_ShopUi_MapKindToMsgGroup      FUN_overlay_12__02135270
#define CityFacC_ShopMsg_LookupShopText        FUN_overlay_12__021352a8
#define CityFacC_ShopUi_DrawCurrencyAndBag     FUN_overlay_12__02135338
#define CityFacC_ShopBuy_CreateGlobal          FUN_overlay_12__02135430
#define CityFacC_ShopBuy_GetGlobal             FUN_overlay_12__02135454
#define CityFacC_ShopBuy_DestroyGlobal         FUN_overlay_12__02135464
#define CityFacC_ShopScene_Ctor                FUN_overlay_12__021354a4
#define CityFacC_ShopScene_Dtor                FUN_overlay_12__021354f4
#define CityFacC_ShopScene_LoadAssets          FUN_overlay_12__02135544
#define CityFacC_ShopScene_UnloadAssets        FUN_overlay_12__0213559c
#define CityFacC_ShopScene_Update              FUN_overlay_12__021355ec
#define CityFacC_ShopScene_PollMenuInput       FUN_overlay_12__02135750
#define CityFacC_ShopScene_DrawMenuLabels      FUN_overlay_12__021357b0
#define CityFacC_ShopScene_DrawMenuButtons     FUN_overlay_12__02135808
#define CityFacC_ShopScene_LoadMainBg          FUN_overlay_12__02135864
#define CityFacC_ShopScene_ClearMainBg3        FUN_overlay_12__021358b4
#define CityFacC_ShopSell_Ctor                 FUN_overlay_12__021358ec
#define CityFacC_ShopSell_Open                 FUN_overlay_12__02135924
#define CityFacC_ShopSell_Update               FUN_overlay_12__021359a4
#define CityFacC_ShopSell_PopulateList         FUN_overlay_12__021359e4
#define CityFacC_ShopSell_OnSelectItem         FUN_overlay_12__02135a80
#define CityFacC_ShopSell_ValidateSale         FUN_overlay_12__02135b54
#define CityFacC_ShopSell_ExecuteSale          FUN_overlay_12__02135c00
#define CityFacC_ShopSell_LookupMsg            FUN_overlay_12__02135c50
#define CityFacC_ShopSell_CreateGlobal         FUN_overlay_12__02135c88
#define CityFacC_ShopSell_GetGlobal            FUN_overlay_12__02135cac
#define CityFacC_ShopSell_DestroyGlobal        FUN_overlay_12__02135cbc
#define CityFacC_PhotonColl_Ctor               FUN_overlay_12__02135cfc
#define CityFacC_PhotonColl_Dtor               FUN_overlay_12__02135da4
#define CityFacC_PhotonColl_Update             FUN_overlay_12__02135dd4
#define CityFacC_PhotonColl_SetListFlag        FUN_overlay_12__02135e68
#define CityFacC_PhotonColl_PopulateList       FUN_overlay_12__02135e7c
#define CityFacC_PhotonColl_BuildItemKey       FUN_overlay_12__02135f68
#define CityFacC_PhotonColl_OnSelectItem       FUN_overlay_12__02135f78
#define CityFacC_PhotonColl_ValidateExchange   FUN_overlay_12__0213602c
#define CityFacC_PhotonColl_ConfirmExchange    FUN_overlay_12__021360f0
#define CityFacC_PhotonColl_FinishExchange     FUN_overlay_12__02136134
#define CityFacC_PhotonColl_ExecuteExchange    FUN_overlay_12__0213617c
#define CityFacC_PhotonColl_CreateGlobal       FUN_overlay_12__02136278
#define CityFacC_PhotonColl_DestroyGlobal      FUN_overlay_12__021362a0
#define CityFacC_PassMsg_LookupEntry           FUN_overlay_12__021362c4
#define CityFacC_PassMsg_LoadBanks             FUN_overlay_12__021362f4
#define CityFacC_PassMsg_UnloadBanks           FUN_overlay_12__02136344
#define CityFacC_PassReward_CreateGlobal       FUN_overlay_12__02136380
#define CityFacC_PassReward_ClearSlot          FUN_overlay_12__021363a4
#define CityFacC_PassReward_Ctor               FUN_overlay_12__021363c4
#define CityFacC_PassReward_DestroyGlobal      FUN_overlay_12__021363e8
#define CityFacC_PassReward_UpdateGlobal       FUN_overlay_12__02136404
#define CityFacC_PassReward_Update             FUN_overlay_12__0213641c
#define CityFacC_PassReward_PrepareDelivery    FUN_overlay_12__0213643c
#define CityFacC_PassReward_ClearPopupFlag     FUN_overlay_12__0213658c
#define CityFacC_PassReward_FormatDecimal      FUN_overlay_12__021365a4
#define CityFacC_PassReward_LoadMissionRewards FUN_overlay_12__02136600
#define CityFacC_PassReward_IsPopupBusy        FUN_overlay_12__021366c0
#define CityFacC_PassReward_GrantAll           FUN_overlay_12__021366d4
#define CityFacC_FacDialog_Exists              FUN_overlay_12__021367f4
#define CityFacC_FacDialog_DestroyById         FUN_overlay_12__02136808
#define CityFacC_FacDialog_UpdateById          FUN_overlay_12__02136818
#define CityFacC_FacDialog_Spawn               FUN_overlay_12__0213682c
#define CityFacC_FacDialog_Ctor                FUN_overlay_12__02136854
#define CityFacC_FacDialog_Configure           FUN_overlay_12__0213689c
#define CityFacC_FacDialog_Dtor                FUN_overlay_12__02136910
#define CityFacC_FacDialog_DelDtor             FUN_overlay_12__0213691c
#define CityFacC_FacDialog_UpdateInput         FUN_overlay_12__02136930
#define CityFacC_FacDialog_Render              FUN_overlay_12__021369ac
#define CityFacC_FacDialog_MeasureText         FUN_overlay_12__02136ba0
#define CityFacC_FacDialog_OnConfirm           FUN_overlay_12__02136bec
#define CityFacC_FacDialog_OnCancel            FUN_overlay_12__02136c44
#define CityFacC_ItemStat_DrawPageTabs         FUN_overlay_12__02136c84
#define CityFacC_ItemStat_UpdateAndRender      FUN_overlay_12__02136db8
#define CityFacC_ItemStat_DrawPage0Stats       FUN_overlay_12__02136e04
#define CityFacC_ItemStat_DrawPage1Resists     FUN_overlay_12__021370e0
#define CityFacC_ItemStat_DrawPage2Extra       FUN_overlay_12__02137178
#define CityFacC_ItemStat_PollPageSwitch       FUN_overlay_12__0213738c
#define CityFacC_ItemStat_DrawClassIcons       FUN_overlay_12__02137420
#define CityFacC_ItemStat_DrawRarityStars      FUN_overlay_12__02137508
#define CityFacC_ItemStat_GetPageCount         FUN_overlay_12__02137564
#define CityFacC_ItemStat_DrawBankLabel        FUN_overlay_12__02137578
#define CityFacC_AltShop_Ctor                  FUN_overlay_12__021375b8
#define CityFacC_AltShop_Dtor                  FUN_overlay_12__021375f8
#define CityFacC_AltShop_LoadAssets            FUN_overlay_12__02137648
#define CityFacC_AltShop_UnloadAssets          FUN_overlay_12__021376a0
#define CityFacC_AltShop_Update                FUN_overlay_12__021376f0
#define CityFacC_AltShop_DrawMenuButtons       FUN_overlay_12__0213785c
#define CityFacC_AltShop_PollMenuInput         FUN_overlay_12__021378d8
#define CityFacC_AltShop_DrawMenuLabels        FUN_overlay_12__02137a24
#define CityFacC_AltShop_LoadMainBg            FUN_overlay_12__02137ab0
#define CityFacC_AltShop_ClearMainBg3          FUN_overlay_12__02137b00
#define CityFacC_StaticInit_MissionEntries     FUN_overlay_12__0213c180
#define CityFacC_StaticInit_ShopSubobject      FUN_overlay_12__0213c19c

/* ---- ARM9 data global symbol bridges ---- */
#define g_PlayerProfileVtableV4                DAT_020fc770
#define g_FaAppReceiverPtr                     DAT_02101dd4
#define g_FieldSignalMgr                       DAT_02108c68
#define g_ResMgr                               DAT_02108c84
#define g_StageResourceMgr                     DAT_02108d5c
#define g_LootOverrideActive                   DAT_0211a500
#define g_LootOverrideRegion                   DAT_0211a501
#define g_LootOverrideMode                     DAT_0211a502
#define g_LootOverrideExtra                    DAT_0211a504
#define g_StageRngOverride                     DAT_0211a508
#define g_LootOverrideActiveData               data_0211a500
#define g_LootOverrideRegionData               data_0211a501
#define g_LootOverrideModeData                 data_0211a502

/* ---- Overlay 12 data global symbol bridges ---- */
#define g_CityFacC_BgPanelListRes              DAT_overlay_12__02138784
#define g_CityFacC_BgPanelCommonRes            DAT_overlay_12__021387ec
#define g_CityFacC_BgPanelTitleRewardRes       DAT_overlay_12__0213880c
#define g_CityFacC_BgPanelItem3DRes            DAT_overlay_12__0213882c
#define g_CityFacC_BgPanelEnemy3DRes           DAT_overlay_12__0213884c
#define g_CityFacC_EnemyCamConfig              DAT_overlay_12__0213b330
#define g_CityFacC_EnemyPreviewTable           DAT_overlay_12__0213b348
#define g_CityFacC_ItemCatRowPosTable          DAT_overlay_12__0213b7f8
#define g_CityFacC_ItemCamConfig               DAT_overlay_12__0213b814
#define g_CityFacC_ItemPreviewCamTable         DAT_overlay_12__0213b82c
#define g_CityFacC_PlayRecordLabelIds          DAT_overlay_12__0213b9dc
#define g_CityFacC_TitleRewardKindMap          DAT_overlay_12__0213b9f4
#define g_CityFacC_TitleRewardDlgTemplate      DAT_overlay_12__0213ba04
#define g_CityFacC_SpriteCommonPalPath         DAT_overlay_12__0213ba28
#define g_CityFacC_CommonCellPatchList         DAT_overlay_12__0213ba3c
#define g_CityFacC_ShopHeldQtyPosTable         DAT_overlay_12__0213ba6c
#define g_CityFacC_QtyPopupDefaultCfg          DAT_overlay_12__0213bac4
#define g_CityFacC_ItemBaseIconTable           DAT_overlay_12__0213bae0
#define g_CityFacC_ItemGrindIconTable          DAT_overlay_12__0213bae4
#define g_CityFacC_QtyPopupCellPatch           DAT_overlay_12__0213bb70
#define g_CityFacC_InfoWinPricePosTable        DAT_overlay_12__0213bbc8
#define g_CityFacC_InfoWinCanvasCfg0           DAT_overlay_12__0213bbe4
#define g_CityFacC_InfoWinCanvasCfg1           DAT_overlay_12__0213bc04
#define g_CityFacC_InfoWinCanvasCfg2           DAT_overlay_12__0213bc24
#define g_CityFacC_PriceCatFallback            DAT_overlay_12__0213bc54
#define g_CityFacC_PriceEntryFallback          DAT_overlay_12__0213bc5c
#define g_CityFacC_EmptyStockEntry             DAT_overlay_12__0213bc64
#define g_CityFacC_PriceModFactorTable         DAT_overlay_12__0213bc78
#define g_CityFacC_CurrencyPosTable            DAT_overlay_12__0213bc8c
#define g_CityFacC_FacilityIconTable           DAT_overlay_12__0213bcac
#define g_CityFacC_BagUsedPos                  DAT_overlay_12__0213bcb4
#define g_CityFacC_BagCapPos                   DAT_overlay_12__0213bcbc
#define g_CityFacC_ShopTitlePos                DAT_overlay_12__0213bcc4
#define g_CityFacC_BagSlashPos                 DAT_overlay_12__0213bccc
#define g_CityFacC_ShopMsgSubTableIds          DAT_overlay_12__0213bcd4
#define g_CityFacC_ShopBuyListCfg              DAT_overlay_12__0213bcec
#define g_CityFacC_ShopDialogTemplate          DAT_overlay_12__0213bd08
#define g_CityFacC_PhotonItemIdTable           DAT_overlay_12__0213bd2c
#define g_CityFacC_ShopMsgIndexGrid            DAT_overlay_12__0213bd80
#define g_CityFacC_ShopMenuBtnPos              DAT_overlay_12__0213be28
#define g_CityFacC_ShopMenuLabelIds            DAT_overlay_12__0213be38
#define g_CityFacC_ShopSellAuxTemplate         DAT_overlay_12__0213be50
#define g_CityFacC_ShopSellListCfg             DAT_overlay_12__0213be68
#define g_CityFacC_PhotonCollAuxTemplate       DAT_overlay_12__0213be8c
#define g_CityFacC_PhotonCollListCfg           DAT_overlay_12__0213bea4
#define g_CityFacC_PhotonExchangeTable         DAT_overlay_12__0213bec0
#define g_CityFacC_DialogLayoutTable           DAT_overlay_12__0213bf50
#define g_CityFacC_DialogStyleTable            DAT_overlay_12__0213bf68
#define g_CityFacC_DialogInputMaskTable        DAT_overlay_12__0213bf6c
#define g_CityFacC_DialogConfirmModeTable      DAT_overlay_12__0213bf70
#define g_CityFacC_DialogCancelModeTable       DAT_overlay_12__0213bf74
#define g_CityFacC_DialogCellPatchList         DAT_overlay_12__0213bfc8
#define g_CityFacC_ItemStatTabPosTable         DAT_overlay_12__0213c0a8
#define g_CityFacC_ClassIconGlyphTable         DAT_overlay_12__0213c10c
#define g_CityFacC_ResistRowTable              DAT_overlay_12__0213c11c
#define g_CityFacC_AltShopBtnPosTable          DAT_overlay_12__0213c158
#define g_CityFacC_AltShopRootLabelIds         DAT_overlay_12__0213c16c
#define g_CityFacC_AltShopSubLabelIds          DAT_overlay_12__0213c174
#define g_CityFacC_FocusedTaskId               DAT_overlay_12__0213e20c
#define g_CityFacC_BossPreviewAvailTable       DAT_overlay_12__0213e4d8
#define g_CityFacC_EnemyActorIdTable           DAT_overlay_12__0213e544
#define g_CityFacC_EnemyUiAssetName            DAT_overlay_12__0213e598
#define g_CityFacC_EnemyUiAssetGroup           DAT_overlay_12__0213e5b0
#define g_CityFacC_Enemy3DAssetName            DAT_overlay_12__0213e5c4
#define g_CityFacC_Enemy3DAssetGroup           DAT_overlay_12__0213e5e4
#define g_CityFacC_ItemModelSpinStep           DAT_overlay_12__0213e600
#define g_CityFacC_ItemCatalogVtable           DAT_overlay_12__0213e60c
#define g_CityFacC_Item3DAssetGroup            DAT_overlay_12__0213e648
#define g_CityFacC_Item3DAssetName             DAT_overlay_12__0213e664
#define g_CityFacC_PlayRecordVtable            DAT_overlay_12__0213e68c
#define g_CityFacC_TitleListVtable             DAT_overlay_12__0213e6d0
#define g_CityFacC_TitleRewardVtable           DAT_overlay_12__0213e714
#define g_CityFacC_SpriteBankNames             DAT_overlay_12__0213e818
#define g_CityFacC_FacTaskTypeTag              DAT_overlay_12__0213e838
#define g_CityFacC_FacTaskVtable               DAT_overlay_12__0213e854
#define g_CityFacC_ShopListVtable              DAT_overlay_12__0213e898
#define g_CityFacC_QtyArrowPosTable            DAT_overlay_12__0213e8d4
#define g_CityFacC_QtyPopupVtable              DAT_overlay_12__0213e8e8
#define g_CityFacC_ShopInfoWinVtable           DAT_overlay_12__0213e92c
#define g_CityFacC_InfoWinFrameAssetName       DAT_overlay_12__0213e968
#define g_CityFacC_InfoWinFrameAssetGroup      DAT_overlay_12__0213e980
#define g_CityFacC_StatPanelAssetName          DAT_overlay_12__0213e994
#define g_CityFacC_StatPanelAssetGroup         DAT_overlay_12__0213e9ac
#define g_CityFacC_StatPanelPalGroup           DAT_overlay_12__0213e9c0
#define g_CityFacC_ShopNarcPathFmt             DAT_overlay_12__0213e9d4
#define g_CityFacC_ShopNarcRootDir             DAT_overlay_12__0213e9ec
#define g_CityFacC_ShopMainBgPaths             DAT_overlay_12__0213e9f0
#define g_CityFacC_ShopSubBgPaths              DAT_overlay_12__0213e9f8
#define g_CityFacC_ShopMsgBankPath             DAT_overlay_12__0213eb08
#define g_CityFacC_ShopMenuSpriteName          DAT_overlay_12__0213eb20
#define g_CityFacC_ShopMenuSpriteGroup         DAT_overlay_12__0213eb40
#define g_CityFacC_ShopMainBgPath              DAT_overlay_12__0213eb54
#define g_CityFacC_PassMsgBankHandles          DAT_overlay_12__0213eb74
#define g_CityFacC_PassMsgBankAPath            DAT_overlay_12__0213eb7c
#define g_CityFacC_PassMsgBankBPath            DAT_overlay_12__0213eb98
#define g_CityFacC_PassRewardFmtStrings        DAT_overlay_12__0213ebb8
#define g_CityFacC_FacDialogVtable             DAT_overlay_12__0213ebd0
#define g_CityFacC_AltShopSpriteName           DAT_overlay_12__0213ec0c
#define g_CityFacC_AltShopSpriteGroup          DAT_overlay_12__0213ec2c
#define g_CityFacC_AltShopMainBgPath           DAT_overlay_12__0213ec40
#define g_CityFacC_MsgPopupMgr                 DAT_overlay_12__0213ec98
#define g_CityFacC_MissionEntryArray           DAT_overlay_12__0213ecb4
#define g_CityFacC_TitleRewardInst             DAT_overlay_12__0213f2d4
#define g_CityFacC_SpriteMgrInst               DAT_overlay_12__0213f2d8
#define g_CityFacC_ShopListInst                DAT_overlay_12__0213f2dc
#define g_CityFacC_QtyPopupInst                DAT_overlay_12__0213f2e0
#define g_CityFacC_ShopInfoWinInst             DAT_overlay_12__0213f2f4
#define g_CityFacC_ShopStockInst               DAT_overlay_12__0213f2f8
#define g_CityFacC_ShopControlState            DAT_overlay_12__0213f2fc
#define g_CityFacC_ShopSubobjGlobal            DAT_overlay_12__0213f310
#define g_CityFacC_ShopBuyInst                 DAT_overlay_12__0213f318
#define g_CityFacC_ShopSceneMsgHandle          DAT_overlay_12__0213f31c
#define g_CityFacC_ShopSellInst                DAT_overlay_12__0213f320
#define g_CityFacC_PhotonCollInst              DAT_overlay_12__0213f324
#define g_CityFacC_PassMsgInitFlag             DAT_overlay_12__0213f328
#define g_CityFacC_PassRewardInst              DAT_overlay_12__0213f32c
#define g_CityFacC_AltShopMsgHandle            DAT_overlay_12__0213f330

/* ---- Per-TU C declarations and extern views ---- */
#ifdef __cplusplus
extern "C" {
#endif

#ifdef OV_SELF_0212F49C
typedef unsigned int u32;
#endif /* OV_SELF_0212F49C */
#ifdef OV_SELF_0212F4A8
extern void AuraFxSlotSet_ApplyPalette(void *),StageActor_BaseDtorV5(void *),psz_delete(void *);
#endif /* OV_SELF_0212F4A8 */
#ifdef OV_SELF_0212F4BC
extern unsigned char g_CityFacC_FocusedTaskId[];
extern unsigned char g_CityFacC_BgPanelEnemy3DRes[];
extern void CityFacC_TextCanvas_Clear(void), CityFacC_EnemyViewer_Init3DScene(void *), CityFacC_FacTask_StartFadeIn(void *, int), CityFacC_BgPanel_LoadSync(const void *), CityFacC_EnemyViewer_SpawnSelectedModel(void *), CityFacC_TextCanvas_ClearSubBg(void);
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *, void *), CityFacC_EnemyViewer_Shutdown3DScene(void *), CityFacC_EnemyViewer_LoadUiAssets(void *), CityFacC_FacTask_InvokeDestroy(void *);
extern const void *const g_CityFacC_BossPreviewAvailTable[];
#endif /* OV_SELF_0212F4BC */
#ifdef OV_SELF_0212F5B8
extern unsigned char g_CityFacC_BgPanelListRes[];
extern unsigned char g_CityFacC_BgPanelCommonRes[];
extern unsigned char g_CityFacC_EnemyUiAssetName[];
extern unsigned char g_CityFacC_EnemyUiAssetGroup[];



extern void CityFacC_TextCanvas_ReinitSurface(void),CityFacC_SpriteMgr_LoadSlot(int),CityFacC_BgPanel_LoadSync(void *),CityFacC_BgPanel_SetMode(void *);extern void *G2dResMgr_GetInstance(void);extern int G10_GfxLoadSubAsset(void *,void *,void *,int);
#endif /* OV_SELF_0212F5B8 */
#ifdef OV_SELF_0212F618
extern char g_CityFacC_BgPanelCommonRes[]; extern char g_CityFacC_BgPanelEnemy3DRes[]; extern char g_CityFacC_EnemyCamConfig[]; extern char g_CityFacC_Enemy3DAssetName[]; extern char g_CityFacC_Enemy3DAssetGroup[];
typedef struct {unsigned word[6];} Config;
extern void CityFacC_Viewer3D_EnterDisplay(void),MagMgr_Startup(void),EffectBank_LoadField(void),CityFacC_SpriteMgr_LoadSlot(int),CityFacC_BgPanel_SetMode(void *),CityFacC_BgPanel_LoadSync(void *);extern int Col2DMgr_Create(void),G10_GfxLoadSubAsset(void *,void *,void *,int);extern void *Camera3D_Create(const Config *),*G2dResMgr_GetInstance(void);
#endif /* OV_SELF_0212F618 */
#ifdef OV_SELF_0212F698
extern void * g_ResMgr;
extern void CityFacC_EnemyViewer_UnloadModel(void *),EffectBank_UnloadField(void),MagMgr_Shutdown(void),Col2DMgr_Destroy(void),Camera3D_Destroy(void *),G2dResMgr_ReleaseHandle(void *,void *),CityFacC_Viewer3D_ExitDisplay(void);extern void *G2dResMgr_GetInstance(void);
#endif /* OV_SELF_0212F698 */
#ifdef OV_SELF_0212F6E0
typedef struct { int x, y, z; } Vec;
typedef struct { int x, y, cam, anim; unsigned short rot, pad; } Entry20;
extern void *g_StageResourceMgr;
extern int *g_ResMgr;
extern const unsigned g_CityFacC_EnemyActorIdTable[];
extern const Entry20 g_CityFacC_EnemyPreviewTable[];
extern const int *CityFacC_CatalogData_GetEnemyIds(int *);
extern void EnemyResourceCache_LoadSync(void *, int), Enemy_InitStatsAndSubObj(void *), FieldEntity_Show(void *), ModelPartList_SetPartVisible(void *, int, int), StageActorTable_BindSlotAnim(void *, int, int, int, int), StageActor_SetModelSlot(void *, int, int, int), StageEvent_StartTrack(void *, int, int, int, unsigned);
extern void *psz_new(unsigned), *EnemyActor_Ctor(void *, unsigned, unsigned);
#endif /* OV_SELF_0212F6E0 */
#ifdef OV_SELF_0212F888
extern int g_CityFacC_BossPreviewAvailTable[];
extern void CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_0212F888 */
#ifdef OV_SELF_0212F8C0
extern void *psz_new(unsigned int);
extern void *StageStateHost_CtorB(void *);
#endif /* OV_SELF_0212F8C0 */
#ifdef OV_SELF_0212F8D4
extern void AuraFxSlotSet_ApplyPalette(void *),StageActor_BaseDtorV5(void *);
#endif /* OV_SELF_0212F8D4 */
#ifdef OV_SELF_0212F8E0
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacC_ItemCatalog_Ctor(void *,void *);
#endif /* OV_SELF_0212F8E0 */
#ifdef OV_SELF_0212F904
extern void * g_FaAppReceiverPtr;
extern unsigned char g_CityFacC_ItemCatalogVtable[];
extern void *CityFacC_FacTask_Ctor(void *,void *,int),*PlayRecord_GetActive(void),*HeapSys_AllocSmall(unsigned),*TaskNode_CtorAlt(void *,void *);
extern void FbMem_ZeroBytes(void *,unsigned),CityFacC_ScrollList_Reset(void *);
extern unsigned int CityFacC_ItemCatalog_CountDiscovered(void *,int);
extern int CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_0212F904 */
#ifdef OV_SELF_0212F9E0
extern const unsigned g_CityFacC_ItemCatalogVtable[];
extern void CityFacC_ItemCatalog_Exit3DPreview(void *),CityFacC_ShopInfoWin_DestroyGlobal(void),psz_delete_buf(void *),CityFacC_TextCanvas_Clear(void);
extern void *CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_0212F9E0 */
#ifdef OV_SELF_0212FA3C
extern const unsigned g_CityFacC_ItemCatalogVtable[];
extern void CityFacC_ItemCatalog_Exit3DPreview(void *),CityFacC_ShopInfoWin_DestroyGlobal(void),psz_delete_buf(void *),CityFacC_TextCanvas_Clear(void),psz_free_secondary(void *);
extern void *CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_0212FA3C */
#ifdef OV_SELF_0212FAA0
extern int g_CityFacC_BgPanelCommonRes;
extern int g_CityFacC_BgPanelListRes;
extern void CityFacC_ScrollList_Init(void *, int, int, int), CityFacC_ShopInfoWin_DestroyGlobal(void), CityFacC_ItemCatalog_Exit3DPreview(void *), CityFacC_SpriteMgr_LoadSlot(int), CityFacC_BgPanel_LoadSync(void *), CityFacC_BgPanel_SetMode(void *);
#endif /* OV_SELF_0212FAA0 */
#ifdef OV_SELF_0212FB0C
extern char *PlayRecord_GetActive(void);
extern int ItemCatalog_CountCategory(void *, int);
extern void CityFacC_ScrollList_Init(void *, int, int, int);
extern void psz_delete_buf(void *);
extern void *psz_new_array(unsigned int);
extern void FbMem_ZeroBytes(void *, int);
extern int CityFacC_ItemCatalog_HasDiscoveredKey(const void *, const void *);
extern void ItemIdKey_Copy(void *, const void *);
#endif /* OV_SELF_0212FB0C */
#ifdef OV_SELF_0212FC08
extern void CityFacC_ItemCatalog_StepListCursor(void *),CityFacC_ItemCatalog_UpdateModelView(void *);
#endif /* OV_SELF_0212FC08 */
#ifdef OV_SELF_0212FC60
extern int InputPad_TestHeldMask(int);extern int Pad_IsHeld(int);extern void StageAudio_PlayCue(int,int,int,int,int);extern int CityFacC_ScrollList_GetPageStep(void *,int);extern void CityFacC_ScrollList_ClampSelection(void *);
#endif /* OV_SELF_0212FC60 */
#ifdef OV_SELF_0212FD1C
enum { E0 = 0, E1 = 1 };


extern void CityFacC_ItemCatalog_StepListCursor(void *),CityFacC_ItemCatalog_ReleaseMagPreview(void *),CityFacC_ItemCatalog_ToggleCamZoom(void *),CityFacC_ItemCatalog_StepCamZoom(void *);
extern int Pad_IsHeld(unsigned),InputPad_TestHeldMask(unsigned),Pad_IsRepeatPressed(unsigned),G8ItemKey_Hash(const void *),PlayerBase_StartAnimBankLoad(void *,int),PlayerBase_IsAnimBankLoading(void *),MagHolder_HasPrimaryRender(void *),MagHolder_HasSecondaryRender(void *),AttachedModel3D_AttachToParent(void *,void *,int);
extern void StageAudio_PlayCue(int,int,int,int,int),MagMgr_UpdateStage(void),Participant_SetState(void *,unsigned short);
extern void *MagMgr_GetInstance(void),*ItemIdKey_Copy(void *,const void *),*BattleItemEntry_Clear(void *),*G9WeaponMgr_CreateModel(void *,int,const void *);
extern const int g_CityFacC_ItemModelSpinStep;
#endif /* OV_SELF_0212FD1C */
#ifdef OV_SELF_02130000
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_02130000 */
#ifdef OV_SELF_02130048
typedef struct { int x, y; } Pair;
typedef struct { short a, b, c, pad; int x, y; } Draw;
extern const Pair g_CityFacC_ItemCatRowPosTable[];
extern char *PlayRecord_GetActive(void);
extern unsigned int ItemCatalog_CalcCompletionPct(void *);
extern void CityFacC_ItemCatalog_DrawHeaderTab(void *), CityFacC_ScrollBar_Draw(void *, int), CityFacC_ListCursor_DrawArrow(void *, int), CityFacC_CounterBanner_Draw(int, unsigned int, int), vec16_zero(void *), G10_IconApplyDefaults(void *), SubHudSprite_Submit(void *, int), CityFacC_TextCanvas_Clear(void), CityFacC_TextCanvas_DrawControlStr(const void *, int, int, int);
extern void *G8TextHud_GetInstance(void), *CityFacC_CatalogText_Lookup(int, int);
extern void HudNumber_DrawCounter(void *, const Pair *, unsigned int, int, int, int, int, int, int);
extern int CityFacC_SpriteMgr_GetHandle(int);
#endif /* OV_SELF_02130048 */
#ifdef OV_SELF_02130150
typedef struct{short glyph,a,b,pad;int x,y;}Draw;
extern void CityFacC_ItemCatalog_DrawHeaderTab(void *),CityFacC_ScrollBar_Draw(void *,int),CityFacC_ListCursor_DrawArrow(void *,int),vec16_zero(void *),G10_IconApplyDefaults(void *),SubHudSprite_Submit(void *,int),BattleItemEntry_Clear(void *),ItemIdKey_Copy(void *,const void *),CityFacC_ShopInfoWin_SetItem(void *),CityFacC_ShopInfoWin_DrawFrameSprite(void),CityFacC_WifiStatusIcon_Draw(void),CityFacC_TextCanvas_Clear(void),CityFacC_TextCanvas_DrawControlStr(const char *,int,int,int);
extern int CityFacC_SpriteMgr_GetHandle(int),ItemText_ReadDesc(char *,const void *,int);
extern const char *CityFacC_CatalogText_Lookup(int,int);
#endif /* OV_SELF_02130150 */
#ifdef OV_SELF_021302B4
extern int CityFacC_ItemCatalog_GetBackFadeChannel(void *);
extern void CityFacC_FacTask_StartFadeOut(void *, int);
extern void StageAudio_PlayCue(int, int, int, int, int);
struct Self_021302b4 {
    int pad0[16];
    int fld_40;
    int fld_44;
    int pad1[2];
    int arr[17];
    int fld_94;
    int fld_98;
    int pad2[5];
    int fb0;
    int fb4;
};
#endif /* OV_SELF_021302B4 */
#ifdef OV_SELF_02130314
#include <m2c_prelude.h>
extern unsigned int CityFacC_ItemCatalog_GetBackFadeChannel();
#endif /* OV_SELF_02130314 */
#ifdef OV_SELF_02130324
extern int CityFacC_ItemCatalog_GetBackFadeChannel(void *);
extern void CityFacC_FacTask_StartFadeOut(void *, int);
#endif /* OV_SELF_02130324 */
#ifdef OV_SELF_02130358
extern void CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_02130358 */
#ifdef OV_SELF_02130388
extern unsigned char g_CityFacC_BgPanelCommonRes[];
extern unsigned char g_CityFacC_FocusedTaskId[];
extern void CityFacC_TextCanvas_Clear(void), CityFacC_ItemCatalog_EnterCategoryList(void *), CityFacC_FacTask_StartFadeIn(void *, int), CityFacC_SpriteMgr_LoadSlot(int), CityFacC_BgPanel_LoadSync(const void *);
extern void CityFacC_ItemCatalog_EnterItemList(void *), CityFacC_ItemCatalog_Load2DView(void *), CityFacC_ItemCatalog_Enter3DPreview(void *);
extern int CityFacC_ItemCatalog_GetBackFadeChannel(void *);
extern void CityFacC_ShopInfoWin_DestroyGlobal(void), CityFacC_ItemCatalog_Exit3DPreview(void *), CityFacC_SpriteMgr_UnloadAll(void), CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02130388 */
#ifdef OV_SELF_02130468
extern int MagHolder_HasPrimaryRender(void *);
extern void *MagMgr_GetInstance(void);
extern void MagMgr_ReleaseRender(void *,void *);
#endif /* OV_SELF_02130468 */
#ifdef OV_SELF_02130494
#pragma opt_propagation off
struct Desc {
    unsigned w[6];
};
struct Entry {
    unsigned fld_0;
    unsigned fld_4;
    unsigned fld_8;
    unsigned fc;
    unsigned fld_10;
    unsigned short fld_14;
    unsigned short fld_16;
};
struct Scene {
    char pad0[0x40];
    int *objs[9];
    int idx;
};
extern void CityFacC_Viewer3D_EnterDisplay(void), MagMgr_Startup(void), ItemModelPool_Init(void), WeaponModelPool_Init(void), WeaponArchive_Acquire(void);
extern void *G2dResMgr_GetInstance(void), *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *);
extern int G10_GfxLoadSubAsset(void *, const void *, const void *, int);
extern void *Camera3D_Create(void *), *PlayerManager_Create(void *), *QuestActorFx_Spawn(void *, int, int);
extern void G10_ActorSetWorldPos(void *, unsigned, unsigned, unsigned), Participant_SetState(void *, unsigned short);
extern void *ItemIdKey_Copy(void *, const void *);
extern void CityFacC_SpriteMgr_LoadSlot(int), CityFacC_BgPanel_SetMode(const void *), CityFacC_BgPanel_LoadSync(const void *);
extern const struct Desc g_CityFacC_ItemCamConfig;
extern const struct Entry g_CityFacC_ItemPreviewCamTable[];
extern unsigned char g_CityFacC_Item3DAssetName[], g_CityFacC_Item3DAssetGroup[], g_CityFacC_BgPanelCommonRes[], g_CityFacC_BgPanelItem3DRes[];
extern struct Scene *g_ResMgr;
#endif /* OV_SELF_02130494 */
#ifdef OV_SELF_021305D0
extern void *MagMgr_GetInstance(void), *G2dResMgr_GetInstance(void);
extern void MagMgr_ReleaseRender(void *, void *), G2dResMgr_ReleaseHandle(void *, int *), Camera3D_Destroy(void *);
extern void WeaponArchive_Reset(void), WeaponModelPool_Reset(void), ItemModelPool_Reset(void), MagMgr_Shutdown(void), ItemParamDB_ReleasePlayerEquip(void), PlayerManager_Destroy(void), CityFacC_Viewer3D_ExitDisplay(void);
extern void *g_ResMgr;
#endif /* OV_SELF_021305D0 */
#ifdef OV_SELF_02130644
extern unsigned char g_CityFacC_BgPanelCommonRes[];
extern unsigned char g_CityFacC_BgPanelListRes[];
extern void CityFacC_SpriteMgr_LoadSlot(int);extern void CityFacC_BgPanel_LoadSync(const void *);extern void CityFacC_BgPanel_SetMode(const void *);extern void CityFacC_ShopInfoWin_CreateExtended(void *,int);
#endif /* OV_SELF_02130644 */
#ifdef OV_SELF_021306C0
typedef struct { int fld_00, fld_04, fld_08, f0c, fld_10, fld_14; } Entry24;
typedef struct { unsigned char fld_0, type, fld_2, fld_3; } Item4;
typedef struct { int pad0[16]; int *children[9]; int idx; } Owner;
typedef struct {
    int pad0[39]; Item4 *items; int pad1[4]; int item_idx; int pad2[3];
    void *obj; int pad3[5]; int state; int dir; int timer;
} Self;
extern Owner *g_ResMgr;
extern const Entry24 g_CityFacC_ItemPreviewCamTable[];
extern void G10_ActorSetWorldPos(void *, int, int, int);
#endif /* OV_SELF_021306C0 */
#ifdef OV_SELF_0213079C
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacC_PlayRecord_Ctor(void *,void *);
#endif /* OV_SELF_0213079C */
#ifdef OV_SELF_021307C0
typedef struct { unsigned int value : 31; unsigned int flag : 1; } EntryWord;
extern void *CityFacC_FacTask_Ctor(void *, void *, int), *PlayRecord_GetActive(void), *FriendRoster_FindByFriendId(unsigned, int);
#pragma thumb off
extern void FbMem_ZeroBytes(void *, unsigned);
#pragma thumb on
extern void CityFacC_ScrollList_Reset(void *), CityFacC_FriendRecord_ClearEntry(void *, int), CityFacC_PlayRecord_EnterCategoryList(void *);
extern int CityFacC_FacTask_StartFadeOut(void *, int);
extern unsigned char g_CityFacC_PlayRecordVtable[];
#endif /* OV_SELF_021307C0 */
#ifdef OV_SELF_0213088C
extern unsigned char g_CityFacC_PlayRecordVtable[];
extern void CityFacC_TextCanvas_Clear(void),CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_0213088C */
#ifdef OV_SELF_021308A8
extern unsigned char g_CityFacC_PlayRecordVtable[];
extern void CityFacC_TextCanvas_Clear(void);
extern void *CityFacC_FacTask_DtorB(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_021308A8 */
#ifdef OV_SELF_021308C8
extern char *PlayRecord_GetActive(void);
extern int CityFacC_FriendRecord_CountActive(void *);
extern void CityFacC_ScrollList_Init(void *, int, int, int);
#endif /* OV_SELF_021308C8 */
#ifdef OV_SELF_02130928
extern char *PlayRecord_GetActive(void);extern int CityFacC_FriendRecord_CountActive(void *);extern void CityFacC_ScrollList_Init(void *,int,int,int);
#endif /* OV_SELF_02130928 */
#ifdef OV_SELF_02130964
extern int InputPad_TestHeldMask(int);extern int Pad_IsHeld(int);extern void StageAudio_PlayCue(int,int,int,int,int);extern int CityFacC_ScrollList_GetPageStep(void *,int);extern void CityFacC_ScrollList_ClampSelection(void *);
#endif /* OV_SELF_02130964 */
#ifdef OV_SELF_02130A88
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_02130A88 */
#ifdef OV_SELF_02130AB8
enum { E0 = 0, E1 = 1 };
extern char *PlayRecord_GetActive(void);
extern void CityFacC_PlayRecord_DrawHeaderTab(void *);
extern void CityFacC_ScrollBar_Draw(void *, int);
extern void CityFacC_ListCursor_DrawArrow(void *, int);
extern void CityFacC_TextCanvas_Clear(void);
extern void CityFacC_TextCanvas_DrawCentered(const void *, int);
extern void CityFacC_TextCanvas_DrawControlStr(const void *, int, int, int);
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void SubHudSprite_Submit(void *, int);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void *CityFacC_CatalogText_Lookup(int, int);
typedef struct { short a, b, c, pad; int x, y; } Draw;
#endif /* OV_SELF_02130AB8 */
#ifdef OV_SELF_02130BBC
typedef struct {short glyph,a,b,pad;int x,y;} Draw;
typedef struct {int x,y;} Point;
typedef struct {unsigned val : 31; unsigned flag : 1;} Rec;
extern const int g_CityFacC_PlayRecordLabelIds[];
extern void CityFacC_PlayRecord_DrawHeaderTab(void *),CityFacC_ScrollBar_Draw(void *,int),CityFacC_ListCursor_DrawArrow(void *,int),vec16_zero(void *),G10_IconApplyDefaults(void *),SubHudSprite_Submit(void *,int);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void *PlayRecord_GetActive(void),*G8TextHud_GetInstance(void),*WifiRoster_GetStatusBlockPtr(void),*FriendRoster_FindByFriendId(unsigned,int);
extern void HudNumber_DrawCounter(void *,const void *,unsigned,int,int,int,int,int,int);
extern void CityFacC_TextCanvas_Clear(void),CityFacC_TextCanvas_DrawControlStr(const char *,int,int,int),CityFacC_TextCanvas_DrawWideStr(const void *,int,int,int);
extern const char *CityFacC_CatalogText_Lookup(int,int);
#endif /* OV_SELF_02130BBC */
#ifdef OV_SELF_02130DA4
extern void CityFacC_PlayRecord_EnterRecordList(void *);
#endif /* OV_SELF_02130DA4 */
#ifdef OV_SELF_02130DDC
extern void CityFacC_PlayRecord_EnterCategoryList(void *);
extern void CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_02130DDC */
#ifdef OV_SELF_02130E04
extern int g_CityFacC_FocusedTaskId;
extern unsigned char g_CityFacC_BgPanelCommonRes[];
extern void CityFacC_TextCanvas_Clear(void),CityFacC_SpriteMgr_LoadSlot(int),CityFacC_BgPanel_LoadSync(void *),CityFacC_FacTask_StartFadeIn(void *,int),CityFacC_SpriteMgr_UnloadAll(void),CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02130E04 */
#ifdef OV_SELF_02130E60
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacC_TitleList_Ctor(void *,void *);
#endif /* OV_SELF_02130E60 */
#ifdef OV_SELF_02130E84
extern unsigned int g_CityFacC_TitleListVtable[];
extern void *CityFacC_FacTask_Ctor(void *, void *, int);
extern int *CityFacC_CatalogData_GetTitleTable(unsigned *);
extern char *PlayRecord_GetActive(void);
extern void CityFacC_ScrollList_Reset(void *), CityFacC_ScrollList_Init(void *, int, int, int);
extern int TitleFlag_IsSet(unsigned, void *), CityFacC_FacTask_StartFadeOut(void *, int);
#endif /* OV_SELF_02130E84 */
#ifdef OV_SELF_02130F50
extern unsigned char g_CityFacC_TitleListVtable[];
extern void CityFacC_TextCanvas_Clear(void),CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_02130F50 */
#ifdef OV_SELF_02130F6C
extern unsigned char g_CityFacC_TitleListVtable[];
extern void CityFacC_TextCanvas_Clear(void);
extern void *CityFacC_FacTask_DtorB(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_02130F6C */
#ifdef OV_SELF_02130F8C
extern int InputPad_TestHeldMask(int);extern int Pad_IsHeld(int);extern void StageAudio_PlayCue(int,int,int,int,int);extern int CityFacC_ScrollList_GetPageStep(void *,int);extern void CityFacC_ScrollList_ClampSelection(void *);
#endif /* OV_SELF_02130F8C */
#ifdef OV_SELF_0213105C
typedef struct {short glyph,a,b,pad;int x,y;} Draw;
extern int g_CityFacC_FocusedTaskId[];
extern void CityFacC_SpriteMgr_ApplyCommonCells(void),CityFacC_TextCanvas_Clear(void);
extern void CityFacC_ScrollBar_Draw(void *,int),CityFacC_Completion_DrawPercent(int,int,int,int);
extern int CityFacC_SpriteMgr_GetHandle(int),CityFacC_TitleList_HasUnlockedId(void *,int);
extern void SubHudSprite_Submit(void *,int);
extern const char *CityFacC_CatalogText_Lookup(int,int);
extern void CityFacC_TextCanvas_DrawControlStr(const char *,int,int,int),CityFacC_TextCanvas_DrawCentered(const char *,int);
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_0213105C */
#ifdef OV_SELF_021311F0
extern unsigned char *CityFacC_CatalogData_GetTitleInfo(void);
#endif /* OV_SELF_021311F0 */
#ifdef OV_SELF_02131224
extern void CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_02131224 */
#ifdef OV_SELF_02131240
extern int g_CityFacC_FocusedTaskId;
extern unsigned char g_CityFacC_BgPanelCommonRes[];
extern void CityFacC_TextCanvas_Clear(void),CityFacC_SpriteMgr_LoadSlot(int),CityFacC_BgPanel_LoadSync(void *),CityFacC_FacTask_StartFadeIn(void *,int),CityFacC_SpriteMgr_UnloadAll(void),CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02131240 */
#ifdef OV_SELF_0213129C
extern unsigned char g_CityFacC_TitleRewardInst[];
extern void *HeapSys_AllocSmall(unsigned int);extern int *CityFacC_TitleReward_Ctor(void *,void *);
#endif /* OV_SELF_0213129C */
#ifdef OV_SELF_021312D0
extern unsigned char g_CityFacC_TitleRewardVtable[];
extern void *CityFacC_FacTask_Ctor(void *,void *,int);extern void FbMem_ZeroBytes(void *,unsigned),CityFacC_ScrollList_Reset(void *),CityFacC_TitleReward_RebuildList(void *);extern int CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_021312D0 */
#ifdef OV_SELF_02131330
extern unsigned int g_CityFacC_TitleRewardInst;
extern unsigned char g_CityFacC_TitleRewardVtable[];
extern void CityFacC_SpriteMgr_UnloadAll(void);
extern void CityFacC_TextCanvas_Clear(void);
extern void *CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_02131330 */
#ifdef OV_SELF_02131358
extern unsigned int g_CityFacC_TitleRewardInst;
extern unsigned char g_CityFacC_TitleRewardVtable[];
extern void CityFacC_SpriteMgr_UnloadAll(void);
extern void CityFacC_TextCanvas_Clear(void);
extern void *CityFacC_FacTask_DtorB(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_02131358 */
#ifdef OV_SELF_02131388
enum { E0 = 0, E1 = 1 };

extern void *CityFacC_CatalogData_GetRewardTable(int *);
extern void *EquipBag_GetInstance(void);
extern signed char *SaveMgr_GetActiveRecord(void *);
extern signed char *CityFacC_RewardTable_GetForClass(void *, int, int, int);
extern char *PlayRecord_GetActive(void);
extern int TitleFlag_IsSet(int, void *);
extern void CityFacC_ScrollList_ClampSelection(void *);
#endif /* OV_SELF_02131388 */
#ifdef OV_SELF_02131448
extern void CityFacC_TitleReward_UpdateInput(void *);extern void CityFacC_TitleReward_WaitSaveDone(void *);
#endif /* OV_SELF_02131448 */
#ifdef OV_SELF_02131464
extern int InputPad_TestHeldMask(int);extern int Pad_IsHeld(int);extern void StageAudio_PlayCue(int,int,int,int,int);extern int CityFacC_ScrollList_GetPageStep(void *,int);extern void CityFacC_ScrollList_ClampSelection(void *);
#endif /* OV_SELF_02131464 */
#ifdef OV_SELF_02131534
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotRead(void *);
extern int Gp3_SaveMgrIsBusy(void *);
extern void CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_02131534 */
#ifdef OV_SELF_0213156C
extern int g_CityFacC_FocusedTaskId;
extern void CityFacC_SpriteMgr_ApplyCommonCells(void);
extern void CityFacC_ScrollBar_DrawTop(void *);
extern void SubHudSprite_Submit(void *, int);
extern void CityFacC_TextCanvas_Clear(void);
extern void CityFacC_TextCanvas_DrawControlStr(const void *, int, int, int);
extern void CityFacC_TextCanvas_DrawCentered(const void *, int);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void *CityFacC_CatalogText_Lookup(int, int);

typedef struct { short a, b, c, pad; int x, y; } Draw;
#endif /* OV_SELF_0213156C */
#ifdef OV_SELF_02131668
extern unsigned char g_CityFacC_TitleRewardDlgTemplate[];
typedef struct {int v[9];} Params;
extern void CityFacC_FacDialog_UpdateById(int,void *,const Params *);extern int CityFacC_FacDialog_Spawn(void *,const Params *);
#endif /* OV_SELF_02131668 */
#ifdef OV_SELF_021316C4
extern void *CityFacC_CatalogText_Lookup(int,int);extern void CityFacC_TitleReward_ClaimSelected(void);extern void CityFacC_TitleReward_CloseDialog(void);extern void CityFacC_TitleReward_ShowDialog(void *,void *,int,int,void (*)(void),void (*)(void));
#endif /* OV_SELF_021316C4 */
#ifdef OV_SELF_021319B0
extern int *g_CityFacC_TitleRewardInst;
extern void CityFacC_FacDialog_DestroyById(int,void *);
#endif /* OV_SELF_021319B0 */
#ifdef OV_SELF_02131A04
extern void *EquipBag_GetInstance(void),*CityFacC_CatalogText_Lookup(int,int);extern int SaveMgr_StartSlotRead(void *),CityFacC_FacTask_StartFadeOut(void *,int);extern void CityFacC_TitleReward_ShowDialog(void *,void *,int,int,int,int);
#endif /* OV_SELF_02131A04 */
#ifdef OV_SELF_02131A5C
extern int g_CityFacC_FocusedTaskId;
extern unsigned char g_CityFacC_BgPanelTitleRewardRes[];
extern void CityFacC_TextCanvas_Clear(void),CityFacC_SpriteMgr_LoadSlot(int),CityFacC_BgPanel_LoadSync(void *),CityFacC_FacTask_StartFadeIn(void *,int),CityFacC_SpriteMgr_UnloadAll(void),CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02131A5C */
#ifdef OV_SELF_02131ABC
extern void CityFacC_SpriteMgr_UnloadSlot(unsigned int);
#endif /* OV_SELF_02131ABC */
#ifdef OV_SELF_02131AD0
typedef struct {int word0;int word4;unsigned handles[8];} Resource_02131ad0;
extern Resource_02131ad0 *g_CityFacC_SpriteMgrInst;
#endif /* OV_SELF_02131AD0 */
#ifdef OV_SELF_02131AEC
extern unsigned int * g_CityFacC_SpriteMgrInst;
extern void CityFacC_SpriteMgr_ReleaseHandle(unsigned int *);
#endif /* OV_SELF_02131AEC */
#ifdef OV_SELF_02131B10
typedef struct {int word0;int word4;unsigned handles[8];} Resource_02131b10;
extern Resource_02131b10 *g_CityFacC_SpriteMgrInst;
extern unsigned int g_CityFacC_SpriteBankNames[8];






extern void CityFacC_SpriteMgr_LoadPalette(void *);extern void CityFacC_SpriteMgr_LoadAsset(int *,unsigned int,int);
#endif /* OV_SELF_02131B10 */
#ifdef OV_SELF_02131B48
extern unsigned char g_CityFacC_SpriteCommonPalPath[];
extern void *G2dResMgr_GetInstance(void);
extern void Res2d_LoadIndexedPalette(void *,const void *,int);
#endif /* OV_SELF_02131B48 */
#ifdef OV_SELF_02131B70
extern struct { void * f[256]; } g_CityFacC_SpriteMgrInst;
extern void *psz_new(unsigned int);
extern void *CityFacC_SpriteMgr_Ctor(void *,unsigned int);
#endif /* OV_SELF_02131B70 */
#ifdef OV_SELF_02131B98
extern struct { void * f[256]; } g_CityFacC_SpriteMgrInst;
extern void *CityFacC_SpriteMgr_Dtor(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_02131B98 */
#ifdef OV_SELF_02131BBC
struct S_02131bbc {
    unsigned int a;
    unsigned int b;
    unsigned int arr[8];
};
#endif /* OV_SELF_02131BBC */
#ifdef OV_SELF_02131BD4
extern int *g_CityFacC_SpriteMgrInst;
extern void CityFacC_SpriteMgr_ReleaseHandle(int *);
#endif /* OV_SELF_02131BD4 */
#ifdef OV_SELF_02131C00
extern unsigned char g_CityFacC_SpriteCommonPalPath[];
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,const void *,const void *,int);
#endif /* OV_SELF_02131C00 */
#ifdef OV_SELF_02131C30
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,int *);
#endif /* OV_SELF_02131C30 */
#ifdef OV_SELF_02131C58
extern unsigned char g_CityFacC_CommonCellPatchList[];
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void *G2dResMgr_GetInstance(void);
extern int G2dResMgr_IsSlotReady(void *,int);
extern void CityFacC_SpriteMgr_PatchCellList(void *,int);
#endif /* OV_SELF_02131C58 */
#ifdef OV_SELF_02131C80
extern int CityFacC_SpriteMgr_GetHandle(int);extern void *G2dResMgr_GetInstance(void);extern int G2dResMgr_IsSlotReady(void *,int);extern unsigned char *G2dResMgr_FindNode(void *,int);extern unsigned char *NNSi_G2dGetCellEntryPtr(void *,unsigned int);extern unsigned short CityFacC_SpriteMgr_MergeCellAttr(const void *,unsigned short);
#endif /* OV_SELF_02131C80 */
#ifdef OV_SELF_02131CF4
extern void *G2dResMgr_GetInstance(void);
extern int G2dResMgr_IsSlotReady(void *, int);
extern unsigned char *G2dResMgr_FindNode(void *, int);
#pragma thumb off
extern unsigned char *NNSi_G2dGetCellEntryPtr(void *, unsigned int);
#pragma thumb reset
extern unsigned short CityFacC_SpriteMgr_MergeCellAttr(const void *, unsigned short);
#endif /* OV_SELF_02131CF4 */
#ifdef OV_SELF_02131D80
extern unsigned char g_CityFacC_FacTaskVtable[];
extern char g_CityFacC_FacTaskTypeTag[];
extern void *TaskNode_Ctor(void *,void *);
#endif /* OV_SELF_02131D80 */
#ifdef OV_SELF_02131DB4
extern void AuraFxSlotSet_ApplyPalette(void *),TaskMgrBase_Dtor(void *);
#endif /* OV_SELF_02131DB4 */
#ifdef OV_SELF_02131DC0
extern void AuraFxSlotSet_ApplyPalette(void *),TaskMgrBase_Dtor(void *),psz_free_secondary(void *);
#endif /* OV_SELF_02131DC0 */
#ifdef OV_SELF_02131DD4
extern void AuraFxSlotSet_ApplyPalette(void *),TaskMgrBase_Dtor(void *);
#endif /* OV_SELF_02131DD4 */
#ifdef OV_SELF_02131E64
extern int ScreenFade_IsChannelIdle(int);
#endif /* OV_SELF_02131E64 */
#ifdef OV_SELF_02131F94
extern int AsyncTask_MatchesId(void *,int);
#endif /* OV_SELF_02131F94 */
#ifdef OV_SELF_02131FD0
extern int CityFacC_FacTask_StartFadeOutCore(void *,int);
#endif /* OV_SELF_02131FD0 */
#ifdef OV_SELF_02131FF8
extern int ScreenFade_Start(int,int,int);
#endif /* OV_SELF_02131FF8 */
#ifdef OV_SELF_02132014
extern void CityFacC_FacTask_StartFadeIn(void *,unsigned int);
#endif /* OV_SELF_02132014 */
#ifdef OV_SELF_02132020
extern int g_CityFacC_FacTaskTypeTag;
extern int AsyncTask_MatchesId(void *, int);
#endif /* OV_SELF_02132020 */
#ifdef OV_SELF_0213205C
typedef struct {
    unsigned char bytes[4];
} Key;

typedef struct {
    Key key;
    unsigned int unk4;
    unsigned int flags;
} Item;

extern int BattleItem_IsGrindAtLimit(void *);
extern int CityFacC_ShopItem_LookupBaseIcon(void *);
extern int g_CityFacC_ItemGrindIconTable[];
#endif /* OV_SELF_0213205C */
#ifdef OV_SELF_021320D4
struct Entry { int a; int b; };
extern struct Entry g_CityFacC_ItemBaseIconTable[];
#endif /* OV_SELF_021320D4 */
#ifdef OV_SELF_02132130
typedef struct { unsigned char bytes[4]; } Key;
typedef struct { unsigned short graphic, a, b, pad; int x, y; } Draw;
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern int CityFacC_ShopItem_GetIconIndex(void *, int *);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void SubHudSprite_Submit(void *, int);
extern int CityFacC_ShopItem_CheckEquipReq(void *);
extern int CityFacC_ShopInfoWin_CanEquipItem(void *);
extern int CityFacC_ShopItem_IsTechLearned(void *, int);
#endif /* OV_SELF_02132130 */
#ifdef OV_SELF_021321F4
extern void ItemIdKey_Clear(void *);
#endif /* OV_SELF_021321F4 */
#ifdef OV_SELF_0213220C
extern void CityFacC_ShopItem_InitPhotonDropKey(void *);
extern int CityFacC_ShopItem_GetInventoryQty(void *);
#endif /* OV_SELF_0213220C */
#ifdef OV_SELF_0213221C
extern int ItemSlot_HasQuantity(const void *);
extern char *EquipBag_GetInstance(void);
extern int ItemBag_FindByKey(void *,const void *);
extern void *G8ActionMgr_LookupEntry(void *,int);
extern int G8Item_GetMesetaValue(const void *);
#endif /* OV_SELF_0213221C */
#ifdef OV_SELF_02132390
extern unsigned int * g_CityFacC_ShopListInst;
#endif /* OV_SELF_02132390 */
#ifdef OV_SELF_021323B0
extern void * g_CityFacC_ShopListInst;
extern int CityFacC_ShopList_AddEntry(void *,unsigned int,unsigned int);
#endif /* OV_SELF_021323B0 */
#ifdef OV_SELF_021323D0
extern int CityFacC_ShopInfoWin_GetEquipGroup(void *);
extern void CityFacC_ShopList_InsertSorted(void *,void *,void *);
#endif /* OV_SELF_021323D0 */
#ifdef OV_SELF_02132410
extern unsigned char * g_CityFacC_ShopListInst;
extern void CityFacC_ShopList_ClearTab(void *);
#endif /* OV_SELF_02132410 */
#ifdef OV_SELF_02132444
extern char * g_CityFacC_ShopListInst;
#endif /* OV_SELF_02132444 */
#ifdef OV_SELF_02132478
extern void * g_CityFacC_ShopListInst;
extern void CityFacC_ShopList_CloseOrFade(void *);
#endif /* OV_SELF_02132478 */
#ifdef OV_SELF_0213248C
extern void * g_CityFacC_ShopListInst;
extern void *HeapSys_AllocSmall(unsigned int);extern void *CityFacC_ShopList_Ctor(void *,void *,void *,unsigned int,unsigned int,unsigned int);
#endif /* OV_SELF_0213248C */
#ifdef OV_SELF_021324CC
extern void BattleItemEntry_Clear(void *);
extern void CityFacC_ShopList_ResetAuxData(void *);
#endif /* OV_SELF_021324CC */
#ifdef OV_SELF_0213265C
extern unsigned char g_CityFacC_ShopListVtable[];
extern void * g_CityFacC_ShopListInst;
extern void CityFacC_ShopList_ClearTextRect(void *);
extern void CityFacC_ShopInfoWin_ClearSurfaces(int);
extern void *CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_0213265C */
#ifdef OV_SELF_0213268C
extern unsigned char g_CityFacC_ShopListVtable[];
extern void * g_CityFacC_ShopListInst;
extern void CityFacC_ShopList_ClearTextRect(void *);
extern void CityFacC_ShopInfoWin_ClearSurfaces(int);
extern void CityFacC_FacTask_DtorB(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0213268C */
#ifdef OV_SELF_021326C4
extern int InputPad_TestHeldMask(int),Pad_IsHeld(int),CityFacC_ScrollList_GetPageStep(void *,int);
extern void StageAudio_PlayCue(int,int,int,int,int),CityFacC_ShopList_LoadTabScroll(void *,void *),CityFacC_ScrollList_ClampSelection(void *),CityFacC_ShopList_SaveTabScroll(void *,void *);
#endif /* OV_SELF_021326C4 */
#ifdef OV_SELF_02132818
extern void CityFacC_FacTask_InvokeDestroy(void *);
extern int CityFacC_FacTask_StartFadeOut(void *,int);
#endif /* OV_SELF_02132818 */
#ifdef OV_SELF_02132838
typedef struct { int x, y; } Point;
typedef struct { unsigned char bytes[4]; } Key;

extern void CityFacC_ShopInfoWin_ClearSurfaces(int);
extern void CityFacC_ShopList_LoadTabScroll(void *, void *);
extern void CityFacC_ShopList_ClearTextRect(void *);
extern void CityFacC_ShopItem_InitPhotonDropKey(void *);
extern int ItemName_FormatFull(char *, const void *, int);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern int CityFacC_ShopItem_GetInventoryQty(const void *);
extern int ItemSlot_HasQuantity(const void *);
extern int G8Item_GetMesetaValue(const void *);
extern void *EquipBag_GetInstance(void);
extern void *G8TextHud_GetInstance(void);
extern char *SaveMgr_GetActiveRecord(void *);
extern void CityFacC_ShopItem_DrawIconAndBadges(void *, int, void *);
extern void HudNumber_DrawCounter(void *, const void *, unsigned short, unsigned short, int, int, int, int, int);
extern void G9UiIcon_DrawAt(unsigned, int, int, int);
extern void CityFacC_TextCanvas_DrawControlStr(const char *, int, int, int);
extern void CityFacC_ShopList_DrawHeldCount(void *, const void *);
extern void CityFacC_ShopList_DrawCursorBar(void *);
extern void CityFacC_ShopList_DrawTabArrows(void *);
extern void CityFacC_ShopList_DrawScrollBar(void *);
extern void CityFacC_ShopList_DrawTabHeaders(void *);
extern void CityFacC_ShopInfoWin_SetItem(void *);

struct Entry {
    Key key;
    int pad[4];
    int fld_14;
    int pad2[3];
    int price;
};

struct Page {
    struct Entry entries[100];
    int count;
    int pad[2];
};

struct Self {
    int fld_00;
    int flags;
    int pad08[14];
    int fld_40;
    int pad44[3];
    int fld_50;
    int fld_54;
    int mode;
    int ready;
    int pageIdx;
    int fld_64;
    int fld_68;
    int sel;
    int top;
    int dirtyPage;
    int dirtyNames;
    int pad7c[2];
    int fld_84;
    int fld_88;
    int pad8c[2];
    int fld_94;
    int fld_98;
    int pad9c[2];
    int baseX;
    int baseY;
    int padac[6];
    struct Page pages[1];
};
#endif /* OV_SELF_02132838 */
#ifdef OV_SELF_02132AA4
typedef struct { unsigned short glyph, b, c, pad; unsigned x, y; } Draw;
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void vec16_zero(Draw *);
extern void G10_IconApplyDefaults(Draw *);
extern void SubHudSprite_Submit(Draw *, int);
#pragma thumb off
extern int FixedMath_Div(int, int);
#pragma thumb reset
#endif /* OV_SELF_02132AA4 */
#ifdef OV_SELF_02132B50
typedef struct { unsigned short glyph, a, b, pad; int x, y; } Draw;
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void vec16_zero(void *), G10_IconApplyDefaults(void *), SubHudSprite_Submit(void *, int);
#endif /* OV_SELF_02132B50 */
#ifdef OV_SELF_02132BA0
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} Draw;

extern void vec16_zero(Draw *), G10_IconApplyDefaults(Draw *), SubHudSprite_Submit(Draw *, int);
extern int CityFacC_SpriteMgr_GetHandle(int);
#endif /* OV_SELF_02132BA0 */
#ifdef OV_SELF_02132C80
typedef struct{unsigned short a,b,c,pad;int x,y;}Draw;
extern int CityFacC_SpriteMgr_GetHandle(int);extern void vec16_zero(Draw *),G10_IconApplyDefaults(Draw *),SubHudSprite_Submit(Draw *,int);
#endif /* OV_SELF_02132C80 */
#ifdef OV_SELF_02132D0C
extern int g_CityFacC_QtyPopupInst;
extern const int g_CityFacC_ShopHeldQtyPosTable[];
extern int ItemSlot_HasQuantity(const void *), ItemParam_GetMaxStackCount(const void *), CityFacC_ShopItem_GetInventoryQty(const void *), CityFacC_SpriteMgr_GetHandle(int);
extern void *G8TextHud_GetInstance(void);
extern void HudNumber_DrawCounter(void *, const void *, unsigned short, int, int, int, int, int, int);
extern void vec16_zero(void *), G10_IconApplyDefaults(void *), SubHudSprite_Submit(void *, int);
typedef struct { short a, b; int c, x, y; } Draw;
#endif /* OV_SELF_02132D0C */
#ifdef OV_SELF_02132E30
typedef struct { unsigned char b[4]; } Key;
typedef struct { int w[7]; } Config;
typedef struct { int w[10]; } Row;
typedef struct {
    Row rows[100];
    int count;
    int pad1, pad2;
} Group;
typedef struct {
    int pad0[17];
    int (*cb17)(void *, int, int);
    int pad1[3];
    int (*cb21)(const void *, int, int);
    int pad2;
    int state;
    int group_idx;
    int pad3[2];
    int row_idx;
    int pad4[7];
    int flag35;
    int pad5[13];
    Group groups[1];
} Panel;
extern const Config g_CityFacC_QtyPopupDefaultCfg;
extern void StageAudio_PlayCue(int, int, int, int, int), CityFacC_QtyPopup_Create(void *, const void *);
extern int ItemSlot_HasQuantity(void *), G8Item_GetMesetaValue(void *);
#endif /* OV_SELF_02132E30 */
#ifdef OV_SELF_02132F70
extern void CityFacC_ShopList_CloseOrFade(void *);
#endif /* OV_SELF_02132F70 */
#ifdef OV_SELF_02132F94
extern void CityFacC_TextCanvas_FillRect(unsigned int,unsigned int,unsigned int,char *);
#endif /* OV_SELF_02132F94 */
#ifdef OV_SELF_02132FB4
extern void CityFacC_ShopList_ClearTextRect(void *),CityFacC_SpriteMgr_LoadSlot(int),CityFacC_FacTask_StartFadeIn(void *,int),CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02132FB4 */
#ifdef OV_SELF_0213302C
extern unsigned int CityFacC_ShopList_CalcSortKey(void *, const void *);
extern int CityFacC_ShopList_CompareTechLevel(void *, const void *, const void *);
extern void BattleItemEntry_Copy(void *, const void *);
extern void CityFacC_ShopList_CopyAuxData(void *, const void *);
#endif /* OV_SELF_0213302C */
#ifdef OV_SELF_0213312C
extern void BattleItemEntry_Clear(void *);
#endif /* OV_SELF_0213312C */
#ifdef OV_SELF_02133150
typedef struct { unsigned char b[4]; } Id_12_3150;
#endif /* OV_SELF_02133150 */
#ifdef OV_SELF_0213323C
extern void CityFacC_ScrollList_ClampSelection(void *);
#endif /* OV_SELF_0213323C */
#ifdef OV_SELF_02133264
extern struct { void * f[256]; } g_CityFacC_QtyPopupInst;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacC_QtyPopup_Ctor(void *,void *,unsigned int);
#endif /* OV_SELF_02133264 */
#ifdef OV_SELF_02133290
extern unsigned char g_CityFacC_QtyPopupCellPatch[];
extern unsigned char g_CityFacC_QtyPopupVtable[];
typedef struct{int w[7];} Args;
extern void *CityFacC_FacTask_Ctor(void *,void *,int);
extern void FbMem_ZeroBytes(void *,int),CityFacC_SpriteMgr_PatchCellList(const void *,int);
extern int CityFacC_SpriteMgr_GetHandle(int);
#endif /* OV_SELF_02133290 */
#ifdef OV_SELF_02133360
extern void * g_CityFacC_QtyPopupInst;
extern void CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02133360 */
#ifdef OV_SELF_02133374
extern void *g_CityFacC_QtyPopupInst;
extern void *CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_02133374 */
#ifdef OV_SELF_02133394
extern void *g_CityFacC_QtyPopupInst;
extern void *CityFacC_FacTask_DtorB(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_02133394 */
#ifdef OV_SELF_021333B8
extern int Pad_IsHeld(unsigned int);
extern unsigned int CityFacC_QtyPopup_GetDigitStep(void *);
extern void CityFacC_QtyPopup_TriggerArrowAnim(void *,int),StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_021333B8 */
#ifdef OV_SELF_021334BC
typedef struct{unsigned short a,b,c,d;int x,y;} D;
extern void vec16_zero(void *),G10_IconApplyDefaults(void *),SubHudSprite_Submit(void *,int),CityFacC_QtyPopup_DrawArrows(void *);
extern int CityFacC_SpriteMgr_GetHandle(int);
#endif /* OV_SELF_021334BC */
#ifdef OV_SELF_02133580
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} Marker_02133580;
extern int g_CityFacC_QtyPopupInst[];
extern int g_CityFacC_QtyArrowPosTable[];
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void SubHudSprite_Submit(void *, int);
#endif /* OV_SELF_02133580 */
#ifdef OV_SELF_0213369C
extern void CityFacC_FacTask_InvokeDestroy(void *),StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0213369C */
#ifdef OV_SELF_021336EC
extern void CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_021336EC */
#ifdef OV_SELF_02133744
extern struct { void * f[256]; } g_CityFacC_ShopInfoWinInst;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacC_ShopInfoWin_Ctor(void *,void *,const void *,int);
#endif /* OV_SELF_02133744 */
#ifdef OV_SELF_02133774
extern struct { void * f[256]; } g_CityFacC_ShopInfoWinInst;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacC_ShopInfoWin_Ctor(void *,void *,const void *,int);
#endif /* OV_SELF_02133774 */
#ifdef OV_SELF_021337A4
extern unsigned char g_PlayerProfileVtableV4[];
typedef struct{unsigned char bytes[8];}Bytes8;typedef struct{unsigned int words[14];}Words14;
extern void *TextTag_CopyNarrow(void *,const void *);
#endif /* OV_SELF_021337A4 */
#ifdef OV_SELF_02133918
extern unsigned char g_CityFacC_ShopInfoWinVtable[];
extern void *g_CityFacC_ShopInfoWinInst;
extern void *G2dResMgr_GetInstance(void), *G8PopupFont_GetBank(void);
extern void G2dResMgr_ReleaseHandle(void *, int *), CityFacC_ShopInfoWin_UnloadPanelGfx(void *), QuestSpriteCache_ReleaseSlot0(void *), QuestSpriteCache_ReleaseSlot1(void *), PaletteFade_NullCallback(void *), CityFacC_FacTask_DtorB(void *), psz_free_secondary(void *);
#pragma thumb off
extern void *G10_GxSubBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(unsigned, void *, unsigned);
#pragma thumb on
#endif /* OV_SELF_02133918 */
#ifdef OV_SELF_021339DC
extern unsigned char g_CityFacC_ShopInfoWinVtable[];
extern void *g_CityFacC_ShopInfoWinInst;
extern void *G2dResMgr_GetInstance(void), *G8PopupFont_GetBank(void);
extern void G2dResMgr_ReleaseHandle(void *, int *), CityFacC_ShopInfoWin_UnloadPanelGfx(void *), QuestSpriteCache_ReleaseSlot0(void *), QuestSpriteCache_ReleaseSlot1(void *), PaletteFade_NullCallback(void *), CityFacC_FacTask_DtorB(void *), psz_free_secondary(void *);
#pragma thumb off
extern void *G10_GxSubBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(unsigned, void *, unsigned);
#pragma thumb on
#endif /* OV_SELF_021339DC */
#ifdef OV_SELF_02133AA4
extern unsigned char g_CityFacC_ShopInfoWinInst[];
typedef struct Object Object;
typedef struct VTable{void *unused;Object *(*destroy)(Object *);} VTable;
struct Object{VTable *vtable;};
#endif /* OV_SELF_02133AA4 */
#ifdef OV_SELF_02133AC4
extern char * g_CityFacC_ShopInfoWinInst;
extern void TextBoxCanvas_ClearSurface(void *,int),BattleItemEntry_Clear(void *),ItemInfoSlot_CopyAndSetMeta(void *,const void *,int,int);extern void *ItemInfoWin_GetInstance(void);
#endif /* OV_SELF_02133AC4 */
#ifdef OV_SELF_02133B2C
extern unsigned char g_CityFacC_InfoWinCanvasCfg0[];
extern unsigned char g_CityFacC_InfoWinCanvasCfg1[];
extern unsigned char g_CityFacC_InfoWinCanvasCfg2[];
extern unsigned char g_CityFacC_InfoWinFrameAssetName[];
extern unsigned char g_CityFacC_InfoWinFrameAssetGroup[];


typedef struct {unsigned words[8];} Config;
extern void *G8PopupFont_GetBank(void),*G2dResMgr_GetInstance(void);
extern int G9UiTexMgr_GetGaugeCtx(void *),G9UiTexMgr_GetIconCtx(void *),G10_GfxLoadSubAsset(void *,const void *,const void *,int);
extern void QuestOverlay_EnsureLoaded(void *),QuestSpriteCache_EnsureBattle(void *),TextCanvas_InitFromDesc(void *,const Config *),TextBoxCanvas_ClearSurface(void *,int),CityFacC_ShopInfoWin_LoadPanelGfx(void *),CityFacC_FacTask_StartFadeIn(void *,int);
#endif /* OV_SELF_02133B2C */
#ifdef OV_SELF_02133C44
extern int *g_CityFacC_ShopInfoWinInst;
extern const int g_CityFacC_InfoWinPricePosTable[];
extern void TextBoxCanvas_ClearSurface(void *, int);
extern void TextLayer_DrawControlStr(void *, const char *, int, int, unsigned int);
extern int ItemName_FormatFull(char *, void *, int);
extern int ItemSlot_HasQuantity(void *);
extern int CombatItem_HasCategory(void *, int);
extern int G8Item_GetMesetaValue(void *);
extern int G8PopupFont_GetHandle(void *);
extern void *G8TextHud_GetInstance(void);
extern void *G8PopupFont_GetBank(void);
extern void HudNumber_DrawCounter(void *, const int *, unsigned int, int, int, int, int, int, int);
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void SubHudSprite_Submit(void *, int);

typedef struct {
    short a, b;
    int c, x, y;
} Draw;

static inline int is_invalid_cat(int cat) {
    if (cat < 0 || cat >= 4) {
        return 1;
    }
    return 0;
}
#endif /* OV_SELF_02133C44 */
#ifdef OV_SELF_02133D48
typedef struct { short glyph, a, b, pad; int x, y; } Draw;
extern int CombatItem_HasCategory(void *, int), CombatItem_HasSubCategory(void *, int), CityFacC_ShopItem_IsTechLearned(void *, int), CityFacC_ShopInfoWin_CanEquipItem(void *), ItemName_FormatFull(char *, void *, int), TextFmt_Printf(char *, unsigned, const char *, ...);
extern void *EquipBag_GetInstance(void);
extern unsigned char *SaveMgr_GetActiveRecord(void *);
extern void TextBoxCanvas_ClearSurface(void *, int), TextLayer_DrawControlStr(void *, const char *, int, int, int), BattleItemEntry_Clear(void *), vec16_zero(void *), G10_IconApplyDefaults(void *), SubHudSprite_Submit(void *, int);
#endif /* OV_SELF_02133D48 */
#ifdef OV_SELF_02133EC4
typedef struct { unsigned char b[4]; } Id;
typedef struct { unsigned a, b, c; } Data;
typedef struct { Id id; Data data; } Item;
typedef struct { unsigned short glyph, b, c, pad; unsigned x, y; } Draw;

extern int *g_CityFacC_ShopInfoWinInst;
extern unsigned G8ItemKey_Hash(const void *);
extern void CityFacC_ShopInfoWin_ClearSurfaces(int);
extern void BattleItemEntry_Clear(void *);
extern void CityFacC_ShopInfoWin_RenderPanel(void *, int);
extern void CityFacC_ShopInfoWin_DrawDetailText(void *);
extern const char *ItemDesc_LookupEntry(const Item *, int);
extern void TextLayer_DrawControlStr(void *, const char *, int, int, int);
extern void vec16_zero(Draw *);
extern void G10_IconApplyDefaults(Draw *);
extern void SubHudSprite_Submit(Draw *, int);
#endif /* OV_SELF_02133EC4 */
#ifdef OV_SELF_02133FC0
extern int * g_CityFacC_ShopInfoWinInst;
typedef struct {short a,b,c,d;int x,y;} D;
extern int CityFacC_ShopInfoWin_IsReady(void);
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_02133FC0 */
#ifdef OV_SELF_02134000
extern unsigned int * g_CityFacC_ShopInfoWinInst;
#endif /* OV_SELF_02134000 */
#ifdef OV_SELF_02134020
extern unsigned char *g_CityFacC_ShopInfoWinInst;
extern int CityFacC_ShopInfoWin_IsReady(void);
extern void *ItemInfoWin_GetInstance(void);
extern int ItemEquip_IsAllowedForActor(void *, void *);
extern int CombatItem_HasCategory(void *, int);
extern int CombatItem_HasSubCategory(void *, int);
extern int TechDisk_CanLearn(void *, void *);
#endif /* OV_SELF_02134020 */
#ifdef OV_SELF_02134074
extern int CityFacC_ShopInfoWin_IsReady(void);
extern void *ItemInfoWin_GetInstance(void);
extern int ItemDesc_GetEquipGroup(void *,const void *);
#endif /* OV_SELF_02134074 */
#ifdef OV_SELF_02134090
extern char g_CityFacC_StatPanelAssetName[]; extern char g_CityFacC_StatPanelAssetGroup[]; extern char g_CityFacC_StatPanelPalGroup[];
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,const void *,const void *,int);
extern void Res2d_LoadIndexedPalette(void *,const void *,int);
extern void ItemInfoWin_Create(void);
#endif /* OV_SELF_02134090 */
#ifdef OV_SELF_021340D0
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,int *);
extern void ItemInfoWin_Destroy(void);
extern void SpriteSlot_ClearEntry(void *,int);
#endif /* OV_SELF_021340D0 */
#ifdef OV_SELF_021340FC
typedef struct{unsigned short a,b,c,pad;int x,y;}Draw;
extern int CityFacC_ItemStat_UpdateAndRender(void *);extern void *ItemInfoWin_GetInstance(void);extern void ItemInfoSlot_CopyAndSetMeta(void *,void *,int,int),ItemDescPanel_Render(void *,void *),vec16_zero(Draw *),G10_IconApplyDefaults(Draw *),SubHudSprite_Submit(Draw *,int);
#endif /* OV_SELF_021340FC */
#ifdef OV_SELF_021341D4
extern unsigned char g_LootOverrideActiveData[];
extern unsigned char g_LootOverrideModeData[];
extern unsigned char g_LootOverrideRegionData[];
#endif /* OV_SELF_021341D4 */
#ifdef OV_SELF_021341F0
extern char g_LootOverrideActive[];
#define G g_LootOverrideActive
#endif /* OV_SELF_021341F0 */
#ifdef OV_SELF_021341FC
extern unsigned int * g_CityFacC_ShopStockInst;
#endif /* OV_SELF_021341FC */
#ifdef OV_SELF_02134214
extern unsigned int * g_CityFacC_ShopStockInst;
extern void CityFacC_ShopStock_FinishNarcLoad(void *);
#endif /* OV_SELF_02134214 */
#ifdef OV_SELF_02134238
extern void *NARC_GetFileByIndex(void *,int);extern void *Rel_ResolveTable(void *);extern int CityFacC_ShopStock_GenerateStock(void *);extern void CityFacC_ShopStock_Destroy(void);
#endif /* OV_SELF_02134238 */
#ifdef OV_SELF_02134274
typedef struct {
    short unused, total, fixed, sample;
    const unsigned char *keys;
} Policy;

typedef struct {
    Policy policies[10];
    int thresholds[10];
} PolicyTable;

typedef struct {
    unsigned long long x;
    unsigned long long mul;
    unsigned long long add;
} RandCtx;

extern unsigned g_LootOverrideExtra;
extern void *g_StageRngOverride;
extern unsigned char g_LootOverrideActive, g_LootOverrideMode, g_LootOverrideRegion;

extern void *RangeState_Create(unsigned, unsigned);
extern void *EquipBag_GetInstance(void);
extern void *SaveMgr_GetActiveRecord(void *);
extern void *psz_new_array(unsigned);
extern void psz_delete_buf(void *);
extern void CityFacC_ShopStock_ClearEntry(void *);
extern void CityFacC_ShopStock_RollItemMods(void *, void *, const void *);

#pragma always_inline on
static inline unsigned math_rand32(RandCtx *ctx, unsigned max) {
    ctx->x = ctx->mul * ctx->x + ctx->add;
    if (max == 0) {
        return (unsigned)(ctx->x >> 32);
    } else {
        return (unsigned)(((ctx->x >> 32) * max) >> 32);
    }
}
#endif /* OV_SELF_02134274 */
#ifdef OV_SELF_02134428
enum { E0 = 0, E1 = 1 };
typedef struct { unsigned char id[4]; unsigned data[3]; unsigned price; } Item;
typedef struct { unsigned char id[4]; unsigned short price; } Price;
extern void ItemDesc_ApplyExtraMod(Item *, int);
extern unsigned G8ItemKey_Hash(const void *);
extern void *CityFacC_ShopStock_FindPriceCategory(void *, const void *);
extern int *CityFacC_ShopStock_FindPriceEntry(void *, const void *);
extern int CityFacC_ShopStock_ApplyPriceModifiers(Item *, int);
#endif /* OV_SELF_02134428 */
#ifdef OV_SELF_021344BC
extern unsigned int *g_CityFacC_ShopStockInst;
extern char g_CityFacC_EmptyStockEntry[];
#endif /* OV_SELF_021344BC */
#ifdef OV_SELF_021344E4
extern unsigned int * g_CityFacC_ShopStockInst;
#endif /* OV_SELF_021344E4 */
#ifdef OV_SELF_021344F8
extern void * g_CityFacC_ShopStockInst;
extern int CityFacC_ShopStock_CalcItemPrice(void *,unsigned int);
#endif /* OV_SELF_021344F8 */
#ifdef OV_SELF_02134514
extern short *CityFacC_ShopStock_FindPriceCategory(void *, void *);
extern int *CityFacC_ShopStock_FindPriceEntry(void *, void *);
extern int CityFacC_ShopStock_ApplyPriceModifiers(void *, int);
#endif /* OV_SELF_02134514 */
#ifdef OV_SELF_02134550
typedef struct { int rows; int columns; unsigned char *entries; } Table;
extern unsigned char g_CityFacC_PriceCatFallback[];
extern int CityFacC_ShopStock_IsSpecialWeapon(void *);
#endif /* OV_SELF_02134550 */
#ifdef OV_SELF_021345C4
extern unsigned char g_CityFacC_PriceEntryFallback[];
extern int CityFacC_ShopStock_IsSpecialWeapon(const void *);
#endif /* OV_SELF_021345C4 */
#ifdef OV_SELF_021345F8
typedef struct { unsigned char a, b, c, d; } Desc;
typedef struct { int v[5]; } Table5;
extern const Table5 g_CityFacC_PriceModFactorTable;
extern int CityFacC_ShopStock_ClampPercentA(int);
extern int CityFacC_ShopStock_ClampPercentB(int);
extern int Weapon_GetElementAdjust(const void *, unsigned int);
#endif /* OV_SELF_021345F8 */
#ifdef OV_SELF_02134784
extern struct { void * f[256]; } g_CityFacC_ShopStockInst;
extern void *psz_new(unsigned int);
extern void *CityFacC_ShopStock_Ctor(void *,unsigned int);
#endif /* OV_SELF_02134784 */
#ifdef OV_SELF_021347AC
extern const char g_CityFacC_ShopNarcPathFmt[];
extern unsigned char g_CityFacC_ShopNarcRootDir[];
extern int Upper_Snprintf(char *,unsigned,const char *,...);extern void *psz_new(unsigned),*NARC_Ctor(void *,void *,int);extern int NARC_LoadAsync(void *,void *,void *);
#endif /* OV_SELF_021347AC */
#ifdef OV_SELF_02134810
extern struct { void * f[256]; } g_CityFacC_ShopStockInst;
extern void *CityFacC_ShopStock_Dtor(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_02134810 */
#ifdef OV_SELF_02134834
extern void psz_delete_buf(void *),psz_delete(void *),RangeState_NullDtor(void *);
#endif /* OV_SELF_02134834 */
#ifdef OV_SELF_02134868
extern int g_CityFacC_ShopControlState[];
#define G g_CityFacC_ShopControlState
#endif /* OV_SELF_02134868 */
#ifdef OV_SELF_02134874
extern int NetSession_IsReadyForField(void);
#endif /* OV_SELF_02134874 */
#ifdef OV_SELF_02134888
extern int CityFacC_ShopStock_IsNetFieldReady(void);
#endif /* OV_SELF_02134888 */
#ifdef OV_SELF_02134A14
extern void AuraFxSlotSet_ApplyPalette(void *),G2dBgLayer_Ctor(void *);
#endif /* OV_SELF_02134A14 */
#ifdef OV_SELF_02134A20
extern void AuraFxSlotSet_ApplyPalette(void *),CityFacC_ShopBg_ClearMainBg3(void *),UiV6_TouchMenuBaseDtor(void *);
#endif /* OV_SELF_02134A20 */
#ifdef OV_SELF_02134A34
extern char g_CityFacC_ShopMainBgPaths[];
extern void G2dBgLayer_LoadSync(void *,const void *,unsigned int,unsigned int,unsigned int);
#endif /* OV_SELF_02134A34 */
#ifdef OV_SELF_02134A58
extern void AT1_MI_CpuFillFast(unsigned int,void *,unsigned int);
extern void *G2_GetBG3ScrPtr(void), *G10_GxMainBg3CharPtr(void);
#endif /* OV_SELF_02134A58 */
#ifdef OV_SELF_02134AE8
extern char g_CityFacC_PhotonItemIdTable[];
extern int CityFacC_ShopCommon_BuildPhotonKey(unsigned char *,int);
#endif /* OV_SELF_02134AE8 */
#ifdef OV_SELF_02134B30
extern char g_CityFacC_PhotonItemIdTable[];
extern void ItemIdKey_Clear(void *);
#endif /* OV_SELF_02134B30 */
#ifdef OV_SELF_02134B68
extern void * g_CityFacC_ShopMsgBankPath;
extern void *Gp2_MsgMgrGetInstance(void);
extern int MsgMgr_LoadBank(void *,void *,int);
#endif /* OV_SELF_02134B68 */
#ifdef OV_SELF_02134B90
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int);
#endif /* OV_SELF_02134B90 */
#ifdef OV_SELF_02134BAC
extern void *CityFacC_ShopBg_Ctor(void *);
extern void *CityFacC_ShopMsg_LoadBank(void *);
extern void BattleItemEntry_Clear(void *);
#endif /* OV_SELF_02134BAC */
#ifdef OV_SELF_02134BDC
extern void * g_CityFacC_ShopInfoWinInst;
extern unsigned char g_CityFacC_ShopBuyListCfg[];
typedef struct {unsigned words[7];} Config;
extern void CityFacC_ShopStock_Create(int),CityFacC_ShopInfoWin_CreateStandard(void *,int);
extern const char *CityFacC_ShopUi_DrawHeaderAlt(int);
extern int CityFacC_ShopStock_GetShopKind(void);
extern void CityFacC_ShopList_Create(void *,const Config *,int,int,int),CityFacC_ShopBg_LoadMainBg(void *,int),CityFacC_ShopUi_DrawShopTitleAndHelp(void *),QuestBanner_CreateGlobal(void);
#endif /* OV_SELF_02134BDC */
#ifdef OV_SELF_02134CA0
extern int CityFacC_ShopStock_PollState(void), CityFacC_ShopStock_GetShopKind(void), CityFacC_ShopItem_GetPhotonDropCount(void), CityFacC_ShopStock_GetStockCount(void);
extern int *CityFacC_ShopStock_GetStockEntry(int);
extern void *EquipBag_GetInstance(void);
extern int *SaveMgr_GetActiveRecord(void *);
extern int ItemSlot_HasQuantity(void *), ItemParam_GetMaxStackCount(void *), CityFacC_ShopItem_GetInventoryQty(void *);
#pragma thumb off
extern long long FixedMath_Div(int, int);
extern void FbMem_ZeroBytes(void *, unsigned int);
#pragma thumb on
extern void CityFacC_ShopList_AddEntryGlobal(void *, void *);
typedef struct { unsigned char b[4]; } Item;
#endif /* OV_SELF_02134CA0 */
#ifdef OV_SELF_02134D70
typedef struct { unsigned char b[4]; } Key;
typedef struct { unsigned w[3]; } Tail;
extern int *CityFacC_ShopBuy_GetGlobal(void);
extern int CityFacC_ShopBuy_ValidatePurchase(const void *, int, int *), CityFacC_ShopUi_MapKindToMsgGroup(unsigned), CityFacC_ShopItem_IsTechLearned(const void *, int), CityFacC_ShopItem_CheckEquipReq(const void *), CityFacC_ShopInfoWin_CanEquipItem(const void *), CityFacC_ShopStock_GetShopKind(void);
extern const char *CityFacC_ShopMsg_LookupShopText(void *, int, int);
extern void CityFacC_ShopBuy_ConfirmPurchase(void), CityFacC_ShopBuy_CancelDialog(void);
extern void CityFacC_ShopUi_OpenDialog(void *, const char *, const char *, unsigned, void (*)(void), void (*)(void), unsigned, unsigned);
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_02134D70 */
#ifdef OV_SELF_02134F0C
extern int CityFacC_ShopStock_GetStockCount(void);
extern int CityFacC_ShopStock_GetShopKind(void);
extern int CityFacC_ShopItem_GetPhotonDropCount(void);
extern int G8Item_GetMesetaValue(void *);
extern int ItemBag_HasItem(void *, void *);
extern int *CityFacC_ShopStock_GetStockEntry(int);
extern char *EquipBag_GetInstance(void);
extern char *SaveMgr_GetActiveRecord(void *);
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_02134F0C */
#ifdef OV_SELF_02134F8C
extern void *g_CityFacC_ShopListInst;
extern int *CityFacC_ShopBuy_GetGlobal(void);
extern int CityFacC_ShopBuy_ExecutePurchase(void *),CityFacC_ShopBuy_PopulateList(void *);
extern void CityFacC_FacDialog_DestroyById(int,void *),CityFacC_ShopList_ClearAllTabs(void);
#endif /* OV_SELF_02134F8C */
#ifdef OV_SELF_02134FE0
extern unsigned int CityFacC_ShopStock_GetShopKind(void);
extern void CityFacC_ShopItem_InitPhotonDropKey(void *),PlayRecord_ResetTrackerRange(int),StageAudio_PlayCue(int,int,int,int,int);
extern char *EquipBag_GetInstance(void),*SaveMgr_GetActiveRecord(void *);
extern int ItemBag_FindByKey(void *,const void *),Inventory_SetSlotCountV3(void *,int,int),G8Inventory_AddItem(void *,void *,int);
#endif /* OV_SELF_02134FE0 */
#ifdef OV_SELF_02135084
extern void CityFacC_ShopUi_DrawCenteredText(void *, int, int);
#endif /* OV_SELF_02135084 */
#ifdef OV_SELF_02135094
extern void CityFacC_TextCanvas_DrawControlStr(const char *,int,int,int);
#endif /* OV_SELF_02135094 */
#ifdef OV_SELF_021350A4
extern unsigned int PSZ_StrNLen(const void *, unsigned int);
extern void CityFacC_TextCanvas_DrawControlStr(const void *, int, int, int);
#endif /* OV_SELF_021350A4 */
#ifdef OV_SELF_02135118
extern void *Gp2_MsgMgrGetInstance(void);
extern void *ResourceTable_LookupEntry(void *,int,int,int);
#endif /* OV_SELF_02135118 */
#ifdef OV_SELF_02135140
extern void CityFacC_SpriteMgr_Create(int),CityFacC_SpriteMgr_LoadSlot(int);
extern void *G8PopupFont_GetBank(void);
extern void QuestOverlay_EnsureLoaded(void *),QuestSpriteCache_EnsureBattle(void *);
#endif /* OV_SELF_02135140 */
#ifdef OV_SELF_02135160
extern void CityFacC_SpriteMgr_Destroy(void *);
#endif /* OV_SELF_02135160 */
#ifdef OV_SELF_02135168
extern void * g_CityFacC_ShopListInst;
extern unsigned char g_CityFacC_ShopDialogTemplate[];
typedef struct { unsigned w[9]; } Rec9_02135168;
extern int TextFmt_Printf(char *, unsigned, const char *, ...);
extern void CityFacC_FacDialog_UpdateById(int, void *, const void *);
extern int CityFacC_FacDialog_Spawn(void *, const void *);
#endif /* OV_SELF_02135168 */
#ifdef OV_SELF_021351E0
extern void * g_CityFacC_ShopListInst;
extern void CityFacC_FacDialog_DestroyById(int,void *);
#endif /* OV_SELF_021351E0 */
#ifdef OV_SELF_021351FC
extern unsigned char g_CityFacC_FacilityIconTable[];
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void G8Minimap_CopyBasePos(void *,void *);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_021351FC */
#ifdef OV_SELF_021352A8
extern void *Gp2_MsgMgrGetInstance(void);
extern void *ResourceTable_LookupEntry(void *, int, int, int);
extern int g_CityFacC_ShopMsgIndexGrid[6][7];
extern int g_CityFacC_ShopMsgSubTableIds[];
#endif /* OV_SELF_021352A8 */
#ifdef OV_SELF_02135338
typedef struct { unsigned x, y; } Point;
typedef struct { unsigned short glyph, b, c, pad; unsigned x, y; } Draw;
extern const Point g_CityFacC_CurrencyPosTable[];
extern const Point g_CityFacC_BagUsedPos;
extern const Point g_CityFacC_BagCapPos;
extern const Point g_CityFacC_BagSlashPos;
extern int CityFacC_ShopStock_GetShopKind(void), CityFacC_ShopItem_GetPhotonDropCount(void), CityFacC_SpriteMgr_GetHandle(int);
extern char *EquipBag_GetInstance(void);
extern int *SaveMgr_GetActiveRecord(void *);
extern int ItemBag_CountOccupied(void *);
extern void *G8TextHud_GetInstance(void);
extern void HudNumber_DrawCounter(void *, const Point *, int, int, int, int, int, int, int);
extern void vec16_zero(Draw *), G10_IconApplyDefaults(Draw *), G8Minimap_CopyBasePos(void *, const void *), SubHudSprite_Submit(Draw *, int);
#endif /* OV_SELF_02135338 */
#ifdef OV_SELF_02135430
extern struct { void * f[256]; } g_CityFacC_ShopBuyInst;
extern void *psz_new(unsigned int);
extern void *CityFacC_ShopBuy_Ctor(void *);
#endif /* OV_SELF_02135430 */
#ifdef OV_SELF_02135454
extern void * g_CityFacC_ShopBuyInst;
#endif /* OV_SELF_02135454 */
#ifdef OV_SELF_02135464
extern char * g_CityFacC_ShopBuyInst;
extern void CityFacC_ShopStock_Destroy(void);extern void CityFacC_ShopInfoWin_DestroyGlobal(void);extern void CityFacC_ShopBg_ClearMainBg3(void *);extern void CityFacC_ShopMsg_UnloadBank(void *);extern void *CityFacC_ShopBg_Dtor(void *);extern void psz_delete(void *);extern void QuestBanner_DestroyGlobal(void);
#endif /* OV_SELF_02135464 */
#ifdef OV_SELF_021354A4
extern void G2dBgLayer_Ctor(void *), CityFacC_ShopScene_LoadAssets(void *), CityFacC_ShopBg_LoadSubBg(void *, int), CityFacC_TextCanvas_Create(int), CityFacC_ShopUi_InitSprites(void);
#endif /* OV_SELF_021354A4 */
#ifdef OV_SELF_021354F4
extern void CityFacC_ShopSell_DestroyGlobal(void),CityFacC_ShopBuy_DestroyGlobal(void),CityFacC_ShopScene_UnloadAssets(void *),CityFacC_ShopUi_DestroySprites(void),CityFacC_TextCanvas_Destroy(void),AT1_MI_CpuFillFast(int,void *,unsigned),UiV6_TouchMenuBaseDtor(void *);extern void *G2_GetBG0CharPtr(void),*G2_GetBG0ScrPtr(void);
#endif /* OV_SELF_021354F4 */
#ifdef OV_SELF_02135544
extern unsigned char g_CityFacC_ShopMsgBankPath[];
extern unsigned char g_CityFacC_ShopMenuSpriteName[];
extern unsigned char g_CityFacC_ShopMenuSpriteGroup[];
extern unsigned char g_CityFacC_ShopSceneMsgHandle[];






extern void CityFacC_ShopScene_LoadMainBg(void *);
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,void *,void *,int);
extern void *psz_new(int);
extern void *Gp2_MsgMgrGetInstance(void);
extern int MsgMgr_LoadBank(void *,void *,int);
#endif /* OV_SELF_02135544 */
#ifdef OV_SELF_0213559C
extern int * g_CityFacC_ShopSceneMsgHandle;
extern void CityFacC_TextCanvas_Clear(void);
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,int *);
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int);
extern void psz_delete(void *);
extern void CityFacC_ShopScene_ClearMainBg3(void *);
#endif /* OV_SELF_0213559C */
#ifdef OV_SELF_021355EC
extern void *g_CityFacC_ShopControlState;
extern void CityFacC_ShopUi_DrawFacilityIcon(int);
extern void StageObjTarget_Dispatch(void);
extern void CityFacC_ShopScene_DrawMenuButtons(int *), CityFacC_ShopScene_DrawMenuLabels(int *);
extern int Pad_IsRepeatPressed(unsigned), CityFacC_ShopScene_PollMenuInput(int *), ScreenFade_IsAnyActive(void);
extern void StageAudio_PlayCue(unsigned, unsigned, int, unsigned, int), ScreenFade_Start(int, int, int);
extern void *CityFacC_ShopSell_GetGlobal(void), *CityFacC_ShopBuy_GetGlobal(void);
extern int CityFacC_ShopSell_Update(void *), CityFacC_ShopBuy_Update(void *);
extern void CityFacC_ShopSell_DestroyGlobal(void), CityFacC_ShopBuy_DestroyGlobal(void);
extern void CityFacC_SpriteMgr_UnloadSlot(int), CityFacC_ShopScene_LoadAssets(int *), CityFacC_ShopScene_UnloadAssets(int *);
extern void CityFacC_ShopBuy_CreateGlobal(void), CityFacC_ShopSell_CreateGlobal(void);
extern void CityFacC_ShopBuy_Open(void *, void *, int), CityFacC_ShopSell_Open(void *, void *, int);
#endif /* OV_SELF_021355EC */
#ifdef OV_SELF_02135750
extern int Pad_IsHeld(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
extern int Pad_IsRepeatPressed(int);
extern int ScreenFade_IsAnyActive(void);
#endif /* OV_SELF_02135750 */
#ifdef OV_SELF_021357B0
extern const int g_CityFacC_ShopMenuLabelIds[];
extern void * g_CityFacC_ShopSceneMsgHandle;
extern void CityFacC_TextCanvas_Clear(void);extern const char *CityFacC_ShopMsg_LookupEntry(void *,int);extern void CityFacC_ShopUi_DrawFooterText(const char *);extern void CityFacC_TextCanvas_DrawControlStr(const char *,int,int,int);
#endif /* OV_SELF_021357B0 */
#ifdef OV_SELF_02135808
extern void SubHudSprite_Submit(void *, int);
struct Pos {
    int x;
    int y;
};
struct Global_0213be28 {
    int pad[6];
    struct Pos pos;
};
extern struct Global_0213be28 g_CityFacC_ShopMenuBtnPos;
struct Draw {
    short a, b, c, pad;
    int x, y;
};
#endif /* OV_SELF_02135808 */
#ifdef OV_SELF_02135864
extern unsigned char g_CityFacC_ShopMainBgPath[];
extern void G2_SetVisiblePlaneMask(int);
extern void G2dBgLayer_LoadSync(void *,void *,int,int,int);
#endif /* OV_SELF_02135864 */
#ifdef OV_SELF_021358B4
extern void AT1_MI_CpuFillFast(unsigned int,void *,unsigned int);
extern void *G2_GetBG3ScrPtr(void), *G10_GxMainBg3CharPtr(void);
#endif /* OV_SELF_021358B4 */
#ifdef OV_SELF_021358EC
extern void *CityFacC_ShopBg_Ctor(void *);
extern void *CityFacC_ShopMsg_LoadBank(void *);
extern void BattleItemEntry_Clear(void *);
#endif /* OV_SELF_021358EC */
#ifdef OV_SELF_02135924
typedef unsigned int u32;
typedef struct { u32 w[7]; } Cfg;
extern void CityFacC_ShopStock_Create(u32);
extern void CityFacC_ShopInfoWin_CreateStandard(void *, u32);
extern void *CityFacC_ShopSell_LookupMsg(int);
extern void CityFacC_ShopList_Create(void *, void *, u32, u32, u32);
extern void CityFacC_ShopBg_LoadMainBg(void *, int);
extern void *CityFacC_ShopMsg_LookupEntry(void *, int);
extern void CityFacC_ShopUi_DrawHeaderDefault(void *);
extern void CityFacC_ShopUi_DrawFooterText(void *);
extern void QuestBanner_CreateGlobal(void);
extern const Cfg g_CityFacC_ShopSellListCfg;
extern char *g_CityFacC_ShopInfoWinInst;
#endif /* OV_SELF_02135924 */
#ifdef OV_SELF_021359E4
extern unsigned char g_CityFacC_ShopSellAuxTemplate[];
typedef struct{int w[6];} Config;
extern int CityFacC_ShopStock_PollState(void),CityFacC_ShopStock_GetSellPriceGlobal(void *);
extern char *EquipBag_GetInstance(void);
extern void *G8ActionMgr_LookupEntry(void *,int);
extern void CityFacC_ShopList_AddEntryGlobal(void *,Config *);
#endif /* OV_SELF_021359E4 */
#ifdef OV_SELF_02135A80
typedef unsigned char u8;
typedef struct { u8 b[4]; } Head4;
typedef struct { unsigned w[3]; } Tail12;
typedef struct { Head4 head; Tail12 tail; } Item16;

extern char *CityFacC_ShopSell_GetGlobal(void);
extern int CityFacC_ShopSell_ValidateSale(void *, int, int, int *), CityFacC_ShopUi_MapKindToMsgGroup(unsigned);
extern const char *CityFacC_ShopMsg_LookupShopText(void *, int, int);
extern void CityFacC_ShopSell_ConfirmDialog(void), CityFacC_ShopSell_CancelDialog(void);
extern void CityFacC_ShopUi_OpenDialog(int *, const char *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#endif /* OV_SELF_02135A80 */
#ifdef OV_SELF_02135B54
extern int CityFacC_ShopStock_GetSellPriceGlobal(void *), G8Item_GetMesetaValue(void *), ItemBag_TryEquipSlot(void *, int, int, int);
extern char *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *);
#endif /* OV_SELF_02135B54 */
#ifdef OV_SELF_02135C00
extern char *EquipBag_GetInstance(void);
extern int G8Item_GetMesetaValue(void *);
extern int Inventory_SetSlotCountV3(void *, int, int);
extern char *SaveMgr_GetActiveRecord(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);
typedef struct { int a; int b; int val; } Sub;
typedef struct { char pad[0x2c]; Sub sub; } Stats;
#endif /* OV_SELF_02135C00 */
#ifdef OV_SELF_02135C50
extern int * g_CityFacC_ShopSellInst;
extern void *Gp2_MsgMgrGetInstance(void);
extern void *ResourceTable_LookupEntry(void *,int,int,int);
#endif /* OV_SELF_02135C50 */
#ifdef OV_SELF_02135C88
extern struct { void * f[256]; } g_CityFacC_ShopSellInst;
extern void *psz_new(unsigned int);
extern void *CityFacC_ShopSell_Ctor(void *);
#endif /* OV_SELF_02135C88 */
#ifdef OV_SELF_02135CAC
extern void * g_CityFacC_ShopSellInst;
#endif /* OV_SELF_02135CAC */
#ifdef OV_SELF_02135CBC
extern char * g_CityFacC_ShopSellInst;
extern void CityFacC_ShopStock_Destroy(void);extern void CityFacC_ShopInfoWin_DestroyGlobal(void);extern void CityFacC_ShopBg_ClearMainBg3(void *);extern void CityFacC_ShopMsg_UnloadBank(void *);extern void *CityFacC_ShopBg_Dtor(void *);extern void psz_delete(void *);extern void QuestBanner_DestroyGlobal(void);
#endif /* OV_SELF_02135CBC */
#ifdef OV_SELF_02135CFC
extern unsigned char g_CityFacC_PhotonCollListCfg[];
typedef struct {unsigned words[7];} Config;
extern void *CityFacC_ShopBg_Ctor(void *),*CityFacC_ShopMsg_LoadBank(void *);
extern void ItemIdKey_Clear(void *),BattleItemEntry_Clear(void *),CityFacC_ShopBg_LoadMainBg(void *,int);
extern void CityFacC_TextCanvas_Create(int),CityFacC_SpriteMgr_Create(int),CityFacC_ShopUi_InitSprites(void),QuestBanner_CreateGlobal(void);
extern void CityFacC_ShopInfoWin_CreateStandard(void *,int),CityFacC_ShopList_Create(void *,const Config *,int,int,int);
extern void CityFacC_ShopList_IsBusy(void),CityFacC_PhotonColl_PopulateList(void *);
extern const char *CityFacC_ShopMsg_LookupEntry(void *,int);
extern void CityFacC_ShopUi_DrawHeaderDefault(const char *),CityFacC_ShopUi_DrawFooterText(const char *);
#endif /* OV_SELF_02135CFC */
#ifdef OV_SELF_02135DA4
extern void CityFacC_TextCanvas_Destroy(void);extern void CityFacC_ShopInfoWin_DestroyGlobal(void);extern void QuestBanner_DestroyGlobal(void);extern void CityFacC_SpriteMgr_Destroy(void);extern void CityFacC_ShopUi_DestroySprites(void);extern void CityFacC_ShopBg_ClearMainBg3(void *);extern void CityFacC_ShopMsg_UnloadBank(void *);extern void *CityFacC_ShopBg_Dtor(void *);
#endif /* OV_SELF_02135DA4 */
#ifdef OV_SELF_02135DD4
typedef struct {
    unsigned char bytes[4];
} Id;

extern void *g_CityFacC_ShopListInst;
extern void CityFacC_ShopUi_DrawFacilityIcon(int);
extern void StageObjTarget_Dispatch(void);
extern void CityFacC_ShopUi_DrawCurrencyAndBag(void);
extern void CityFacC_PhotonColl_SetListFlag(int);
extern void CityFacC_ShopInfoWin_SetItem(void *);
extern unsigned G8ItemKey_Hash(const Id *);
#endif /* OV_SELF_02135DD4 */
#ifdef OV_SELF_02135E68
extern char * g_CityFacC_ShopListInst;
#endif /* OV_SELF_02135E68 */
#ifdef OV_SELF_02135E7C
typedef unsigned char u8;

typedef struct Rec24 {
    unsigned w[6];
} Rec24;

typedef struct ExchangeEntry {
    u8 item[4];
    unsigned price;
} ExchangeEntry;

extern const Rec24 g_CityFacC_PhotonCollAuxTemplate;
extern const ExchangeEntry g_CityFacC_PhotonExchangeTable[];
extern char *EquipBag_GetInstance(void);
extern void CityFacC_PhotonColl_BuildItemKey(u8 *, int);
extern int ItemBag_FindByKey(void *, void *);
extern void *G8ActionMgr_LookupEntry(void *, int);
extern int G8Item_GetMesetaValue(void *);
extern void CityFacC_ShopList_AddEntryGlobal(void *, void *);
extern int ItemBag_CountOccupied(void *);
extern const char *CityFacC_ShopMsg_LookupShopText(void *, int, int);
extern void CityFacC_PhotonColl_OnResultClose(void);
extern void CityFacC_ShopUi_OpenDialog(void *, const char *, unsigned, unsigned, void (*)(void), unsigned, unsigned, unsigned);
extern void StageAudio_PlayCue(unsigned, unsigned, int, unsigned, int);
#endif /* OV_SELF_02135E7C */
#ifdef OV_SELF_02135F78
typedef unsigned char u8;
typedef struct { u8 b[4]; } Id_12;
extern char *g_CityFacC_PhotonCollInst;
extern int CityFacC_PhotonColl_ValidateExchange(Id_12 *, unsigned, int *, Id_12 *);
extern void *ItemIdKey_Copy(void *, const void *);
extern const char *CityFacC_ShopMsg_LookupShopText(void *, int, int);
extern int ItemText_ReadDesc(void *, Id_12 *, int);
extern void CityFacC_PhotonColl_ConfirmExchange(void);
extern void CityFacC_PhotonColl_CancelDialog(void);
extern void CityFacC_ShopUi_OpenDialog(int *, const char *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#endif /* OV_SELF_02135F78 */
#ifdef OV_SELF_0213602C
typedef unsigned char u8;

typedef struct ItemCode {
    u8 b[4];
} ItemCode;

typedef struct ExchangeEntry {
    u8 item[4];
    int price;
} ExchangeEntry;

extern ExchangeEntry g_CityFacC_PhotonExchangeTable[];
extern void CityFacC_PhotonColl_BuildItemKey(ItemCode *, int);
extern unsigned G8ItemKey_Hash(ItemCode *);
extern char *EquipBag_GetInstance(void);
extern char *SaveMgr_GetActiveRecord(void *);
extern void *BattleItemEntry_Clear(u8 *);
extern void *ItemIdKey_Copy(u8 *, const u8 *);
extern int ItemBag_HasItem(void *, void *);
#endif /* OV_SELF_0213602C */
#ifdef OV_SELF_021360F0
extern char * g_CityFacC_PhotonCollInst;
extern int CityFacC_PhotonColl_ExecuteExchange(void *);
extern void CityFacC_ShopUi_CloseDialog(void *);
extern void CityFacC_ShopList_ClearAllTabs(void);
extern void CityFacC_PhotonColl_PopulateList(void *);
#endif /* OV_SELF_021360F0 */
#ifdef OV_SELF_02136134
extern char * g_CityFacC_PhotonCollInst;
extern void CityFacC_ShopUi_CloseDialog(int *);
extern void *BattleItemEntry_Clear(void *);
extern void CityFacC_ShopList_ClearAllTabs(void),CityFacC_PhotonColl_PopulateList(void *);
#endif /* OV_SELF_02136134 */
#ifdef OV_SELF_0213617C
typedef unsigned char u8;
typedef struct { u8 b[4]; } Head4;
typedef struct { unsigned w[3]; } Tail12;
typedef struct { Head4 head; Tail12 tail; } Item16;

extern char *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *);
extern int ItemBag_FindByKey(void *, void *), Inventory_SetSlotCountV3(void *, int, int), G8Inventory_AddItem(void *, void *, int);
extern void StageAudio_PlayCue(unsigned, unsigned, int, unsigned, int);
extern void *BattleItemEntry_Clear(void *), *ItemIdKey_Copy(void *, const void *);
extern void CityFacC_ShopStock_SetLootOverride(int, int), ItemDesc_ApplyExtraMod(void *, int), CityFacC_ShopStock_ClearLootOverride(void);
extern const char *CityFacC_ShopMsg_LookupShopText(void *, int, int);
extern int ItemName_FormatFull(void *, void *, int);
extern void CityFacC_PhotonColl_FinishExchange(void);
extern void CityFacC_ShopUi_OpenDialog(int *, const char *, unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
#endif /* OV_SELF_0213617C */
#ifdef OV_SELF_02136278
extern struct { void * f[256]; } g_CityFacC_PhotonCollInst;
extern void *psz_new(unsigned int);
extern void *CityFacC_PhotonColl_Ctor(void *,unsigned int);
#endif /* OV_SELF_02136278 */
#ifdef OV_SELF_021362A0
extern struct { void * f[256]; } g_CityFacC_PhotonCollInst;
extern void *CityFacC_PhotonColl_Dtor(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_021362A0 */
#ifdef OV_SELF_021362C4
extern int g_CityFacC_PassMsgBankHandles[];
extern void *Gp2_MsgMgrGetInstance(void);
extern void *ResourceTable_LookupEntry(void *,int,int,int);
#endif /* OV_SELF_021362C4 */
#ifdef OV_SELF_021362F4
extern int g_CityFacC_PassMsgInitFlag[];
extern int g_CityFacC_PassMsgBankHandles[];
extern char g_CityFacC_PassMsgBankAPath[];
extern char g_CityFacC_PassMsgBankBPath[];




extern void *Gp2_MsgMgrGetInstance(void);
extern int MsgMgr_LoadBank(void *,const void *,int);
extern void *G8InteractPrompt_Get(void);
extern void QuestTracker_SetActiveId(void *,int);
#endif /* OV_SELF_021362F4 */
#ifdef OV_SELF_02136344
extern int g_CityFacC_PassMsgBankHandles[];
extern int g_CityFacC_PassMsgInitFlag[];
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int);
#endif /* OV_SELF_02136344 */
#ifdef OV_SELF_02136380
extern struct { void * f[256]; } g_CityFacC_PassRewardInst;
extern void *psz_new(unsigned int);
extern void *CityFacC_PassReward_Ctor(void *);
#endif /* OV_SELF_02136380 */
#ifdef OV_SELF_021363A4
extern void ItemIdKey_Clear(void *);
#endif /* OV_SELF_021363A4 */
#ifdef OV_SELF_021363C4
extern void *CityFacC_PassReward_ClearSlot(void *);
#endif /* OV_SELF_021363C4 */
#ifdef OV_SELF_021363E8
extern void * g_CityFacC_PassRewardInst;
extern void psz_delete(void *);
#endif /* OV_SELF_021363E8 */
#ifdef OV_SELF_02136404
extern void * g_CityFacC_PassRewardInst;
extern int CityFacC_PassReward_Update(void *);
#endif /* OV_SELF_02136404 */
#ifdef OV_SELF_0213641C
extern void CityFacC_PassReward_PrepareDelivery(void *);
extern int CityFacC_PassReward_IsPopupBusy(void *);
#endif /* OV_SELF_0213641C */
#ifdef OV_SELF_0213643C
typedef struct { unsigned char b[4]; } Key;
typedef struct { unsigned char b[20]; } Row;
typedef struct {
    int state;
    Row rows[4];
    int count;
    int total;
} Exchange;
extern const char *g_CityFacC_PassRewardFmtStrings[];
extern int *QuestSave_GetModeState(void);
extern void CityFacC_PassReward_ClearPopupFlag(void), CityFacC_PassReward_LoadMissionRewards(void *), CityFacC_PassReward_GrantAll(void);
extern const char *CityFacC_MsgPopup_ShowByKey(int, int);
extern void CityFacC_MsgPopup_FormatPrintf(const char *, const void *, int, int, unsigned, unsigned, unsigned, unsigned, unsigned);
extern int ItemText_ReadDesc(void *, void *, int), ItemSlot_HasQuantity(void *), G8Item_GetMesetaValue(void *);
extern int TextFmt_Printf(char *, unsigned, const char *, ...);
extern void CityFacC_PassReward_FormatDecimal(char *, int, int);
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_0213643C */
#ifdef OV_SELF_0213658C
extern char * g_CityFacC_MsgPopupMgr;
#endif /* OV_SELF_0213658C */
#ifdef OV_SELF_02136600
typedef struct {
    unsigned char b[4];
} Id;

typedef struct {
    unsigned int w[3];
} Payload;

typedef struct {
    Id id;
    Payload payload;
} Record;

typedef struct {
    Id id;
    Payload payload;
    int full;
} Slot;

typedef struct {
    int pad0;
    Slot slots[4];
    int count;
    int meseta;
} Obj;

extern char *QuestSave_GetModeState(void);
extern char *EquipBag_GetInstance(void);
extern void *CombatAudio_GetMgr(void);
extern void *G8MissionDB_FindRow(void *, int, int);
extern void *G8MissionRow_GetReward(void *, int);
extern void ItemRecord_BuildFromPreset(Record *, void *);
extern int ItemBag_HasItem(void *, void *);
#endif /* OV_SELF_02136600 */
#ifdef OV_SELF_021366C0
extern int CityFacC_MsgPopup_IsBusy(void);
#endif /* OV_SELF_021366C0 */
#ifdef OV_SELF_021366D4
typedef unsigned char u8;
typedef struct { u8 b[4]; } Key;
extern u8 *g_CityFacC_PassRewardInst;
extern void *g_FieldSignalMgr;
extern void ItemIdKey_Clear(void *);
extern int ItemSlot_HasQuantity(void *);
extern int ItemText_ReadDesc(void *, void *, int);
extern const char *CityFacC_MsgPopup_ShowByKey(int, int);
extern void CityFacC_MsgPopup_FormatPrintf(const char *, const void *, int, int, int, int, int, int, int);
extern void StageAudio_PlayCue(unsigned, unsigned, int, unsigned, int);
extern void G8FieldMenu_OpenMode(void *, unsigned);
extern void CityFacC_MissionEntry_ResetAll(void);
extern void CityFacC_PassReward_ClearPopupFlag(void);
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_021366D4 */
#ifdef OV_SELF_021367F4
extern void *CityFacC_FacTask_FindChildById(unsigned int,void *);
#endif /* OV_SELF_021367F4 */
#ifdef OV_SELF_02136808
extern void *CityFacC_FacTask_FindChildById(int,void *);
extern void CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02136808 */
#ifdef OV_SELF_02136818
extern void *CityFacC_FacTask_FindChildById(int,void *);
extern void CityFacC_FacDialog_Configure(void *,const void *);
#endif /* OV_SELF_02136818 */
#ifdef OV_SELF_0213682C
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacC_FacDialog_Ctor(void *,void *,const void *);
#endif /* OV_SELF_0213682C */
#ifdef OV_SELF_02136854
extern unsigned char g_CityFacC_FacDialogVtable[];
typedef struct {int v[9];} Params;
extern void *CityFacC_FacTask_Ctor(void *,void *,int);extern void FbMem_ZeroBytes(void *,unsigned int);extern void CityFacC_FacDialog_Configure(void *,const Params *);
#endif /* OV_SELF_02136854 */
#ifdef OV_SELF_0213689C
extern unsigned char g_CityFacC_DialogCellPatchList[];
extern void *crt_memcpy(void *, const void *, unsigned int);
extern void CityFacC_SpriteMgr_PatchCellList(const void *, int);
#endif /* OV_SELF_0213689C */
#ifdef OV_SELF_02136910
extern void AuraFxSlotSet_ApplyPalette(void *),CityFacC_FacTask_DtorB(void *);
#endif /* OV_SELF_02136910 */
#ifdef OV_SELF_0213691C
extern void AuraFxSlotSet_ApplyPalette(void *),CityFacC_FacTask_DtorB(void *),psz_free_secondary(void *);
#endif /* OV_SELF_0213691C */
#ifdef OV_SELF_02136930
typedef struct {int field[6];} Record_02136930;






extern Record_02136930 g_CityFacC_DialogInputMaskTable[];
extern int Pad_IsRepeatPressed(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_02136930 */
#ifdef OV_SELF_02136BEC
typedef struct {
    int active;
    int pad[5];
} Entry;
extern Entry g_CityFacC_DialogConfirmModeTable[];
extern void CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02136BEC */
#ifdef OV_SELF_02136C44
typedef struct { int a, b, c, d, e, f; } Entry;
extern const Entry g_CityFacC_DialogCancelModeTable[];
extern void CityFacC_FacTask_InvokeDestroy(void *);
#endif /* OV_SELF_02136C44 */
#ifdef OV_SELF_02136C84
typedef struct { unsigned short glyph, a, b, pad; int x, y; } Draw;
typedef struct { int v[2]; } Pair;
extern const struct {
    int pad[21];
    Pair a;
    Pair b;
} g_CityFacC_ItemStatTabPosTable;
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void SubHudSprite_Submit(void *, int);
extern void HudNumber_DrawCounter(void *, void *, int, int, int, int, int, int, int);
extern void *G8TextHud_GetInstance(void);
extern void *G8PopupFont_GetBank(void);
extern int G9UiTexMgr_GetGaugeCtx(void *);
extern int InputPad_TestHeldMask(int);
extern int CityFacC_ItemStat_GetPageCount(void *);
#endif /* OV_SELF_02136C84 */
#ifdef OV_SELF_02136DB8
extern void CityFacC_ItemStat_PollPageSwitch(void *),CityFacC_ItemStat_DrawPageTabs(void *),CityFacC_ItemStat_DrawPage0Stats(void *),CityFacC_ItemStat_DrawPage1Resists(void *),CityFacC_ItemStat_DrawPage2Extra(void *);
#endif /* OV_SELF_02136DB8 */
#ifdef OV_SELF_021370E0
typedef struct { unsigned short glyph, a, b, pad; int x, y; } Draw;
typedef struct { unsigned short glyph, pad; int x, percent; } Row;
extern const Row g_CityFacC_ResistRowTable[];
extern void vec16_zero(void *), G10_IconApplyDefaults(void *), SubHudSprite_Submit(void *, int), QuestHud_SpawnToast(void *, int, int, int, int, int, int), G9UiIcon_DrawAt(int, int, int, int);
extern void *G8TextHud_GetInstance(void), *G8PopupFont_GetBank(void);
extern int G9UiTexMgr_GetIconCtx(void *);
#endif /* OV_SELF_021370E0 */
#ifdef OV_SELF_02137178
typedef unsigned char u8;
typedef struct { u8 b[4]; } Header4;
typedef struct {
    u8 pad0[5];
    u8 fld_5;
    u8 pad6[2];
    unsigned short f8_low : 6;
    unsigned short f8_kind : 4;
    unsigned short f8_hi : 6;
} Def_ov12;

extern Def_ov12 *CombatItemDB_GetWeaponGrindRec(u8 *);
extern u8 *G9PaTable_GetEntry(int, int);
extern void *CityFacC_PassMsg_LookupEntry(int, int), *G8TextHud_GetInstance(void);
extern void vec16_zero(void *), G10_IconApplyDefaults(void *);
extern void G9UiIcon_DrawAt(int, int, int, void *);
extern int ItemText_ReadPrimaryEntry(void *, int), ItemText_ReadCategoryEntry(void *, int, int);
extern void TextLayer_DrawControlStr(void *, const void *, int, int, int);
extern void QuestHud_SpawnToast(void *, int, int, int, unsigned short, int, int);
extern void *G8PopupFont_GetBank(void), *G9UiTexMgr_GetIconCtx(void *);
#endif /* OV_SELF_02137178 */
#ifdef OV_SELF_0213738C
extern int CityFacC_ItemStat_GetPageCount(void *),Pad_IsHeld(int),InputPad_TestHeldMask(int);extern void TextBoxCanvas_ClearSurface(void *,int);
#endif /* OV_SELF_0213738C */
#ifdef OV_SELF_02137420
typedef struct {
    unsigned char b[4];
} Id;
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} Draw;

extern void *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *);
extern int G9Char_ResolveClassIndex(int, int);
extern void vec16_zero(Draw *), G10_IconApplyDefaults(Draw *), SubHudSprite_Submit(Draw *, int);
extern unsigned int *CombatItemDB_GetWeaponGrindRec(const Id *);
extern unsigned short *CombatItemDB_GetArmorGrindRec(const Id *);
extern const unsigned short g_CityFacC_ClassIconGlyphTable[];
#endif /* OV_SELF_02137420 */
#ifdef OV_SELF_02137508
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern void SubHudSprite_Submit(void *, int);
#endif /* OV_SELF_02137508 */
#ifdef OV_SELF_02137578
extern void *Gp2_MsgMgrGetInstance(void);
extern void *G8InteractPrompt_Get(void);
extern int QuestTracker_GetActiveId(void *);
extern void *ResourceTable_LookupEntry(void *,int,int,int);
extern void TextLayer_DrawControlStr(void *,void *,int,int,int);
#endif /* OV_SELF_02137578 */
#ifdef OV_SELF_021375B8
extern void G2dBgLayer_Ctor(void *),CityFacC_AltShop_LoadAssets(void *),CityFacC_ShopBg_LoadSubBg(void *,int),CityFacC_TextCanvas_Create(int),CityFacC_ShopUi_InitSprites(void);
#endif /* OV_SELF_021375B8 */
#ifdef OV_SELF_021375F8
extern void CityFacC_ShopSell_DestroyGlobal(void),CityFacC_ShopBuy_DestroyGlobal(void),CityFacC_AltShop_UnloadAssets(void *),CityFacC_ShopUi_DestroySprites(void),CityFacC_TextCanvas_Destroy(void),AT1_MI_CpuFillFast(int,void *,unsigned),UiV6_TouchMenuBaseDtor(void *);extern void *G2_GetBG0CharPtr(void),*G2_GetBG0ScrPtr(void);
#endif /* OV_SELF_021375F8 */
#ifdef OV_SELF_02137648
extern unsigned char g_CityFacC_ShopMsgBankPath[];
extern unsigned char g_CityFacC_AltShopSpriteName[];
extern unsigned char g_CityFacC_AltShopSpriteGroup[];
extern unsigned char g_CityFacC_AltShopMsgHandle[];






extern void CityFacC_AltShop_LoadMainBg(void *);
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,void *,void *,int);
extern void *psz_new(int);
extern void *Gp2_MsgMgrGetInstance(void);
extern int MsgMgr_LoadBank(void *,void *,int);
#endif /* OV_SELF_02137648 */
#ifdef OV_SELF_021376A0
extern int * g_CityFacC_AltShopMsgHandle;
extern void CityFacC_TextCanvas_Clear(void);
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,int *);
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int);
extern void psz_delete(void *);
extern void CityFacC_AltShop_ClearMainBg3(void *);
#endif /* OV_SELF_021376A0 */
#ifdef OV_SELF_021376F0
extern void *g_CityFacC_ShopControlState;
extern void CityFacC_ShopUi_DrawFacilityIcon(int);
extern void StageObjTarget_Dispatch(void);
extern void CityFacC_AltShop_DrawMenuButtons(int *), CityFacC_AltShop_DrawMenuLabels(int *);
extern int Pad_IsRepeatPressed(unsigned int), CityFacC_AltShop_PollMenuInput(int *), ScreenFade_IsAnyActive(void);
extern void StageAudio_PlayCue(unsigned int, unsigned int, int, unsigned int, int), ScreenFade_Start(int, int, int);
extern void *CityFacC_ShopSell_GetGlobal(void), *CityFacC_ShopBuy_GetGlobal(void);
extern int CityFacC_ShopSell_Update(void *), CityFacC_ShopBuy_Update(void *);
extern void CityFacC_ShopSell_DestroyGlobal(void), CityFacC_ShopBuy_DestroyGlobal(void);
extern void CityFacC_SpriteMgr_UnloadSlot(int), CityFacC_AltShop_LoadAssets(int *), CityFacC_AltShop_UnloadAssets(int *);
extern void CityFacC_ShopBuy_CreateGlobal(void), CityFacC_ShopSell_CreateGlobal(void);
extern void CityFacC_ShopBuy_Open(void *, void *, int), CityFacC_ShopSell_Open(void *, void *, int);
#endif /* OV_SELF_021376F0 */
#ifdef OV_SELF_0213785C
typedef struct {
    int x, y;
} Vec2;
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} Draw;
extern int g_CityFacC_AltShopBtnPosTable[];
extern void SubHudSprite_Submit(void *, int);
#endif /* OV_SELF_0213785C */
#ifdef OV_SELF_021378D8
extern int Pad_IsRepeatPressed(unsigned);
extern int Pad_IsHeld(unsigned);
extern int ScreenFade_IsAnyActive(void);
extern void StageAudio_PlayCue(unsigned, unsigned, int, unsigned, int);
#endif /* OV_SELF_021378D8 */
#ifdef OV_SELF_02137A24
extern int g_CityFacC_AltShopRootLabelIds[];
extern int g_CityFacC_AltShopSubLabelIds[];
extern void * g_CityFacC_AltShopMsgHandle[];
extern void CityFacC_TextCanvas_Clear(void),CityFacC_ShopUi_DrawFooterText(void *),CityFacC_TextCanvas_DrawControlStr(void *,int,int,int);extern void *CityFacC_ShopMsg_LookupEntry(void *,int);
#define G (*g_CityFacC_AltShopMsgHandle)
#endif /* OV_SELF_02137A24 */
#ifdef OV_SELF_02137AB0
extern unsigned char g_CityFacC_AltShopMainBgPath[];
extern void G2_SetVisiblePlaneMask(int);
extern void G2dBgLayer_LoadSync(void *,void *,int,int,int);
#endif /* OV_SELF_02137AB0 */
#ifdef OV_SELF_02137B00
extern void AT1_MI_CpuFillFast(unsigned int,void *,unsigned int);
extern void *G2_GetBG3ScrPtr(void), *G10_GxMainBg3CharPtr(void);
#endif /* OV_SELF_02137B00 */
#ifdef OV_SELF_0213C180
extern unsigned char g_CityFacC_MissionEntryArray[];
extern void CityFacC_MissionEntry_Ctor(void *);
extern void crt_construct_array(void *,unsigned int,unsigned int,void (*)(void *),void (*)(void *));
#endif /* OV_SELF_0213C180 */
#ifdef OV_SELF_0213C19C
extern unsigned char g_CityFacC_ShopSubobjGlobal[];
extern void CityFacC_ShopSubobj_Init(void *);
#endif /* OV_SELF_0213C19C */

#ifdef __cplusplus
}
#endif

/* ---- Per-TU C++ declarations and extern views ---- */
#ifdef OV_SELF_0212FFC4
extern "C" {
extern int g_CityFacC_FocusedTaskId;
extern void CityFacC_SpriteMgr_ApplyCommonCells(void);
extern void CityFacC_ItemCatalog_DrawCategoryList(void *);
extern void CityFacC_ItemCatalog_DrawItemList(void *);
}
#endif /* OV_SELF_0212FFC4 */
#ifdef OV_SELF_02130A4C
extern "C" {
extern int g_CityFacC_FocusedTaskId;
extern void CityFacC_SpriteMgr_ApplyCommonCells(void);
extern void CityFacC_PlayRecord_DrawCategoryList(void *);
extern void CityFacC_PlayRecord_DrawRecordList(void *);
}
#endif /* OV_SELF_02130A4C */
#ifdef OV_SELF_02131708
#pragma always_inline on
typedef unsigned int u32;
typedef unsigned char u8;

struct Key4 {
    u8 b[4];
    inline Key4() {
        b[0] = 0xff;
        b[1] = 0xff;
        b[2] = 0xff;
        b[3] = 0xff;
    }
    inline bool IsInvalid() const {
        bool res = false;
        u32 v = ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
        if (v == 0xffffffffu) res = true;
        return res;
    }
};

struct Item16 {
    Key4 id;
    u32 w[3];
    inline Item16() {
        for (int i = 0; i < 3; i++) w[i] = 0;
    }
};

struct Choice {
    Key4 id;
    signed char reward_qty;
};

struct SelfObj {
    u8 pad0[0x48];
    int slots[103];
    int cur;
    int pad1[2];
    int done;
};

struct Player {
    u8 pad0[12];
    short cap;
    short max_cap;
    u8 inv[1];
    inline void *GetInv() { return inv; }
};

extern "C" {
extern SelfObj *g_CityFacC_TitleRewardInst;
extern const u8 g_CityFacC_TitleRewardKindMap[3];
extern const char *CityFacC_CatalogData_GetRewardTable(int *);
extern const char *CityFacC_CatalogText_Lookup(int, int);
extern const Choice *CityFacC_RewardTable_GetForClass(const void *, int, int, int);
extern Player *EquipBag_GetInstance(void);
extern signed char *SaveMgr_GetActiveRecord(void *);
extern char *PlayRecord_GetActive(void);
extern void G10_ItemSetStackCount(void *, int);
extern void CityFacC_ShopStock_SetLootOverride(unsigned, unsigned);
extern void ItemDesc_ApplyExtraMod(void *, int);
extern void CityFacC_ShopStock_ClearLootOverride(void);
extern void SaveStats_SyncInventoryRecs(void);
extern void StageAudio_PlayCue(int, int, int, int, int);
extern void CityFacC_TitleReward_OnDialogResult(void);
extern int G8Inventory_AddItem(void *, const void *, int);
extern int ItemName_FormatFull(char *, const void *, int);
extern int ItemSlot_HasQuantity(const void *);
extern int G8Item_GetMesetaValue(const void *);
extern int ItemBag_AdjustCapacity(void *, int);
extern int CityFacC_TitleFlags_MarkBit(unsigned, void *);
extern int TextFmt_Printf(char *, unsigned, const char *, ...);
extern unsigned PSZ_StrCopyPadControl1(char *, const char *, unsigned);
extern void CityFacC_TitleReward_ShowDialog(void *, const char *, int, int, void (*)(void), void (*)(void));

static inline int check_key(const Item16 *item)
{
    Key4 key = item->id;
    return ItemSlot_HasQuantity(&key);
}

static inline void format_int(char *digits, int quantity)
{
    signed char reversed[8];
    int j = 0;
    int last = 0;
    while (quantity > 0 && j < 7) {
        last = j;
        reversed[j] = (signed char)((quantity % 10) + '0');
        quantity /= 10;
        j++;
    }
    int n = 0;
    while (last >= 0) {
        digits[n] = reversed[last];
        n++;
        last--;
    }
    digits[n] = 0;
}
}
#endif /* OV_SELF_02131708 */
#ifdef OV_SELF_02131DE0
struct O_FUN_overlay_12__02131de0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); int f[15]; };
extern "C" void CityFacC_FacTask_WaitFadeIn(void *),CityFacC_FacTask_WaitFadeOut(void *),CityFacC_FacTask_PollButtons(void *);
extern "C" O_FUN_overlay_12__02131de0 *CityFacC_FacTask_FindChildById(int,void *);
#endif /* OV_SELF_02131DE0 */
#ifdef OV_SELF_02131E48
extern "C" int ScreenFade_IsChannelIdle(int);
struct O_FUN_overlay_12__02131e48 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); };
#endif /* OV_SELF_02131E48 */
#ifdef OV_SELF_02131E78
class Scope_overlay_12__02131e78 {public: virtual void invoke0(void);virtual void invoke4(void);virtual void invoke8(void);virtual void invoke12(void);virtual void invoke16(void);virtual void invoke20(void);virtual void invoke24(void);virtual int invoke28(void);virtual int invoke32(void);virtual int invoke36(void);virtual int invoke40(void);virtual int invoke44(void);virtual int invoke48(void);virtual void invoke52(void);};

extern "C" int CityFacC_FacTask_IsTopMost(void *),ScreenFade_IsAnyActive(void),Pad_IsRepeatPressed(int);
extern "C" void StageAudio_PlayCue(int,int,int,int,int);
#define CALL_BOOL(slot) (((Scope_overlay_12__02131e78 *)self)->invoke##slot())
#define CALL_VOID(slot) (((Scope_overlay_12__02131e78 *)self)->invoke##slot())
#endif /* OV_SELF_02131E78 */
#ifdef OV_SELF_02132254
extern "C" {
extern void *EquipBag_GetInstance(void);
extern unsigned char *SaveMgr_GetActiveRecord(void *);
extern int CombatItem_HasSubCategory(void *, int);
extern unsigned char *CombatItemDB_GetWeaponGrindRec(void *);
extern unsigned char *CombatItemDB_GetArmorGrindRec(void *);
extern signed char G9Char_ResolveClassIndex(int, int);
}
#endif /* OV_SELF_02132254 */
#ifdef OV_SELF_0213233C
extern "C" {
extern int CombatItem_HasSubCategory(void *, int);
extern void *EquipBag_GetInstance();
extern unsigned char *SaveMgr_GetActiveRecord(void *);
}
struct Sub {
    char pad[0x2b];
    unsigned char learned[11];
};
#endif /* OV_SELF_0213233C */
#ifdef OV_SELF_02132500
struct Settings { int word[7]; };
struct Obj_2500 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
};
extern "C" {
extern const unsigned g_CityFacC_ShopListVtable[];
extern void *CityFacC_FacTask_Ctor(void *, void *, unsigned);
extern void CityFacC_ScrollList_Reset(void *), CityFacC_FacTask_StartFadeOut(void *, int);
#pragma thumb off
extern void *FbMem_ZeroBytes(void *, int);
#pragma thumb on
extern void *CityFacC_ShopList_InitTabBuffer(void *);
}
#endif /* OV_SELF_02132500 */
#ifdef OV_SELF_0213381C
extern "C" {
extern unsigned char g_CityFacC_ShopInfoWinVtable[];
}
class Scope_overlay_12__0213381c {public: virtual void unused0(void);virtual void unused1(void);virtual void unused2(void);virtual void unused3(void);virtual void unused4(void);virtual void unused5(void);virtual void unused6(void);virtual void unused7(void);virtual void unused8(void);virtual void unused9(void);virtual void unused10(void);virtual void unused11(void);virtual void unused12(void);virtual void unused13(void);virtual void invoke(void);};


extern "C" void CityFacC_FacTask_Ctor(void *,void *,int),BattleItemEntry_Clear(void *),CityFacC_FacTask_StartFadeOut(void *,int),PSZ_Str16_Init(void *);
extern "C" void *PaletteFade_Ctor(void *),*EquipBag_GetInstance(void),*psz_new(unsigned),*CityFacC_ShopInfoWin_InitPlayerProxy(void *,const void *,int);
extern "C" int G10_LocalPlayerGetId(void),SaveSlot_CopySummaryRecord(void *,void *);
#endif /* OV_SELF_0213381C */
#ifdef OV_SELF_02134A90
extern "C" {
extern void G2dBgLayer_LoadSync(void *, void *, int, int, int);
extern void *g_CityFacC_ShopSubBgPaths[];
}
static inline int GXS_GetVisiblePlane() {
    return (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
}
static inline void GXS_SetVisiblePlane(int plane) {
    *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) | (plane << 8);
}
#endif /* OV_SELF_02134A90 */
#ifdef OV_SELF_02134C60
extern "C" {
extern int g_CityFacC_ShopListInst;
extern void CityFacC_ShopUi_DrawCurrencyAndBag(void *);
extern int CityFacC_ShopBuy_PopulateList(void *);
}
#endif /* OV_SELF_02134C60 */
#ifdef OV_SELF_021350CC
extern "C" {
extern const int g_CityFacC_ShopTitlePos[];
}
extern "C" {
extern int CityFacC_ShopStock_GetShopKind(void);
extern const char *CityFacC_ShopMsg_LookupEntry(void *, int);
extern void CityFacC_ShopUi_DrawCenteredText(const char *, int, const int *);
extern void CityFacC_TextCanvas_DrawControlStr(const char *, int, int, int);
}
static inline bool is_mode4(void) { return CityFacC_ShopStock_GetShopKind() == 4; }
#endif /* OV_SELF_021350CC */
#ifdef OV_SELF_021359A4
extern "C" {
extern int g_CityFacC_ShopListInst;
extern void CityFacC_ShopUi_DrawCurrencyAndBag(void *);
extern int CityFacC_ShopSell_PopulateList(void *);
}
#endif /* OV_SELF_021359A4 */
#ifdef OV_SELF_021369AC
typedef unsigned int u32;
typedef unsigned short u16;

struct Table24 {
    int fld_0;
    int pad[3];
    int fld_10;
    int fld_14;
};
struct Table8 {
    int id;
    u16 a0;
    u16 a1;
};
struct DrawBase {
    u16 a, b, c;

};
struct Draw : DrawBase {
    u32 x, y;

};

extern "C" {
extern Table24 g_CityFacC_DialogStyleTable[];
extern Table8 g_CityFacC_DialogLayoutTable[];
extern void CityFacC_TextCanvas_FillRect(int, int, int, int);
extern void CityFacC_FacDialog_MeasureText(int *, int *, const char *);
extern void CityFacC_TextCanvas_DrawControlStr(const void *, int, int, int);
extern const void *CityFacC_PassMsg_LookupEntry(int, int);
extern int CityFacC_Text_CalcNarrowWidth(const void *);
extern int CityFacC_SpriteMgr_GetHandle(int);
extern void SubHudSprite_Submit(Draw *, int);
}

struct Dialog {
    int m_00;
    int m_04;
    unsigned char pad0[0x38];
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    unsigned char pad1[0xc];
    int m_60;
    unsigned char pad2[0x8];
    char text[1];

    inline int has_flag() const { return (m_04 & 1) ? 1 : 0; }
};
#endif /* OV_SELF_021369AC */
#ifdef OV_SELF_02136E04
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Header4 { u8 b[4]; };
struct Draw { u16 a, b, c, pad; int x, y; };

struct Def {
    u32 stat1 : 12;
    u32 stat1_hi : 20;
    u8 pad4[2];
    signed char fld_6;
    u8 fld_7;
    u16 kind : 6;
    u16 kind_hi : 10;
    u16 stat2;
};

struct Panel {
    u8 pad0[0x48];
    void *fld_48;
    u8 pad4C[0x13C - 0x4C];
    Header4 header;
    u8 pad140[0x154 - 0x140];
    int fld_154;
    u8 pad158[0x168 - 0x158];
    int fld_168;
};

extern "C" {
Def *CombatItemDB_GetWeaponGrindRec(Header4 *);
void vec16_zero(void *);
void G10_IconApplyDefaults(void *);
void *G8TextHud_GetInstance(void);
void *G8PopupFont_GetBank(void);
void *G9UiTexMgr_GetIconCtx(void *);
void CityFacC_ItemStat_DrawBankLabel(void *, int, int, int, int);
void SubHudSprite_Submit(Draw *, void *);
void G9UiIcon_DrawAt(int, int, int, void *);
void QuestHud_SpawnToast(void *, int, int, int, u16, int, int);
int ItemDB_MapBonusValue(int, int);
void CityFacC_ItemStat_DrawClassIcons(void *);
void CityFacC_ItemStat_DrawRarityStars(void *, int);
}
#endif /* OV_SELF_02136E04 */

#endif /* PSZ_OV012_C_H */
