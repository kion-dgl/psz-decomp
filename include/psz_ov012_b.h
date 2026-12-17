/* Readable-layer structs, MMIO helpers, symbol bridges, and per-TU extern views
 * for overlay ov012 middle third (CityFacB -- Dairon City Facilities: Custom Shop,
 * Storage/Trunk, Online Trade, Confirmation Dialogs, BG/Text Singletons, and
 * Collector/Catalog/Bestiary Sub-Views).
 */
#ifndef PSZ_OV012_B_H
#define PSZ_OV012_B_H

#include "psz_ov_common.h"

/* ---- Codegen-neutral pointer, symbol-address, volatile, and MMIO helpers ---- */
typedef enum { OV012B_FALSE = 0, OV012B_TRUE = 1 } Ov012bBool;
typedef void (*CityFacB_VoidCb)(void);

#define OV_S8PTR(p)                ((signed char *)(p))
#define OV_U16PTR(p)               ((unsigned short *)(p))
#define OV_S16PTR(p)               ((short *)(p))
#define OV_U32PTR(p)               ((unsigned int *)(p))
#define OV_S32PTR(p)               ((int *)(p))
#define OV012B_CCPTR(p)            ((const char *)(p))
#define OV012B_CU8PTR(p)           ((const unsigned char *)(p))
#define OV012B_CS8PTR(p)           ((const signed char *)(p))
#define OV012B_CU16PTR(p)          ((const unsigned short *)(p))
#define OV012B_CS16PTR(p)          ((const short *)(p))
#define OV012B_CU32PTR(p)          ((const unsigned int *)(p))
#define OV012B_CS32PTR(p)          ((const int *)(p))
#define OV012B_VPPTR(p)            ((void **)(p))
#define OV012B_VPPPTR(p)           ((void ***)(p))
#define OV012B_S32PPTR(p)          ((int **)(p))
#define OV012B_U32PPTR(p)          ((unsigned int **)(p))
#define OV012B_CPPPTR(p)           ((char **)(p))
#define OV012B_CU8_AT(p, off)      (*(const unsigned char *)((const char *)(p) + (off)))
#define OV012B_CS8_AT(p, off)      (*(const signed char *)((const char *)(p) + (off)))
#define OV012B_CU16_AT(p, off)     (*(const unsigned short *)((const char *)(p) + (off)))
#define OV012B_CS16_AT(p, off)     (*(const short *)((const char *)(p) + (off)))
#define OV012B_CU32_AT(p, off)     (*(const unsigned int *)((const char *)(p) + (off)))
#define OV012B_CS32_AT(p, off)     (*(const int *)((const char *)(p) + (off)))
#define OV012B_SYM_U32(sym)        ((unsigned int)(sym))
#define OV012B_SYM_U32_0(sym)      ((unsigned int)(sym) + 0u)
#define OV012B_SYM_VPTR(sym)       ((void *)((unsigned int)(sym)))
#define OV012B_SYM_VPTR0(sym)      ((void *)((unsigned int)(sym) + 0u))
#define OV012B_BOOL_NZ(expr)       (OV_BOOL_TEST(expr) != 0)
#define OV012B_BOOL_Z(expr)        (OV_BOOL_TEST(expr) == 0)
#define OV012B_EBOOL(expr)         ((expr) ? OV012B_TRUE : OV012B_FALSE)
#define OV012B_EBOOL_NZ(expr)      (OV012B_EBOOL(expr) != 0)
#define OV012B_EBOOL_Z(expr)       (OV012B_EBOOL(expr) == 0)
#define OV012B_IS_NZ(expr)         ((expr) != 0)
#define OV012B_VCALL1_PTR(obj)     (((void *(*)(void *))(*(void ***)(obj))[1])(obj))
#define OV012B_VOL_S32(lval)       (*(volatile int *)&(lval))
#define OV012B_VOL_PTR(T, lval)    ((volatile T *)&(lval))
#define OV012B_DECL_VOL_PTR(T, nm, lval) volatile T *nm = &(lval)

/* Hardware MMIO and VRAM address constants */
#define OV012B_REG_BG1CNT_MAIN     OV_REG_U16_PTR(0x0400000au)
#define OV012B_REG_BG3CNT_SUB      OV_REG_U16_PTR(0x0400100eu)
#define OV012B_VRAM_BG_MAIN        ((void *)0x06000000u)
#define OV012B_PLTT_BG_MAIN        ((void *)0x05000000u)
#define OV012B_VRAM_OBJ_MAIN       ((void *)0x06400000u)

/* ---- ARM9 function symbol bridges ---- */
#define crt_memcpy                             FUN_020014d4
#define crt_destroy_array                      FUN_0200c4d4
#define FbMem_ZeroBytes                        FUN_0200c938
#define CombatAudio_GetMgr                     FUN_02031a74
#define G8MissionDB_FindRow                    FUN_02031cb8
#define QuestManager_GetQuestText              FUN_02032208
#define G8BossObj_Detach                       FUN_020357f4
#define G8StageBoss_UpdateBody                 FUN_02035804
#define NetPacket_InitHeader                   FUN_02036094
#define NetPacket_SetMeta                      FUN_020360a4
#define BattleItemEntry_Clear                  FUN_0203955c
#define EquipItem_IsEmpty                      FUN_0203a1fc
#define CombatItem_HasCategory                 FUN_0203a820
#define EnemyResourceCache_UnloadEnemy         FUN_0203fdb0
#define G9TextMgr_GetString                    FUN_02040340
#define StageEvent_StartTrack                  FUN_02040c0c
#define StageEvent_IsTrackEnding               FUN_02040d44
#define EnemyAiSched_TickV5                    FUN_020427a4
#define AuraFxSlotSet_ApplyPalette             FUN_020485c8
#define WM_GetAID                              FUN_02053860
#define GX_SetBankForBG                        FUN_0205d094
#define Gx_SetBankForOBJ                       FUN_0205d324
#define GX_SetBankForTex                       FUN_0205d620
#define Gx_SetBankForTexPltt                   FUN_0205d7f8
#define Display_ResetLayer00                   FUN_0205dee0
#define Display_ResetLayer01                   FUN_0205def4
#define Display_ResetLayer04                   FUN_0205df50
#define Display_ResetLayer05                   FUN_0205df64
#define G10_GxMainBg1ScrPtr                    FUN_0205e090
#define G10_GxSubBg1ScrPtr                     FUN_0205e0c4
#define G2_GetBG3ScrPtr                        FUN_0205e1dc
#define G10_GxMainBg3CharPtr                   FUN_0205e40c
#define AT1_MI_CpuFillFast                     FUN_0206557c
#define CharStats_GetMaterialLimits            FUN_0206e98c
#define vec16_zero                             FUN_02071d0c
#define NetSession_IsPartySlotActive           FUN_02073218
#define G8PopupFont_GetBank                    FUN_02077f3c
#define QuestOverlay_EnsureLoaded              FUN_02077fa4
#define G9UiTexMgr_GetGaugeCtx                 FUN_02077fec
#define QuestSpriteCache_EnsureBattle          FUN_02077ff0
#define G9UiTexMgr_GetIconCtx                  FUN_02078038
#define ItemSlot_IsValid                       FUN_02078188
#define G8TextHud_GetInstance                  FUN_02079114
#define QuestBanner_CreateGlobal               FUN_02079120
#define QuestBanner_DestroyGlobal              FUN_02079144
#define HudNumber_DrawCounter                  FUN_02079160
#define CombatItemDB_GetWeaponGrindRec         FUN_02084568
#define CombatItemDB_GetArmorGrindRec          FUN_020845a8
#define ItemDB_LookupUnitBonus                 FUN_020845fc
#define CombatItemDB_GetGeneralParam           FUN_02084638
#define G9Char_ResolveClassIndex               FUN_020848d0
#define ItemSlot_HasQuantity                   FUN_02084900
#define G8Item_GetMesetaValue                  FUN_020849d4
#define G10_ItemSetStackCount                  FUN_02084a1c
#define G8NetMode_IsMultiplayer                FUN_02084bf8
#define GameConfig_IsWifiEnabled               FUN_02084c1c
#define G8NetMode_GetLocalSlot                 FUN_02084cc0
#define G9PartySlot_GetState                   FUN_02086150
#define EquipBag_GetInstance                   FUN_02086e3c
#define SaveMgr_GetActiveRecord                FUN_020870c4
#define G8SaveMgr_GetStats                     FUN_0208724c
#define SaveMgr_StartSlotRead                  FUN_02087254
#define SaveMgr_StartSlotWrite                 FUN_0208728c
#define Gp3_SaveMgrIsBusy                      FUN_020872c4
#define MsgMgr_LoadBank                        FUN_0208ef48
#define ResourceTable_LookupEntry              FUN_0208efa8
#define MsgMgr_UnloadBank                      FUN_0208efd4
#define Gp2_MsgMgrGetInstance                  FUN_0208f068
#define G8Audio_ConfigureMode                  FUN_02090848
#define G10_IconApplyDefaults                  FUN_02090b44
#define StageObjTarget_Dispatch                FUN_02091708
#define ItemName_FormatFull                    FUN_0209ca8c
#define TextTable_Ctor                         FUN_0209e1d4
#define TextTable_Dtor                         FUN_0209e1f8
#define TextTable_LookupEntry                  FUN_0209e294
#define PlayRecord_GetActive                   FUN_020a0ce8
#define SaveStats_SyncInventoryRecs            FUN_020a0d10
#define PlayRecord_SetVisitedFlag              FUN_020a11fc
#define ItemCatalog_CountCategory              FUN_020a1320
#define ItemCatalog_CalcCompletionPct          FUN_020a1368
#define TitleFlag_IsSet                        FUN_020a1580
#define TitleLedger_TryUnlockSlot              FUN_020a15a4
#define G2_SetVisiblePlaneMask                 FUN_020a45a4
#define ItemBag_ClearAllSlots                  FUN_020b0084
#define G8ActionMgr_LookupEntry                FUN_020b00ac
#define ItemBag_GetSlot                        FUN_020b00d0
#define BagInventory_CalcAddRoom               FUN_020b00e8
#define ItemBag_HasItem                        FUN_020b025c
#define ItemBag_HasEquippedItem                FUN_020b0274
#define G8Inventory_AddItem                    FUN_020b028c
#define ItemBag_TryEquipSlot                   FUN_020b03bc
#define Inventory_SetSlotCountV3               FUN_020b0450
#define ItemBag_CountOccupied                  FUN_020b0494
#define SaveListView_Init3                     FUN_020b0528
#define SlotTable_ActivateEntry                FUN_020b054c
#define G8SlotTable_Prepare                    FUN_020b057c
#define G8ActionMgr_RecordPrimary              FUN_020b05bc
#define G8ActionMgr_Commit                     FUN_020b05f0
#define EquipBag_EquipMag                      FUN_020b0648
#define EquipBag_UnequipMag                    FUN_020b0684
#define G8ActionMgr_RecordEquip                FUN_020b06d0
#define EquipBag_UnequipUnitSlot               FUN_020b0714
#define EquipBag_FindWeaponSlot                FUN_020b077c
#define EquipBag_FindArmorSlot                 FUN_020b07f4
#define EquipBag_FindMagSlot                   FUN_020b086c
#define EquipBag_FindEquippedUnit              FUN_020b08e4
#define TaskNode_Ctor                          FUN_020b9cb0
#define TaskMgrBase_Dtor                       FUN_020b9e28
#define TaskList_DestroyAll                    FUN_020b9e9c
#define psz_new                                FUN_020ba894
#define psz_new_array                          FUN_020ba8a0
#define psz_delete                             FUN_020ba8ac
#define psz_delete_buf                         FUN_020ba8b4
#define HeapSys_AllocSmall                     FUN_020ba918
#define psz_free_secondary                     FUN_020ba940
#define Pad_IsRepeatPressed                    FUN_020bbf6c
#define Pad_IsHeld                             FUN_020bbf94
#define InputPad_TestHeldMask                  FUN_020bbfa8
#define NetSession_SendPacket                  FUN_020bce3c
#define ColliderMgr_GetInstance                FUN_020be450
#define ColTable_ResetAll                      FUN_020be480
#define StageAudio_PlayCue                     FUN_020c193c
#define G2dResMgr_GetInstance                  FUN_020c1fc8
#define Res2d_LoadIndexedPalette               FUN_020c23bc
#define G10_GfxLoadSubAsset                    FUN_020c2438
#define G2dResMgr_ReleaseHandle                FUN_020c2624
#define G2dBgLayer_Ctor                        FUN_020c2b50
#define UiV6_TouchMenuBaseDtor                 FUN_020c2b68
#define G2dBgLayer_LoadSync                    FUN_020c2b84
#define BgLayer_ZeroHeader                     FUN_020c2cd0
#define BgLayerData_IsReady                    FUN_020c2d1c
#define ScreenFade_Start                       FUN_020c2d94
#define ScreenFade_IsAnyActive                 FUN_020c2e38
#define SubHudSprite_Submit                    FUN_020c32b4
#define PaletteFade_Ctor                       FUN_020c3564
#define PaletteFade_NullCallback               FUN_020c3578
#define TextCanvas_InitFromDesc                FUN_020c35d4
#define TextLayer_DrawControlStr               FUN_020c3788
#define TextLayer_DrawWideStr                  FUN_020c3864
#define TextLayer_DispatchStr                  FUN_020c38a0
#define TextBoxCanvas_ClearSurface             FUN_020c38f0
#define TextBoxCanvas_FillSurfaceRect          FUN_020c3900
#define PSZ_StrCopyPadControl1                 FUN_020c3f00
#define PSZ_StrNLen                            FUN_020c3f6c
#define TextFmt_Printf                         FUN_020c3f90
#define PSZ_Str16_Init                         FUN_020c4434
#define TaggedName_Copy                        FUN_020c44e4

/* ---- Cross-shard ov012 function symbol bridges ---- */
#define CityFac_ScrollState_Reset              FUN_overlay_12__0211f17c
#define CityFac_ScrollState_Configure          FUN_overlay_12__0211f870
#define CityFac_ScrollState_Clamp              FUN_overlay_12__0211f880
#define CityFac_Bg3_ClearAndLoadSync           FUN_overlay_12__02120d58
#define CityFac_QuestHud_EnsureSprites         FUN_overlay_12__02120fe4
#define CityFac_QuestHud_ReleaseSprites        FUN_overlay_12__02121010
#define CityFac_SceneState_IsReady             FUN_overlay_12__0212144c
#define CityFac_NoticePrompt_Ctor              FUN_overlay_12__02125ce4
#define CityFac_SavePrompt_Ctor                FUN_overlay_12__02125d80
#define CityFac_Prompt_SetMessage              FUN_overlay_12__02125f0c
#define CityFac_Prompt_AddOption               FUN_overlay_12__02125f28
#define CityFac_Prompt_PollInput               FUN_overlay_12__02125fd8
#define CityFac_CustomSubA_Ctor                FUN_overlay_12__02126340
#define CityFac_CustomSubB_Ctor                FUN_overlay_12__02126fd8
#define CityFac_CustomRes_Ctor                 FUN_overlay_12__0212796c
#define CityFac_CustomRes_ReleaseGfx           FUN_overlay_12__021279fc
#define CityFac_StorageCounter_SyncBag         FUN_overlay_12__02127f4c
#define CityFac_Trade_CommitCb                 FUN_overlay_12__0212af20
#define CityFac_Trade_CancelCommitCb           FUN_overlay_12__0212af68
#define CityFac_TradeOffer_RemoveLocal         FUN_overlay_12__0212c000
#define CityFac_TradeOffer_ApplyRemote         FUN_overlay_12__0212c07c
#define CityFac_Bestiary_GetModelResId         FUN_overlay_12__0212f49c
#define CityFac_Bestiary_Shutdown3D            FUN_overlay_12__0212f698
#define CityFac_Bestiary_SpawnModel            FUN_overlay_12__0212f6e0
#define CityFac_Bestiary_RequestModelSwap      FUN_overlay_12__0212f888
#define CityFac_WeaponCatalog_Create           FUN_overlay_12__0212f8e0
#define CityFac_PlayRecord_Create              FUN_overlay_12__0213079c
#define CityFac_TitleList_Create               FUN_overlay_12__02130e60
#define CityFac_VisualRecord_Create            FUN_overlay_12__0213129c
#define CityFac_GfxBank_FlushAll               FUN_overlay_12__02131abc
#define CityFac_GfxBank_GetHandle              FUN_overlay_12__02131ad0
#define CityFac_GfxBank_LoadGroup              FUN_overlay_12__02131b10
#define CityFac_GfxBank_Create                 FUN_overlay_12__02131b70
#define CityFac_GfxBank_Destroy                FUN_overlay_12__02131b98
#define CityFac_GfxBank_SyncReady              FUN_overlay_12__02131c58
#define CityFac_GfxBank_RegisterTable          FUN_overlay_12__02131c80
#define CityFac_Task_Ctor                      FUN_overlay_12__02131d80
#define CityFac_Task_Dtor                      FUN_overlay_12__02131dd4
#define CityFac_Task_UpdateState               FUN_overlay_12__02131de0
#define CityFac_Task_MarkDone                  FUN_overlay_12__02131f88
#define CityFac_Task_RequestClose              FUN_overlay_12__02131fd0
#define CityFac_Task_StartFade                 FUN_overlay_12__02131ff8
#define CityFac_Task_FindChildById             FUN_overlay_12__02132020
#define CityFac_ItemIcon_GetGlyph              FUN_overlay_12__021320d4
#define CityFac_ItemList_IsOpen                FUN_overlay_12__02132390
#define CityFac_ItemList_AddEntry              FUN_overlay_12__021323b0
#define CityFac_ItemList_Clear                 FUN_overlay_12__02132410
#define CityFac_ItemList_Destroy               FUN_overlay_12__02132478
#define CityFac_ItemList_Create                FUN_overlay_12__0213248c
#define CityFac_MesetaPrompt_Create            FUN_overlay_12__02133264
#define CityFac_MesetaPrompt_Close             FUN_overlay_12__02133360
#define CityFac_ItemCard_Create                FUN_overlay_12__02133744
#define CityFac_ItemCard_Destroy               FUN_overlay_12__02133aa4
#define CityFac_ItemCard_DrawSummary           FUN_overlay_12__02133c44
#define CityFac_ItemCard_SetItem               FUN_overlay_12__02133ec4
#define CityFac_UiInput_SetBlocked             FUN_overlay_12__02134868
#define CityFac_UiInput_IsBlocked              FUN_overlay_12__02134888
#define CityFac_UiHeader_DrawBanner            FUN_overlay_12__02135094
#define CityFac_MsgTable_Lookup                FUN_overlay_12__021362c4

/* ---- CityFacB (ov012 middle third) function symbol bridges ---- */
#define CityFacB_CustomMenu_RecreateTextCanvas     FUN_overlay_12__02127a3c
#define CityFacB_CustomMenu_LoadMsgBank            FUN_overlay_12__02127a90
#define CityFacB_CustomMenu_LoadSprites            FUN_overlay_12__02127ab8
#define CityFacB_CustomMenu_Ctor                   FUN_overlay_12__02127b04
#define CityFacB_CustomMenu_Update                 FUN_overlay_12__02127bec
#define CityFacB_CustomMenu_PollNavInput           FUN_overlay_12__02127d64
#define CityFacB_CustomMenu_CreateSubPanel         FUN_overlay_12__02127dec
#define CityFacB_CustomMenu_DrawButtons            FUN_overlay_12__02127e28
#define CityFacB_CustomMenu_DrawLabels             FUN_overlay_12__02127e94
#define CityFacB_CustomMenu_DestroyRes             FUN_overlay_12__02127ef4
#define CityFacB_Hud_DrawDualCounters              FUN_overlay_12__021280a0
#define CityFacB_Hud_DrawSingleCounter             FUN_overlay_12__02128108
#define CityFacB_DialogCanvas_Ctor                 FUN_overlay_12__02128148
#define CityFacB_DialogCanvas_Dtor                 FUN_overlay_12__02128158
#define CityFacB_DialogCanvas_Delete               FUN_overlay_12__0212817c
#define CityFacB_DialogCanvas_BuildMenuLabels      FUN_overlay_12__021281a4
#define CityFacB_ResBlock_LookupMsg                FUN_overlay_12__02128228
#define CityFacB_DialogCanvas_ClearAndFree         FUN_overlay_12__02128258
#define CityFacB_DialogCanvas_DrawMenuButtons      FUN_overlay_12__0212828c
#define CityFacB_StoragePanelBase_Ctor             FUN_overlay_12__02128304
#define CityFacB_StorageMsgAdapter_Ctor            FUN_overlay_12__02128318
#define CityFacB_ItemList_RequestRefresh           FUN_overlay_12__02128324
#define CityFacB_StorageItemPanel_Ctor             FUN_overlay_12__02128338
#define CityFacB_StorageItemPanel_Dtor             FUN_overlay_12__02128484
#define CityFacB_StorageAdapter_Delete             FUN_overlay_12__021284cc
#define CityFacB_StorageItemPanel_Delete           FUN_overlay_12__021284d8
#define CityFacB_StorageItemPanel_Update           FUN_overlay_12__02128528
#define CityFacB_StorageItemPanel_NeedsSave        FUN_overlay_12__021285f0
#define CityFacB_StorageItemPanel_RebuildList      FUN_overlay_12__02128600
#define CityFacB_StorageItemPanel_TransferItem     FUN_overlay_12__021287a8
#define CityFacB_StorageItemPanel_OnSelectItem     FUN_overlay_12__021288b4
#define CityFacB_StorageItemPanel_OpenErrorPrompt  FUN_overlay_12__02128934
#define CityFacB_StorageItemPanel_ClosePrompt      FUN_overlay_12__02128a28
#define CityFacB_StorageItemPanel_OpenSavePrompt   FUN_overlay_12__02128a40
#define CityFacB_StorageItemPanel_FormatItemNotice FUN_overlay_12__02128b48
#define CityFacB_StorageItemPanel_StepWorkflow     FUN_overlay_12__02128b8c
#define CityFacB_StorageItemPanel_StepExitSave     FUN_overlay_12__02128c9c
#define CityFacB_StorageItemPanel_DrawBanner       FUN_overlay_12__02128d08
#define CityFacB_StorageAdapter_Free               FUN_overlay_12__02128d64
#define CityFacB_StorageRes_Ctor                   FUN_overlay_12__02128d74
#define CityFacB_StorageRes_Dtor                   FUN_overlay_12__02128d8c
#define CityFacB_StorageRes_ReleasePrimaryGfx      FUN_overlay_12__02128dc0
#define CityFacB_StorageRes_ReleaseExtraGfx        FUN_overlay_12__02128df4
#define CityFacB_StorageRes_LoadMsgBank            FUN_overlay_12__02128e10
#define CityFacB_StorageRes_LoadPrimaryGfx         FUN_overlay_12__02128e38
#define CityFacB_StorageCtrl_Ctor                  FUN_overlay_12__02128e84
#define CityFacB_StorageCtrl_Dtor                  FUN_overlay_12__02128ee8
#define CityFacB_StorageCtrl_Delete                FUN_overlay_12__02128f20
#define CityFacB_StorageCtrl_PollNavInput          FUN_overlay_12__02128f5c
#define CityFacB_StorageCtrl_Update                FUN_overlay_12__02128fe4
#define CityFacB_StorageCtrl_CreateSubPanel        FUN_overlay_12__0212911c
#define CityFacB_StorageRes_Delete                 FUN_overlay_12__021291cc
#define CityFacB_StorageMesetaPanel_Ctor           FUN_overlay_12__02129208
#define CityFacB_StorageMesetaPanel_Dtor           FUN_overlay_12__02129350
#define CityFacB_StorageMesetaPanel_Delete         FUN_overlay_12__02129390
#define CityFacB_StorageMesetaPanel_NeedsSave      FUN_overlay_12__0212947c
#define CityFacB_StorageMesetaPanel_DrawHeader     FUN_overlay_12__021295b8
#define CityFacB_StorageMesetaPanel_OpenSavePrompt FUN_overlay_12__021295e8
#define CityFacB_StorageMesetaPanel_ClosePrompt    FUN_overlay_12__021296f0
#define CityFacB_StorageMesetaPanel_StepWorkflow   FUN_overlay_12__02129708
#define CityFacB_StorageMesetaPanel_StepExitSave   FUN_overlay_12__021297e8
#define CityFacB_TradeLobby_MarkPartnerGone        FUN_overlay_12__021298c0
#define CityFacB_TradeLobby_RequestClose           FUN_overlay_12__021298f4
#define CityFacB_TradeLobby_Create                 FUN_overlay_12__02129908
#define CityFacB_TradeLobby_Ctor                   FUN_overlay_12__02129930
#define CityFacB_TradeLobby_Dtor                   FUN_overlay_12__0212998c
#define CityFacB_TradeLobby_Delete                 FUN_overlay_12__021299ac
#define CityFacB_TradeLobby_Update                 FUN_overlay_12__021299d0
#define CityFacB_TradeLobby_Draw                   FUN_overlay_12__02129acc
#define CityFacB_TradeLobby_MeasureAsciiWidth      FUN_overlay_12__02129c70
#define CityFacB_TradeLobby_ConfirmPartner         FUN_overlay_12__02129c98
#define CityFacB_TradeLobby_Cancel                 FUN_overlay_12__02129cd8
#define CityFacB_TradeLobby_Activate               FUN_overlay_12__02129cf8
#define CityFacB_TradeLobby_SetClosing             FUN_overlay_12__02129d04
#define CityFacB_TradePacket_HasValidSlots         FUN_overlay_12__02129d10
#define CityFacB_TradeNet_SendLobbyEnter           FUN_overlay_12__02129d34
#define CityFacB_TradeNet_InitControlPacket        FUN_overlay_12__02129d60
#define CityFacB_TradeNet_SendPresencePing         FUN_overlay_12__02129d84
#define CityFacB_TradeNet_SendLobbyLeave           FUN_overlay_12__02129db0
#define CityFacB_TradeNet_SendInvite               FUN_overlay_12__02129ddc
#define CityFacB_TradeNet_SendBusyReject           FUN_overlay_12__02129e08
#define CityFacB_TradeNet_SendOfferSlot            FUN_overlay_12__02129e34
#define CityFacB_TradeNet_SendAccept               FUN_overlay_12__02129ea4
#define CityFacB_TradeNet_SendCancel               FUN_overlay_12__02129ed4
#define CityFacB_TradeNet_SendTimeout              FUN_overlay_12__02129f04
#define CityFacB_TradeNet_SendReady                FUN_overlay_12__02129f34
#define CityFacB_TradeNet_SendCommitAck            FUN_overlay_12__02129f64
#define CityFacB_TradeNet_SendSyncComplete         FUN_overlay_12__02129f94
#define CityFacB_TradeInv_GetPlayerBag             FUN_overlay_12__02129fc4
#define CityFacB_TradeInv_GetEquipMgr              FUN_overlay_12__02129fd0
#define CityFacB_TradeInv_GetSaveRecord            FUN_overlay_12__02129fd8
#define CityFacB_TradeItem_IsTradeable             FUN_overlay_12__02129fe4
#define CityFacB_TradeItem_ValidateMag             FUN_overlay_12__0212a0c8
#define CityFacB_TradeItem_ValidateWeapon          FUN_overlay_12__0212a1a0
#define CityFacB_TradeItem_ValidateArmor           FUN_overlay_12__0212a2a4
#define CityFacB_TradeItem_ValidateConsumable      FUN_overlay_12__0212a300
#define CityFacB_TradeNet_GetPartyMemberName       FUN_overlay_12__0212a380
#define CityFacB_TradeOverlayFlag_Ensure           FUN_overlay_12__0212a43c
#define CityFacB_TradeOverlayFlag_Free             FUN_overlay_12__0212a458
#define CityFacB_TradeMgr_Create                   FUN_overlay_12__0212a474
#define CityFacB_TradeCursor_Reset                 FUN_overlay_12__0212a49c
#define CityFacB_TradeBackup_Ctor                  FUN_overlay_12__0212a4a8
#define CityFacB_TradeBackup_FreeBuf               FUN_overlay_12__0212a4d4
#define CityFacB_TradeMgr_Ctor                     FUN_overlay_12__0212a4ec
#define CityFacB_TradeMgr_Dtor                     FUN_overlay_12__0212a694
#define CityFacB_TradeMgr_Delete                   FUN_overlay_12__0212a6e8
#define CityFacB_TradeMgr_StartInvite              FUN_overlay_12__0212a740
#define CityFacB_TradeMgr_SendPresence             FUN_overlay_12__0212a788
#define CityFacB_TradeMgr_ExitLobby                FUN_overlay_12__0212a7a4
#define CityFacB_TradeMgr_IsTextReady              FUN_overlay_12__0212a7d8
#define CityFacB_TradeMgr_LookupMsg                FUN_overlay_12__0212a7f8
#define CityFacB_TradeMgr_Update                   FUN_overlay_12__0212a818
#define CityFacB_TradeMgr_InvokeMainHandler        FUN_overlay_12__0212a828
#define CityFacB_TradeMgr_StatePollSave            FUN_overlay_12__0212a850
#define CityFacB_TradeMgr_StateLobbyWait           FUN_overlay_12__0212a884
#define CityFacB_TradeMgr_StateNegotiate           FUN_overlay_12__0212a8d0
#define CityFacB_TradeMgr_ClearHandlers            FUN_overlay_12__0212a934
#define CityFacB_TradeMgr_CheckNegotiateFlags      FUN_overlay_12__0212a94c
#define CityFacB_TradeMgr_ResetReadyState          FUN_overlay_12__0212aadc
#define CityFacB_TradeMgr_StateFinalizing          FUN_overlay_12__0212aaf0
#define CityFacB_TradeMgr_CheckFinalizeFlags       FUN_overlay_12__0212ab50
#define CityFacB_TradeMgr_InvokePostSave           FUN_overlay_12__0212acf0
#define CityFacB_TradeMgr_EnterNegotiate           FUN_overlay_12__0212ad18
#define CityFacB_TradeMgr_OnPartnerLeftNotice      FUN_overlay_12__0212ad54
#define CityFacB_TradeMgr_OnLocalReadyPrompt       FUN_overlay_12__0212ad7c
#define CityFacB_TradeMgr_OnResumeNegotiate        FUN_overlay_12__0212adbc
#define CityFacB_TradeMgr_OnRemoteReadyPrompt      FUN_overlay_12__0212addc
#define CityFacB_TradeMgr_CommitOfferClick         FUN_overlay_12__0212ae08
#define CityFacB_TradeMgr_CancelAndClose           FUN_overlay_12__0212af34
#define CityFacB_TradeMgr_ConfirmFinalTrade        FUN_overlay_12__0212af9c
#define CityFacB_TradeMgr_EnterFinalize            FUN_overlay_12__0212b000
#define CityFacB_TradeMgr_ShowRollbackNotice       FUN_overlay_12__0212b050
#define CityFacB_TradeMgr_RollbackAndSaveA         FUN_overlay_12__0212b084
#define CityFacB_TradeMgr_RollbackAndSaveB         FUN_overlay_12__0212b0d4
#define CityFacB_TradeMgr_ApplyAndSaveTrade        FUN_overlay_12__0212b124
#define CityFacB_TradeMgr_CloseSession             FUN_overlay_12__0212b174
#define CityFacB_TradeMgr_ShowDialog               FUN_overlay_12__0212b19c
#define CityFacB_TradeMgr_ShowPartnerDialog        FUN_overlay_12__0212b1f4
#define CityFacB_TradeNet_OnPartnerLeave           FUN_overlay_12__0212b240
#define CityFacB_TradeNet_OnInvitePacket           FUN_overlay_12__0212b270
#define CityFacB_TradeNet_OnRejectPacket           FUN_overlay_12__0212b2d8
#define CityFacB_TradeMgr_IsPartnerConnected       FUN_overlay_12__0212b48c
#define CityFacB_TradeMgr_MatchesPartner           FUN_overlay_12__0212b4c0
#define CityFacB_TradeMgr_RestoreBackupInv         FUN_overlay_12__0212b4f4
#define CityFacB_TradeMgr_PollGridInput            FUN_overlay_12__0212b5e0
#define CityFacB_TradeCursor_MoveUp                FUN_overlay_12__0212b648
#define CityFacB_TradeCursor_MoveDown              FUN_overlay_12__0212b684
#define CityFacB_TradeCursor_MoveRight             FUN_overlay_12__0212b6bc
#define CityFacB_TradeCursor_MoveLeft              FUN_overlay_12__0212b6ec
#define CityFacB_TradeMgr_Draw                     FUN_overlay_12__0212b71c
#define CityFacB_TradeMgr_OnActionConfirm          FUN_overlay_12__0212b9dc
#define CityFacB_TradeMgr_OnEnterScene             FUN_overlay_12__0212bbc0
#define CityFacB_TradeMgr_RefreshBg                FUN_overlay_12__0212bc08
#define CityFacB_TradeMgr_GetLocalOfferSlot        FUN_overlay_12__0212bc2c
#define CityFacB_TradeMgr_OnPickOfferItem          FUN_overlay_12__0212bc4c
#define CityFacB_TradeMgr_CanAcceptPartnerOffer    FUN_overlay_12__0212bd4c
#define CityFacB_TradeMgr_ApplyPartnerOffer        FUN_overlay_12__0212bd5c
#define CityFacB_TradeMgr_RemoveLocalOffer         FUN_overlay_12__0212bd6c
#define CityFacB_TradeMgr_RecordTradedMags         FUN_overlay_12__0212bd78
#define CityFacB_TradeOfferTable_Ctor              FUN_overlay_12__0212bdc0
#define CityFacB_TradeOfferTable_GetSlot           FUN_overlay_12__0212be04
#define CityFacB_TradeOfferTable_FindByBagIdx      FUN_overlay_12__0212be18
#define CityFacB_TradeOfferTable_GetSlotValue      FUN_overlay_12__0212be3c
#define CityFacB_TradeOfferTable_ValidateSlot      FUN_overlay_12__0212be58
#define CityFacB_TradeOfferTable_SetLocalSlot      FUN_overlay_12__0212becc
#define CityFacB_TradeOfferTable_SetSlotCount      FUN_overlay_12__0212bf0c
#define CityFacB_TradeOfferTable_SetRemoteSlot     FUN_overlay_12__0212bf68
#define CityFacB_TradeOfferTable_SimulateFit       FUN_overlay_12__0212c0fc
#define CityFacB_ConfirmDlg_IsOpen                 FUN_overlay_12__0212c200
#define CityFacB_ConfirmDlg_CloseById              FUN_overlay_12__0212c214
#define CityFacB_ConfirmDlg_Create                 FUN_overlay_12__0212c224
#define CityFacB_ConfirmDlg_CopyString             FUN_overlay_12__0212c24c
#define CityFacB_ConfirmDlg_Ctor                   FUN_overlay_12__0212c27c
#define CityFacB_ConfirmDlg_Dtor                   FUN_overlay_12__0212c2e8
#define CityFacB_ConfirmDlg_Delete                 FUN_overlay_12__0212c30c
#define CityFacB_ConfirmDlg_Update                 FUN_overlay_12__0212c334
#define CityFacB_ConfirmDlg_Draw                   FUN_overlay_12__0212c3a8
#define CityFacB_ConfirmDlg_OnConfirm              FUN_overlay_12__0212c570
#define CityFacB_ConfirmDlg_OnCancel               FUN_overlay_12__0212c5c4
#define CityFacB_BgMgr_ResetDefaultBg3             FUN_overlay_12__0212c608
#define CityFacB_BgMgr_ConfigureBg3                FUN_overlay_12__0212c614
#define CityFacB_Hw_SetMainBg3Cnt                  FUN_overlay_12__0212c64c
#define CityFacB_Hw_SetSubBg3Cnt                   FUN_overlay_12__0212c670
#define CityFacB_BgMgr_LoadMainBg3                 FUN_overlay_12__0212c694
#define CityFacB_BgMgr_LoadSubBg3                  FUN_overlay_12__0212c6b4
#define CityFacB_BgLayer_LoadSync                  FUN_overlay_12__0212c6cc
#define CityFacB_BgMgr_Create                      FUN_overlay_12__0212c6dc
#define CityFacB_BgMgr_Destroy                     FUN_overlay_12__0212c700
#define CityFacB_Hw_SetMainBg1Cnt                  FUN_overlay_12__0212c72c
#define CityFacB_BgMgr_Ctor                        FUN_overlay_12__0212c758
#define CityFacB_BgLayer_ClearVram                 FUN_overlay_12__0212c7b4
#define CityFacB_BgLayer_IsReady                   FUN_overlay_12__0212c7e8
#define CityFacB_BgLayer_Ctor                      FUN_overlay_12__0212c7fc
#define CityFacB_TextMgr_Create                    FUN_overlay_12__0212c824
#define CityFacB_TextMgr_Destroy                   FUN_overlay_12__0212c84c
#define CityFacB_TextMgr_Ctor                      FUN_overlay_12__0212c870
#define CityFacB_TextMgr_Dtor                      FUN_overlay_12__0212c8bc
#define CityFacB_TextMgr_DrawMainControlStr        FUN_overlay_12__0212c8f8
#define CityFacB_TextMgr_DrawMainDispatchStr       FUN_overlay_12__0212c920
#define CityFacB_TextMgr_DrawMainWideStr           FUN_overlay_12__0212c94c
#define CityFacB_TextMgr_FillMainRect              FUN_overlay_12__0212c978
#define CityFacB_TextMgr_ClearMain                 FUN_overlay_12__0212c9a0
#define CityFacB_TextMgr_InitSubCanvas             FUN_overlay_12__0212c9b8
#define CityFacB_TextMgr_ClearSubAndVram           FUN_overlay_12__0212ca04
#define CityFacB_TextMgr_DrawSubControlStr         FUN_overlay_12__0212ca2c
#define CityFacB_TextMgr_ClearSub                  FUN_overlay_12__0212ca54
#define CityFacB_CatalogMgr_Create                 FUN_overlay_12__0212ca6c
#define CityFacB_CatalogProgress_Reset             FUN_overlay_12__0212ca94
#define CityFacB_CatalogMgr_Ctor                   FUN_overlay_12__0212cad4
#define CityFacB_CatalogMgr_Dtor                   FUN_overlay_12__0212cb1c
#define CityFacB_CatalogMgr_Delete                 FUN_overlay_12__0212cb74
#define CityFacB_CatalogMgr_GetProgress            FUN_overlay_12__0212cbd0
#define CityFacB_Catalog_GetEnemyTable             FUN_overlay_12__0212cbe4
#define CityFacB_Catalog_GetTitleTable             FUN_overlay_12__0212cbf0
#define CityFacB_Catalog_GetRewardTable            FUN_overlay_12__0212cbfc
#define CityFacB_CatalogMgr_Update                 FUN_overlay_12__0212cc08
#define CityFacB_Title_UnlockNextEligible          FUN_overlay_12__0212cc94
#define CityFacB_TitleCond_Evaluate                FUN_overlay_12__0212ccfc
#define CityFacB_TitleCond_CheckRecordStat         FUN_overlay_12__0212cd24
#define CityFacB_TitleCond_CheckPlayerStat         FUN_overlay_12__0212d024
#define CityFacB_CatalogMgr_ScanNewUnlocks         FUN_overlay_12__0212d08c
#define CityFacB_CatalogMgr_LookupMsg              FUN_overlay_12__0212d268
#define CityFacB_CatalogMgr_LookupGlobalOrLocal    FUN_overlay_12__0212d288
#define CityFacB_Catalog_FindClassSlot             FUN_overlay_12__0212d2a8
#define CityFacB_Catalog_IsCategoryComplete        FUN_overlay_12__0212d2e8
#define CityFacB_Catalog_TestGridBit               FUN_overlay_12__0212d320
#define CityFacB_Catalog_IsItemDiscovered          FUN_overlay_12__0212d354
#define CityFacB_QuestRecord_GetClearCount         FUN_overlay_12__0212d394
#define CityFacB_QuestRecord_GetClearById          FUN_overlay_12__0212d3b8
#define CityFacB_TitleFlags_TrySetBit              FUN_overlay_12__0212d3fc
#define CityFacB_RecordLog_ClearEntry              FUN_overlay_12__0212d42c
#define CityFacB_RecordLog_CountUsed               FUN_overlay_12__0212d454
#define CityFacB_CatalogUi_DrawRightScrollbar      FUN_overlay_12__0212d470
#define CityFacB_CatalogUi_DrawListScrollbar       FUN_overlay_12__0212d488
#define CityFacB_CatalogUi_DrawScrollbarCore       FUN_overlay_12__0212d4ac
#define CityFacB_CatalogUi_DrawListCursor          FUN_overlay_12__0212d51c
#define CityFacB_CatalogUi_DrawPercentBadge        FUN_overlay_12__0212d570
#define CityFacB_CatalogUi_DrawCounterBadge        FUN_overlay_12__0212d598
#define CityFacB_CatalogUi_DrawCenteredNotice      FUN_overlay_12__0212d63c
#define CityFacB_CatalogUi_LoadWifiIcon            FUN_overlay_12__0212d6bc
#define CityFacB_CatalogUi_SetOverlayIndicator     FUN_overlay_12__0212d700
#define CityFacB_CatalogUi_DrawWifiIcon            FUN_overlay_12__0212d710
#define CityFacB_CatalogUi_UnloadWifiIcon          FUN_overlay_12__0212d77c
#define CityFacB_CatalogHw_SetTexPlttBank          FUN_overlay_12__0212d7a4
#define CityFacB_CatalogHw_ResetLayer05            FUN_overlay_12__0212d7b0
#define CityFacB_CatalogHw_Enter3DPreviewVram      FUN_overlay_12__0212d7b8
#define CityFacB_Hw_SetMainScreenSwap              FUN_overlay_12__0212d82c
#define CityFacB_CatalogHw_Exit3DPreviewVram       FUN_overlay_12__0212d844
#define CityFacB_UnlockPopup_Create                FUN_overlay_12__0212d8ac
#define CityFacB_UnlockPopup_Ctor                  FUN_overlay_12__0212d8d4
#define CityFacB_UnlockPopup_CopyProgress          FUN_overlay_12__0212d938
#define CityFacB_UnlockPopup_Dtor                  FUN_overlay_12__0212d990
#define CityFacB_UnlockPopup_Delete                FUN_overlay_12__0212d9b8
#define CityFacB_UnlockPopup_Draw                  FUN_overlay_12__0212d9e4
#define CityFacB_UnlockPopup_FormatEntry           FUN_overlay_12__0212daf8
#define CityFacB_UnlockPopup_AdvanceCategory       FUN_overlay_12__0212db9c
#define CityFacB_UnlockPopup_OnConfirm             FUN_overlay_12__0212dbc0
#define CityFacB_UnlockPopup_OnCancel              FUN_overlay_12__0212dc20
#define CityFacB_UnlockPopup_OnStateChange         FUN_overlay_12__0212dc24
#define CityFacB_UnlockPopup_OnIdle                FUN_overlay_12__0212dc64
#define CityFacB_CatalogHub_Create                 FUN_overlay_12__0212dc68
#define CityFacB_CatalogHub_Ctor                   FUN_overlay_12__0212dc94
#define CityFacB_CatalogHub_Dtor                   FUN_overlay_12__0212dd00
#define CityFacB_CatalogHub_Delete                 FUN_overlay_12__0212dd38
#define CityFacB_CatalogHub_Update                 FUN_overlay_12__0212dd78
#define CityFacB_CatalogHub_Draw                   FUN_overlay_12__0212dde4
#define CityFacB_CatalogHub_OnConfirm              FUN_overlay_12__0212de94
#define CityFacB_CatalogHub_OnCancel               FUN_overlay_12__0212dee4
#define CityFacB_CatalogHub_OnStateChange          FUN_overlay_12__0212df00
#define CityFacB_CatalogHub_OnSubViewClosed        FUN_overlay_12__0212df90
#define CityFacB_CatalogHub_SetupScreen            FUN_overlay_12__0212dfa8
#define CityFacB_CatalogHub_ReleaseMenuGfx         FUN_overlay_12__0212e01c
#define CityFacB_CatalogHub_MarkNeedsVramReset     FUN_overlay_12__0212e044
#define CityFacB_ItemCatalog_Create                FUN_overlay_12__0212e058
#define CityFacB_ItemCatalog_Ctor                  FUN_overlay_12__0212e07c
#define CityFacB_ItemCatalog_Dtor                  FUN_overlay_12__0212e224
#define CityFacB_ItemCatalog_Delete                FUN_overlay_12__0212e240
#define CityFacB_ItemCatalog_Update                FUN_overlay_12__0212e260
#define CityFacB_Scroll_GetStepSize                FUN_overlay_12__0212e340
#define CityFacB_ItemCatalog_Draw                  FUN_overlay_12__0212e34c
#define CityFacB_ItemCatalog_OnCancel              FUN_overlay_12__0212e4b4
#define CityFacB_ItemCatalog_OnStateChange         FUN_overlay_12__0212e4d0
#define CityFacB_QuestCatalog_Create               FUN_overlay_12__0212e52c
#define CityFacB_QuestCatalog_Ctor                 FUN_overlay_12__0212e550
#define CityFacB_QuestCatalog_Dtor                 FUN_overlay_12__0212e6ec
#define CityFacB_QuestCatalog_Delete               FUN_overlay_12__0212e710
#define CityFacB_QuestCatalog_ShowCategories       FUN_overlay_12__0212e73c
#define CityFacB_QuestCatalog_ShowQuestList        FUN_overlay_12__0212e764
#define CityFacB_QuestCatalog_Update               FUN_overlay_12__0212e798
#define CityFacB_QuestCatalog_Draw                 FUN_overlay_12__0212e8a4
#define CityFacB_QuestCatalog_DrawCategoryNames    FUN_overlay_12__0212e92c
#define CityFacB_QuestCatalog_DrawQuestNames       FUN_overlay_12__0212e980
#define CityFacB_QuestCatalog_OnConfirm            FUN_overlay_12__0212ea84
#define CityFacB_QuestCatalog_OnCancel             FUN_overlay_12__0212eaa8
#define CityFacB_QuestCatalog_OnStateChange        FUN_overlay_12__0212eae0
#define CityFacB_QuestPreview_Ctor                 FUN_overlay_12__0212eb48
#define CityFacB_QuestPreview_LoadAssets           FUN_overlay_12__0212eb54
#define CityFacB_QuestPreview_DrawDetail           FUN_overlay_12__0212eb90
#define CityFacB_QuestPreview_ReleaseAssets        FUN_overlay_12__0212ec70
#define CityFacB_Bestiary_Create                   FUN_overlay_12__0212ec90
#define CityFacB_Bestiary_Ctor                     FUN_overlay_12__0212ecb4
#define CityFacB_Bestiary_Dtor                     FUN_overlay_12__0212ed80
#define CityFacB_Bestiary_Delete                   FUN_overlay_12__0212edc0
#define CityFacB_Bestiary_Update                   FUN_overlay_12__0212ee08
#define CityFacB_Bestiary_PollListScroll           FUN_overlay_12__0212ee44
#define CityFacB_Bestiary_UpdateListMode           FUN_overlay_12__0212ef00
#define CityFacB_Bestiary_Update3DPreview          FUN_overlay_12__0212ef28
#define CityFacB_Bestiary_BeginExit                FUN_overlay_12__0212f090
#define CityFacB_Bestiary_DrawHeaderFrame          FUN_overlay_12__0212f0b8
#define CityFacB_Bestiary_DrawStatsAndList         FUN_overlay_12__0212f0f4
#define CityFacB_Bestiary_IsNewlyUnlocked          FUN_overlay_12__0212f264
#define CityFacB_Bestiary_Draw                     FUN_overlay_12__0212f294
#define CityFacB_Bestiary_DrawListMode             FUN_overlay_12__0212f2c4
#define CityFacB_Bestiary_Draw3DMode               FUN_overlay_12__0212f388
#define CityFacB_Bestiary_OnCancel                 FUN_overlay_12__0212f410
#define CityFacB_Bestiary_OnConfirm                FUN_overlay_12__0212f424
#define CityFacB_Bestiary_UnloadActiveModel        FUN_overlay_12__0212f454

/* ---- Global data symbol bridges ---- */
#define g_Arm9_NullMemberPtr                   DAT_020ebb98
#define g_Arm9_QuestIdTable                    DAT_020f4c4c
#define g_Arm9_TextMgrPtr                      DAT_02108d5c
#define g_Arm9_NetSessionCtx                   DAT_0211a51c
#define g_Arm9_TradeActiveFlag                 DAT_0211a9a4
#define g_CityFacB_CustomCanvasDesc            DAT_overlay_12__02138470
#define g_CityFacB_HudCounterCoords            DAT_overlay_12__021384d0
#define g_CityFacB_StorageCanvasDesc           DAT_overlay_12__021384e8
#define g_CityFacB_DepositListCfg              DAT_overlay_12__02138508
#define g_CityFacB_WithdrawListCfg             DAT_overlay_12__02138524
#define g_CityFacB_MesetaDepositCfg            DAT_overlay_12__02138540
#define g_CityFacB_MesetaWithdrawCfg           DAT_overlay_12__0213855c
#define g_CityFacB_TradeLobbyGfxRec            DAT_overlay_12__02138588
#define g_CityFacB_TradeMesetaCoords           DAT_overlay_12__02138590
#define g_CityFacB_TradeGridRowY               DAT_overlay_12__021385a4
#define g_CityFacB_TradeGridColX               DAT_overlay_12__021385b4
#define g_CityFacB_TradeIconColX               DAT_overlay_12__021385c4
#define g_CityFacB_TradeIconRowY               DAT_overlay_12__021385d4
#define g_CityFacB_TradeItemEntryDefaults      DAT_overlay_12__021385e4
#define g_CityFacB_TradeOfferListCfg           DAT_overlay_12__021385fc
#define g_CityFacB_TradeMesetaPromptCfg        DAT_overlay_12__02138618
#define g_CityFacB_ConfirmDlgGfxRecs           DAT_overlay_12__02138634
#define g_CityFacB_CatalogHubBgSubAsset        DAT_overlay_12__02138784
#define g_CityFacB_TradeBgAsset                DAT_overlay_12__0213879c
#define g_CityFacB_CatalogHubBgMainAsset       DAT_overlay_12__021387cc
#define g_CityFacB_CatalogListBgAsset          DAT_overlay_12__021387ec
#define g_CityFacB_MainTextCanvasDesc          DAT_overlay_12__0213886c
#define g_CityFacB_SubTextCanvasDesc           DAT_overlay_12__0213888c
#define g_CityFacB_TitleStatThresholdTbl       DAT_overlay_12__021388b0
#define g_CityFacB_TitleCondDispatchTbl        DAT_overlay_12__021388f8
#define g_CityFacB_EnemyCatalogTable           DAT_overlay_12__02138928
#define g_CityFacB_TitleDisplayTable           DAT_overlay_12__02138a30
#define g_CityFacB_TitleCondTable              DAT_overlay_12__02138bc0
#define g_CityFacB_TitleRewardTable            DAT_overlay_12__021396b0
#define g_CityFacB_QuestCategoryMap            DAT_overlay_12__0213b208
#define g_CityFacB_PercentBadgeCoords          DAT_overlay_12__0213b25c
#define g_CityFacB_CatalogHubEnableDefaults    DAT_overlay_12__0213b2a0
#define g_CityFacB_ItemCatalogHeaderPos        DAT_overlay_12__0213b2bc
#define g_CityFacB_ItemCatalogKindTable        DAT_overlay_12__0213b2c4
#define g_CityFacB_ItemCatalogRowTable         DAT_overlay_12__0213b2dc
#define g_CityFacB_BestiaryCounterCoords       DAT_overlay_12__0213b30c
#define g_CityFacB_ConfirmDlgStyleTable        DAT_overlay_12__0213bf68
#define g_CityFacB_ConfirmDlgAcceptTable       DAT_overlay_12__0213bf70
#define g_CityFacB_ConfirmDlgCancelTable       DAT_overlay_12__0213bf74
#define g_CityFacB_StorageMesetaCounterVtbl    DAT_overlay_12__0213ddd8
#define g_CityFacB_StorageItemCounterVtbl      DAT_overlay_12__0213dde8
#define g_CityFacB_CustomMsgBankPath           DAT_overlay_12__0213de2c
#define g_CityFacB_CustomMenuVtbl              DAT_overlay_12__0213de38
#define g_CityFacB_CustomBtnPlttPath           DAT_overlay_12__0213de40
#define g_CityFacB_CustomBannerPlttPath        DAT_overlay_12__0213de54
#define g_CityFacB_CustomBannerCharPath        DAT_overlay_12__0213de68
#define g_CityFacB_CustomSubBgPath             DAT_overlay_12__0213de80
#define g_CityFacB_CustomResVtbl               DAT_overlay_12__0213dea0
#define g_CityFacB_CustomTopBgPath             DAT_overlay_12__0213decc
#define g_CityFacB_CustomMainBgPath            DAT_overlay_12__0213dee8
#define g_CityFacB_CustomBtnCharPath           DAT_overlay_12__0213df08
#define g_CityFacB_DialogCanvasVtbl            DAT_overlay_12__0213df30
#define g_CityFacB_StorageItemPanelVtbl        DAT_overlay_12__0213df40
#define g_CityFacB_StorageAdapterVtbl          DAT_overlay_12__0213df58
#define g_CityFacB_StoragePanelBaseVtbl        DAT_overlay_12__0213df70
#define g_CityFacB_StorageMsgBankPath          DAT_overlay_12__0213df98
#define g_CityFacB_StorageCtrlVtbl             DAT_overlay_12__0213dfa4
#define g_CityFacB_StorageResVtbl              DAT_overlay_12__0213dfb4
#define g_CityFacB_StorageBtnPlttPath          DAT_overlay_12__0213dfbc
#define g_CityFacB_StorageBannerPlttPath       DAT_overlay_12__0213dfd0
#define g_CityFacB_StorageBannerCharPath       DAT_overlay_12__0213dfe4
#define g_CityFacB_StorageBtnCharPath          DAT_overlay_12__0213e018
#define g_CityFacB_StorageSubBgPath            DAT_overlay_12__0213e038
#define g_CityFacB_StorageMesetaPanelVtbl      DAT_overlay_12__0213e060
#define g_CityFacB_StorageMesetaBgPath         DAT_overlay_12__0213e070
#define g_CityFacB_TradeLobbyVtbl              DAT_overlay_12__0213e090
#define g_CityFacB_TradeStateHandlers          DAT_overlay_12__0213e0cc
#define g_CityFacB_TradeMgrVtbl                DAT_overlay_12__0213e13c
#define g_CityFacB_TradeMsgBankPath            DAT_overlay_12__0213e178
#define g_CityFacB_TradeNameDrawCoords         DAT_overlay_12__0213e18c
#define g_CityFacB_ConfirmDlgVtbl              DAT_overlay_12__0213e1a0
#define g_CityFacB_CatalogMgrVtbl              DAT_overlay_12__0213e1e4
#define g_CityFacB_CatalogMsgBankPath          DAT_overlay_12__0213e1f8
#define g_CityFacB_CatalogUiState              DAT_overlay_12__0213e20c
#define g_CityFacB_CatalogWifiHandle           DAT_overlay_12__0213e218
#define g_CityFacB_CatalogWifiAssetPath        DAT_overlay_12__0213e220
#define g_CityFacB_UnlockPopupVtbl             DAT_overlay_12__0213e244
#define g_CityFacB_CatalogHubVtbl              DAT_overlay_12__0213e288
#define g_CityFacB_CatalogHubBtnCharPath       DAT_overlay_12__0213e2c4
#define g_CityFacB_CatalogHubBtnPlttPath       DAT_overlay_12__0213e2e4
#define g_CityFacB_ItemCatalogVtbl             DAT_overlay_12__0213e300
#define g_CityFacB_QuestCatalogVtbl            DAT_overlay_12__0213e344
#define g_CityFacB_QuestCatalogSubBgPath       DAT_overlay_12__0213e380
#define g_CityFacB_QuestPreviewCharPath        DAT_overlay_12__0213e394
#define g_CityFacB_QuestPreviewPlttPath        DAT_overlay_12__0213e3b4
#define g_CityFacB_QuestPortraitCharPath       DAT_overlay_12__0213e3d4
#define g_CityFacB_QuestPortraitPlttPath       DAT_overlay_12__0213e3f8
#define g_CityFacB_BestiaryVtbl                DAT_overlay_12__0213e500
#define g_CityFacB_OverlayIndicatorPtr         DAT_overlay_12__0213ec94
#define g_CityFacB_StorageItemPanelPtr         DAT_overlay_12__0213f198
#define g_CityFacB_ItemNameScratchBuf          DAT_overlay_12__0213f19c
#define g_CityFacB_ItemNoticeScratchBuf        DAT_overlay_12__0213f1b8
#define g_CityFacB_StorageMesetaPanelPtr       DAT_overlay_12__0213f2b8
#define g_CityFacB_TradeLobbyPtr               DAT_overlay_12__0213f2bc
#define g_CityFacB_TradeMgrPtr                 DAT_overlay_12__0213f2c0
#define g_CityFacB_BgMgrPtr                    DAT_overlay_12__0213f2c4
#define g_CityFacB_TextMgrPtr                  DAT_overlay_12__0213f2c8
#define g_CityFacB_CatalogMgrPtr               DAT_overlay_12__0213f2cc
#define g_CityFacB_CatalogHubPtr               DAT_overlay_12__0213f2d0
#define g_CityFacB_ItemListViewPtr             DAT_overlay_12__0213f2dc
#define g_CityFacB_MesetaPromptPtr             DAT_overlay_12__0213f2e0
#define g_CityFacB_RootTaskPtr                 DAT_overlay_12__0213f2fc
#define g_Arm9_ItemCategoryCaps                data_020f4c90
#define g_Arm9_EnemyResCachePtr                data_02108d5c
#define g_Arm9_EnemyAiSched                    data_02108d68

/* ---- Per-TU C++ class and member-pointer declarations ---- */
#ifdef __cplusplus
#ifdef OV_SELF_02127BEC
struct Child {
    virtual ~Child();
    virtual int update();
};
#endif /* OV_SELF_02127BEC */
#ifdef OV_SELF_02127E94
class Renderer_02127e94 {
public:
    virtual void v0();
    virtual void v1();
    virtual void *get();
    virtual void *lookup(int);
};
struct Self_02127e94 {
    int pad[5];
    Renderer_02127e94 r;
};
#endif /* OV_SELF_02127E94 */
#ifdef OV_SELF_02129930
class Scope_overlay_12__02129930 {public: virtual void unused0(void);virtual void unused1(void);virtual void unused2(void);virtual void unused3(void);virtual void unused4(void);virtual void unused5(void);virtual void unused6(void);virtual void unused7(void);virtual void unused8(void);virtual void unused9(void);virtual void unused10(void);virtual void unused11(void);virtual void unused12(void);virtual void unused13(void);virtual void invoke(void);};
#endif /* OV_SELF_02129930 */
#ifdef OV_SELF_021299D0
class Scope_overlay_12__021299d0 {public: virtual void unused0(void);virtual void unused1(void);virtual void unused2(void);virtual void unused3(void);virtual void unused4(void);virtual void unused5(void);virtual void unused6(void);virtual void unused7(void);virtual int invoke(void);};
#endif /* OV_SELF_021299D0 */
#ifdef OV_SELF_0212A300
struct Header {
    unsigned char b[4];
};
#endif /* OV_SELF_0212A300 */
#ifdef OV_SELF_0212A4EC
struct Pair { int x, y; };
struct Obj_a4ec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
};
#endif /* OV_SELF_0212A4EC */
#ifdef OV_SELF_0212A828
class Scope_0212a828;
typedef void (Scope_0212a828::*Action_0212a828)();
class Scope_0212a828 {public:unsigned pad[18];Action_0212a828 first,second;};
#endif /* OV_SELF_0212A828 */
#ifdef OV_SELF_0212ACF0
class Scope_0212acf0;
typedef void (Scope_0212acf0::*Action_0212acf0)();
class Scope_0212acf0 {public:unsigned pad[18];Action_0212acf0 first,second;};
#endif /* OV_SELF_0212ACF0 */
#ifdef OV_SELF_0212BF0C
struct Item_0212bf0c {
    int f[5];
};
#endif /* OV_SELF_0212BF0C */
#ifdef OV_SELF_0212C0FC
struct Inventory {
    virtual ~Inventory();
    void *items;
    short count;
    short capacity;
};
#endif /* OV_SELF_0212C0FC */
#ifdef OV_SELF_0212C870
struct T { int w[8]; };
#endif /* OV_SELF_0212C870 */
#ifdef OV_SELF_0212CC08
struct Obj_cc08 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    int pad[7];
    int state;   
    int handle;  
    int pad2[52];
    int ready;   
};
#endif /* OV_SELF_0212CC08 */
#ifdef OV_SELF_0212CCFC
struct Cond {
    int kind;
};
typedef int (Cond::*CondFn)();
extern CondFn const g_CityFacB_TitleCondDispatchTbl[];
#endif /* OV_SELF_0212CCFC */
#ifdef OV_SELF_0212D2A8
struct Slot { signed char b[5]; };
struct Row { Slot sides[2]; };
#endif /* OV_SELF_0212D2A8 */
#ifdef OV_SELF_0212D8D4
struct Obj_0212d8d4 {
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
#endif /* OV_SELF_0212D8D4 */
#ifdef OV_SELF_0212DC94
struct Obj_0212dc94 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14();
};
#endif /* OV_SELF_0212DC94 */
#endif /* __cplusplus */

/* ---- Per-TU C struct and extern views ---- */
#ifdef __cplusplus
extern "C" {
#endif

#ifdef OV_SELF_02127A3C
extern unsigned char g_CityFacB_CustomCanvasDesc[];
typedef struct {int words[8];} Config;
extern void *psz_new(unsigned),*PaletteFade_Ctor(void *);
extern void TextCanvas_InitFromDesc(void *,void *),TextBoxCanvas_ClearSurface(void *,int);
#endif /* OV_SELF_02127A3C */
#ifdef OV_SELF_02127A90
extern void * g_CityFacB_CustomMsgBankPath;
extern void *Gp2_MsgMgrGetInstance(void);
extern int MsgMgr_LoadBank(void *,void *,int);
#endif /* OV_SELF_02127A90 */
#ifdef OV_SELF_02127AB8
extern char g_CityFacB_CustomBtnCharPath[];
extern char g_CityFacB_CustomBtnPlttPath[];
extern char g_CityFacB_CustomBannerCharPath[];
extern char g_CityFacB_CustomBannerPlttPath[];
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,void *,void *,int);
#endif /* OV_SELF_02127AB8 */
#ifdef OV_SELF_02127B04
extern unsigned char g_CityFacB_CustomMenuVtbl[];
extern unsigned char g_CityFacB_CustomMainBgPath[];
extern unsigned char g_CityFacB_CustomTopBgPath[];
extern void *CityFac_CustomRes_Ctor(void *),*G8PopupFont_GetBank(void);
extern void QuestBanner_CreateGlobal(void),CityFacB_CustomMenu_RecreateTextCanvas(void *),CityFacB_CustomMenu_LoadMsgBank(void *),CityFacB_CustomMenu_LoadSprites(void *),CityFacB_CustomMenu_DrawLabels(void *),QuestOverlay_EnsureLoaded(void *),QuestSpriteCache_EnsureBattle(void *),G2dBgLayer_LoadSync(void *,void *,int,int,int);
#endif /* OV_SELF_02127B04 */
#ifdef OV_SELF_02127BEC
extern void *G8PopupFont_GetBank(void);
extern int G9UiTexMgr_GetGaugeCtx(void *), G9UiTexMgr_GetIconCtx(void *);
extern void StageObjTarget_Dispatch(void);
extern int ScreenFade_IsAnyActive(void), Pad_IsRepeatPressed(unsigned);
extern void CityFacB_CustomMenu_DrawButtons(void *), CityFacB_CustomMenu_DrawLabels(void *), CityFac_CustomRes_ReleaseGfx(void *), CityFacB_CustomMenu_LoadSprites(void *), CityFacB_CustomMenu_RecreateTextCanvas(void *);
extern int CityFacB_CustomMenu_PollNavInput(void *);
extern Child *CityFacB_CustomMenu_CreateSubPanel(void *, int);
extern void ScreenFade_Start(int, int, int), StageAudio_PlayCue(int, int, int, int, int), G2dBgLayer_LoadSync(void *, void *, int, int, int), TextBoxCanvas_ClearSurface(void *, int);
extern char g_CityFacB_CustomMainBgPath[];
extern char g_CityFacB_CustomTopBgPath[];
extern char g_CityFacB_CustomSubBgPath[];
#endif /* OV_SELF_02127BEC */
#ifdef OV_SELF_02127D64
extern int Pad_IsHeld(int);
extern int Pad_IsRepeatPressed(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_02127D64 */
#ifdef OV_SELF_02127DEC
extern void *psz_new(unsigned int);
extern void *CityFac_CustomSubA_Ctor(void *, void *);
extern void *CityFac_CustomSubB_Ctor(void *, void *);
#endif /* OV_SELF_02127DEC */
#ifdef OV_SELF_02127E28
extern void SubHudSprite_Submit(void *, int);
#endif /* OV_SELF_02127E28 */
#ifdef OV_SELF_02127E94
extern void TextLayer_DrawControlStr(void *, void *, int, int, int);
#endif /* OV_SELF_02127E94 */
#ifdef OV_SELF_02127EF4
extern unsigned char g_CityFacB_CustomResVtbl[];
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int),CityFac_CustomRes_ReleaseGfx(void *),crt_destroy_array(void *,int,int,void (*)(void *)),UiV6_TouchMenuBaseDtor(void *),psz_delete(void *);
#endif /* OV_SELF_02127EF4 */
#ifdef OV_SELF_021280A0
typedef struct {
    int x, y;
} Point;
extern const volatile Point g_CityFacB_HudCounterCoords[];
extern int CityFac_GfxBank_GetHandle(int);
extern void *G8TextHud_GetInstance(void);
extern void HudNumber_DrawCounter(void *, const Point *, int, int, int, int, int, int, int);
#endif /* OV_SELF_021280A0 */
#ifdef OV_SELF_02128108
extern struct { unsigned char pad_0[16]; unsigned int field_10; unsigned int field_14; } g_CityFacB_HudCounterCoords;
extern int CityFac_GfxBank_GetHandle(int);
extern void *G8TextHud_GetInstance(void);
extern void HudNumber_DrawCounter(void *,const void *,int,int,unsigned int,int,int,int,int);
#endif /* OV_SELF_02128108 */
#ifdef OV_SELF_02128148
extern unsigned char g_CityFacB_DialogCanvasVtbl[];
#endif /* OV_SELF_02128148 */
#ifdef OV_SELF_02128158
extern unsigned char g_CityFacB_DialogCanvasVtbl[];
typedef struct Text Text;
typedef struct Table{void *reserved;Text *(*destroy)(Text *);} Table;
struct Text{Table *table;};
extern void psz_delete(void *);
#endif /* OV_SELF_02128158 */
#ifdef OV_SELF_0212817C
extern unsigned char g_CityFacB_DialogCanvasVtbl[];
typedef struct Text Text;
typedef struct Table{void *reserved;Text *(*destroy)(Text *);} Table;
struct Text{Table *table;};
extern void psz_delete(void *);
#endif /* OV_SELF_0212817C */
#ifdef OV_SELF_021281A4
typedef struct { unsigned words[8]; } Config;
extern const Config g_CityFacB_StorageCanvasDesc;
extern void *psz_new(unsigned), *PaletteFade_Ctor(void *), *CityFacB_ResBlock_LookupMsg(void *, int);
extern void TextCanvas_InitFromDesc(void *, Config *), TextBoxCanvas_ClearSurface(void *, int), TextLayer_DrawControlStr(void *, void *, int, int, int);
#endif /* OV_SELF_021281A4 */
#ifdef OV_SELF_02128228
extern void *Gp2_MsgMgrGetInstance(void);
extern void *ResourceTable_LookupEntry(void *,int,int,int);
#endif /* OV_SELF_02128228 */
#ifdef OV_SELF_02128258
typedef struct Text Text;
typedef struct Table{void *reserved;Text *(*destroy)(Text *);} Table;
struct Text{Table *table;};
extern void TextBoxCanvas_ClearSurface(void *,int);
#pragma thumb off
extern void *G10_GxMainBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(unsigned,void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_02128258 */
#ifdef OV_SELF_0212828C
extern void SubHudSprite_Submit(void *, int);
struct D_828c {
    unsigned short a;
    unsigned short b;
    unsigned short c;
    unsigned short pad;
    int x;
    int y;
};
#endif /* OV_SELF_0212828C */
#ifdef OV_SELF_02128304
extern unsigned char g_CityFacB_StoragePanelBaseVtbl[];
#endif /* OV_SELF_02128304 */
#ifdef OV_SELF_02128318
extern unsigned char g_CityFacB_StorageAdapterVtbl[];
#endif /* OV_SELF_02128318 */
#ifdef OV_SELF_02128324
extern unsigned char g_CityFacB_ItemListViewPtr[];
#endif /* OV_SELF_02128324 */
#ifdef OV_SELF_02128338
extern void * g_CityFacB_StorageItemPanelPtr;
extern void * g_CityFacB_RootTaskPtr;
extern unsigned char g_CityFacB_StorageItemPanelVtbl[];
extern unsigned char g_CityFacB_StorageItemCounterVtbl[];
extern unsigned char g_CityFacB_DepositListCfg[];
extern unsigned char g_CityFacB_WithdrawListCfg[];
typedef struct Config{unsigned words[7];}Config;
extern void CityFacB_StoragePanelBase_Ctor(void *,void *),CityFac_UiInput_SetBlocked(int),CityFacB_TextMgr_Create(unsigned),CityFac_GfxBank_Create(unsigned),CityFac_GfxBank_LoadGroup(int),CityFac_ItemCard_Create(void *,unsigned),CityFac_ItemList_Create(void *,Config *,unsigned,unsigned,unsigned),CityFacB_TextMgr_DrawMainControlStr(void *,int,int,int),CityFacB_StorageItemPanel_RebuildList(void *),CityFac_StorageCounter_SyncBag(void *,void *,int);
extern void *BattleItemEntry_Clear(void *),*psz_new(unsigned),*CityFacB_StorageMsgAdapter_Ctor(void *,void *),*CityFacB_ResBlock_LookupMsg(void *,int);
extern char *EquipBag_GetInstance(void);
extern unsigned CityFacB_ItemList_RequestRefresh(void);
#endif /* OV_SELF_02128338 */
#ifdef OV_SELF_02128484
extern unsigned char g_CityFacB_StorageItemPanelVtbl[];
extern unsigned char g_CityFacB_StorageItemPanelPtr[];
typedef struct Object Object;
typedef struct Table{void *unused;Object *(*destroy)(Object *);} Table;
struct Object{Table *table;};
extern void CityFac_UiInput_SetBlocked(int),CityFacB_StorageItemPanel_ClosePrompt(void *),CityFacB_StorageMesetaPanel_ClosePrompt(void *);
extern void CityFac_ItemList_Destroy(void),CityFac_ItemCard_Destroy(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),psz_delete(void *);
#endif /* OV_SELF_02128484 */
#ifdef OV_SELF_021284CC
extern void psz_delete(void *);
#endif /* OV_SELF_021284CC */
#ifdef OV_SELF_021284D8
extern unsigned char g_CityFacB_StorageItemPanelVtbl[];
extern unsigned char g_CityFacB_StorageItemPanelPtr[];
typedef struct Object Object;
typedef struct Table{void *unused;Object *(*destroy)(Object *);} Table;
struct Object{Table *table;};
extern void CityFac_UiInput_SetBlocked(int),CityFacB_StorageItemPanel_ClosePrompt(void *),CityFacB_StorageMesetaPanel_ClosePrompt(void *);
extern void CityFac_ItemList_Destroy(void),CityFac_ItemCard_Destroy(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),psz_delete(void *);
#endif /* OV_SELF_021284D8 */
#ifdef OV_SELF_02128528
extern char *EquipBag_GetInstance(void);
extern void CityFac_StorageCounter_SyncBag(void *,void *,int),CityFac_UiInput_SetBlocked(int),CityFacB_StorageItemPanel_ClosePrompt(void *),CityFac_ItemList_Destroy(void);
extern int CityFac_UiInput_IsBlocked(void),CityFacB_StorageItemPanel_NeedsSave(void *),CityFacB_StorageItemPanel_StepWorkflow(void *),CityFacB_StorageItemPanel_StepExitSave(void *);
#endif /* OV_SELF_02128528 */
#ifdef OV_SELF_02128600
typedef struct Config { int words[6]; } Config;
extern void CityFac_ItemList_Clear(void);
extern void CityFac_ItemList_AddEntry(void *, Config *);
extern char *EquipBag_GetInstance(void);
extern void *G8ActionMgr_LookupEntry(void *, int);
extern int EquipItem_IsEmpty(void *);
extern int ItemBag_CountOccupied(void *);
extern int BagInventory_CalcAddRoom(void *, void *, int, int *);
#pragma thumb off
extern void FbMem_ZeroBytes(void *, unsigned);
#pragma thumb reset
#endif /* OV_SELF_02128600 */
#ifdef OV_SELF_021287A8
extern char *EquipBag_GetInstance(void);
extern int ItemBag_HasEquippedItem(void *,void *),ItemBag_HasItem(void *,void *),G8Item_GetMesetaValue(void *),ItemBag_TryEquipSlot(void *,int,int,int),G8Inventory_AddItem(void *,void *,int),Inventory_SetSlotCountV3(void *,int,int);
#endif /* OV_SELF_021287A8 */
#ifdef OV_SELF_021288B4
typedef struct { unsigned char bytes[4]; } Tag;
typedef struct { unsigned words[3]; } Tail;
extern int CityFacB_StorageItemPanel_TransferItem(void *, const void *, int);
extern void CityFacB_StorageItemPanel_RebuildList(void *);
extern char *g_CityFacB_StorageItemPanelPtr;
#endif /* OV_SELF_021288B4 */
#ifdef OV_SELF_02128934
extern void CityFacB_StorageItemPanel_ClosePrompt(void *);
extern int EquipItem_IsEmpty(void *);
extern int ItemSlot_HasQuantity(void *);
extern int CityFac_GfxBank_GetHandle(int);
extern void *HeapSys_AllocSmall(unsigned);
extern void *CityFac_NoticePrompt_Ctor(void *, void *, int, unsigned short, unsigned short);
extern const char *CityFacB_StorageItemPanel_FormatItemNotice(void *, const char *);
extern void CityFac_Prompt_SetMessage(void *, const char *);
extern int CityFac_Prompt_AddOption(void *, unsigned);
typedef const char *(*Lookup)(void *, int);
typedef struct { unsigned char b[4]; } Key;
#endif /* OV_SELF_02128934 */
#ifdef OV_SELF_02128A28
typedef struct Object Object;
typedef struct VTable {void *reserved;Object *(*destroy)(Object *);} VTable;
struct Object {VTable *vtable;};
#endif /* OV_SELF_02128A28 */
#ifdef OV_SELF_02128A40
extern void * g_CityFacB_RootTaskPtr;
typedef struct Adapter Adapter;
typedef struct Table{void *unused[3];void *(*text)(Adapter *,int);} Table;
struct Adapter{Table *table;};
extern void CityFacB_StorageItemPanel_ClosePrompt(void *),CityFac_Prompt_SetMessage(void *,void *);
extern void *HeapSys_AllocSmall(unsigned),*CityFac_SavePrompt_Ctor(void *,void *,int,unsigned short,unsigned short,void *);
extern int CityFac_GfxBank_GetHandle(int),CityFac_Prompt_AddOption(void *,unsigned);
#endif /* OV_SELF_02128A40 */
#ifdef OV_SELF_02128B48
extern char g_CityFacB_ItemNameScratchBuf[];
extern char g_CityFacB_ItemNoticeScratchBuf[];
extern int EquipItem_IsEmpty(void *);
extern int ItemName_FormatFull(void *,void *,int);
extern int TextFmt_Printf(char *,unsigned int,const char *,...);
#endif /* OV_SELF_02128B48 */
#ifdef OV_SELF_02128B8C
extern unsigned char g_CityFacB_ItemListViewPtr[];
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotWrite(void *),SaveMgr_StartSlotRead(void *),Gp3_SaveMgrIsBusy(void *),CityFacB_StorageItemPanel_NeedsSave(void *),CityFac_Prompt_PollInput(void *);
extern void CityFacB_StorageItemPanel_OpenErrorPrompt(void *),CityFacB_StorageItemPanel_ClosePrompt(void *),CityFacB_StorageItemPanel_RebuildList(void *),CityFacB_StorageItemPanel_OpenSavePrompt(void *,int);
#endif /* OV_SELF_02128B8C */
#ifdef OV_SELF_02128C9C
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotWrite(void *),SaveMgr_StartSlotRead(void *),Gp3_SaveMgrIsBusy(void *);
extern void CityFacB_StorageItemPanel_OpenSavePrompt(void *,int);
#endif /* OV_SELF_02128C9C */
#ifdef OV_SELF_02128D08
typedef struct{unsigned short graphic,a,b,pad;int x,y;}Draw;
extern int CityFac_GfxBank_GetHandle(int);
extern void SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_02128D08 */
#ifdef OV_SELF_02128D64
extern void psz_delete(void *);
#endif /* OV_SELF_02128D64 */
#ifdef OV_SELF_02128D74
extern unsigned char g_CityFacB_StorageResVtbl[];
#endif /* OV_SELF_02128D74 */
#ifdef OV_SELF_02128D8C
extern unsigned char g_CityFacB_StorageResVtbl[];
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int);
extern void CityFacB_StorageRes_ReleasePrimaryGfx(void *);
extern void CityFacB_StorageRes_ReleaseExtraGfx(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_02128D8C */
#ifdef OV_SELF_02128DC0
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,int *);
#endif /* OV_SELF_02128DC0 */
#ifdef OV_SELF_02128DF4
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,unsigned int *);
#endif /* OV_SELF_02128DF4 */
#ifdef OV_SELF_02128E10
extern void * g_CityFacB_StorageMsgBankPath;
extern void *Gp2_MsgMgrGetInstance(void);
extern int MsgMgr_LoadBank(void *,void *,int);
#endif /* OV_SELF_02128E10 */
#ifdef OV_SELF_02128E38
extern unsigned char g_CityFacB_StorageBtnPlttPath[];
extern unsigned char g_CityFacB_StorageBannerPlttPath[];
extern unsigned char g_CityFacB_StorageBannerCharPath[];
extern unsigned char g_CityFacB_StorageBtnCharPath[];
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,void *,void *,int);
#endif /* OV_SELF_02128E38 */
#ifdef OV_SELF_02128E84
extern unsigned char g_CityFacB_StorageCtrlVtbl[];
extern void *CityFacB_StorageRes_Ctor(void *),*CityFacB_DialogCanvas_Ctor(void *);
extern void QuestBanner_CreateGlobal(void),CityFacB_StorageRes_LoadMsgBank(void *),CityFacB_StorageRes_LoadPrimaryGfx(void *),CityFacB_DialogCanvas_BuildMenuLabels(void *,void *),CityFacB_DialogCanvas_DrawMenuButtons(void *,void *,int,int);
#endif /* OV_SELF_02128E84 */
#ifdef OV_SELF_02128EE8
extern unsigned char g_CityFacB_StorageCtrlVtbl[];
typedef struct Child Child;
typedef struct Table{void *unused[3];Child *(*destroy)(Child *);} Table;
struct Child{Table *table;};
extern void QuestBanner_DestroyGlobal(void),psz_delete(void *);
extern void *CityFacB_DialogCanvas_Dtor(void *),*CityFacB_StorageRes_Dtor(void *);
#endif /* OV_SELF_02128EE8 */
#ifdef OV_SELF_02128F20
extern unsigned char g_CityFacB_StorageCtrlVtbl[];
typedef struct Child Child;
typedef struct Table{void *unused[3];Child *(*destroy)(Child *);} Table;
struct Child{Table *table;};
extern void QuestBanner_DestroyGlobal(void),psz_delete(void *);
extern void *CityFacB_DialogCanvas_Dtor(void *),*CityFacB_StorageRes_Dtor(void *);
#endif /* OV_SELF_02128F20 */
#ifdef OV_SELF_02128F5C
extern int Pad_IsHeld(int);
extern int Pad_IsRepeatPressed(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_02128F5C */
#ifdef OV_SELF_02128FE4
extern unsigned char g_CityFacB_StorageSubBgPath[];
typedef struct Child Child;
typedef struct Table{int (*update)(Child *);void (*draw)(Child *,void *);void *unused;Child *(*destroy)(Child *);} Table;
struct Child{Table *table;};
extern int ScreenFade_IsAnyActive(void),CityFacB_StorageCtrl_PollNavInput(void *),Pad_IsRepeatPressed(unsigned);
extern void CityFacB_DialogCanvas_DrawMenuButtons(void *,void *,int,int),ScreenFade_Start(int,int,int),StageAudio_PlayCue(unsigned,unsigned,unsigned,unsigned,int);
extern void *CityFac_SceneState_IsReady(void),*CityFacB_StorageCtrl_CreateSubPanel(void *,unsigned);
extern void CityFac_Bg3_ClearAndLoadSync(void *,void *),CityFacB_StorageRes_LoadPrimaryGfx(void *),CityFacB_DialogCanvas_BuildMenuLabels(void *,void *),CityFacB_StorageRes_ReleasePrimaryGfx(void *),CityFacB_DialogCanvas_ClearAndFree(void *,void *);
#endif /* OV_SELF_02128FE4 */
#ifdef OV_SELF_0212911C
typedef struct Child Child;
typedef struct Table{void *unused[3];Child *(*destroy)(Child *);} Table;
struct Child{Table *table;};
extern void *psz_new(unsigned),*CityFacB_StorageItemPanel_Ctor(void *,void *,void *),*CityFacB_StorageMesetaPanel_Ctor(void *,void *,void *);
#endif /* OV_SELF_0212911C */
#ifdef OV_SELF_021291CC
extern unsigned char g_CityFacB_StorageResVtbl[];
extern void *Gp2_MsgMgrGetInstance(void);
extern void MsgMgr_UnloadBank(void *,int);
extern void CityFacB_StorageRes_ReleasePrimaryGfx(void *);
extern void CityFacB_StorageRes_ReleaseExtraGfx(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_021291CC */
#ifdef OV_SELF_02129208
extern unsigned char g_CityFacB_StorageMesetaPanelVtbl[];
extern unsigned char g_CityFacB_StorageMesetaCounterVtbl[];
extern char g_CityFacB_MesetaDepositCfg[];
extern char g_CityFacB_MesetaWithdrawCfg[];
extern char g_CityFacB_StorageMesetaBgPath[];
extern char g_CityFacB_StorageMesetaPanelPtr[];
extern char g_CityFacB_RootTaskPtr[];
typedef struct Config{unsigned words[7];}Config;
extern void CityFacB_StoragePanelBase_Ctor(void *,void *),CityFac_UiInput_SetBlocked(int),CityFacB_TextMgr_Create(unsigned),CityFac_GfxBank_Create(unsigned),CityFac_GfxBank_LoadGroup(int),CityFac_Bg3_ClearAndLoadSync(void *,void *),CityFac_MesetaPrompt_Create(void *,Config *),CityFacB_StorageMesetaPanel_DrawHeader(void *,void *);
extern void *psz_new(unsigned),*CityFacB_StorageMsgAdapter_Ctor(void *,void *),*CityFac_SceneState_IsReady(void),*EquipBag_GetInstance(void);
extern char *SaveMgr_GetActiveRecord(void *),*G8SaveMgr_GetStats(void *);
#endif /* OV_SELF_02129208 */
#ifdef OV_SELF_02129350
extern unsigned char g_CityFacB_StorageMesetaPanelVtbl[];
extern unsigned char g_CityFacB_StorageMesetaPanelPtr[];
typedef struct Object Object;
typedef struct Table{void *unused;Object *(*destroy)(Object *);} Table;
struct Object{Table *table;};
extern void CityFac_UiInput_SetBlocked(int),CityFacB_StorageItemPanel_ClosePrompt(void *),CityFacB_StorageMesetaPanel_ClosePrompt(void *);
extern void CityFac_ItemList_Destroy(void),CityFac_ItemCard_Destroy(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),psz_delete(void *);
#endif /* OV_SELF_02129350 */
#ifdef OV_SELF_02129390
extern unsigned char g_CityFacB_StorageMesetaPanelVtbl[];
extern unsigned char g_CityFacB_StorageMesetaPanelPtr[];
typedef struct Object Object;
typedef struct Table{void *unused;Object *(*destroy)(Object *);} Table;
struct Object{Table *table;};
extern void CityFac_UiInput_SetBlocked(int),CityFacB_StorageItemPanel_ClosePrompt(void *),CityFacB_StorageMesetaPanel_ClosePrompt(void *);
extern void CityFac_ItemList_Destroy(void),CityFac_ItemCard_Destroy(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),psz_delete(void *);
#endif /* OV_SELF_02129390 */
#ifdef OV_SELF_021295B8
extern void *CityFacB_ResBlock_LookupMsg(void *,int);
extern void CityFacB_TextMgr_DrawMainControlStr(void *,int,int,int);
#endif /* OV_SELF_021295B8 */
#ifdef OV_SELF_021295E8
extern void * g_CityFacB_RootTaskPtr;
typedef struct Adapter Adapter;
typedef struct Table{void *unused[3];void *(*text)(Adapter *,int);} Table;
struct Adapter{Table *table;};
extern void CityFacB_StorageMesetaPanel_ClosePrompt(void *),CityFac_Prompt_SetMessage(void *,void *);
extern void *HeapSys_AllocSmall(unsigned),*CityFac_SavePrompt_Ctor(void *,void *,int,unsigned short,unsigned short,void *);
extern int CityFac_GfxBank_GetHandle(int),CityFac_Prompt_AddOption(void *,unsigned);
#endif /* OV_SELF_021295E8 */
#ifdef OV_SELF_021296F0
typedef struct Object Object;
typedef struct VTable {void *reserved;Object *(*destroy)(Object *);} VTable;
struct Object {VTable *vtable;};
#endif /* OV_SELF_021296F0 */
#ifdef OV_SELF_02129708
extern int g_CityFacB_MesetaPromptPtr;
extern unsigned int CityFacB_StorageMesetaPanel_NeedsSave(void *);
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotWrite(void *), SaveMgr_StartSlotRead(void *), Gp3_SaveMgrIsBusy(void *);
extern void CityFacB_StorageMesetaPanel_OpenSavePrompt(void *, int);
extern int CityFac_Prompt_PollInput(void *);
#endif /* OV_SELF_02129708 */
#ifdef OV_SELF_021297E8
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotWrite(void *),SaveMgr_StartSlotRead(void *),Gp3_SaveMgrIsBusy(void *);
extern void CityFacB_StorageMesetaPanel_OpenSavePrompt(void *,int);
#endif /* OV_SELF_021297E8 */
#ifdef OV_SELF_021298C0
struct S { int pad[19]; int status[4]; };
extern struct S *g_CityFacB_TradeLobbyPtr;
extern char g_Arm9_NetSessionCtx[];
extern int G8NetMode_GetLocalSlot(const void *);
#endif /* OV_SELF_021298C0 */
#ifdef OV_SELF_021298F4
extern void * g_CityFacB_TradeLobbyPtr;
extern void CityFacB_TradeLobby_SetClosing(void *);
#endif /* OV_SELF_021298F4 */
#ifdef OV_SELF_02129908
extern struct { void * f[256]; } g_CityFacB_TradeLobbyPtr;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacB_TradeLobby_Ctor(void *,unsigned int);
#endif /* OV_SELF_02129908 */
#ifdef OV_SELF_02129930
extern unsigned char g_CityFacB_TradeLobbyVtbl[];
extern unsigned char g_CityFacB_TradeLobbyGfxRec[];
extern void *CityFac_Task_Ctor(void *,void *,int);
extern void FbMem_ZeroBytes(void *,unsigned),CityFac_GfxBank_RegisterTable(void *,int);
#endif /* OV_SELF_02129930 */
#ifdef OV_SELF_0212998C
extern void *g_CityFacB_TradeLobbyPtr;
extern void *CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212998C */
#ifdef OV_SELF_021299AC
extern void *g_CityFacB_TradeLobbyPtr;
extern void *CityFac_Task_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_021299AC */
#ifdef OV_SELF_021299D0
extern void CityFac_ItemCard_Create(void *,int),CityFac_Task_MarkDone(void *),CityFacB_TradeMgr_SendPresence(void);
extern int CityFac_UiInput_IsBlocked(void),G9PartySlot_GetState(int),Pad_IsHeld(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_021299D0 */
#ifdef OV_SELF_02129ACC
typedef struct { short glyph, a, b, pad; int x, y; } Draw;
enum { E0 = 0, E1 = 1 };
extern char g_Arm9_NetSessionCtx[];
extern void CityFacB_TextMgr_ClearMain(void), CityFacB_TextMgr_DrawMainControlStr(const char *, int, int, int), CityFacB_TextMgr_DrawMainDispatchStr(const void *, int, int, int), SubHudSprite_Submit(void *, int);
extern int CityFacB_TradeMgr_IsTextReady(void), CityFacB_TradeLobby_MeasureAsciiWidth(const void *), G8NetMode_GetLocalSlot(void *), CityFac_GfxBank_GetHandle(int);
extern const char *CityFacB_TradeMgr_LookupMsg(unsigned);
extern const unsigned char *CityFacB_TradeNet_GetPartyMemberName(int);
#pragma thumb off
extern void *crt_memcpy(void *, const void *, unsigned);
#pragma thumb on
#endif /* OV_SELF_02129ACC */
#ifdef OV_SELF_02129C98
extern void CityFacB_TradeMgr_StartInvite(int), CityFacB_TradeLobby_SetClosing(void *);
#endif /* OV_SELF_02129C98 */
#ifdef OV_SELF_02129CD8
extern void CityFacB_TradeMgr_ExitLobby(void);
extern void CityFacB_TradeLobby_SetClosing(void *);
#endif /* OV_SELF_02129CD8 */
#ifdef OV_SELF_02129D10
extern int ItemSlot_IsValid(int);
#endif /* OV_SELF_02129D10 */
#ifdef OV_SELF_02129D34
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129D34 */
#ifdef OV_SELF_02129D60
extern void NetPacket_InitHeader(void *);
extern void NetPacket_SetMeta(void *,int,int,int);
#endif /* OV_SELF_02129D60 */
#ifdef OV_SELF_02129D84
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129D84 */
#ifdef OV_SELF_02129DB0
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129DB0 */
#ifdef OV_SELF_02129DDC
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129DDC */
#ifdef OV_SELF_02129E08
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129E08 */
#ifdef OV_SELF_02129E34
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { int x, y, z; } Triple;
typedef struct { unsigned char b[4]; } Four;
typedef struct {
    unsigned char header[4];
    volatile signed char sender, subject;
    volatile short index;
    Four bytes;
    Triple triple;
} Message;
extern void NetPacket_InitHeader(void *);
extern void NetPacket_SetMeta(void *, int, int, int);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(void *);
#endif /* OV_SELF_02129E34 */
#ifdef OV_SELF_02129EA4
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129EA4 */
#ifdef OV_SELF_02129ED4
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129ED4 */
#ifdef OV_SELF_02129F04
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129F04 */
#ifdef OV_SELF_02129F34
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129F34 */
#ifdef OV_SELF_02129F64
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129F64 */
#ifdef OV_SELF_02129F94
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned int header; short sender, subject; int opcode; } Message;
extern Message *CityFacB_TradeNet_InitControlPacket(Message *);
extern int G8NetMode_GetLocalSlot(void *);
extern unsigned int NetSession_SendPacket(Message *);
#endif /* OV_SELF_02129F94 */
#ifdef OV_SELF_02129FC4
extern char *EquipBag_GetInstance(void);
#endif /* OV_SELF_02129FC4 */
#ifdef OV_SELF_02129FD0
extern void *EquipBag_GetInstance(void);
#endif /* OV_SELF_02129FD0 */
#ifdef OV_SELF_02129FD8
extern void *EquipBag_GetInstance(void);
extern unsigned int SaveMgr_GetActiveRecord(void *);
#endif /* OV_SELF_02129FD8 */
#ifdef OV_SELF_02129FE4
typedef struct { unsigned char b[4]; } Head4;
extern int CityFacB_TradeItem_ValidateMag(const void *), CityFacB_TradeItem_ValidateWeapon(const void *), CityFacB_TradeItem_ValidateArmor(const void *), CityFacB_TradeItem_ValidateConsumable(const void *), G8Item_GetMesetaValue(const void *);
extern void *ItemDB_LookupUnitBonus(const unsigned char *);
#endif /* OV_SELF_02129FE4 */
#ifdef OV_SELF_0212A0C8
typedef struct { unsigned char b[4]; } Hdr;
typedef struct { Hdr h; int a; int b; } Desc;
#endif /* OV_SELF_0212A0C8 */
#ifdef OV_SELF_0212A1A0
extern signed char *CombatItemDB_GetWeaponGrindRec(void *);
typedef struct { unsigned char b[4]; } Header;
#endif /* OV_SELF_0212A1A0 */
#ifdef OV_SELF_0212A2A4
typedef struct { unsigned char b[4]; } Key_0212a2a4;
extern signed char *CombatItemDB_GetArmorGrindRec(void *);
#endif /* OV_SELF_0212A2A4 */
#ifdef OV_SELF_0212A300
extern void *CombatItemDB_GetGeneralParam(void *);
extern int G8Item_GetMesetaValue(int *);
#endif /* OV_SELF_0212A300 */
#ifdef OV_SELF_0212A380
extern unsigned char g_Arm9_NetSessionCtx[];
extern int ItemSlot_IsValid(int);
extern int G8NetMode_IsMultiplayer(void *);
extern void *G9PartySlot_GetState(int);
#endif /* OV_SELF_0212A380 */
#ifdef OV_SELF_0212A43C
extern void * g_Arm9_TradeActiveFlag;
extern void *psz_new(unsigned int);
#endif /* OV_SELF_0212A43C */
#ifdef OV_SELF_0212A458
extern void * g_Arm9_TradeActiveFlag;
extern void psz_delete(void *);
#endif /* OV_SELF_0212A458 */
#ifdef OV_SELF_0212A474
extern struct { void * f[256]; } g_CityFacB_TradeMgrPtr;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacB_TradeMgr_Ctor(void *,void *);
#endif /* OV_SELF_0212A474 */
#ifdef OV_SELF_0212A4A8
extern void FbMem_ZeroBytes(void *,unsigned int);
#endif /* OV_SELF_0212A4A8 */
#ifdef OV_SELF_0212A4D4
extern void psz_delete_buf(void *);
#endif /* OV_SELF_0212A4D4 */
#ifdef OV_SELF_0212A4EC
extern const unsigned g_CityFacB_TradeMgrVtbl[];
extern Pair g_Arm9_NullMemberPtr;
extern const Pair g_CityFacB_TradeStateHandlers[];
extern const char g_CityFacB_TradeMsgBankPath[];
extern void *CityFac_Task_Ctor(void *, void *, unsigned), *TextTable_Ctor(void *, const void *), *CityFacB_TradeOfferTable_Ctor(void *), *CityFacB_TradeBackup_Ctor(void *), *CityFacB_TradeOverlayFlag_Ensure(void);
extern void CityFacB_TradeCursor_Reset(void *), CityFac_UiInput_SetBlocked(int), CityFacB_TextMgr_Create(unsigned), CityFac_GfxBank_Create(unsigned), QuestBanner_CreateGlobal(void), CityFacB_TradeLobby_Create(unsigned);
extern void *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *), *psz_new_array(unsigned), *ItemBag_GetSlot(void *, int);
#pragma thumb off
extern void *crt_memcpy(void *, const void *, unsigned);
#pragma thumb on
extern int EquipBag_FindWeaponSlot(void *), EquipBag_FindArmorSlot(void *), EquipBag_FindMagSlot(void *), EquipBag_FindEquippedUnit(void *, unsigned);
#endif /* OV_SELF_0212A4EC */
#ifdef OV_SELF_0212A694
extern unsigned char g_CityFacB_TradeMgrVtbl[];
extern void * g_CityFacB_TradeMgrPtr;
extern void QuestBanner_DestroyGlobal(void),CityFacB_TradeOverlayFlag_Free(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),CityFacB_BgMgr_Destroy(void),CityFac_UiInput_SetBlocked(int);
extern void *CityFacB_TradeBackup_FreeBuf(void *),*TextTable_Dtor(void *),*CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212A694 */
#ifdef OV_SELF_0212A6E8
extern unsigned char g_CityFacB_TradeMgrVtbl[];
extern char g_CityFacB_TradeMgrPtr[];
extern void psz_free_secondary(void *);
extern void QuestBanner_DestroyGlobal(void),CityFacB_TradeOverlayFlag_Free(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),CityFacB_BgMgr_Destroy(void),CityFac_UiInput_SetBlocked(int);
extern void *CityFacB_TradeBackup_FreeBuf(void *),*TextTable_Dtor(void *),*CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212A6E8 */
#ifdef OV_SELF_0212A740
extern int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeMgr_EnterNegotiate(void *);
extern void CityFacB_TradeMgr_ShowPartnerDialog(void *,int,int,int,int,void (*)(void),void (*)(void));
extern void CityFacB_TradeNet_SendInvite(int);
#endif /* OV_SELF_0212A740 */
#ifdef OV_SELF_0212A788
extern unsigned int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeNet_SendPresencePing(void);
#endif /* OV_SELF_0212A788 */
#ifdef OV_SELF_0212A7A4
extern int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeMgr_ClearHandlers(void *);
extern int CityFac_Task_RequestClose(void *,int);
extern void CityFacB_TradeNet_SendLobbyLeave(void);
#endif /* OV_SELF_0212A7A4 */
#ifdef OV_SELF_0212A7D8
extern unsigned int * g_CityFacB_TradeMgrPtr;
#endif /* OV_SELF_0212A7D8 */
#ifdef OV_SELF_0212A7F8
extern char * g_CityFacB_TradeMgrPtr;
extern void *TextTable_LookupEntry(void *,unsigned int,unsigned int);
#endif /* OV_SELF_0212A7F8 */
#ifdef OV_SELF_0212A818
extern void CityFac_Task_UpdateState(void *),CityFacB_TradeMgr_InvokeMainHandler(void *);
#endif /* OV_SELF_0212A818 */
#ifdef OV_SELF_0212A850
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotRead(void *);
extern int Gp3_SaveMgrIsBusy(void *);
extern void CityFacB_TradeMgr_InvokePostSave(void *);
#endif /* OV_SELF_0212A850 */
#ifdef OV_SELF_0212A884
extern void CityFacB_TradeMgr_EnterNegotiate(void *);
extern void CityFacB_TradeMgr_ShowPartnerDialog(void *,int,int,int,int,void (*)(void),void (*)(void));
extern void CityFacB_TradeNet_SendLobbyEnter(void);
extern void CityFacB_TradeLobby_RequestClose(void);
#endif /* OV_SELF_0212A884 */
#ifdef OV_SELF_0212A8D0
extern int CityFacB_TradeMgr_CheckNegotiateFlags(void *),CityFac_UiInput_IsBlocked(void),CityFacB_TradeMgr_IsPartnerConnected(void *);
extern void CityFacB_TradeMgr_ClearHandlers(void *),CityFacB_TradeMgr_CloseSession(void),CityFacB_TradeMgr_ShowDialog(void *,int,int,int,void (*)(void),int);
extern void CityFac_MesetaPrompt_Close(void);
#endif /* OV_SELF_0212A8D0 */
#ifdef OV_SELF_0212A934
typedef struct { unsigned int a, b; } Pair;
extern Pair g_Arm9_NullMemberPtr;
#endif /* OV_SELF_0212A934 */
#ifdef OV_SELF_0212A94C
enum { E0 = 0, E1 = 1 };
extern void *CityFacB_TradeMgr_ResetReadyState(void *);
extern void *CityFacB_TradeMgr_ClearHandlers(void *);
extern void CityFacB_TradeNet_SendSyncComplete(void *);
extern void CityFacB_TradeNet_SendTimeout(void *);
extern void CityFacB_TradeNet_SendCancel(void *);
extern void CityFacB_TradeMgr_EnterNegotiate(void *);
extern void CityFacB_TradeMgr_CloseSession(void);
extern int CityFac_ItemList_IsOpen(void);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
#endif /* OV_SELF_0212A94C */
#ifdef OV_SELF_0212AAF0
extern int CityFacB_TradeMgr_CheckFinalizeFlags(void *),CityFac_UiInput_IsBlocked(void),CityFacB_TradeMgr_IsPartnerConnected(void *);
extern void CityFacB_TradeMgr_ClearHandlers(void *),CityFacB_TradeMgr_CloseSession(void),CityFacB_TradeMgr_ShowDialog(void *,int,int,int,void (*)(void),int);
#endif /* OV_SELF_0212AAF0 */
#ifdef OV_SELF_0212AB50
extern void *CityFacB_TradeMgr_ClearHandlers(void *);
extern int CityFacB_TradeMgr_ApplyPartnerOffer(void *);
extern void CityFacB_TradeMgr_RollbackAndSaveA(void);
extern void CityFacB_TradeMgr_ApplyAndSaveTrade(void);
extern void CityFacB_TradeMgr_RollbackAndSaveB(void);
extern void CityFacB_TradeNet_SendCancel(void *);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
#endif /* OV_SELF_0212AB50 */
#ifdef OV_SELF_0212AD18
typedef struct { int a, b; } Pair;
extern unsigned char g_CityFacB_TradeStateHandlers[];
extern Pair g_Arm9_NullMemberPtr;
extern void CityFacB_TradeMgr_ClearHandlers(void *);
#endif /* OV_SELF_0212AD18 */
#ifdef OV_SELF_0212AD54
extern void CityFacB_TradeMgr_CloseSession(void);
extern void CityFacB_TradeMgr_ShowDialog(void *,int,int,int,unsigned int,int);
extern void CityFacB_TradeMgr_ClearHandlers(void *);
#endif /* OV_SELF_0212AD54 */
#ifdef OV_SELF_0212AD7C
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
extern void CityFacB_TradeMgr_EnterFinalize(void);
extern void CityFacB_TradeMgr_ClearHandlers(void *);
extern void CityFacB_TradeNet_SendAccept(void *);
#endif /* OV_SELF_0212AD7C */
#ifdef OV_SELF_0212ADBC
extern void CityFacB_TradeMgr_ShowDialog(void *,int,int,int,int,int);
extern void CityFacB_TradeMgr_EnterNegotiate(void *);
#endif /* OV_SELF_0212ADBC */
#ifdef OV_SELF_0212ADDC
extern void CityFacB_TradeMgr_ShowDialog(void *,int,int,int,void (*)(void),void (*)(void));
extern void CityFacB_TradeMgr_ShowRollbackNotice(void);
extern void CityFacB_TradeMgr_ClearHandlers(void *);
extern void CityFacB_TradeNet_SendAccept(void *);
#endif /* OV_SELF_0212ADDC */
#ifdef OV_SELF_0212AE08
typedef struct { int a, b; } Pair;
extern int *g_CityFacB_TradeMgrPtr;
extern const Pair g_CityFacB_TradeStateHandlers[];
extern int CityFacB_TradeMgr_RemoveLocalOffer(void *), CityFacB_TradeMgr_ApplyPartnerOffer(void *), CityFacB_TradeMgr_CanAcceptPartnerOffer(void *), SaveMgr_StartSlotRead(void *);
extern void *EquipBag_GetInstance(void);
extern void CityFacB_TradeMgr_RecordTradedMags(void *), CityFacB_TradeMgr_ClearHandlers(void *), CityFacB_TradeNet_SendReady(void *), CityFacB_TradeMgr_RollbackAndSaveB(void);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_0212AE08 */
#ifdef OV_SELF_0212AF34
extern int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeMgr_ClearHandlers(void *);
extern int CityFac_Task_RequestClose(void *,int);
extern void CityFacB_TradeNet_SendCancel(void *);
#endif /* OV_SELF_0212AF34 */
#ifdef OV_SELF_0212AF9C
extern int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeMgr_ShowDialog(void *,int,int,int,void (*)(void),void (*)(void));
extern void CityFacB_TradeNet_SendCommitAck(void *);
#endif /* OV_SELF_0212AF9C */
#ifdef OV_SELF_0212B000
typedef struct { int a, b; } Pair;
extern int *g_CityFacB_TradeMgrPtr;
extern unsigned char g_CityFacB_TradeStateHandlers[];
extern Pair g_Arm9_NullMemberPtr;
extern void CityFacB_TradeMgr_ClearHandlers(void *);
extern void CityFac_Trade_CancelCommitCb(void);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
#endif /* OV_SELF_0212B000 */
#ifdef OV_SELF_0212B050
extern void * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeMgr_CloseSession(void);
extern void CityFacB_TradeMgr_ShowDialog(void *,int,int,int,unsigned int,unsigned int);
extern void CityFacB_TradeMgr_ClearHandlers(void *);
#endif /* OV_SELF_0212B050 */
#ifdef OV_SELF_0212B084
typedef struct { int a, b; } Pair;
extern int *g_CityFacB_TradeMgrPtr;
extern const Pair g_CityFacB_TradeStateHandlers[];
extern void CityFacB_TradeMgr_RestoreBackupInv(void *);
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotRead(void *);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void *, int);
#endif /* OV_SELF_0212B084 */
#ifdef OV_SELF_0212B0D4
typedef struct { int a, b; } Pair;
extern int *g_CityFacB_TradeMgrPtr;
extern const Pair g_CityFacB_TradeStateHandlers[];
extern void CityFacB_TradeMgr_RestoreBackupInv(void *);
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotRead(void *);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void *, int);
#endif /* OV_SELF_0212B0D4 */
#ifdef OV_SELF_0212B124
typedef struct { int a, b; } Pair;
extern int *g_CityFacB_TradeMgrPtr;
extern Pair g_CityFacB_TradeStateHandlers[5];
extern void CityFacB_TradeMgr_RecordTradedMags(void *);
extern void *EquipBag_GetInstance(void);
extern int SaveMgr_StartSlotRead(void *);
extern void CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
#endif /* OV_SELF_0212B124 */
#ifdef OV_SELF_0212B174
extern unsigned int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeMgr_ClearHandlers(void *);
extern void CityFac_Task_RequestClose(void *,int);
#endif /* OV_SELF_0212B174 */
#ifdef OV_SELF_0212B19C
extern void * g_CityFacB_ItemListViewPtr;
extern void CityFacB_ConfirmDlg_CloseById(int,void *);
extern void *TextTable_LookupEntry(void *,unsigned int,unsigned int);
extern int CityFacB_ConfirmDlg_Create(void *,const void *);
extern void *FbMem_ZeroBytes(void *,int);
#endif /* OV_SELF_0212B19C */
#ifdef OV_SELF_0212B1F4
extern void CityFacB_ConfirmDlg_CloseById(int,void *);
extern void *TextTable_LookupEntry(void *,unsigned int,unsigned int);
extern int CityFacB_ConfirmDlg_Create(void *,const void *);
extern void *CityFacB_TradeNet_GetPartyMemberName(int);
#endif /* OV_SELF_0212B1F4 */
#ifdef OV_SELF_0212B240
extern int * g_CityFacB_TradeMgrPtr;
extern void CityFacB_TradeLobby_MarkPartnerGone(int);
#endif /* OV_SELF_0212B240 */
#ifdef OV_SELF_0212B270
extern unsigned char g_Arm9_NetSessionCtx[];
extern struct { int * field_0; } g_CityFacB_TradeMgrPtr;
extern int CityFacB_TradePacket_HasValidSlots(const void *);
extern int G8NetMode_GetLocalSlot(void *);
extern void CityFacB_TradeNet_SendBusyReject(int);
#endif /* OV_SELF_0212B270 */
#ifdef OV_SELF_0212B2D8
extern int * g_CityFacB_TradeMgrPtr;
extern int CityFacB_TradeMgr_MatchesPartner(void *,int,int);
#endif /* OV_SELF_0212B2D8 */
#ifdef OV_SELF_0212B48C
extern void *G9PartySlot_GetState(int);
extern int NetSession_IsPartySlotActive(int);
#endif /* OV_SELF_0212B48C */
#ifdef OV_SELF_0212B4C0
extern unsigned char g_Arm9_NetSessionCtx[];
extern int G8NetMode_GetLocalSlot(void *);
#endif /* OV_SELF_0212B4C0 */
#ifdef OV_SELF_0212B4F4
extern char *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *);
extern void G8SlotTable_Prepare(void *), G8ActionMgr_Commit(void *), EquipBag_UnequipMag(void *), EquipBag_UnequipUnitSlot(void *, unsigned char);
extern int ItemBag_CountOccupied(void *);
extern void Inventory_SetSlotCountV3(void *, int, int);
extern void *ItemBag_GetSlot(void *, int);
extern void crt_memcpy(void *, const void *, unsigned int);
extern void SlotTable_ActivateEntry(void *, int), G8ActionMgr_RecordPrimary(void *, int), EquipBag_EquipMag(void *, int), G8ActionMgr_RecordEquip(void *, int, unsigned char);
#endif /* OV_SELF_0212B4F4 */
#ifdef OV_SELF_0212B5E0
extern int Pad_IsHeld(int);
extern void CityFacB_TradeCursor_MoveRight(void *),CityFacB_TradeCursor_MoveLeft(void *),CityFacB_TradeCursor_MoveDown(void *),CityFacB_TradeCursor_MoveUp(void *);
#endif /* OV_SELF_0212B5E0 */
#ifdef OV_SELF_0212B648
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212B648 */
#ifdef OV_SELF_0212B684
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212B684 */
#ifdef OV_SELF_0212B6BC
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212B6BC */
#ifdef OV_SELF_0212B6EC
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212B6EC */
#ifdef OV_SELF_0212B71C
typedef struct { short glyph, a, b, pad; int x, y; } Draw;
typedef struct { unsigned char b[4]; } ItemHead;
typedef struct { unsigned int w[3]; } ItemTail;
typedef struct { ItemHead h; ItemTail t; } Item;
typedef struct { Item item; int extra; } SlotItem;
typedef struct { int x, y; } Point;
extern void *g_CityFacB_TradeLobbyPtr;
extern unsigned char g_Arm9_NetSessionCtx[];
extern int g_CityFacB_TradeNameDrawCoords[], g_CityFacB_TradeGridColX[], g_CityFacB_TradeGridRowY[], g_CityFacB_TradeIconColX[], g_CityFacB_TradeIconRowY[];
extern const volatile int g_CityFacB_TradeMesetaCoords[];
extern void vec16_zero(void *), G10_IconApplyDefaults(void *), SubHudSprite_Submit(void *, int);
extern void CityFacB_TextMgr_DrawMainDispatchStr(const void *, int, int, int);
extern void CityFac_ItemCard_SetItem(void *), CityFac_ItemCard_DrawSummary(void *, int);
extern void *BattleItemEntry_Clear(void *), *CityFacB_TradeNet_GetPartyMemberName(int), *G8TextHud_GetInstance(void);
extern int CityFac_GfxBank_GetHandle(int), CityFac_ItemList_IsOpen(void), CityFacB_ConfirmDlg_IsOpen(int, void *);
extern int G8NetMode_GetLocalSlot(void *), EquipItem_IsEmpty(const void *), G8Item_GetMesetaValue(const void *), CityFac_ItemIcon_GetGlyph(const void *);
extern void HudNumber_DrawCounter(void *, const void *, unsigned, int, int, int, int, int, int);
#endif /* OV_SELF_0212B71C */
#ifdef OV_SELF_0212B9DC
typedef struct { int w[7]; } Config7;
typedef struct { int w[6]; } Config6;
enum { E0 = 0, E1 = 1 };
extern const Config7 g_CityFacB_TradeMesetaPromptCfg, g_CityFacB_TradeOfferListCfg;
extern const Config6 g_CityFacB_TradeItemEntryDefaults;
extern int *g_CityFacB_MesetaPromptPtr;
extern int CityFacB_TradeMgr_GetLocalOfferSlot(void *), EquipItem_IsEmpty(void *), ItemSlot_HasQuantity(void *), G8Item_GetMesetaValue(void *), CityFacB_TradeOfferTable_FindByBagIdx(void *, int), CityFac_ItemList_AddEntry(void *, const void *);
extern int *CityFacB_TradeInv_GetSaveRecord(void);
extern char *CityFacB_TradeInv_GetPlayerBag(void), *CityFacB_TradeInv_GetEquipMgr(void);
extern void *G8ActionMgr_LookupEntry(void *, int), *CityFacB_TradeMgr_ResetReadyState(void *);
extern void CityFac_MesetaPrompt_Create(void *, const void *), BattleItemEntry_Clear(void *), CityFacB_TradeNet_SendOfferSlot(void *, int), CityFacB_TextMgr_ClearMain(void), CityFac_ItemList_Create(void *, const void *, unsigned, unsigned, unsigned), StageAudio_PlayCue(int, int, int, int, int);
extern void CityFacB_TradeMgr_CommitOfferClick(void), CityFac_Trade_CommitCb(void), CityFacB_TradeMgr_CancelAndClose(void), CityFacB_TradeMgr_ShowDialog(void *, int, int, int, void (*)(void), void (*)(void));
#endif /* OV_SELF_0212B9DC */
#ifdef OV_SELF_0212BBC0
extern unsigned char g_CityFacB_TradeBgAsset[];
extern void CityFacB_BgMgr_Create(void),CityFac_GfxBank_LoadGroup(int),CityFacB_BgMgr_LoadMainBg3(const void *),CityFac_Task_StartFade(void *,int),CityFac_Task_MarkDone(void *);
#endif /* OV_SELF_0212BBC0 */
#ifdef OV_SELF_0212BC08
extern unsigned char g_CityFacB_TradeBgAsset[];
extern void CityFacB_BgMgr_LoadMainBg3(const void *);
extern void CityFac_Task_StartFade(void *,int);
#endif /* OV_SELF_0212BC08 */
#ifdef OV_SELF_0212BC4C
extern char * g_CityFacB_TradeMgrPtr;
extern int CityFacB_TradeMgr_GetLocalOfferSlot(void *),CityFacB_TradeOfferTable_SetLocalSlot(void *,int,int,void *);
extern void CityFacB_TradeMgr_ResetReadyState(void *),CityFacB_TradeNet_SendOfferSlot(void *,int),CityFac_ItemList_Destroy(void);
#endif /* OV_SELF_0212BC4C */
#ifdef OV_SELF_0212BD4C
extern int CityFacB_TradeOfferTable_SimulateFit(void *);
#endif /* OV_SELF_0212BD4C */
#ifdef OV_SELF_0212BD5C
extern int CityFac_TradeOffer_ApplyRemote(void *);
#endif /* OV_SELF_0212BD5C */
#ifdef OV_SELF_0212BD6C
extern int CityFac_TradeOffer_RemoveLocal(void *);
#endif /* OV_SELF_0212BD6C */
#ifdef OV_SELF_0212BD78
extern int EquipItem_IsEmpty(void *),CombatItem_HasCategory(void *,int);
extern void PlayRecord_SetVisitedFlag(void),SaveStats_SyncInventoryRecs(void);
#endif /* OV_SELF_0212BD78 */
#ifdef OV_SELF_0212BDC0
extern void BattleItemEntry_Clear(void *);
extern void G10_ItemSetStackCount(void *,int);
#endif /* OV_SELF_0212BDC0 */
#ifdef OV_SELF_0212BE18
struct Entry {
    unsigned int f[4];
    unsigned int key;
};
#endif /* OV_SELF_0212BE18 */
#ifdef OV_SELF_0212BE3C
extern unsigned int G8Item_GetMesetaValue(void *);
#endif /* OV_SELF_0212BE3C */
#ifdef OV_SELF_0212BE58
extern void *CityFacB_TradeInv_GetPlayerBag(void);
extern void *G8ActionMgr_LookupEntry(void *, int);
extern void *CityFacB_TradeOfferTable_GetSlot(void *, int);
extern int EquipItem_IsEmpty(void *);
extern int G8Item_GetMesetaValue(void *);
extern int ItemSlot_HasQuantity(void *);
extern int CityFacB_TradeOfferTable_FindByBagIdx(void *, int);
#endif /* OV_SELF_0212BE58 */
#ifdef OV_SELF_0212BECC
struct Hdr { unsigned char b[4]; };
struct Vec { int a, b, c; };
struct Entry {
    struct Hdr h;
    struct Vec v;
    int index;
};
extern int CityFacB_TradeOfferTable_ValidateSlot(void *, int, int, void *);
#endif /* OV_SELF_0212BECC */
#ifdef OV_SELF_0212BF0C
extern int EquipItem_IsEmpty(void *);
extern int ItemSlot_HasQuantity(void *);
extern void BattleItemEntry_Clear(void *);
extern void G10_ItemSetStackCount(void *, int);
#endif /* OV_SELF_0212BF0C */
#ifdef OV_SELF_0212BF68
enum { E0 = 0, E1 = 1 };
typedef struct { unsigned char b[4]; } Id;
typedef struct { unsigned a, b, c; } Data;
typedef struct { Id id; Data data; } Item;
typedef struct { Id id; Data data; unsigned other; } Slot;
extern int CityFacB_TradeItem_IsTradeable(const Item *);
extern int CombatItem_HasCategory(const Id *, unsigned char);
#endif /* OV_SELF_0212BF68 */
#ifdef OV_SELF_0212C0FC
extern Inventory *CityFacB_TradeInv_GetPlayerBag(void);
extern Inventory *SaveListView_Init3(void *, void *, short, short);
extern unsigned char *CityFacB_TradeInv_GetSaveRecord(void);
extern void *psz_new_array(unsigned);
extern void *psz_new(unsigned);
extern void *G8ActionMgr_LookupEntry(Inventory *, int);
extern void ItemBag_ClearAllSlots(Inventory *);
extern void psz_delete_buf(void *);
extern int EquipItem_IsEmpty(void *);
extern int CityFacB_TradeItem_IsTradeable(void *);
extern int G8Inventory_AddItem(Inventory *, void *, int);
extern int G8Item_GetMesetaValue(void *);
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_0212C0FC */
#ifdef OV_SELF_0212C200
extern void *CityFac_Task_FindChildById(unsigned int,void *);
#endif /* OV_SELF_0212C200 */
#ifdef OV_SELF_0212C214
extern void *CityFac_Task_FindChildById(int,void *);
extern void CityFac_Task_MarkDone(void *);
#endif /* OV_SELF_0212C214 */
#ifdef OV_SELF_0212C224
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacB_ConfirmDlg_Ctor(void *,void *,const void *);
#endif /* OV_SELF_0212C224 */
#ifdef OV_SELF_0212C24C
#pragma thumb off
extern void *crt_memcpy(void *, const void *, unsigned int);
#pragma thumb on
#endif /* OV_SELF_0212C24C */
#ifdef OV_SELF_0212C27C
extern unsigned char g_CityFacB_ConfirmDlgVtbl[];
extern unsigned char g_CityFacB_ConfirmDlgGfxRecs[];
typedef struct {unsigned word[6];} Descriptor;
extern void *CityFac_Task_Ctor(void *,void *,int);
extern void PSZ_Str16_Init(void *),TaggedName_Copy(void *,const void *),CityFacB_ConfirmDlg_CopyString(void *,const void *),CityFac_GfxBank_RegisterTable(void *,int);
#pragma thumb off
extern void FbMem_ZeroBytes(void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_0212C27C */
#ifdef OV_SELF_0212C2E8
extern unsigned char g_CityFacB_ConfirmDlgVtbl[];
extern void CityFacB_TextMgr_FillMainRect(int,int,int,int);
extern void *CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212C2E8 */
#ifdef OV_SELF_0212C30C
extern unsigned char g_CityFacB_ConfirmDlgVtbl[];
extern void CityFacB_TextMgr_FillMainRect(unsigned int,unsigned int,unsigned int,unsigned int);
extern void *CityFac_Task_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0212C30C */
#ifdef OV_SELF_0212C334
extern int Pad_IsRepeatPressed(int);
extern void StageAudio_PlayCue(int, int, int, int, int);
typedef struct { int a, b, c, d, e, f; } Row;
extern const Row g_CityFacB_ConfirmDlgStyleTable[];
#endif /* OV_SELF_0212C334 */
#ifdef OV_SELF_0212C3A8
typedef struct { short glyph, a, b, pad; int x, y; } Draw;
typedef struct { int a, b, c, d, e, f; } Row;
extern const Row g_CityFacB_ConfirmDlgStyleTable[];
extern void CityFacB_TextMgr_FillMainRect(unsigned, unsigned, unsigned, unsigned), CityFacB_TextMgr_DrawMainDispatchStr(const void *, int, int, int), CityFacB_TextMgr_DrawMainControlStr(const char *, int, int, int), SubHudSprite_Submit(void *, int);
extern const char *CityFac_MsgTable_Lookup(int, int);
extern int CityFacB_TradeLobby_MeasureAsciiWidth(const char *), CityFac_GfxBank_GetHandle(int);
#endif /* OV_SELF_0212C3A8 */
#ifdef OV_SELF_0212C570
typedef struct { int a; int pad[5]; } Entry;
extern const Entry g_CityFacB_ConfirmDlgAcceptTable[];
extern void CityFac_Task_MarkDone(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);
typedef void (*Cb)(void);
typedef struct {
    int pad[16];
    int mode;
    int pad2[3];
    int idx;
    int pad3;
    Cb cb0;
    Cb cb1;
} Obj;
#endif /* OV_SELF_0212C570 */
#ifdef OV_SELF_0212C5C4
typedef struct {int field[6];} Record_0212c5c4;
extern const Record_0212c5c4 g_CityFacB_ConfirmDlgCancelTable[];
extern void CityFac_Task_MarkDone(void *);
#endif /* OV_SELF_0212C5C4 */
#ifdef OV_SELF_0212C608
extern void CityFacB_BgMgr_ConfigureBg3(int, int);
#endif /* OV_SELF_0212C608 */
#ifdef OV_SELF_0212C614
extern unsigned int * g_CityFacB_BgMgrPtr;
extern void CityFacB_Hw_SetMainBg3Cnt(unsigned int,unsigned int,unsigned int,unsigned int);
extern void CityFacB_BgLayer_ClearVram(void *);
extern unsigned int G10_GxMainBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(unsigned int,unsigned int,unsigned int);
#endif /* OV_SELF_0212C614 */
#ifdef OV_SELF_0212C694
extern unsigned int * g_CityFacB_BgMgrPtr;
extern void G2dBgLayer_LoadSync(void *,const void *,unsigned int,unsigned int,unsigned int);
#endif /* OV_SELF_0212C694 */
#ifdef OV_SELF_0212C6B4
extern char * g_CityFacB_BgMgrPtr;
extern void CityFacB_BgLayer_LoadSync(void *,unsigned int);
#endif /* OV_SELF_0212C6B4 */
#ifdef OV_SELF_0212C6CC
extern void G2dBgLayer_LoadSync(void *,unsigned int,int,int,int);
#endif /* OV_SELF_0212C6CC */
#ifdef OV_SELF_0212C6DC
extern struct { void * f[256]; } g_CityFacB_BgMgrPtr;
extern void *psz_new(unsigned int);
extern void *CityFacB_BgMgr_Ctor(void *);
#endif /* OV_SELF_0212C6DC */
#ifdef OV_SELF_0212C700
extern unsigned char g_CityFacB_BgMgrPtr[];
extern void *UiV6_TouchMenuBaseDtor(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_0212C700 */
#ifdef OV_SELF_0212C758
extern void *CityFacB_BgLayer_Ctor(void *,int,int,int,int);
extern void G2_SetVisiblePlaneMask(int),G8Audio_ConfigureMode(int),CityFacB_Hw_SetMainBg1Cnt(int,int,int,int,int),CityFacB_Hw_SetMainBg3Cnt(int,int,int,int),CityFacB_Hw_SetSubBg3Cnt(int,int,int,int);
#endif /* OV_SELF_0212C758 */
#ifdef OV_SELF_0212C7B4
extern int CityFacB_BgLayer_IsReady(void *);
#pragma thumb off
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
extern void AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#pragma thumb on
#endif /* OV_SELF_0212C7B4 */
#ifdef OV_SELF_0212C7E8
extern int BgLayerData_IsReady(unsigned *);
#endif /* OV_SELF_0212C7E8 */
#ifdef OV_SELF_0212C7FC
extern void *G2dBgLayer_Ctor(void *);
extern void BgLayer_ZeroHeader(void *);
#endif /* OV_SELF_0212C7FC */
#ifdef OV_SELF_0212C824
extern struct { void * f[256]; } g_CityFacB_TextMgrPtr;
extern void *psz_new(unsigned int);
extern void *CityFacB_TextMgr_Ctor(void *,unsigned int);
#endif /* OV_SELF_0212C824 */
#ifdef OV_SELF_0212C84C
extern struct { void * f[256]; } g_CityFacB_TextMgrPtr;
extern void *CityFacB_TextMgr_Dtor(void *);
extern void psz_delete(void *);
#endif /* OV_SELF_0212C84C */
#ifdef OV_SELF_0212C870
extern T g_CityFacB_MainTextCanvasDesc;
extern void *PaletteFade_Ctor(void *);
extern void TextCanvas_InitFromDesc(void *, void *);
extern void TextBoxCanvas_ClearSurface(void *, int);
#endif /* OV_SELF_0212C870 */
#ifdef OV_SELF_0212C8BC
extern void TextBoxCanvas_ClearSurface(void *,int);
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G10_GxMainBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(int,void *,unsigned int);
extern void PaletteFade_NullCallback(void *);
#endif /* OV_SELF_0212C8BC */
#ifdef OV_SELF_0212C8F8
extern char * g_CityFacB_TextMgrPtr;
extern void TextLayer_DrawControlStr(void *,const char *,int,int,int);
#endif /* OV_SELF_0212C8F8 */
#ifdef OV_SELF_0212C920
extern char * g_CityFacB_TextMgrPtr;
extern void TextLayer_DispatchStr(void *,const void *,int,int,int);
#endif /* OV_SELF_0212C920 */
#ifdef OV_SELF_0212C94C
extern char * g_CityFacB_TextMgrPtr;
extern void TextLayer_DrawWideStr(void *,const void *,int,int,int);
#endif /* OV_SELF_0212C94C */
#ifdef OV_SELF_0212C978
extern char * g_CityFacB_TextMgrPtr;
extern void TextBoxCanvas_FillSurfaceRect(void *,unsigned int,unsigned int,unsigned int,unsigned int);
#endif /* OV_SELF_0212C978 */
#ifdef OV_SELF_0212C9A0
extern char * g_CityFacB_TextMgrPtr;
extern void TextBoxCanvas_ClearSurface(void *,int);
#endif /* OV_SELF_0212C9A0 */
#ifdef OV_SELF_0212C9B8
extern char * g_CityFacB_TextMgrPtr;
extern unsigned char g_CityFacB_SubTextCanvasDesc[];
enum { E0 = 0, E1 = 1 };
typedef struct {int v[8];} T;
extern void TextCanvas_InitFromDesc(void *,void *);
extern void TextBoxCanvas_ClearSurface(void *,int);
#endif /* OV_SELF_0212C9B8 */
#ifdef OV_SELF_0212CA04
extern char * g_CityFacB_TextMgrPtr;
extern void TextBoxCanvas_ClearSurface(void *,unsigned int);
extern void *G10_GxSubBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(unsigned int,void *,unsigned int);
#endif /* OV_SELF_0212CA04 */
#ifdef OV_SELF_0212CA2C
extern char * g_CityFacB_TextMgrPtr;
extern void TextLayer_DrawControlStr(void *,const char *,int,int,int);
#endif /* OV_SELF_0212CA2C */
#ifdef OV_SELF_0212CA54
extern char * g_CityFacB_TextMgrPtr;
extern void TextBoxCanvas_ClearSurface(void *,int);
#endif /* OV_SELF_0212CA54 */
#ifdef OV_SELF_0212CA6C
extern struct { void * f[256]; } g_CityFacB_CatalogMgrPtr;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacB_CatalogMgr_Ctor(void *,unsigned int);
#endif /* OV_SELF_0212CA6C */
#ifdef OV_SELF_0212CA94
extern void FbMem_ZeroBytes(void *,unsigned int);
#endif /* OV_SELF_0212CA94 */
#ifdef OV_SELF_0212CAD4
extern unsigned char g_CityFacB_CatalogMgrVtbl[];
extern unsigned char g_CityFacB_CatalogMsgBankPath[];
extern void *TaskNode_Ctor(void *,void *);
extern void CityFacB_CatalogProgress_Reset(void *),TextTable_Ctor(void *,void *),CityFacB_CatalogHw_SetTexPlttBank(void),CityFacB_TextMgr_Create(int),CityFac_GfxBank_Create(int),QuestBanner_CreateGlobal(void);
#endif /* OV_SELF_0212CAD4 */
#ifdef OV_SELF_0212CB1C
extern void *g_CityFacB_CatalogMgrVtbl[];
extern void *g_CityFacB_CatalogMgrPtr;
extern void TaskList_DestroyAll(void *);
extern char *PlayRecord_GetActive(void);
extern void QuestBanner_DestroyGlobal(void);
extern void CityFac_GfxBank_Destroy(void);
extern void CityFacB_TextMgr_Destroy(void);
extern void CityFacB_BgMgr_Destroy(void);
extern void CityFacB_CatalogHw_ResetLayer05(void);
extern void *TextTable_Dtor(void *);
extern void *TaskMgrBase_Dtor(void *);
#endif /* OV_SELF_0212CB1C */
#ifdef OV_SELF_0212CB74
extern void *g_CityFacB_CatalogMgrVtbl[];
extern void *g_CityFacB_CatalogMgrPtr;
extern void TaskList_DestroyAll(void *);
extern char *PlayRecord_GetActive(void);
extern void QuestBanner_DestroyGlobal(void);
extern void CityFac_GfxBank_Destroy(void);
extern void CityFacB_TextMgr_Destroy(void);
extern void CityFacB_BgMgr_Destroy(void);
extern void CityFacB_CatalogHw_ResetLayer05(void);
extern void *TextTable_Dtor(void *);
extern void *TaskMgrBase_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0212CB74 */
#ifdef OV_SELF_0212CBD0
extern char * g_CityFacB_CatalogMgrPtr;
#endif /* OV_SELF_0212CBD0 */
#ifdef OV_SELF_0212CBE4
extern unsigned char g_CityFacB_EnemyCatalogTable[];
#endif /* OV_SELF_0212CBE4 */
#ifdef OV_SELF_0212CBF0
extern unsigned char g_CityFacB_TitleDisplayTable[];
#endif /* OV_SELF_0212CBF0 */
#ifdef OV_SELF_0212CBFC
extern unsigned char g_CityFacB_TitleRewardTable[];
#endif /* OV_SELF_0212CBFC */
#ifdef OV_SELF_0212CC08
extern int CityFacB_CatalogMgr_ScanNewUnlocks(void *);
extern void CityFacB_CatalogHub_Create(void *, unsigned int);
extern void *CityFac_Task_FindChildById(int, void *);
extern void *g_CityFacB_CatalogHubPtr;
enum { E0 = 0, E1 = 1 };
#endif /* OV_SELF_0212CC08 */
#ifdef OV_SELF_0212CC94
extern unsigned char *PlayRecord_GetActive(void);
extern int TitleFlag_IsSet(unsigned int, void *);
extern int CityFacB_TitleCond_Evaluate(void *);
extern int CityFacB_TitleFlags_TrySetBit(unsigned int, void *);
extern unsigned char g_CityFacB_TitleCondTable[];
#endif /* OV_SELF_0212CC94 */
#ifdef OV_SELF_0212CD24
extern void *PlayRecord_GetActive(void);
extern const int g_CityFacB_TitleStatThresholdTbl[], g_CityFacB_EnemyCatalogTable[];
#endif /* OV_SELF_0212CD24 */
#ifdef OV_SELF_0212D024
extern char *EquipBag_GetInstance(void), *SaveMgr_GetActiveRecord(void *);
extern int CharStats_GetMaterialLimits(signed char *);
#endif /* OV_SELF_0212D024 */
#ifdef OV_SELF_0212D08C
typedef struct { int pad; unsigned short counts[69]; } Profile;
extern void *PlayRecord_GetActive(void);
extern void TitleLedger_TryUnlockSlot(void *,int,unsigned,int);
extern unsigned ItemCatalog_CalcCompletionPct(void *);
extern int CityFacB_Title_UnlockNextEligible(void *),CityFacB_UnlockPopup_Create(void *,const void *);
#endif /* OV_SELF_0212D08C */
#ifdef OV_SELF_0212D268
extern char * g_CityFacB_CatalogMgrPtr;
extern void *TextTable_LookupEntry(void *,unsigned int,unsigned int);
#endif /* OV_SELF_0212D268 */
#ifdef OV_SELF_0212D288
extern void * g_Arm9_TextMgrPtr;
extern void *CityFacB_CatalogMgr_LookupMsg(unsigned int,unsigned int);
extern void *G9TextMgr_GetString(void *,unsigned int);
#endif /* OV_SELF_0212D288 */
#ifdef OV_SELF_0212D2A8
extern int G9Char_ResolveClassIndex(int, int);
#endif /* OV_SELF_0212D2A8 */
#ifdef OV_SELF_0212D2E8
extern unsigned char g_Arm9_ItemCategoryCaps[];
extern int ItemCatalog_CountCategory(void *,int);
#endif /* OV_SELF_0212D2E8 */
#ifdef OV_SELF_0212D320
struct Rec { unsigned char pad[2]; unsigned char bit; unsigned char row; };
#endif /* OV_SELF_0212D320 */
#ifdef OV_SELF_0212D354
struct Table {
    unsigned char grids[16][12];
    unsigned char extra[8];
};
extern int CityFacB_Catalog_TestGridBit(const unsigned char *, const unsigned char *);
#endif /* OV_SELF_0212D354 */
#ifdef OV_SELF_0212D3B8
extern unsigned char g_Arm9_QuestIdTable[];
extern unsigned char g_Arm9_NetSessionCtx[];
extern int G8NetMode_IsMultiplayer(void *);
extern int CityFacB_QuestRecord_GetClearCount(void *,int,int);
#endif /* OV_SELF_0212D3B8 */
#ifdef OV_SELF_0212D3FC
extern int TitleFlag_IsSet(unsigned int,const unsigned char *);
#endif /* OV_SELF_0212D3FC */
#ifdef OV_SELF_0212D454
struct Entry {
    unsigned int val : 31;
    unsigned int flag : 1;
};
#endif /* OV_SELF_0212D454 */
#ifdef OV_SELF_0212D470
extern void CityFacB_CatalogUi_DrawScrollbarCore(unsigned int,unsigned int,unsigned int,unsigned int);
#endif /* OV_SELF_0212D470 */
#ifdef OV_SELF_0212D488
extern void CityFacB_CatalogUi_DrawScrollbarCore(int,int,int,void *);
#endif /* OV_SELF_0212D488 */
#ifdef OV_SELF_0212D4AC
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} Draw;
extern void vec16_zero(Draw *);
extern void G10_IconApplyDefaults(Draw *);
extern void SubHudSprite_Submit(Draw *, int);
extern int CityFac_GfxBank_GetHandle(int);
#endif /* OV_SELF_0212D4AC */
#ifdef OV_SELF_0212D51C
typedef struct {unsigned short glyph,a,b,pad;int x,y;} Draw;
extern int CityFac_GfxBank_GetHandle(int);
extern void vec16_zero(void *),G10_IconApplyDefaults(void *),SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_0212D51C */
#ifdef OV_SELF_0212D570
extern void CityFacB_CatalogUi_DrawCounterBadge(void *,int,int);
#endif /* OV_SELF_0212D570 */
#ifdef OV_SELF_0212D598
extern unsigned char g_CityFacB_PercentBadgeCoords[];
typedef struct {unsigned x,y;} Point;
typedef struct {unsigned short glyph,b,c,pad;unsigned x,y;} Draw;
extern int CityFac_GfxBank_GetHandle(int);
extern void *G8TextHud_GetInstance(void);
extern void HudNumber_DrawCounter(void *,const Point *,int,int,int,int,int,int,int);
extern void vec16_zero(Draw *),G10_IconApplyDefaults(Draw *),SubHudSprite_Submit(Draw *,int);
#endif /* OV_SELF_0212D598 */
#ifdef OV_SELF_0212D63C
typedef struct { int fld_0, y, x; } Center_0213e20c;
extern const Center_0213e20c g_CityFacB_CatalogUiState;
extern unsigned PSZ_StrNLen(char *, unsigned);
extern int PSZ_StrCopyPadControl1(char *, char *, unsigned);
extern void CityFacB_TextMgr_DrawMainControlStr(char *, int, int, int);
#endif /* OV_SELF_0212D63C */
#ifdef OV_SELF_0212D6BC
extern void CityFacB_CatalogUi_SetOverlayIndicator(int);
extern int G8NetMode_IsMultiplayer(void *);
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *, const void *, const void *, int);
extern int g_Arm9_NetSessionCtx;
extern int g_CityFacB_CatalogWifiAssetPath;
extern int g_CityFacB_CatalogUiState[];
#endif /* OV_SELF_0212D6BC */
#ifdef OV_SELF_0212D700
extern unsigned int * g_CityFacB_OverlayIndicatorPtr;
#endif /* OV_SELF_0212D700 */
#ifdef OV_SELF_0212D710
extern unsigned char g_Arm9_NetSessionCtx[];
typedef struct { unsigned short a, b, c, pad; int x, y; } Draw;
extern int G8NetMode_IsMultiplayer(void *);
extern int GameConfig_IsWifiEnabled(void *);
extern void vec16_zero(Draw *);
extern void G10_IconApplyDefaults(Draw *);
extern void SubHudSprite_Submit(Draw *, int);
#pragma thumb off
extern unsigned WM_GetAID(void);
#pragma thumb on
extern int g_CityFacB_CatalogUiState[];
#endif /* OV_SELF_0212D710 */
#ifdef OV_SELF_0212D77C
extern unsigned int g_CityFacB_CatalogWifiHandle[];
extern unsigned char g_Arm9_NetSessionCtx[];
extern void CityFacB_CatalogUi_SetOverlayIndicator(int);
extern int G8NetMode_IsMultiplayer(const void *);
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,unsigned int *);
#endif /* OV_SELF_0212D77C */
#ifdef OV_SELF_0212D7A4
extern void Gx_SetBankForTexPltt(int);
#endif /* OV_SELF_0212D7A4 */
#ifdef OV_SELF_0212D7B0
extern void Display_ResetLayer05(void *);
#endif /* OV_SELF_0212D7B0 */
#ifdef OV_SELF_0212D7B8
extern void CityFac_QuestHud_ReleaseSprites(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),CityFacB_Hw_SetMainScreenSwap(int),CityFacB_BgMgr_ConfigureBg3(int,int),CityFacB_TextMgr_Create(int),CityFac_GfxBank_Create(int),CityFacB_CatalogUi_LoadWifiIcon(int);
#pragma thumb off
extern void Display_ResetLayer00(void),Display_ResetLayer01(void),GX_SetBankForTex(int),GX_SetBankForBG(int),Gx_SetBankForOBJ(int),AT1_MI_CpuFillFast(unsigned,void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_0212D7B8 */
#ifdef OV_SELF_0212D844
extern void CityFacB_CatalogUi_UnloadWifiIcon(void),CityFac_GfxBank_Destroy(void),CityFacB_TextMgr_Destroy(void),CityFacB_Hw_SetMainScreenSwap(int),CityFacB_BgMgr_ResetDefaultBg3(void),CityFacB_TextMgr_Create(int),CityFac_GfxBank_Create(int),CityFac_QuestHud_EnsureSprites(void);
#pragma thumb off
extern void Display_ResetLayer00(void),Display_ResetLayer04(void),GX_SetBankForBG(int),Gx_SetBankForOBJ(int),AT1_MI_CpuFillFast(unsigned,void *,unsigned);
#pragma thumb on
#endif /* OV_SELF_0212D844 */
#ifdef OV_SELF_0212D8AC
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacB_UnlockPopup_Ctor(void *,void *,const void *);
#endif /* OV_SELF_0212D8AC */
#ifdef OV_SELF_0212D8D4
extern unsigned char g_CityFacB_UnlockPopupVtbl[];
extern void *CityFac_Task_Ctor(void *,void *,int),*CityFacB_UnlockPopup_CopyProgress(void *,const void *);
extern int CityFacB_UnlockPopup_AdvanceCategory(void *),CityFac_Task_RequestClose(void *,int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212D8D4 */
#ifdef OV_SELF_0212D938
typedef struct {unsigned char data[100];} Copy_overlay_12__0212d938_1_100;
typedef struct {unsigned char data[12];} Copy_overlay_12__0212d938_1_12;
typedef struct {unsigned char data[69];} Copy_overlay_12__0212d938_1_69;
typedef struct {unsigned int x,y,z;} Vec;
#endif /* OV_SELF_0212D938 */
#ifdef OV_SELF_0212D990
extern unsigned char g_CityFacB_UnlockPopupVtbl[];
extern void TaskList_DestroyAll(void *);
extern void CityFacB_TextMgr_FillMainRect(unsigned int,unsigned int,unsigned int,unsigned int);
extern void *CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212D990 */
#ifdef OV_SELF_0212D9B8
extern unsigned char g_CityFacB_UnlockPopupVtbl[];
extern void TaskList_DestroyAll(void *);
extern void CityFacB_TextMgr_FillMainRect(int,int,int,int);
extern void *CityFac_Task_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0212D9B8 */
#ifdef OV_SELF_0212D9E4
enum { E0 = 0, E1 = 1 };
extern int g_CityFacB_CatalogUiState;
extern void CityFac_GfxBank_SyncReady(void),SubHudSprite_Submit(void *,int),CityFacB_TextMgr_FillMainRect(int,int,int,int),CityFacB_TextMgr_DrawMainControlStr(const void *,int,int,int);
extern int CityFac_GfxBank_GetHandle(int),CityFacB_UnlockPopup_FormatEntry(void *,char *,int);
extern const signed char *CityFac_MsgTable_Lookup(int,int);
typedef struct {short a,b,c,pad;int x,y;} Draw;
#endif /* OV_SELF_0212D9E4 */
#ifdef OV_SELF_0212DAF8
typedef struct {
    unsigned char pad0[0x44];
    int category;
    unsigned char pad1[0x0c];
    unsigned char arr0[0x45];
    unsigned char arr1[0x0c];
    unsigned char arr2[0x67];
    int counts[3];
} Obj_12_daf8;
extern const char *CityFacB_CatalogMgr_LookupMsg(int, int);
extern const char *CityFacB_CatalogMgr_LookupGlobalOrLocal(int);
extern int TextFmt_Printf(char *, unsigned, const char *, ...);
#endif /* OV_SELF_0212DAF8 */
#ifdef OV_SELF_0212DBC0
extern int CityFacB_UnlockPopup_AdvanceCategory(void *);
extern void CityFac_Task_RequestClose(void *, int);
extern void StageAudio_PlayCue(int, int, int, int, int);
struct S_0212dbc0 {
    int pad0[16];
    int state;
    int idx;
    int timer;
    int f4c;
    int pad1[47];
    int limit[4];
};
#endif /* OV_SELF_0212DBC0 */
#ifdef OV_SELF_0212DC24
extern int g_CityFacB_CatalogUiState;
extern void CityFacB_BgMgr_Create(void),CityFacB_TextMgr_ClearMain(void),CityFac_GfxBank_LoadGroup(int),CityFac_Task_StartFade(void *,int),CityFac_GfxBank_FlushAll(void),CityFac_Task_MarkDone(void *);
#endif /* OV_SELF_0212DC24 */
#ifdef OV_SELF_0212DC68
extern struct { void * f[256]; } g_CityFacB_CatalogHubPtr;
extern void *HeapSys_AllocSmall(unsigned int);
extern void *CityFacB_CatalogHub_Ctor(void *,void *,unsigned int);
#endif /* OV_SELF_0212DC68 */
#ifdef OV_SELF_0212DC94
extern unsigned int g_CityFacB_CatalogHubVtbl[];
extern const int g_CityFacB_CatalogHubEnableDefaults[7];
extern void *CityFac_Task_Ctor(void *, void *, int);
extern int CityFac_Task_RequestClose(void *, int);
#pragma thumb off
extern void FbMem_ZeroBytes(void *, unsigned), AT1_MI_CpuFillFast(unsigned, void *, unsigned);
#pragma thumb on
#endif /* OV_SELF_0212DC94 */
#ifdef OV_SELF_0212DD00
extern unsigned char g_CityFacB_CatalogHubVtbl[];
extern char g_CityFacB_CatalogHubPtr[];
extern void TaskList_DestroyAll(void *);
extern void CityFacB_TextMgr_ClearMain(void);
extern void CityFacB_CatalogHub_ReleaseMenuGfx(void *);
extern void *CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212DD00 */
#ifdef OV_SELF_0212DD38
extern unsigned char g_CityFacB_CatalogHubVtbl[];
extern struct { int * field_0; } g_CityFacB_CatalogHubPtr;
extern void TaskList_DestroyAll(void *);
extern void CityFacB_TextMgr_ClearMain(void);
extern void CityFacB_CatalogHub_ReleaseMenuGfx(void *);
extern void *CityFac_Task_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0212DD38 */
#ifdef OV_SELF_0212DD78
extern int Pad_IsHeld(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212DD78 */
#ifdef OV_SELF_0212DDE4
enum { E0 = 0, E1 = 1 };
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} D_12;
extern int g_CityFacB_CatalogUiState;
extern int CityFac_GfxBank_GetHandle(int);
extern void SubHudSprite_Submit(void *, int);
extern void CityFacB_TextMgr_DrawMainControlStr(const char *, int, int, int);
extern const char *CityFacB_CatalogMgr_LookupMsg(unsigned int, unsigned int);
#endif /* OV_SELF_0212DDE4 */
#ifdef OV_SELF_0212DE94
enum { E0 = 0, E1 = 1 };
extern void CityFac_Task_RequestClose(void *,int);
extern void StageAudio_PlayCue(int,int,int,int,int);
#endif /* OV_SELF_0212DE94 */
#ifdef OV_SELF_0212DEE4
extern void CityFac_Task_RequestClose(void *,int);
#endif /* OV_SELF_0212DEE4 */
#ifdef OV_SELF_0212DF00
extern void CityFacB_CatalogHub_SetupScreen(void *);
extern void CityFacB_CatalogHub_ReleaseMenuGfx(void *);
extern void CityFac_Task_MarkDone(void *);
extern unsigned int CityFacB_ItemCatalog_Create(void *);
extern unsigned int CityFacB_QuestCatalog_Create(void *);
extern unsigned int CityFacB_Bestiary_Create(void *);
extern unsigned int CityFac_WeaponCatalog_Create(void *);
extern unsigned int CityFac_PlayRecord_Create(void *);
extern unsigned int CityFac_TitleList_Create(void *);
extern int CityFac_VisualRecord_Create(void *);
#endif /* OV_SELF_0212DF00 */
#ifdef OV_SELF_0212DF90
extern void CityFacB_CatalogHub_SetupScreen(void *);
#endif /* OV_SELF_0212DF90 */
#ifdef OV_SELF_0212DFA8
extern char g_CityFacB_CatalogHubBgSubAsset[];
extern char g_CityFacB_CatalogHubBgMainAsset[];
extern char g_CityFacB_CatalogUiState[];
extern char g_CityFacB_CatalogHubBtnCharPath[];
extern char g_CityFacB_CatalogHubBtnPlttPath[];
extern void CityFacB_BgMgr_Create(void),CityFacB_TextMgr_ClearMain(void),CityFac_UiHeader_DrawBanner(void *),CityFac_GfxBank_LoadGroup(int),CityFacB_BgMgr_LoadMainBg3(void *),CityFacB_BgMgr_LoadSubBg3(void *),CityFac_Task_StartFade(void *,int);
extern void *CityFacB_CatalogMgr_LookupMsg(int,int),*G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,void *,void *,int);
#endif /* OV_SELF_0212DFA8 */
#ifdef OV_SELF_0212E01C
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,int *);
#endif /* OV_SELF_0212E01C */
#ifdef OV_SELF_0212E044
extern unsigned char g_CityFacB_CatalogHubPtr[];
#endif /* OV_SELF_0212E044 */
#ifdef OV_SELF_0212E058
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacB_ItemCatalog_Ctor(void *,void *);
#endif /* OV_SELF_0212E058 */
#ifdef OV_SELF_0212E07C
typedef struct {
    int kind;
    int index;
} KindEntry;
typedef struct {
    void *vtable;
    int pad[15];
    int fld_40;
    int fld_44;
    int counts[12];
    int visible[12];
    int menu[4];
    int fb8;
} SelfE07C;
typedef struct {
    unsigned char pad0[188];
    unsigned short reach[3];
    unsigned char flags[3];
} Progress;
extern int g_CityFacB_ItemCatalogVtbl[];
extern const KindEntry g_CityFacB_ItemCatalogKindTable[];
extern const int g_CityFacB_QuestCategoryMap[3][7];
extern void *CityFac_Task_Ctor(void *,void *,int);
extern void FbMem_ZeroBytes(void *,unsigned int),CityFac_ScrollState_Reset(void *),CityFac_ScrollState_Configure(void *,int,int,int),CityFac_Task_RequestClose(void *,int);
extern char *PlayRecord_GetActive(void);
extern int CityFacB_QuestRecord_GetClearCount(void *,int,int);
#endif /* OV_SELF_0212E07C */
#ifdef OV_SELF_0212E224
extern unsigned char g_CityFacB_ItemCatalogVtbl[];
extern void CityFacB_TextMgr_ClearMain(void),CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212E224 */
#ifdef OV_SELF_0212E240
extern unsigned char g_CityFacB_ItemCatalogVtbl[];
extern void CityFacB_TextMgr_ClearMain(void);
extern void *CityFac_Task_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0212E240 */
#ifdef OV_SELF_0212E260
extern int InputPad_TestHeldMask(int);
extern int Pad_IsHeld(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
extern int CityFacB_Scroll_GetStepSize(void *,int);
extern void CityFac_ScrollState_Clamp(void *);
#endif /* OV_SELF_0212E260 */
#ifdef OV_SELF_0212E34C
enum { E0 = 0, E1 = 1 };
typedef struct{short glyph,a,b,pad;int x,y;}Draw;
typedef struct{int x,y;}Pair;
extern int g_CityFacB_CatalogUiState;
extern const Pair g_CityFacB_ItemCatalogHeaderPos;
extern const int g_CityFacB_ItemCatalogRowTable[];
extern void CityFac_GfxBank_SyncReady(void),CityFacB_CatalogUi_DrawListScrollbar(void *,int),CityFacB_CatalogUi_DrawListCursor(void *,int),SubHudSprite_Submit(void *,int),CityFacB_TextMgr_ClearMain(void),CityFacB_TextMgr_DrawMainControlStr(const char *,int,int,int),HudNumber_DrawCounter(void *,const Pair *,unsigned,int,int,int,int,int,int);
extern int CityFac_GfxBank_GetHandle(int);
extern void *G8TextHud_GetInstance(void);
extern const char *CityFacB_CatalogMgr_LookupMsg(int,int);
#endif /* OV_SELF_0212E34C */
#ifdef OV_SELF_0212E4B4
extern void CityFac_Task_RequestClose(void *,int);
#endif /* OV_SELF_0212E4B4 */
#ifdef OV_SELF_0212E4D0
extern int g_CityFacB_CatalogUiState;
extern unsigned char g_CityFacB_CatalogListBgAsset[];
extern void CityFacB_TextMgr_ClearMain(void),CityFac_GfxBank_LoadGroup(int),CityFacB_BgMgr_LoadMainBg3(void *),CityFac_Task_StartFade(void *,int),CityFac_GfxBank_FlushAll(void),CityFac_Task_MarkDone(void *);
#endif /* OV_SELF_0212E4D0 */
#ifdef OV_SELF_0212E52C
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacB_QuestCatalog_Ctor(void *,void *);
#endif /* OV_SELF_0212E52C */
#ifdef OV_SELF_0212E550
extern const int g_CityFacB_QuestCategoryMap[3][7];
extern const short g_Arm9_QuestIdTable[];
extern void *g_CityFacB_QuestCatalogVtbl[];
extern void *CityFac_Task_Ctor(void *, void *, int), *CityFacB_QuestPreview_Ctor(void *);
extern void FbMem_ZeroBytes(void *, unsigned int), CityFac_ScrollState_Reset(void *), CityFacB_QuestCatalog_ShowCategories(void *), CityFac_Task_RequestClose(void *, int);
extern char *PlayRecord_GetActive(void);
extern int CityFacB_QuestRecord_GetClearCount(void *, int, int);
typedef struct {
    void *vtbl;
    int pad1[15];
    int fld_40;
    int fld_44;
    int active[5];
    int active_count;
    int fld_60;
    int rows[3][7][2];
    int listA[15][2];
    int listB[14][2];
    int counts[5];
    int sub1[4];
    int fld_218;
    int f21c;
    int sub2[1];
} ObjE550;
#endif /* OV_SELF_0212E550 */
#ifdef OV_SELF_0212E6EC
extern unsigned char g_CityFacB_QuestCatalogVtbl[];
extern void CityFacB_TextMgr_ClearMain(void);
extern void *CityFacB_QuestPreview_ReleaseAssets(void *);
extern void *CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212E6EC */
#ifdef OV_SELF_0212E710
extern unsigned char g_CityFacB_QuestCatalogVtbl[];
extern void CityFacB_TextMgr_ClearMain(void);
extern void *CityFacB_QuestPreview_ReleaseAssets(void *);
extern void *CityFac_Task_Dtor(void *);
extern void psz_free_secondary(void *);
#endif /* OV_SELF_0212E710 */
#ifdef OV_SELF_0212E73C
extern void CityFac_ScrollState_Configure(void *, int, int, int);
#endif /* OV_SELF_0212E73C */
#ifdef OV_SELF_0212E764
struct S {
    int pad0[17];
    int fld_44;
    int arr1[6];
    int fld_60;
    int pad1[100];
    int arr2[5];
    int fld_208;
    int pad2;
    int fld_210;
    int pad3[2];
    int f21c;
};
extern void CityFac_ScrollState_Configure(void *, int, int, int);
#endif /* OV_SELF_0212E764 */
#ifdef OV_SELF_0212E798
extern int g_CityFacB_CatalogUiState;
extern void CityFacB_QuestPreview_LoadAssets(void *),CityFacB_CatalogUi_LoadWifiIcon(int),CityFac_Task_StartFade(void *,int),StageAudio_PlayCue(int,int,int,int,int),CityFac_ScrollState_Clamp(void *);
extern int InputPad_TestHeldMask(int),Pad_IsHeld(int),CityFacB_Scroll_GetStepSize(void *,int);
#endif /* OV_SELF_0212E798 */
#ifdef OV_SELF_0212E8A4
extern int g_CityFacB_CatalogUiState;
typedef struct{unsigned short a,b,c,pad;int x,y;}Draw;
extern void CityFac_GfxBank_SyncReady(void),CityFacB_CatalogUi_DrawWifiIcon(void),CityFacB_CatalogUi_DrawListScrollbar(void *,int),CityFacB_CatalogUi_DrawListCursor(void *,int),vec16_zero(Draw *),G10_IconApplyDefaults(Draw *),SubHudSprite_Submit(Draw *,int),CityFacB_QuestCatalog_DrawCategoryNames(void *),CityFacB_QuestCatalog_DrawQuestNames(void *);
extern int CityFac_GfxBank_GetHandle(int);
#endif /* OV_SELF_0212E8A4 */
#ifdef OV_SELF_0212E92C
extern void CityFacB_TextMgr_ClearMain(void),CityFacB_CatalogUi_DrawCenteredNotice(void *,int),CityFacB_TextMgr_DrawMainControlStr(void *,int,int,int);
extern void *CityFacB_CatalogMgr_LookupMsg(int,int);
#endif /* OV_SELF_0212E92C */
#ifdef OV_SELF_0212E980
typedef struct { int a; int id; } Entry;
typedef struct {
    unsigned char pad0[0x48];
    int cats[6];
    int cat_idx;
    unsigned char pad64[0x1a4];
    int count;
    int pad20c;
    int sel_idx;
    int scroll_idx;
    int pad218;
    int dirty;
    unsigned char widget[4];
} Self12;
extern void CityFacB_TextMgr_ClearMain(void);
extern void CityFacB_CatalogUi_DrawCenteredNotice(const void *, int);
extern void CityFacB_TextMgr_DrawMainControlStr(const void *, int, int, int);
extern void CityFacB_QuestPreview_DrawDetail(void *, int, int);
extern void *CityFacB_CatalogMgr_LookupMsg(int, int);
extern void *CombatAudio_GetMgr(void);
extern signed char *G8MissionDB_FindRow(void *, int, int);
extern void *QuestManager_GetQuestText(void *, int, int, int, int);
#endif /* OV_SELF_0212E980 */
#ifdef OV_SELF_0212EA84
extern void CityFacB_QuestCatalog_ShowQuestList(void *);
#endif /* OV_SELF_0212EA84 */
#ifdef OV_SELF_0212EAA8
extern void CityFac_Task_RequestClose(void *,int);
extern void CityFacB_TextMgr_ClearSub(void);
extern void CityFacB_QuestCatalog_ShowCategories(void *);
#endif /* OV_SELF_0212EAA8 */
#ifdef OV_SELF_0212EAE0
extern int g_CityFacB_CatalogUiState;
extern unsigned char g_CityFacB_CatalogListBgAsset[];
extern unsigned char g_CityFacB_QuestCatalogSubBgPath[];
extern void CityFacB_TextMgr_ClearMain(void),CityFac_GfxBank_LoadGroup(int),CityFacB_BgMgr_LoadMainBg3(void *),CityFac_GfxBank_FlushAll(void),CityFacB_CatalogUi_UnloadWifiIcon(void),CityFac_Task_MarkDone(void *);
extern void *G2dResMgr_GetInstance(void);
extern void Res2d_LoadIndexedPalette(void *,void *,int);
#endif /* OV_SELF_0212EAE0 */
#ifdef OV_SELF_0212EB54
extern char g_CityFacB_QuestPreviewCharPath[];
extern char g_CityFacB_QuestPreviewPlttPath[];
extern char g_CityFacB_QuestPortraitCharPath[];
extern char g_CityFacB_QuestPortraitPlttPath[];
extern void CityFacB_TextMgr_InitSubCanvas(void);
extern void *G2dResMgr_GetInstance(void);
extern int G10_GfxLoadSubAsset(void *,const void *,const void *,int);
#endif /* OV_SELF_0212EB54 */
#ifdef OV_SELF_0212EB90
typedef struct {
    unsigned short a, b, c, pad;
    int x, y;
} Draw;
extern void *CombatAudio_GetMgr(void);
extern signed char *G8MissionDB_FindRow(void *, int, int);
extern void CityFacB_TextMgr_ClearSub(void);
extern const char *QuestManager_GetQuestText(void *, int, int, int, int);
extern void CityFacB_TextMgr_DrawSubControlStr(const char *, int, int, int);
extern void vec16_zero(Draw *), G10_IconApplyDefaults(Draw *), SubHudSprite_Submit(Draw *, int);
#endif /* OV_SELF_0212EB90 */
#ifdef OV_SELF_0212EC70
extern void CityFacB_TextMgr_ClearSubAndVram(void);
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,void *);
#endif /* OV_SELF_0212EC70 */
#ifdef OV_SELF_0212EC90
extern void *HeapSys_AllocSmall(unsigned int);
extern unsigned int *CityFacB_Bestiary_Ctor(void *,void *);
#endif /* OV_SELF_0212EC90 */
#ifdef OV_SELF_0212ECB4
extern unsigned char g_CityFacB_BestiaryVtbl[];
extern void *CityFac_Task_Ctor(void *,void *,int),*CityFacB_Catalog_GetEnemyTable(unsigned *),*PlayRecord_GetActive(void);
extern void FbMem_ZeroBytes(void *,unsigned),CityFac_ScrollState_Reset(void *),CityFac_ScrollState_Configure(void *,int,int,int);
extern int CityFac_Task_RequestClose(void *,int);
#endif /* OV_SELF_0212ECB4 */
#ifdef OV_SELF_0212ED80
extern unsigned char g_CityFacB_BestiaryVtbl[];
extern void CityFac_Bestiary_Shutdown3D(void *);
extern void CityFacB_TextMgr_ClearSubAndVram(void);
extern void *G2dResMgr_GetInstance(void);
extern void G2dResMgr_ReleaseHandle(void *,void *);
extern void G2_SetVisiblePlaneMask(int);
extern void CityFacB_TextMgr_ClearMain(void);
extern void *CityFac_Task_Dtor(void *);
#endif /* OV_SELF_0212ED80 */
#ifdef OV_SELF_0212EDC0
extern unsigned char g_CityFacB_BestiaryVtbl[];
extern void CityFac_Bestiary_Shutdown3D(void *),CityFacB_TextMgr_ClearSubAndVram(void),G2dResMgr_ReleaseHandle(void *,void *),G2_SetVisiblePlaneMask(int),CityFacB_TextMgr_ClearMain(void),CityFac_Task_Dtor(void *),psz_free_secondary(void *);
extern void *G2dResMgr_GetInstance(void);
#endif /* OV_SELF_0212EDC0 */
#ifdef OV_SELF_0212EE08
extern void CityFacB_Bestiary_Update3DPreview(void *);
extern void CityFacB_Bestiary_UpdateListMode(void *);
#endif /* OV_SELF_0212EE08 */
#ifdef OV_SELF_0212EE44
extern int InputPad_TestHeldMask(int);
extern int Pad_IsHeld(int);
extern void StageAudio_PlayCue(int,int,int,int,int);
extern int CityFacB_Scroll_GetStepSize(void *,int);
extern void CityFac_ScrollState_Clamp(void *);
#endif /* OV_SELF_0212EE44 */
#ifdef OV_SELF_0212EF00
extern void CityFacB_Bestiary_PollListScroll(void *);
#endif /* OV_SELF_0212EF00 */
#ifdef OV_SELF_0212EF28
extern void *g_Arm9_EnemyAiSched;
extern void EnemyAiSched_TickV5(void *),G2_SetVisiblePlaneMask(int),StageEvent_StartTrack(void *,int,int,int,unsigned),G8StageBoss_UpdateBody(void *),ColTable_ResetAll(void *);
extern void *ColliderMgr_GetInstance(void);
extern int StageEvent_IsTrackEnding(void *,int),InputPad_TestHeldMask(int),ScreenFade_IsAnyActive(void);
extern void CityFacB_Bestiary_PollListScroll(void *),CityFacB_Bestiary_UnloadActiveModel(void *),CityFac_Bestiary_RequestModelSwap(void *),CityFac_Task_RequestClose(void *,int),CityFac_Bestiary_SpawnModel(void *);
#endif /* OV_SELF_0212EF28 */
#ifdef OV_SELF_0212F090
extern void CityFacB_CatalogHub_MarkNeedsVramReset(void *);
extern void CityFac_Task_RequestClose(void *,int);
#endif /* OV_SELF_0212F090 */
#ifdef OV_SELF_0212F0B8
typedef struct {short a,b,c,d;int x,y;} D;
extern void vec16_zero(void *);
extern void G10_IconApplyDefaults(void *);
extern int CityFac_GfxBank_GetHandle(int);
extern void SubHudSprite_Submit(void *,int);
#endif /* OV_SELF_0212F0B8 */
#ifdef OV_SELF_0212F0F4
typedef struct { int x, y; } Pair;
typedef struct { short a, b, c, pad; int x, y; } Draw;
extern const int g_CityFacB_BestiaryCounterCoords[];
extern void CityFacB_CatalogUi_DrawPercentBadge(int,int,int,int),vec16_zero(void *),G10_IconApplyDefaults(void *),SubHudSprite_Submit(void *,int),HudNumber_DrawCounter(void *,const Pair *,unsigned int,int,int,int,int,int,int),CityFacB_CatalogUi_DrawListScrollbar(void *,int),CityFacB_CatalogUi_DrawListCursor(void *,int),CityFacB_TextMgr_ClearMain(void),CityFacB_TextMgr_DrawMainControlStr(const char *,int,int,int),CityFacB_CatalogUi_DrawCenteredNotice(const char *,int);
extern int CityFac_GfxBank_GetHandle(int),CityFacB_Bestiary_IsNewlyUnlocked(void *,int);
extern char *PlayRecord_GetActive(void);
extern void *G8TextHud_GetInstance(void);
extern const char *CityFacB_CatalogMgr_LookupGlobalOrLocal(int),*CityFacB_CatalogMgr_LookupMsg(int,int);
#endif /* OV_SELF_0212F0F4 */
#ifdef OV_SELF_0212F264
extern unsigned char *CityFacB_CatalogMgr_GetProgress(void);
#endif /* OV_SELF_0212F264 */
#ifdef OV_SELF_0212F294
extern void CityFacB_Bestiary_Draw3DMode(void *);
extern void CityFacB_Bestiary_DrawListMode(void *);
extern int g_CityFacB_CatalogUiState;
#endif /* OV_SELF_0212F294 */
#ifdef OV_SELF_0212F2C4
typedef struct{short a,b,c,d;int x,y;} D;
extern void vec16_zero(void *),G10_IconApplyDefaults(void *),CityFac_GfxBank_SyncReady(void),CityFacB_Bestiary_DrawHeaderFrame(void *,int),SubHudSprite_Submit(void *,int),CityFacB_Bestiary_DrawStatsAndList(void *,int),CityFacB_TextMgr_ClearSub(void),CityFacB_TextMgr_DrawSubControlStr(const void *,int,int,int);
extern const void *CityFacB_CatalogMgr_LookupMsg(int,int);
#endif /* OV_SELF_0212F2C4 */
#ifdef OV_SELF_0212F388
typedef struct {unsigned short glyph,b,c,pad; unsigned x,y;} Draw;
extern void vec16_zero(Draw *),G10_IconApplyDefaults(Draw *),SubHudSprite_Submit(Draw *,int);
extern void CityFacB_Bestiary_DrawHeaderFrame(void *,int),CityFacB_Bestiary_DrawStatsAndList(void *,int),CityFacB_CatalogUi_DrawWifiIcon(void);
#endif /* OV_SELF_0212F388 */
#ifdef OV_SELF_0212F410
extern void CityFacB_Bestiary_BeginExit(void *);
#endif /* OV_SELF_0212F410 */
#ifdef OV_SELF_0212F424
extern void CityFac_Task_RequestClose(void *,int);
#endif /* OV_SELF_0212F424 */
#ifdef OV_SELF_0212F454
extern void *g_Arm9_EnemyResCachePtr;
extern int CityFac_Bestiary_GetModelResId(void *);
extern void G8BossObj_Detach(void *),EnemyResourceCache_UnloadEnemy(void *,int);
#endif /* OV_SELF_0212F454 */

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV012_B_H */
