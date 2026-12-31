/* Readable-layer structs, constants, and symbol bridges for overlay ov004
 * (FieldHud — field/city HUD, action palette, party bar, minimap, and menus).
 */
#ifndef PSZ_OV004_H
#define PSZ_OV004_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers & hardware registers ---- */
#define OV004_REG_DISPCNT_SUB      OV_REG_U32(0x04001000u)
#define OV004_REG_BG3CNT_SUB       OV_REG_U16_PTR(0x0400100eu)
#define OV004_VOL_S32(v)           ((int)(OvVs32)(v))
#define OV004_VOL_CPTR(v)          ((char *)(OvVs32)(v))
#define OV004_VOL_TS_MONTH(p)      (((volatile FieldHudTimestamp *)((char *)(p) + 36))->month)
#define OV004_VCALL_DTOR(obj)      (((void (*)(void *))(*(void ***)(obj))[1])(obj))
#define OV004_VCALL_DTOR_ARG(obj)  (((void (*)(void *, int))(*(void ***)(obj))[1])((obj), 1))
#define OV004_ENUM_EQ(expr)        (((expr) ? OV004_E1 : OV004_E0))
#define OV004_BIT_SET(v, m)        OV004_ENUM_EQ(((v) & (m)) != 0)
#define OV004_ADDR_U32(sym)        ((unsigned int)(sym))
#define OV004_FN_LIFECYCLE(sym)    ((FieldHudLifecycleFn)((unsigned int)(sym)))

#if defined(OV_SELF_02120084) || defined(OV_SELF_0212A574)
typedef enum { OV004_E0 = 0, OV004_E1 = 1 } FieldHudBoolEnum;
#endif
typedef void *(*FieldHudLifecycleFn)(void *);

/* ---- Shared HUD & menu structs ---- */
typedef struct { int x; int y; } FieldHudPair;
typedef struct { unsigned int lo; unsigned int hi; } FieldHudPair64;
typedef struct { unsigned short h[4]; int xy[2]; } FieldHudDraw;
typedef struct { short glyph; short attr1; short attr2; short attr3; int x; int y; } FieldHudDrawPos;
typedef struct { unsigned short kind; unsigned short attr1; unsigned short attr2; unsigned short pad; int x; int y; } FieldHudDrawTouch;
typedef struct { unsigned short h[4]; FieldHudPair xy; } FieldHudDrawPair;
typedef struct { unsigned char b[4]; } FieldHudKey4;
typedef struct { int w[4]; } FieldHudItem16;
typedef struct { unsigned int w[4]; } FieldHudQuad;
typedef struct { unsigned int w[8]; } FieldHudTemplate32;
typedef struct { int v[3]; } FieldHudTriple;
typedef struct { unsigned int x; unsigned int y; unsigned int z; } FieldHudU32Triple;
typedef struct { unsigned short h[3]; } FieldHudU16x3;
typedef struct { unsigned short h[4]; } FieldHudU16x4;
typedef struct { unsigned short h[11]; } FieldHudU16x11;
typedef struct { int xy[3][2]; } FieldHudPos3;
typedef struct { int xy[6][2]; } FieldHudPos6;
typedef struct { FieldHudPair p[4]; } FieldHudFourPairs;
typedef struct { FieldHudPair p[2][4]; } FieldHudEightPairs;
typedef struct { FieldHudPair p[3][4]; } FieldHudTwelvePairs;
typedef struct { int v[34]; } FieldHudQuestSnap;
typedef struct { const char *path[3]; } FieldHudPathTriple;
typedef struct { unsigned int year_off : 7, month : 4, day : 5, hour : 8, minute : 8; } FieldHudTimestamp;
typedef struct { unsigned short rank : 5; } FieldHudRank16;
typedef struct { unsigned char rank : 5; } FieldHudRank8;
typedef struct { FieldHudQuad header; unsigned int slot_idx; unsigned int extra; } FieldHudMagRow;
typedef struct { unsigned int w[4]; int bag_idx; } FieldHudItemEntry;
typedef struct { FieldHudKey4 tag; FieldHudU32Triple values; } FieldHudMagPickupRec;
typedef struct { unsigned char b[20]; } FieldHudEnemyName;
typedef struct { int first; int second; } FieldHudStatPair;
typedef struct { FieldHudEnemyName name; int attr_id; int status_id; int buff_kind; FieldHudStatPair mods; } FieldHudEnemySummary;
typedef struct { void *bg_layer; int state; } FieldHudBgGlobal;
typedef struct { int state; void *bg_layer; } FieldHudSaveBgGlobal;
typedef struct { void *bg_layer; void *panel; int ready; } FieldHudQuestInfoGlobal;
typedef struct { int ready; int reserved; void *bg_layer; } FieldHudOptionGlobal;
typedef struct { void *panel; } FieldHudPanelGlobal;
typedef struct { unsigned char b[7]; } FieldHudEquipKinds;
typedef struct { union { FieldHudKey4 key; unsigned char b[16]; } u; int slot; int selected; } FieldHudMagRow24;

/* ---- Established ARM9 symbol bridges (arm9_bridges.json) ---- */
#define Mem_FillZeroBytes                  FUN_02001540
#define crt_construct_array                FUN_0200c394
#define crt_destroy_array                  FUN_0200c4d4
#define crt_register_atexit                FUN_0200c594
#define FbMem_ZeroBytes                    FUN_0200c938
#define NNS_G2dPushMtx                     FUN_020144f0
#define NNS_G2dPopMtx                      FUN_02014714
#define CombatAudio_GetMgr                 FUN_02031a74
#define StageCtrl_IsReady                  FUN_02031c44
#define AreaManager_GetBlockMarker         FUN_02032854
#define G10_ZoneGetMapTable                FUN_02032ca0
#define G8Session_InitDesc                 FUN_02032dfc
#define AreaManager_FindPathDirection      FUN_02032fe0
#define StageMgr_FindByPairId              FUN_02033724
#define StageActor_GetScreenPos            FUN_02033758
#define BattleItemEntry_Copy               FUN_02039534
#define BattleItemEntry_Clear              FUN_0203955c
#define CombatItem_HasSubCategory          FUN_0203a1a8
#define EquipItem_IsEmpty                  FUN_0203a1fc
#define CombatItem_HasCategory             FUN_0203a820
#define PlayerActor_GetMappedTechLevel     FUN_0203c338
#define LocalPlayer_ResetIdleIfActive      FUN_0203d010
#define SceneLand_NormalizeAreaKey         FUN_02041bcc
#define ItemIdKey_Clear                    FUN_02045848
#define MagMgr_GetInstance                 FUN_0204f3b8
#define MagMgr_IsStageActive               FUN_0204f464
#define MagMgr_CopyActiveEntry             FUN_0204f478
#define EnemyInfo_QuerySummary             FUN_02051aa4
#define CombatMode_OnNoOpA                 FUN_02051c5c
#define AT1_MI_CpuFill8                    FUN_020656b8
#define Upper_Snprintf                     FUN_020662b4
#define AreaKey_IsValid                    FUN_0206d1fc
#define AreaKey_GetBlockChar               FUN_0206d248
#define G9StageRec_FormatKey               FUN_0206d2e4
#define AreaKey_GetCityVariant             FUN_0206d36c
#define AreaKey_IsField                    FUN_0206d428
#define vec16_zero                         FUN_02071d0c
#define QuestSceneFlow_GetInstance         FUN_02072af0
#define G8GlobalEventMgr_Test              FUN_02072c20
#define NetSession_QueryPeerA              FUN_02073aa8
#define NetSession_QueryPeerB              FUN_02073acc
#define NetSession_QueryPeerPair           FUN_02073b94
#define QuestSlotList_Ctor                 FUN_02077794
#define G8InteractPrompt_Get               FUN_02077930
#define QuestTracker_MarkDirty             FUN_02077a84
#define QuestTracker_IsObjectiveDone       FUN_02077b00
#define QuestTracker_CopyObjectives        FUN_02077b40
#define G8InteractPrompt_Consume           FUN_02077d50
#define ActionPalette_SwitchBank           FUN_02077d58
#define QuestTracker_GetActiveId           FUN_02077d98
#define QuestTracker_GetSubState           FUN_02077da8
#define QuestTracker_SetEventPending       FUN_02077e10
#define QuestTracker_SetRewardParams       FUN_02077e34
#define QuestTracker_ClearLockFlag         FUN_02077e78
#define QuestTracker_SetLockFlag           FUN_02077e84
#define QuestTracker_ClearAbortFlag        FUN_02077e90
#define G8PopupFont_GetBank                FUN_02077f3c
#define G9UiTexMgr_GetGaugeCtx             FUN_02077fec
#define G9UiTexMgr_GetIconCtx              FUN_02078038
#define FieldActorId_IsValid               FUN_02078198
#define ActorId_IsObject                   FUN_020781b0
#define G8TextHud_GetInstance              FUN_02079114
#define HudNumber_DrawCounter              FUN_02079160
#define QuestHud_SpawnToast                FUN_0207920c
#define CombatItemDB_GetWeaponGrindRec     FUN_02084568
#define CombatItemDB_GetArmorGrindRec      FUN_020845a8
#define ItemDB_LookupUnitBonus             FUN_020845fc
#define CombatItemDB_GetGeneralParam       FUN_02084638
#define TechDb_GetEntry                    FUN_02084778
#define ItemSlot_HasQuantity               FUN_02084900
#define G8Item_GetMesetaValue              FUN_020849d4
#define GameConfig_GetLinkState            FUN_02084be4
#define G8NetMode_CanRecruitNpc            FUN_02084be8
#define G8NetMode_IsMultiplayer            FUN_02084bf8
#define GameConfig_IsWifiEnabled           FUN_02084c1c
#define G8NetMode_GetLocalSlot             FUN_02084cc0
#define PartyMgr_GetFirstActiveUid         FUN_02084cc8
#define G10_LocalPlayerGetId               FUN_0208546c
#define PartyMgr_GetMemberState            FUN_020855bc
#define G8Party_GetMemberState             FUN_020856f4
#define G9PartySlot_GetState               FUN_02086150
#define EquipBag_GetInstance               FUN_02086e3c
#define SaveMgr_GetActiveRecord            FUN_020870c4
#define G8SaveMgr_HasLoadedProfile         FUN_02087138
#define SaveMgr_StartSlotRead              FUN_02087254
#define Gp3_SaveMgrIsBusy                  FUN_020872c4
#define ItemInfoWin_GetInstance            FUN_02088c7c
#define ItemInfoWin_Create                 FUN_02088c88
#define ItemDescPanel_Render               FUN_02088cd0
#define ItemInfoSlot_CopyAndSetMeta        FUN_02088dd8
#define ItemInfoWin_SetItemDesc            FUN_02088e10
#define ItemInfoWin_HideLabels             FUN_02088ee8
#define G8Minimap_CopyBasePos              FUN_0208971c
#define ItemInfoWin_ResetView              FUN_0208b4e8
#define ItemStatBox_DrawPrimaryBadge       FUN_0208b52c
#define ItemStatBox_DrawSecondaryBadge     FUN_0208b55c
#define Item_CanActiveCharEquip            FUN_0208b99c
#define ItemDesc_GetEquipGroup             FUN_0208bb6c
#define HudTextOverlay_GetInstance         FUN_0208bce4
#define G10_PictoResetBrush                FUN_0208bcf0
#define FieldHud_RenderOverlay             FUN_0208bd14
#define Overlay4Singleton_Get              FUN_0208bda0
#define SubHudOverlay_Destroy              FUN_0208bdb8
#define ResourceTable_LookupEntry          FUN_0208efa8
#define Gp2_MsgMgrGetInstance              FUN_0208f068
#define NetPlayer_SendWarpPos              FUN_020907a0
#define G10_IconApplyDefaults              FUN_02090b44
#define ItemPreview_DrawCategoryIcon       FUN_0209178c
#define G10_AiMgrGetInstance               FUN_02096488
#define FieldChatMgr_CountPending          FUN_020967a4
#define G8ItemKey_Hash                     FUN_02098d84
#define ItemName_FormatFull                FUN_0209ca8c
#define ItemDesc_LookupEntry               FUN_0209e0b0
#define FieldHud_GetPaletteId              FUN_0209e2e8
#define HudRect4_Set                       FUN_020a1e20
#define TouchMenu_QueueTransition          FUN_020a5000
#define MagFeed_CanFeedNow                 FUN_020a8b1c
#define ActionActor_EquipSlotItem          FUN_020ac8b8
#define PlayerActor_TriggerShortcut        FUN_020ac904
#define ShopParam_GetWord                  FUN_020afdf4
#define ShopParam_GetHalfword              FUN_020afe00
#define G8ActionMgr_LookupEntry            FUN_020b00ac
#define ItemBag_GetSlot                    FUN_020b00d0
#define ItemKey_IsEmpty                    FUN_020b0244
#define ItemBag_FindByKey                  FUN_020b04f4
#define EquipBag_FindWeaponSlot            FUN_020b077c
#define GlobalEquip_GetTertiaryPtr         FUN_020b07b0
#define EquipBag_FindArmorSlot             FUN_020b07f4
#define GlobalEquip_GetSecondaryPtr        FUN_020b0828
#define EquipBag_FindMagSlot               FUN_020b086c
#define GlobalEquip_GetPrimaryPtr          FUN_020b08a0
#define EquipBag_FindEquippedUnit          FUN_020b08e4
#define EquipBag_GetUnitItem               FUN_020b091c
#define G8Pickup_HasTarget                 FUN_020b491c
#define CharStat_GetTechLevel              FUN_020b7030
#define TaskMgrBase_Dtor                   FUN_020b9e28
#define psz_new                            FUN_020ba894
#define psz_delete                         FUN_020ba8ac
#define psz_free_secondary                 FUN_020ba940
#define Pad_IsRepeatPressed                FUN_020bbf6c
#define Pad_IsHeld                         FUN_020bbf94
#define InputPad_TestHeldMask              FUN_020bbfa8
#define Touch_HitTestTriggered             FUN_020bc220
#define FriendSave_BeginAsyncLoad          FUN_020c1234
#define WifiSaveSync_PollError             FUN_020c1298
#define StageAudio_PlayCue                 FUN_020c193c
#define G2dResMgr_GetInstance              FUN_020c1fc8
#define Res2d_QueueAsyncCellAndChar        FUN_020c247c
#define G2dResMgr_IsSlotReady              FUN_020c2608
#define G2dResMgr_ReleaseHandle            FUN_020c2624
#define G2dBgLayer_Ctor                    FUN_020c2b50
#define UiV6_TouchMenuBaseDtor             FUN_020c2b68
#define G2dBgLayer_LoadAsync               FUN_020c2bfc
#define G2dBgLayer_ClearVramIfReady        FUN_020c2c4c
#define BgLayer_IsLoaded                   FUN_020c2c80
#define UpperSlot_TeardownAndUnregister    FUN_020c2c8c
#define ScreenFade_Start                   FUN_020c2d94
#define ScreenFade_IsAnyActive             FUN_020c2e38
#define SubHudSprite_Submit                FUN_020c32b4
#define G9UiIcon_DrawAt                    FUN_020c331c
#define PaletteFade_Ctor                   FUN_020c3564
#define PaletteFade_UploadBlackPltt        FUN_020c35ac
#define TextCanvas_InitFromDesc            FUN_020c35d4
#define TextLayer_DrawControlStr           FUN_020c3788
#define TextLayer_DrawWideStr              FUN_020c3864
#define TextLayer_DispatchStr              FUN_020c38a0
#define TextBoxCanvas_ClearSurface         FUN_020c38f0
#define TextFmt_Printf                     FUN_020c3f90
#define PSZ_Str16_Init                     FUN_020c4434
#define TaskSlot_ClearRecord               FUN_020c4560

/* ---- ARM9 external globals ---- */
#define g_FieldHud_PaletteFadeNullThumb    DAT_020c3579
#define g_FieldHud_StaticZeroPair64        DAT_020ebb98
#define g_FieldHud_StageDescPtr            DAT_02108c64
#define g_FieldHud_LocalPlayerPtr          DAT_02108d04
#define g_FieldHud_MissionBannerFlags      DAT_0211a3b8
#define g_FieldHud_DifficultyState         DAT_0211a3c4
#define g_FieldHud_LinkConfig              DAT_0211a51c
#define g_FieldHud_StageDescRef            data_02108c64
#define g_FieldHud_LocalPlayerRef          data_02108d04
#define g_FieldHud_EnemyDbPtr              data_0210e24c
#define g_FieldHud_LinkConfigRef           data_0211a51c

/* ---- Overlay ov004 function bridges ---- */
#define FieldHud_PartyBarCtor              FUN_overlay_4__0211ee2c
#define FieldHud_PartyBarDtor              FUN_overlay_4__0211ee84
#define FieldHud_PartyBarGetInstance       FUN_overlay_4__0211ef18
#define FieldHud_PartyBarCreate            FUN_overlay_4__0211ef24
#define FieldHud_PartyBarDestroy           FUN_overlay_4__0211ef44
#define FieldHud_PartyBarInitTextCanvas    FUN_overlay_4__0211f02c
#define FieldHud_PartyBarSlotDtor          FUN_overlay_4__0211f108
#define FieldHud_PartyBarSlotDelete        FUN_overlay_4__0211f114
#define FieldHud_PartyBarRenderSlot        FUN_overlay_4__0211f128
#define FieldHud_PartyBarDrawMeter         FUN_overlay_4__0211f1dc
#define FieldHud_PartyBarDrawStatus        FUN_overlay_4__0211f2fc
#define FieldHud_SubPanelDestroy           FUN_overlay_4__0211f54c
#define FieldHud_PaletteDrawMarker         FUN_overlay_4__0211f9f4
#define FieldHud_PaletteCtor               FUN_overlay_4__0211fa28
#define FieldHud_PaletteGetInstance        FUN_overlay_4__0211fa60
#define FieldHud_PaletteUpdateBank         FUN_overlay_4__0211fdcc
#define FieldHud_PaletteGetSlotState       FUN_overlay_4__0211fe0c
#define FieldHud_PaletteAnimTransition     FUN_overlay_4__0211fe28
#define FieldHud_PaletteDrawSlotAnim       FUN_overlay_4__0211feac
#define FieldHud_PaletteDrawItemCount      FUN_overlay_4__0211ff3c
#define FieldHud_PaletteMapActionItemKey   FUN_overlay_4__0211ffbc
#define FieldHud_PaletteCountBagItem       FUN_overlay_4__02120084
#define FieldHud_PaletteIsResReady         FUN_overlay_4__02120110
#define FieldHud_PaletteReleaseRes         FUN_overlay_4__02120138
#define FieldHud_CoreInitBg                FUN_overlay_4__0212016c
#define FieldHud_CoreWriteDispRegs         FUN_overlay_4__021201e8
#define FieldHud_CoreTeardown              FUN_overlay_4__0212020c
#define FieldHud_CoreCheckTouchOpen        FUN_overlay_4__021204d4
#define FieldHud_CoreDrawStatusIcon        FUN_overlay_4__0212052c
#define FieldHud_MagMenuClearText          FUN_overlay_4__02121f6c
#define FieldHud_MagMenuPollLoad           FUN_overlay_4__02122010
#define FieldHud_MagMenuWaitFadeIn         FUN_overlay_4__02122038
#define FieldHud_MagMenuUpdateList         FUN_overlay_4__0212205c
#define FieldHud_MagMenuCopyRow            FUN_overlay_4__02122148
#define FieldHud_MagMenuRefreshList        FUN_overlay_4__02122168
#define FieldHud_MagMenuMoveCursor         FUN_overlay_4__02122840
#define FieldHud_MagMenuDrawTabs           FUN_overlay_4__02122a64
#define FieldHud_MagMenuDrawCursor         FUN_overlay_4__02122aec
#define FieldHud_MagMenuDrawRowCursor      FUN_overlay_4__02122b48
#define FieldHud_MagMenuDrawScrollbar      FUN_overlay_4__02122bc8
#define FieldHud_MagMenuDrawMagRows        FUN_overlay_4__02122c48
#define FieldHud_MagMenuDrawFeedRows       FUN_overlay_4__02122cf4
#define FieldHud_MagMenuDrawItemDetail     FUN_overlay_4__02122e50
#define FieldHud_MagMenuDrawFrame          FUN_overlay_4__02122eec
#define FieldHud_MagMenuDrawHeaderIcons    FUN_overlay_4__02122f18
#define FieldHud_MagMenuTickArrows         FUN_overlay_4__02122fb4
#define FieldHud_MagMenuBuildMagList       FUN_overlay_4__0212306c
#define FieldHud_EquipCandidateClear       FUN_overlay_4__0212331c
#define FieldHud_EquipSlotClear            FUN_overlay_4__02123348
#define FieldHud_EquipMenuCtor             FUN_overlay_4__0212335c
#define FieldHud_EquipMenuCloseOnce        FUN_overlay_4__02123528
#define FieldHud_EquipMenuTick             FUN_overlay_4__02123568
#define FieldHud_EquipMenuWaitFade         FUN_overlay_4__0212361c
#define FieldHud_EquipMenuLoadEquipped     FUN_overlay_4__02123648
#define FieldHud_EquipMenuUpdateCandidates FUN_overlay_4__02123ea8
#define FieldHud_EquipMenuUpdateDetail     FUN_overlay_4__02124140
#define FieldHud_EquipMenuMoveSlotCursor   FUN_overlay_4__02124188
#define FieldHud_EquipMenuDrawSlotCursor   FUN_overlay_4__0212427c
#define FieldHud_EquipMenuMoveCandCursor   FUN_overlay_4__021242bc
#define FieldHud_EquipMenuDrawCandCursor   FUN_overlay_4__021244a4
#define FieldHud_EquipMenuDrawSubHeader    FUN_overlay_4__021244e8
#define FieldHud_EquipMenuDrawEquippedRows FUN_overlay_4__0212452c
#define FieldHud_EquipMenuDrawCandRows     FUN_overlay_4__02124700
#define FieldHud_EquipMenuDrawDetailView   FUN_overlay_4__021248d0
#define FieldHud_EquipMenuDrawScrollbar    FUN_overlay_4__02124990
#define FieldHud_EquipMenuEnterSubState    FUN_overlay_4__02124a2c
#define FieldHud_EquipMenuApplyPendingSel  FUN_overlay_4__02124a64
#define FieldHud_EquipMenuIsUnitSlot       FUN_overlay_4__02124a88
#define FieldHud_EquipMenuGetSlotCategory  FUN_overlay_4__02124a98
#define FieldHud_ItemEntryClear            FUN_overlay_4__02124be8
#define FieldHud_ItemMenuCtor              FUN_overlay_4__02124bf8
#define FieldHud_ItemMenuInitTextCanvas    FUN_overlay_4__02124eb0
#define FieldHud_ItemMenuSwitchGroup       FUN_overlay_4__02124f18
#define FieldHud_ItemMenuMoveCursor        FUN_overlay_4__02124fa0
#define FieldHud_ItemMenuSetState          FUN_overlay_4__0212512c
#define FieldHud_ItemMenuOpenPanel         FUN_overlay_4__02125138
#define FieldHud_ItemMenuPopulateAndEnter  FUN_overlay_4__02125168
#define FieldHud_ItemMenuWaitConfirm       FUN_overlay_4__021251b8
#define FieldHud_ItemMenuUpdateBrowse      FUN_overlay_4__021251dc
#define FieldHud_ItemEntryAssign           FUN_overlay_4__02125764
#define FieldHud_ItemMenuBuildGroups       FUN_overlay_4__02125b5c
#define FieldHud_ItemMenuSyncInfoPanel     FUN_overlay_4__021263e0
#define FieldHud_ItemMenuDrawCursor        FUN_overlay_4__02126460
#define FieldHud_ItemMenuDrawGroupTab      FUN_overlay_4__02126504
#define FieldHud_ItemMenuDrawActionCursor  FUN_overlay_4__02126554
#define FieldHud_ItemMenuDrawHeaderIcons   FUN_overlay_4__021265b8
#define FieldHud_ItemMenuShowCategoryIcon  FUN_overlay_4__02126694
#define FieldHud_ItemMenuTickArrows        FUN_overlay_4__021266b8
#define FieldHud_ItemMenuDrawPageArrows    FUN_overlay_4__02126758
#define FieldHud_ItemMenuCheckStartExit    FUN_overlay_4__021268c0
#define FieldHud_ItemMenuCheckCancelBack   FUN_overlay_4__02126910
#define FieldHud_TechMenuCtor              FUN_overlay_4__02128090
#define FieldHud_TechMenuDtor              FUN_overlay_4__0212811c
#define FieldHud_TechMenuInitCanvases      FUN_overlay_4__021281f4
#define FieldHud_TechMenuIsValidState      FUN_overlay_4__0212825c
#define FieldHud_TechMenuSetState          FUN_overlay_4__0212826c
#define FieldHud_TechMenuDispatchState     FUN_overlay_4__02128288
#define FieldHud_TechMenuWaitFade          FUN_overlay_4__021282b4
#define FieldHud_TechMenuUpdateRoot        FUN_overlay_4__021282cc
#define FieldHud_TechMenuClearCanvasesA    FUN_overlay_4__02128390
#define FieldHud_TechMenuUpdateList        FUN_overlay_4__021283a8
#define FieldHud_TechMenuMoveCursor        FUN_overlay_4__02128584
#define FieldHud_TechMenuDrawCursor        FUN_overlay_4__021285e8
#define FieldHud_TechMenuDrawCategoryHeader FUN_overlay_4__02128620
#define FieldHud_TechMenuDrawRowIcons      FUN_overlay_4__0212864c
#define FieldHud_TechMenuDrawDetail        FUN_overlay_4__02128690
#define FieldHud_TechMenuDrawRootHelp      FUN_overlay_4__021288d0
#define FieldHud_TechMenuClearCanvasesB    FUN_overlay_4__02128940
#define FieldHud_TechMenuOpenBg            FUN_overlay_4__02128958
#define FieldHud_SaveMenuReadProfile       FUN_overlay_4__02128c74
#define FieldHud_SaveMenuTick              FUN_overlay_4__02128d04
#define FieldHud_SaveMenuDispatchState     FUN_overlay_4__02128d14
#define FieldHud_SaveMenuUpdateConfirm     FUN_overlay_4__02128db8
#define FieldHud_SaveMenuStartSave         FUN_overlay_4__02128ec8
#define FieldHud_SaveMenuPollSave          FUN_overlay_4__02128f18
#define FieldHud_SaveMenuPollWifiSync      FUN_overlay_4__02128f5c
#define FieldHud_SaveMenuUpdateDone        FUN_overlay_4__02128fa0
#define FieldHud_SaveMenuUpdateError       FUN_overlay_4__02129028
#define FieldHud_SaveMenuDrawCursor        FUN_overlay_4__021290a0
#define FieldHud_SaveMenuDrawSummary       FUN_overlay_4__021290d8
#define FieldHud_SaveMenuDrawTimestamp     FUN_overlay_4__02129280
#define FieldHud_SaveMenuDrawPromptMsg     FUN_overlay_4__02129368
#define FieldHud_SaveMenuDrawPromptDone    FUN_overlay_4__021293a4
#define FieldHud_SaveMenuIsCancelPressed   FUN_overlay_4__021293e4
#define FieldHud_SaveMenuIsStartPressed    FUN_overlay_4__021293f8
#define FieldHud_SaveMenuOpenBg            FUN_overlay_4__0212940c
#define FieldHud_SaveMenuInitCanvases      FUN_overlay_4__02129814
#define FieldHud_BadgeDrawAilment          FUN_overlay_4__02129998
#define FieldHud_BadgeDrawBuffDebuff       FUN_overlay_4__021299fc
#define FieldHud_BadgeStepAlternate        FUN_overlay_4__02129a90
#define FieldHud_BadgeGetAilmentGlyph      FUN_overlay_4__02129ad8
#define FieldHud_BadgeGetStatSign          FUN_overlay_4__02129b18
#define FieldHud_BadgeGetBuffGlyph         FUN_overlay_4__02129b2c
#define FieldHud_BadgeIsSlotInvalid        FUN_overlay_4__02129b6c
#define FieldHud_MinimapCtor               FUN_overlay_4__02129b7c
#define FieldHud_MinimapMarkerClear        FUN_overlay_4__02129bf0
#define FieldHud_MinimapFormatAreaPath     FUN_overlay_4__02129c00
#define FieldHud_MinimapReloadArea         FUN_overlay_4__02129ca8
#define FieldHud_MinimapReleaseRes         FUN_overlay_4__02129eb8
#define FieldHud_MinimapGetInstance        FUN_overlay_4__02129ed4
#define FieldHud_MinimapResetAllSlots      FUN_overlay_4__02129f10
#define FieldHud_MinimapUpdatePartyDot     FUN_overlay_4__0212a010
#define FieldHud_MinimapUpdateEntityDot    FUN_overlay_4__0212a294
#define FieldHud_MinimapUpdateBossPortal   FUN_overlay_4__0212a574
#define FieldHud_MinimapDrawRemoteDir      FUN_overlay_4__0212a630
#define FieldHud_MinimapClearGroupASlot    FUN_overlay_4__0212a980
#define FieldHud_MinimapClearGroupBSlot    FUN_overlay_4__0212a9a0
#define FieldHud_MinimapResetGroups        FUN_overlay_4__0212a9bc
#define FieldHud_QuitMenuInitCanvases      FUN_overlay_4__0212ac78
#define FieldHud_QuitMenuUpdate            FUN_overlay_4__0212ad3c
#define FieldHud_QuitMenuMoveCursor        FUN_overlay_4__0212adf0
#define FieldHud_QuitMenuDrawCursor        FUN_overlay_4__0212ae48
#define FieldHud_QuitMenuCheckCancel       FUN_overlay_4__0212af1c
#define FieldHud_QuitMenuCheckStart        FUN_overlay_4__0212af44
#define FieldHud_TargetHudCtor             FUN_overlay_4__0212af6c
#define FieldHud_TargetHudDtor             FUN_overlay_4__0212afc0
#define FieldHud_TargetHudInitCanvas       FUN_overlay_4__0212b030
#define FieldHud_TargetHudClearText        FUN_overlay_4__0212b06c
#define FieldHud_TargetHudDestroy          FUN_overlay_4__0212b084
#define FieldHud_TargetHudUpdateMag        FUN_overlay_4__0212b20c
#define FieldHud_TargetHudDrawPickupMsg    FUN_overlay_4__0212b260
#define FieldHud_TargetHudUpdateObject     FUN_overlay_4__0212b2a4
#define FieldHud_TargetHudUpdateEnemy      FUN_overlay_4__0212b2d0
#define FieldHud_TargetHudDrawEnemyInfo    FUN_overlay_4__0212b3ec
#define FieldHud_TargetHudDrawItemInfo     FUN_overlay_4__0212b480
#define FieldHud_TargetHudGetItemRarity    FUN_overlay_4__0212b664
#define FieldHud_TargetHudDrawObjectName   FUN_overlay_4__0212b71c
#define FieldHud_TargetHudDrawModeBanner   FUN_overlay_4__0212b780
#define FieldHud_TargetHudFormatDigits     FUN_overlay_4__0212b884
#define FieldHud_TouchBarCtor              FUN_overlay_4__0212b8f4
#define FieldHud_TouchBarSetMode           FUN_overlay_4__0212b904
#define FieldHud_TouchBarDestroy           FUN_overlay_4__0212b934
#define FieldHud_TouchBarTick              FUN_overlay_4__0212b958
#define FieldHud_TouchBarUpdate            FUN_overlay_4__0212b96c
#define FieldHud_TouchBarGetUpperGlyph     FUN_overlay_4__0212bb04
#define FieldHud_TouchBarGetUpperMenuId    FUN_overlay_4__0212bb28
#define FieldHud_TouchBarGetLowerGlyph     FUN_overlay_4__0212bb4c
#define FieldHud_TouchBarGetLowerMenuId    FUN_overlay_4__0212bb70
#define FieldHud_TouchBarMapCategory       FUN_overlay_4__0212bbb0
#define FieldHud_QuestInfoOpenBg           FUN_overlay_4__0212bbdc
#define FieldHud_QuestInfoTick             FUN_overlay_4__0212bc48
#define FieldHud_QuestInfoCtor             FUN_overlay_4__0212bd1c
#define FieldHud_QuestInfoDtor             FUN_overlay_4__0212bda8
#define FieldHud_QuestInfoCreate           FUN_overlay_4__0212bdec
#define FieldHud_QuestInfoUpdateGlobal     FUN_overlay_4__0212be10
#define FieldHud_QuestInfoDestroy          FUN_overlay_4__0212be24
#define FieldHud_QuestInfoUpdate           FUN_overlay_4__0212bef0
#define FieldHud_QuestInfoDrawText         FUN_overlay_4__0212bfb4
#define FieldHud_QuestInfoInitCanvases     FUN_overlay_4__0212c0a0
#define FieldHud_PartyMenuCtor             FUN_overlay_4__0212c540
#define FieldHud_PartyMenuDtor             FUN_overlay_4__0212c5ac
#define FieldHud_PartyMenuCreate           FUN_overlay_4__0212c608
#define FieldHud_PartyMenuDestroy          FUN_overlay_4__0212c62c
#define FieldHud_PartyMenuInitCanvas       FUN_overlay_4__0212c650
#define FieldHud_PartyMenuClearText        FUN_overlay_4__0212c688
#define FieldHud_PartyMenuTick             FUN_overlay_4__0212c6a0
#define FieldHud_PartyMenuDispatchState    FUN_overlay_4__0212c6bc
#define FieldHud_PartyMenuSetState         FUN_overlay_4__0212c6f0
#define FieldHud_PartyMenuStartBgLoad      FUN_overlay_4__0212c6f4
#define FieldHud_PartyMenuWaitBgLoad       FUN_overlay_4__0212c724
#define FieldHud_PartyMenuEnterList        FUN_overlay_4__0212c764
#define FieldHud_PartyMenuUpdateList       FUN_overlay_4__0212c778
#define FieldHud_PartyMenuUpdateConfirm    FUN_overlay_4__0212c89c
#define FieldHud_PartyMenuMoveCursor       FUN_overlay_4__0212ca7c
#define FieldHud_PartyMenuToggleConfirm    FUN_overlay_4__0212cad8
#define FieldHud_PartyMenuCheckExit        FUN_overlay_4__0212cb30
#define FieldHud_PartyMenuDrawMemberList   FUN_overlay_4__0212cb9c
#define FieldHud_OptionMenuOpenBg          FUN_overlay_4__0212cc88
#define FieldHud_OptionMenuUpdateList      FUN_overlay_4__0212cfa8
#define FieldHud_OptionMenuUpdateConfirm   FUN_overlay_4__0212cffc
#define FieldHud_OptionMenuApplyModes      FUN_overlay_4__0212d054
#define FieldHud_OptionMenuInitCanvas      FUN_overlay_4__0212d080
#define FieldHud_OptionMenuMapTacticMode   FUN_overlay_4__0212d0b4
#define FieldHud_OptionMenuMoveCursor      FUN_overlay_4__0212d0f0
#define FieldHud_OptionMenuToggleConfirm   FUN_overlay_4__0212d1f0
#define FieldHud_OptionMenuDrawGrid        FUN_overlay_4__0212d244
#define FieldHud_OptionMenuDrawConfirm     FUN_overlay_4__0212d2d8
#define FieldHud_OptionMenuDrawConfirmText FUN_overlay_4__0212d30c
#define FieldHud_OptionMenuDrawRowArrows   FUN_overlay_4__0212d388
#define FieldHud_StaticInit                FUN_overlay_4__0212e638

/* ---- Overlay ov004 global bridges ---- */
#define g_FieldHud_PartyBarSlotCtorThumb   DAT_overlay_4__0211f0e9
#define g_FieldHud_PartyBarSlotDtorThumb   DAT_overlay_4__0211f109
#define g_FieldHud_PartyBarStatusGlyphs    DAT_overlay_4__0212d444
#define g_FieldHud_PartyBarLeaderPosX      DAT_overlay_4__0212d464
#define g_FieldHud_PartyBarSlotOffsetX     DAT_overlay_4__0212d470
#define g_FieldHud_PartyBarStatusPosB      DAT_overlay_4__0212d47c
#define g_FieldHud_PartyBarMeterPos        DAT_overlay_4__0212d494
#define g_FieldHud_PartyBarStatusPosA      DAT_overlay_4__0212d4ac
#define g_FieldHud_PartyBarCanvasDesc      DAT_overlay_4__0212d4c4
#define g_FieldHud_PaletteTransGlyphs      DAT_overlay_4__0212d544
#define g_FieldHud_PaletteAnimGlyphs       DAT_overlay_4__0212d554
#define g_FieldHud_PaletteCountGlyphs      DAT_overlay_4__0212d55c
#define g_FieldHud_PaletteCountPos         DAT_overlay_4__0212d574
#define g_FieldHud_PaletteSlotCoords       DAT_overlay_4__0212d58c
#define g_FieldHud_MagMenuCoords           DAT_overlay_4__0212d764
#define g_FieldHud_MagMenuTabDescsA        DAT_overlay_4__0212d798
#define g_FieldHud_MagMenuTabDescsB        DAT_overlay_4__0212d7c8
#define g_FieldHud_EquipMenuCoords         DAT_overlay_4__0212d840
#define g_FieldHud_EquipScrollGlyphs       DAT_overlay_4__0212d854
#define g_FieldHud_EquipSlotKindIds        DAT_overlay_4__0212d858
#define g_FieldHud_EquipBadgeOrigin        DAT_overlay_4__0212d860
#define g_FieldHud_EquipDetailOrigin       DAT_overlay_4__0212d868
#define g_FieldHud_EquipCursorOrigin       DAT_overlay_4__0212d870
#define g_FieldHud_EquipScrollTrackPos     DAT_overlay_4__0212d878
#define g_FieldHud_EquipScrollThumbPos     DAT_overlay_4__0212d880
#define g_FieldHud_EquipStateHandlers      DAT_overlay_4__0212d8e0
#define g_FieldHud_ItemPageArrowCoords     DAT_overlay_4__0212d918
#define g_FieldHud_ItemGroupTabPosX        DAT_overlay_4__0212d96c
#define g_FieldHud_ItemMenuCanvasDesc      DAT_overlay_4__0212d998
#define g_FieldHud_TechMenuIconGlyphs      DAT_overlay_4__0212df2c
#define g_FieldHud_TechMenuResPaths        DAT_overlay_4__0212df44
#define g_FieldHud_TechRootActionMap       DAT_overlay_4__0212df5c
#define g_FieldHud_TechCategoryCounts      DAT_overlay_4__0212df68
#define g_FieldHud_TechCanvasDescA         DAT_overlay_4__0212df74
#define g_FieldHud_TechCanvasDescB         DAT_overlay_4__0212df94
#define g_FieldHud_TechStateHandlers       DAT_overlay_4__0212e02c
#define g_FieldHud_SaveStateHandlers       DAT_overlay_4__0212e1c0
#define g_FieldHud_SaveCanvasDescA         DAT_overlay_4__0212e1fc
#define g_FieldHud_SaveCanvasDescB         DAT_overlay_4__0212e21c
#define g_FieldHud_AilmentBadgePos         DAT_overlay_4__0212e268
#define g_FieldHud_BuffBadgePos            DAT_overlay_4__0212e298
#define g_FieldHud_MinimapStraightGlyphs   DAT_overlay_4__0212e2cc
#define g_FieldHud_MinimapRemoteGlyphs     DAT_overlay_4__0212e2d4
#define g_FieldHud_MinimapDiagGlyphs       DAT_overlay_4__0212e2dc
#define g_FieldHud_MinimapDirOffsetX       DAT_overlay_4__0212e2ec
#define g_FieldHud_MinimapDirOffsetY       DAT_overlay_4__0212e2fc
#define g_FieldHud_MinimapOnePeerPos       DAT_overlay_4__0212e30c
#define g_FieldHud_MinimapTwoPeerPos       DAT_overlay_4__0212e32c
#define g_FieldHud_MinimapThreePeerPos     DAT_overlay_4__0212e36c
#define g_FieldHud_QuitCanvasDescA         DAT_overlay_4__0212e44c
#define g_FieldHud_QuitCanvasDescB         DAT_overlay_4__0212e46c
#define g_FieldHud_TargetItemCoords        DAT_overlay_4__0212e48c
#define g_FieldHud_TargetEnemyAttrGlyphs   DAT_overlay_4__0212e4b0
#define g_FieldHud_TargetCanvasDesc        DAT_overlay_4__0212e4b8
#define g_FieldHud_TouchBarGlyphs          DAT_overlay_4__0212e4d8
#define g_FieldHud_QuestCanvasDescA        DAT_overlay_4__0212e4e8
#define g_FieldHud_QuestCanvasDescB        DAT_overlay_4__0212e508
#define g_FieldHud_PartyMenuCanvasDesc     DAT_overlay_4__0212e584
#define g_FieldHud_PartyMenuStateHandlers  DAT_overlay_4__0212e5a4
#define g_FieldHud_OptionCanvasDesc        DAT_overlay_4__0212e618
#define g_FieldHud_PartyBarVtable          DAT_overlay_4__0212e6b4
#define g_FieldHud_CoreInitDispMask        DAT_overlay_4__0212e738
#define g_FieldHud_CoreExitDispMask        DAT_overlay_4__0212e73c
#define g_FieldHud_CoreBgPath              DAT_overlay_4__0212e740
#define g_FieldHud_EquipSelectedBagIdx     DAT_overlay_4__0212e848
#define g_FieldHud_EquipSubStateTable      DAT_overlay_4__0212e894
#define g_FieldHud_TechRowTables           DAT_overlay_4__0212ea38
#define g_FieldHud_TechBgPath              DAT_overlay_4__0212ea94
#define g_FieldHud_SaveBgPath              DAT_overlay_4__0212eac4
#define g_FieldHud_MinimapCityFmt          DAT_overlay_4__0212eaf4
#define g_FieldHud_MinimapAreaNames        DAT_overlay_4__0212eaf8
#define g_FieldHud_MinimapPathBuf          DAT_overlay_4__0212eb78
#define g_FieldHud_MinimapFieldFmtA        DAT_overlay_4__0212eb98
#define g_FieldHud_MinimapFieldFmtB        DAT_overlay_4__0212eba4
#define g_FieldHud_QuestInfoBgPath         DAT_overlay_4__0212ebec
#define g_FieldHud_QuestInfoResPath        DAT_overlay_4__0212ec04
#define g_FieldHud_PartyMenuBgPath         DAT_overlay_4__0212ec4c
#define g_FieldHud_PartyMenuResPath        DAT_overlay_4__0212ec68
#define g_FieldHud_OptionMenuBgPath        DAT_overlay_4__0212ec84
#define g_FieldHud_PartyBarInst            DAT_overlay_4__02192cd0
#define g_FieldHud_SubPanelInst            DAT_overlay_4__02192cd4
#define g_FieldHud_PaletteInst             DAT_overlay_4__02192cd8
#define g_FieldHud_CoreState               DAT_overlay_4__02192cdc
#define g_FieldHud_StaticAtExitNode        DAT_overlay_4__02192d04
#define g_FieldHud_StaticPaletteFade       DAT_overlay_4__02192d10
#define g_FieldHud_MagMenuRows             DAT_overlay_4__02192d68
#define g_FieldHud_MagFeedTabRows          DAT_overlay_4__021934e8
#define g_FieldHud_EquipSelectedItem       DAT_overlay_4__021952f4
#define g_FieldHud_EquipCandidates         DAT_overlay_4__02195304
#define g_FieldHud_EquipCandIndexCol       DAT_overlay_4__02195314
#define g_FieldHud_EquipCandKindCol        DAT_overlay_4__02195328
#define g_FieldHud_ItemDirectEntries       DAT_overlay_4__02195f90
#define g_FieldHud_ItemGroupEntries        DAT_overlay_4__021965d0
#define g_FieldHud_TechMenuGlobal          DAT_overlay_4__02197f0c
#define g_FieldHud_SaveMenuGlobal          DAT_overlay_4__02197f18
#define g_FieldHud_MinimapState            DAT_overlay_4__02197f28
#define g_FieldHud_TargetHudGlobal         DAT_overlay_4__02197f3c
#define g_FieldHud_TouchBarInst            DAT_overlay_4__02197f40
#define g_FieldHud_QuestInfoGlobal         DAT_overlay_4__02197f44
#define g_FieldHud_PartyMenuGlobal         DAT_overlay_4__02197f70
#define g_FieldHud_OptionMenuGlobal        DAT_overlay_4__02197f74

/* ---- ARM9 extern function declarations ---- */
extern void * Mem_FillZeroBytes(void *,int,unsigned int);
extern void crt_construct_array(void *, int, int, FieldHudLifecycleFn, FieldHudLifecycleFn);
extern void crt_destroy_array(void *, unsigned int, unsigned int, FieldHudLifecycleFn);
extern void crt_register_atexit(void *, unsigned int, void *);
extern void FbMem_ZeroBytes(void *, unsigned int);
extern void NNS_G2dPushMtx(void);
extern void NNS_G2dPopMtx(void);
extern void * CombatAudio_GetMgr(void);
extern int StageCtrl_IsReady(void *);
extern unsigned short AreaManager_GetBlockMarker(void *);
extern int *G10_ZoneGetMapTable(void *, int);
extern void G8Session_InitDesc(int *, void *);
extern int AreaManager_FindPathDirection(void *, int, int, int);
extern const signed char * StageMgr_FindByPairId(unsigned int);
extern void StageActor_GetScreenPos(short *,unsigned int);
extern void BattleItemEntry_Copy(void *, const void *);
extern void BattleItemEntry_Clear(void *);
extern int CombatItem_HasSubCategory(const void *, int);
extern int EquipItem_IsEmpty(const void *);
extern int CombatItem_HasCategory(const void *, int);
extern int PlayerActor_GetMappedTechLevel(void *,int);
extern void LocalPlayer_ResetIdleIfActive(void *);
extern void SceneLand_NormalizeAreaKey(void *, const void *);
extern void ItemIdKey_Clear(unsigned char *);
extern void * MagMgr_GetInstance(void);
extern int MagMgr_IsStageActive(void *);
extern void MagMgr_CopyActiveEntry(void *, void *);
extern int EnemyInfo_QuerySummary(void *, void *, int, int);
extern void CombatMode_OnNoOpA(void *, int);
extern void AT1_MI_CpuFill8(void *, int, unsigned int);
extern int Upper_Snprintf(void *, unsigned int, const char *, ...);
extern int AreaKey_IsValid(const int *);
extern int AreaKey_GetBlockChar(signed char *, int);
extern int G9StageRec_FormatKey(const int *, void *);
extern int AreaKey_GetCityVariant(const int *, int *);
extern int AreaKey_IsField(int *);
extern void vec16_zero(void *);
extern int *QuestSceneFlow_GetInstance(void);
extern int G8GlobalEventMgr_Test(void *, int, int);
extern int NetSession_QueryPeerA(int);
extern int NetSession_QueryPeerB(int);
extern int NetSession_QueryPeerPair(int,int);
extern void QuestSlotList_Ctor(void *);
extern void *G8InteractPrompt_Get(void);
extern void QuestTracker_MarkDirty(void *);
extern int QuestTracker_IsObjectiveDone(void *, int);
extern void QuestTracker_CopyObjectives(void *, void *);
extern unsigned int G8InteractPrompt_Consume(void *);
extern void ActionPalette_SwitchBank(void *,unsigned int);
extern int QuestTracker_GetActiveId(void *);
extern int QuestTracker_GetSubState(void *);
extern void QuestTracker_SetEventPending(void *);
extern void QuestTracker_SetRewardParams(void *, int, int, int);
extern void QuestTracker_ClearLockFlag(void *);
extern void QuestTracker_SetLockFlag(void *);
extern void QuestTracker_ClearAbortFlag(void *);
extern void *G8PopupFont_GetBank(void);
extern int G9UiTexMgr_GetGaugeCtx(void *);
extern int G9UiTexMgr_GetIconCtx(void *);
extern int FieldActorId_IsValid(int);
extern int ActorId_IsObject(int);
extern void * G8TextHud_GetInstance(void);
extern void HudNumber_DrawCounter(void *, void *, int, unsigned short, int, int, int, int, int);
extern void QuestHud_SpawnToast(void *, int, int, int, unsigned short, int, int);
extern char * CombatItemDB_GetWeaponGrindRec(const void *);
extern FieldHudRank16 *CombatItemDB_GetArmorGrindRec(const void *);
extern FieldHudRank8 *ItemDB_LookupUnitBonus(const void *);
extern FieldHudRank16 *CombatItemDB_GetGeneralParam(const void *);
extern unsigned char * TechDb_GetEntry(int,int);
extern int ItemSlot_HasQuantity(void *);
extern int G8Item_GetMesetaValue(void *);
extern int GameConfig_GetLinkState(void *);
extern int G8NetMode_CanRecruitNpc(const void *);
extern int G8NetMode_IsMultiplayer(const void *);
extern int GameConfig_IsWifiEnabled(void *);
extern int G8NetMode_GetLocalSlot(void *);
extern int PartyMgr_GetFirstActiveUid(const void *);
extern int G10_LocalPlayerGetId(void);
extern int PartyMgr_GetMemberState(int);
extern signed char *G8Party_GetMemberState(int);
extern const void * G9PartySlot_GetState(int);
extern char *EquipBag_GetInstance(void);
extern char *SaveMgr_GetActiveRecord(void *);
extern int G8SaveMgr_HasLoadedProfile(void *);
extern int SaveMgr_StartSlotRead(void *);
extern int Gp3_SaveMgrIsBusy(void *);
extern void *ItemInfoWin_GetInstance(void);
extern void ItemInfoWin_Create(void);
extern void ItemDescPanel_Render(void *, void *);
extern void ItemInfoSlot_CopyAndSetMeta(void *, const void *, int, int);
extern void ItemInfoWin_SetItemDesc(void *, const void *, int, int);
extern void ItemInfoWin_HideLabels(void *);
extern void G8Minimap_CopyBasePos(void *, const void *);
extern void ItemInfoWin_ResetView(void *);
extern void ItemStatBox_DrawPrimaryBadge(void *, const void *, int, void *);
extern void ItemStatBox_DrawSecondaryBadge(void *, const void *, int, void *);
extern int Item_CanActiveCharEquip(void *,void *);
extern int ItemDesc_GetEquipGroup(void *, const void *);
extern void * HudTextOverlay_GetInstance(void);
extern void * G10_PictoResetBrush(void);
extern void FieldHud_RenderOverlay(void *);
extern void * Overlay4Singleton_Get(void);
extern void SubHudOverlay_Destroy(void);
extern const signed char *ResourceTable_LookupEntry(void *, int, int, int);
extern void *Gp2_MsgMgrGetInstance(void);
extern int NetPlayer_SendWarpPos(void *);
extern void G10_IconApplyDefaults(void *);
extern void ItemPreview_DrawCategoryIcon(void *);
extern void * G10_AiMgrGetInstance(void);
extern int FieldChatMgr_CountPending(void *);
extern unsigned int G8ItemKey_Hash(const void *);
extern int ItemName_FormatFull(char *, const void *, int);
extern const signed char * ItemDesc_LookupEntry(void *,int);
extern int FieldHud_GetPaletteId(void *);
extern void HudRect4_Set(int *, int, int, int, int);
extern void TouchMenu_QueueTransition(int);
extern int MagFeed_CanFeedNow(void *);
extern void ActionActor_EquipSlotItem(void *,int,unsigned int);
extern void PlayerActor_TriggerShortcut(void *,unsigned int);
extern int ShopParam_GetWord(unsigned int);
extern int ShopParam_GetHalfword(unsigned int);
extern FieldHudItem16 *G8ActionMgr_LookupEntry(void *, int);
extern void * ItemBag_GetSlot(void *, int);
extern int ItemKey_IsEmpty(void *);
extern int ItemBag_FindByKey(void *, const void *);
extern int EquipBag_FindWeaponSlot(void *);
extern FieldHudItem16 *GlobalEquip_GetTertiaryPtr(void *);
extern int EquipBag_FindArmorSlot(void *);
extern FieldHudItem16 *GlobalEquip_GetSecondaryPtr(void *);
extern int EquipBag_FindMagSlot(void *);
extern FieldHudItem16 *GlobalEquip_GetPrimaryPtr(void *);
extern int EquipBag_FindEquippedUnit(void *,int);
extern FieldHudItem16 *EquipBag_GetUnitItem(void *, int);
extern int G8Pickup_HasTarget(void);
extern int CharStat_GetTechLevel(void *,int);
extern void TaskMgrBase_Dtor(void *);
extern void * psz_new(unsigned int);
extern void psz_delete(void *);
extern void psz_free_secondary(void *);
extern int Pad_IsRepeatPressed(unsigned int);
extern int Pad_IsHeld(unsigned int);
extern int InputPad_TestHeldMask(unsigned int);
extern int Touch_HitTestTriggered(const int *);
extern int FriendSave_BeginAsyncLoad(void);
extern int WifiSaveSync_PollError(int *,int *);
extern void StageAudio_PlayCue(int, int, int, int, int);
extern void *G2dResMgr_GetInstance(void);
extern int Res2d_QueueAsyncCellAndChar(void *, const char *, int);
extern int G2dResMgr_IsSlotReady(void *,int);
extern void G2dResMgr_ReleaseHandle(void *, void *);
extern void * G2dBgLayer_Ctor(void *);
extern void UiV6_TouchMenuBaseDtor(void *);
extern void G2dBgLayer_LoadAsync(void *, const void *, int, int, int);
extern void G2dBgLayer_ClearVramIfReady(void *);
extern int BgLayer_IsLoaded(void *);
extern void UpperSlot_TeardownAndUnregister(void *);
extern int ScreenFade_Start(int, int, int);
extern int ScreenFade_IsAnyActive(void);
extern void SubHudSprite_Submit(const void *, int);
extern void G9UiIcon_DrawAt(int, int, int, int);
extern void * PaletteFade_Ctor(void *);
extern void PaletteFade_UploadBlackPltt(void *,int);
extern void TextCanvas_InitFromDesc(void *, const void *);
extern void TextLayer_DrawControlStr(void *, const void *, int, int, int);
extern void TextLayer_DrawWideStr(void *, const void *, int, int, int);
extern void TextLayer_DispatchStr(void *, const void *, int, int, int);
extern void TextBoxCanvas_ClearSurface(void *, int);
extern int TextFmt_Printf(char *, unsigned int, const char *, ...);
extern void * PSZ_Str16_Init(void *);
extern void TaskSlot_ClearRecord(void *);

/* ---- ARM9 extern global declarations ---- */
extern unsigned char  g_FieldHud_PaletteFadeNullThumb[];
extern FieldHudPair64 g_FieldHud_StaticZeroPair64;
extern void          *g_FieldHud_StageDescPtr;
extern unsigned char *g_FieldHud_LocalPlayerPtr;
extern unsigned short g_FieldHud_MissionBannerFlags[];
extern int            g_FieldHud_DifficultyState[];
extern unsigned char  g_FieldHud_LinkConfig[];
extern void          *g_FieldHud_StageDescRef;
#ifndef OV_SELF_02123EA8
extern char          *g_FieldHud_LocalPlayerRef;
#endif
extern void          *g_FieldHud_EnemyDbPtr;
extern char           g_FieldHud_LinkConfigRef[];

/* ---- Overlay ov004 extern function declarations (guarded by OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_0211EE2C
extern void * FieldHud_PartyBarCtor(void *, unsigned int);
#endif
#ifndef OV_SELF_0211EF18
extern char * FieldHud_PartyBarGetInstance(void);
#endif
#ifndef OV_SELF_0211EF44
extern void FieldHud_PartyBarDestroy(void);
#endif
#ifndef OV_SELF_0211F02C
extern void FieldHud_PartyBarInitTextCanvas(void *);
#endif
#ifndef OV_SELF_0211F108
extern void * FieldHud_PartyBarSlotDtor(void *);
#endif
#ifndef OV_SELF_0211F1DC
extern void FieldHud_PartyBarDrawMeter(void *, void *, int);
#endif
#ifndef OV_SELF_0211F2FC
extern void FieldHud_PartyBarDrawStatus(void *, void *, int);
#endif
#ifndef OV_SELF_0211F54C
extern void FieldHud_SubPanelDestroy(void);
#endif
#ifndef OV_SELF_0211FA60
extern void * FieldHud_PaletteGetInstance(void);
#endif
#ifndef OV_SELF_0211FE0C
extern int FieldHud_PaletteGetSlotState(void *);
#endif
#ifndef OV_SELF_0211FFBC
extern unsigned int FieldHud_PaletteMapActionItemKey(void *, int);
#endif
#ifndef OV_SELF_02120084
extern unsigned int FieldHud_PaletteCountBagItem(void *, int);
#endif
#ifndef OV_SELF_02120110
extern int FieldHud_PaletteIsResReady(void *);
#endif
#ifndef OV_SELF_02120138
extern void FieldHud_PaletteReleaseRes(void *);
#endif
#ifndef OV_SELF_021201E8
extern void FieldHud_CoreWriteDispRegs(unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02121F6C
extern void FieldHud_MagMenuClearText(void *);
#endif
#ifndef OV_SELF_02122148
extern void * FieldHud_MagMenuCopyRow(void *, const void *);
#endif
#ifndef OV_SELF_02122840
extern void FieldHud_MagMenuMoveCursor(void *);
#endif
#ifndef OV_SELF_02122A64
extern void FieldHud_MagMenuDrawTabs(void *, int);
#endif
#ifndef OV_SELF_02122B48
extern void FieldHud_MagMenuDrawRowCursor(void *, int, int, int);
#endif
#ifndef OV_SELF_02122BC8
extern void FieldHud_MagMenuDrawScrollbar(void *, int, int);
#endif
#ifndef OV_SELF_02122C48
extern void FieldHud_MagMenuDrawMagRows(void *);
#endif
#ifndef OV_SELF_02122EEC
extern void FieldHud_MagMenuDrawFrame(void *);
#endif
#ifndef OV_SELF_02122FB4
extern void FieldHud_MagMenuTickArrows(void *);
#endif
#ifndef OV_SELF_0212306C
extern void FieldHud_MagMenuBuildMagList(void *);
#endif
#ifndef OV_SELF_0212331C
extern void FieldHud_EquipCandidateClear(void *);
#endif
#ifndef OV_SELF_02123348
extern void FieldHud_EquipSlotClear(void *);
#endif
#ifndef OV_SELF_02123528
extern void FieldHud_EquipMenuCloseOnce(void *);
#endif
#ifndef OV_SELF_021242BC
extern void FieldHud_EquipMenuMoveCandCursor(void *, void *, int);
#endif
#ifndef OV_SELF_021244A4
extern void FieldHud_EquipMenuDrawCandCursor(void *, void *, int);
#endif
#ifndef OV_SELF_021244E8
extern void FieldHud_EquipMenuDrawSubHeader(void *);
#endif
#ifndef OV_SELF_02124700
extern void FieldHud_EquipMenuDrawCandRows(void *);
#endif
#ifndef OV_SELF_021248D0
extern void FieldHud_EquipMenuDrawDetailView(void *);
#endif
#ifndef OV_SELF_02124990
extern void FieldHud_EquipMenuDrawScrollbar(void *, int);
#endif
#ifndef OV_SELF_02124A2C
extern int FieldHud_EquipMenuEnterSubState(void *, int);
#endif
#ifndef OV_SELF_02124A64
extern void FieldHud_EquipMenuApplyPendingSel(void *);
#endif
#ifndef OV_SELF_02124A88
extern int FieldHud_EquipMenuIsUnitSlot(void *, int);
#endif
#ifndef OV_SELF_02124A98
extern int FieldHud_EquipMenuGetSlotCategory(void *, int);
#endif
#ifndef OV_SELF_02124BE8
extern void FieldHud_ItemEntryClear(void *);
#endif
#ifndef OV_SELF_02124EB0
extern void FieldHud_ItemMenuInitTextCanvas(void *);
#endif
#ifndef OV_SELF_02124F18
extern void FieldHud_ItemMenuSwitchGroup(void *);
#endif
#ifndef OV_SELF_02124FA0
extern void FieldHud_ItemMenuMoveCursor(void *, void *, void *, int);
#endif
#ifndef OV_SELF_0212512C
extern void FieldHud_ItemMenuSetState(void *, unsigned int);
#endif
#ifndef OV_SELF_02125764
extern void * FieldHud_ItemEntryAssign(void *, const void *);
#endif
#ifndef OV_SELF_02125B5C
extern int FieldHud_ItemMenuBuildGroups(void *);
#endif
#ifndef OV_SELF_02126694
extern int FieldHud_ItemMenuShowCategoryIcon(const void *);
#endif
#ifndef OV_SELF_021266B8
extern void FieldHud_ItemMenuTickArrows(void *);
#endif
#ifndef OV_SELF_021268C0
extern void FieldHud_ItemMenuCheckStartExit(void *);
#endif
#ifndef OV_SELF_02126910
extern void FieldHud_ItemMenuCheckCancelBack(void *);
#endif
#ifndef OV_SELF_021281F4
extern void FieldHud_TechMenuInitCanvases(void *);
#endif
#ifndef OV_SELF_0212825C
extern int FieldHud_TechMenuIsValidState(void *, int);
#endif
#ifndef OV_SELF_0212826C
extern void FieldHud_TechMenuSetState(void *, int);
#endif
#ifndef OV_SELF_02128584
extern void FieldHud_TechMenuMoveCursor(void *, void *, int);
#endif
#ifndef OV_SELF_021285E8
extern void FieldHud_TechMenuDrawCursor(void *);
#endif
#ifndef OV_SELF_02128620
extern void FieldHud_TechMenuDrawCategoryHeader(void *);
#endif
#ifndef OV_SELF_0212864C
extern void FieldHud_TechMenuDrawRowIcons(void *, int, void *, int, int);
#endif
#ifndef OV_SELF_02128690
extern void FieldHud_TechMenuDrawDetail(void *, void *);
#endif
#ifndef OV_SELF_021288D0
extern void FieldHud_TechMenuDrawRootHelp(void *);
#endif
#ifndef OV_SELF_02128940
extern void FieldHud_TechMenuClearCanvasesB(void *);
#endif
#ifndef OV_SELF_02128C74
extern void FieldHud_SaveMenuReadProfile(void *);
#endif
#ifndef OV_SELF_02128D14
extern void FieldHud_SaveMenuDispatchState(void *);
#endif
#ifndef OV_SELF_021290A0
extern void FieldHud_SaveMenuDrawCursor(void *);
#endif
#ifndef OV_SELF_021290D8
extern void FieldHud_SaveMenuDrawSummary(void *);
#endif
#ifndef OV_SELF_02129280
extern void FieldHud_SaveMenuDrawTimestamp(void *);
#endif
#ifndef OV_SELF_02129368
extern void FieldHud_SaveMenuDrawPromptMsg(void *);
#endif
#ifndef OV_SELF_021293A4
extern void FieldHud_SaveMenuDrawPromptDone(void *);
#endif
#ifndef OV_SELF_021293E4
extern int FieldHud_SaveMenuIsCancelPressed(void *);
#endif
#ifndef OV_SELF_021293F8
extern int FieldHud_SaveMenuIsStartPressed(void *);
#endif
#ifndef OV_SELF_02129998
extern void FieldHud_BadgeDrawAilment(void *, int, int);
#endif
#ifndef OV_SELF_021299FC
extern void FieldHud_BadgeDrawBuffDebuff(void *, int, void *);
#endif
#ifndef OV_SELF_02129A90
extern int FieldHud_BadgeStepAlternate(void *, int, const void *);
#endif
#ifndef OV_SELF_02129AD8
extern unsigned short FieldHud_BadgeGetAilmentGlyph(void *, int, int);
#endif
#ifndef OV_SELF_02129B18
extern unsigned int FieldHud_BadgeGetStatSign(void *, int);
#endif
#ifndef OV_SELF_02129B2C
extern unsigned short FieldHud_BadgeGetBuffGlyph(void *, int, int, int);
#endif
#ifndef OV_SELF_02129B6C
extern int FieldHud_BadgeIsSlotInvalid(void *, int);
#endif
#ifndef OV_SELF_02129BF0
extern void FieldHud_MinimapMarkerClear(void *);
#endif
#ifndef OV_SELF_02129EB8
extern void FieldHud_MinimapReleaseRes(void *);
#endif
#ifndef OV_SELF_02129ED4
extern void * FieldHud_MinimapGetInstance(void);
#endif
#ifndef OV_SELF_02129F10
extern void * FieldHud_MinimapResetAllSlots(void *);
#endif
#ifndef OV_SELF_0212A574
extern void FieldHud_MinimapUpdateBossPortal(void *, const void *);
#endif
#ifndef OV_SELF_0212A9BC
extern void FieldHud_MinimapResetGroups(void *, int);
#endif
#ifndef OV_SELF_0212ADF0
extern void FieldHud_QuitMenuMoveCursor(void *);
#endif
#ifndef OV_SELF_0212AE48
extern void FieldHud_QuitMenuDrawCursor(void *);
#endif
#ifndef OV_SELF_0212AF1C
extern int FieldHud_QuitMenuCheckCancel(void *);
#endif
#ifndef OV_SELF_0212AF44
extern int FieldHud_QuitMenuCheckStart(void *);
#endif
#ifndef OV_SELF_0212AFC0
extern void * FieldHud_TargetHudDtor(void *);
#endif
#ifndef OV_SELF_0212B030
extern void FieldHud_TargetHudInitCanvas(void *);
#endif
#ifndef OV_SELF_0212B06C
extern void FieldHud_TargetHudClearText(void *);
#endif
#ifndef OV_SELF_0212B084
extern void FieldHud_TargetHudDestroy(void);
#endif
#ifndef OV_SELF_0212B3EC
extern void FieldHud_TargetHudDrawEnemyInfo(void *, void *);
#endif
#ifndef OV_SELF_0212B480
extern void FieldHud_TargetHudDrawItemInfo(void *, void *);
#endif
#ifndef OV_SELF_0212B664
extern int FieldHud_TargetHudGetItemRarity(void *, const void *);
#endif
#ifndef OV_SELF_0212B71C
extern void FieldHud_TargetHudDrawObjectName(void *, unsigned int);
#endif
#ifndef OV_SELF_0212B884
extern void FieldHud_TargetHudFormatDigits(void *, void *, int, int);
#endif
#ifndef OV_SELF_0212B8F4
extern void * FieldHud_TouchBarCtor(void *);
#endif
#ifndef OV_SELF_0212B934
extern void FieldHud_TouchBarDestroy(void);
#endif
#ifndef OV_SELF_0212B96C
extern void FieldHud_TouchBarUpdate(void *);
#endif
#ifndef OV_SELF_0212BB04
extern int FieldHud_TouchBarGetUpperGlyph(void *);
#endif
#ifndef OV_SELF_0212BB28
extern int FieldHud_TouchBarGetUpperMenuId(void *);
#endif
#ifndef OV_SELF_0212BB4C
extern int FieldHud_TouchBarGetLowerGlyph(void *);
#endif
#ifndef OV_SELF_0212BB70
extern int FieldHud_TouchBarGetLowerMenuId(void *);
#endif
#ifndef OV_SELF_0212BBB0
extern int FieldHud_TouchBarMapCategory(void *, unsigned int);
#endif
#ifndef OV_SELF_0212BD1C
extern void * FieldHud_QuestInfoCtor(void *);
#endif
#ifndef OV_SELF_0212BDA8
extern void * FieldHud_QuestInfoDtor(void *);
#endif
#ifndef OV_SELF_0212BDEC
extern void FieldHud_QuestInfoCreate(void);
#endif
#ifndef OV_SELF_0212BE10
extern void FieldHud_QuestInfoUpdateGlobal(void);
#endif
#ifndef OV_SELF_0212BEF0
extern void FieldHud_QuestInfoUpdate(void *);
#endif
#ifndef OV_SELF_0212BFB4
extern void FieldHud_QuestInfoDrawText(void *);
#endif
#ifndef OV_SELF_0212C0A0
extern void FieldHud_QuestInfoInitCanvases(void *);
#endif
#ifndef OV_SELF_0212C540
extern void * FieldHud_PartyMenuCtor(void *);
#endif
#ifndef OV_SELF_0212C5AC
extern void * FieldHud_PartyMenuDtor(void *);
#endif
#ifndef OV_SELF_0212C650
extern void FieldHud_PartyMenuInitCanvas(void *);
#endif
#ifndef OV_SELF_0212C688
extern void FieldHud_PartyMenuClearText(void *);
#endif
#ifndef OV_SELF_0212C6BC
extern void FieldHud_PartyMenuDispatchState(void *);
#endif
#ifndef OV_SELF_0212C6F0
extern void FieldHud_PartyMenuSetState(void *, int);
#endif
#ifndef OV_SELF_0212CA7C
extern void FieldHud_PartyMenuMoveCursor(void *, int);
#endif
#ifndef OV_SELF_0212CAD8
extern void FieldHud_PartyMenuToggleConfirm(void *);
#endif
#ifndef OV_SELF_0212CB30
extern void FieldHud_PartyMenuCheckExit(void *);
#endif
#ifndef OV_SELF_0212CB9C
extern void FieldHud_PartyMenuDrawMemberList(void *);
#endif
#ifndef OV_SELF_0212D0B4
extern int FieldHud_OptionMenuMapTacticMode(void *, int);
#endif
#ifndef OV_SELF_0212D0F0
extern void FieldHud_OptionMenuMoveCursor(void *, int);
#endif
#ifndef OV_SELF_0212D1F0
extern void FieldHud_OptionMenuToggleConfirm(void *);
#endif
#ifndef OV_SELF_0212D244
extern void FieldHud_OptionMenuDrawGrid(void *);
#endif
#ifndef OV_SELF_0212D2D8
extern void FieldHud_OptionMenuDrawConfirm(void *);
#endif
#ifndef OV_SELF_0212D30C
extern void FieldHud_OptionMenuDrawConfirmText(void *);
#endif
#ifndef OV_SELF_0212D388
extern void FieldHud_OptionMenuDrawRowArrows(void *);
#endif

/* ---- Overlay ov004 extern global declarations ---- */
extern unsigned char g_FieldHud_PartyBarSlotCtorThumb[];
extern unsigned char g_FieldHud_PartyBarSlotDtorThumb[];
extern const unsigned short g_FieldHud_PartyBarStatusGlyphs[];
extern const FieldHudTriple g_FieldHud_PartyBarLeaderPosX;
extern const FieldHudTriple g_FieldHud_PartyBarSlotOffsetX;
extern const FieldHudPos3 g_FieldHud_PartyBarStatusPosB;
extern FieldHudPos3 g_FieldHud_PartyBarMeterPos;
extern const FieldHudPos3 g_FieldHud_PartyBarStatusPosA;
extern unsigned char g_FieldHud_PartyBarCanvasDesc[];
extern const unsigned short g_FieldHud_PaletteTransGlyphs[];
extern const FieldHudU16x4 g_FieldHud_PaletteAnimGlyphs;
extern const FieldHudU16x11 g_FieldHud_PaletteCountGlyphs;
extern const FieldHudPos3 g_FieldHud_PaletteCountPos;
extern const int g_FieldHud_PaletteSlotCoords[][2];
extern const int g_FieldHud_MagMenuCoords[];
extern unsigned char g_FieldHud_MagMenuTabDescsA[];
extern unsigned char g_FieldHud_MagMenuTabDescsB[];
extern const int g_FieldHud_EquipMenuCoords[];
extern const unsigned short g_FieldHud_EquipScrollGlyphs[];
extern const FieldHudEquipKinds g_FieldHud_EquipSlotKindIds;
extern const FieldHudPair g_FieldHud_EquipBadgeOrigin;
extern const int g_FieldHud_EquipDetailOrigin[];
extern unsigned char g_FieldHud_EquipCursorOrigin[];
extern const int g_FieldHud_EquipScrollTrackPos[];
extern const int g_FieldHud_EquipScrollThumbPos[];
extern int g_FieldHud_ItemPageArrowCoords[];
extern unsigned char g_FieldHud_ItemGroupTabPosX[];
extern unsigned char g_FieldHud_ItemMenuCanvasDesc[];
extern const unsigned short g_FieldHud_TechMenuIconGlyphs[];
extern const FieldHudPathTriple g_FieldHud_TechMenuResPaths;
extern const FieldHudTriple g_FieldHud_TechRootActionMap;
extern const FieldHudTriple g_FieldHud_TechCategoryCounts;
extern unsigned char g_FieldHud_TechCanvasDescA[];
extern unsigned char g_FieldHud_TechCanvasDescB[];
extern unsigned char g_FieldHud_SaveCanvasDescA[];
extern unsigned char g_FieldHud_SaveCanvasDescB[];
extern const FieldHudPos6 g_FieldHud_AilmentBadgePos;
extern const FieldHudPos6 g_FieldHud_BuffBadgePos;
extern const FieldHudU16x4 g_FieldHud_MinimapStraightGlyphs;
extern const FieldHudU16x4 g_FieldHud_MinimapRemoteGlyphs;
extern const FieldHudU16x4 g_FieldHud_MinimapDiagGlyphs;
extern int g_FieldHud_MinimapDirOffsetX[];
extern int g_FieldHud_MinimapDirOffsetY[];
extern const FieldHudFourPairs g_FieldHud_MinimapOnePeerPos;
extern const FieldHudEightPairs g_FieldHud_MinimapTwoPeerPos;
extern const FieldHudTwelvePairs g_FieldHud_MinimapThreePeerPos;
extern unsigned char g_FieldHud_QuitCanvasDescA[];
extern unsigned char g_FieldHud_QuitCanvasDescB[];
extern int g_FieldHud_TargetItemCoords[];
extern const FieldHudU16x4 g_FieldHud_TargetEnemyAttrGlyphs;
extern unsigned char g_FieldHud_TargetCanvasDesc[];
extern unsigned short g_FieldHud_TouchBarGlyphs[];
extern unsigned char g_FieldHud_QuestCanvasDescA[];
extern unsigned char g_FieldHud_QuestCanvasDescB[];
extern unsigned char g_FieldHud_PartyMenuCanvasDesc[];
extern unsigned char g_FieldHud_OptionCanvasDesc[];
extern unsigned int g_FieldHud_PartyBarVtable[];
extern int g_FieldHud_CoreInitDispMask[];
extern int g_FieldHud_CoreExitDispMask;
extern const char g_FieldHud_CoreBgPath[];
extern int g_FieldHud_EquipSelectedBagIdx[];
extern unsigned int g_FieldHud_EquipSubStateTable[];
extern char *g_FieldHud_TechRowTables[];
extern unsigned char g_FieldHud_TechBgPath[];
extern unsigned char g_FieldHud_SaveBgPath[];
extern const char *g_FieldHud_MinimapCityFmt;
extern const char *g_FieldHud_MinimapAreaNames[];
extern char g_FieldHud_MinimapPathBuf[];
extern const char g_FieldHud_MinimapFieldFmtA[];
extern const char g_FieldHud_MinimapFieldFmtB[];
extern unsigned char g_FieldHud_QuestInfoBgPath[];
extern const char g_FieldHud_QuestInfoResPath[];
extern unsigned char g_FieldHud_PartyMenuBgPath[];
extern const char g_FieldHud_PartyMenuResPath[];
extern const char g_FieldHud_OptionMenuBgPath[];
extern void *g_FieldHud_PartyBarInst;
extern void *g_FieldHud_PaletteInst;
extern int g_FieldHud_CoreState[];
extern unsigned char g_FieldHud_StaticAtExitNode[];
extern unsigned char g_FieldHud_StaticPaletteFade[];
#ifdef OV_SELF_0212306C
extern FieldHudMagRow24 g_FieldHud_MagMenuRows[];
#elif defined(OV_SELF_02122168)
extern int g_FieldHud_MagMenuRows[][6];
#else
extern char g_FieldHud_MagMenuRows[];
#endif
extern char g_FieldHud_MagFeedTabRows[];
extern char g_FieldHud_EquipSelectedItem[];
#ifndef OV_SELF_02123EA8
extern char g_FieldHud_EquipCandidates[];
#endif
extern int g_FieldHud_EquipCandIndexCol[];
extern char g_FieldHud_EquipCandKindCol[];
extern char g_FieldHud_ItemDirectEntries[];
#ifndef OV_SELF_02125B5C
extern char g_FieldHud_ItemGroupEntries[];
#endif
extern FieldHudBgGlobal g_FieldHud_TechMenuGlobal;
extern FieldHudSaveBgGlobal g_FieldHud_SaveMenuGlobal;
extern int g_FieldHud_MinimapState[];
extern FieldHudPanelGlobal g_FieldHud_TargetHudGlobal;
extern int *g_FieldHud_TouchBarInst;
extern FieldHudQuestInfoGlobal g_FieldHud_QuestInfoGlobal;
extern FieldHudPanelGlobal g_FieldHud_PartyMenuGlobal;
extern FieldHudOptionGlobal g_FieldHud_OptionMenuGlobal;

#ifdef __cplusplus
}

/* ---- C++ member-function tables and operator-delete wrappers ---- */
struct FieldHudSubPanelObj {
    inline void operator delete(void *ptr) { psz_delete(ptr); }
    inline ~FieldHudSubPanelObj() {}
};
extern "C" FieldHudSubPanelObj *g_FieldHud_SubPanelInst;

class FieldHudEquipScope { public: int words[52]; int state; };
typedef void (FieldHudEquipScope::*FieldHudEquipActionFn)(void);
extern "C" FieldHudEquipActionFn g_FieldHud_EquipStateHandlers[];

class FieldHudEquipActor;
typedef void (FieldHudEquipActor::*FieldHudEquipWithIdxFn)(int);
typedef void (FieldHudEquipActor::*FieldHudEquipNoIdxFn)(void);
struct FieldHudEquipCandCpp {
    int item[4];
    int bag_index;
    FieldHudEquipWithIdxFn apply_with_idx;
    FieldHudEquipNoIdxFn   apply_no_idx;
    int kind;
};
#ifdef OV_SELF_02123EA8
extern "C" FieldHudEquipCandCpp g_FieldHud_EquipCandidates[];
extern "C" FieldHudEquipActor  *g_FieldHud_LocalPlayerRef;
#endif

struct FieldHudItemUnion {
    union {
        struct { FieldHudKey4 key; unsigned int vals[3]; };
        unsigned int raw[4];
    };
};
struct FieldHudItemEntryCpp {
    union {
        struct { FieldHudItemUnion item; int bag_index; };
        unsigned int raw[5];
    };
    inline FieldHudItemEntryCpp &operator=(const FieldHudItemEntryCpp &other) {
        return *OV_PTR(FieldHudItemEntryCpp *, FieldHud_ItemEntryAssign(this, &other));
    }
};
#ifdef OV_SELF_02125B5C
extern "C" FieldHudItemEntryCpp g_FieldHud_ItemGroupEntries[4][80];
#endif

class FieldHudTechScope { public: int pad[2]; int state; };
typedef void (FieldHudTechScope::*FieldHudTechActionFn)(void);
extern "C" FieldHudTechActionFn g_FieldHud_TechStateHandlers[];

class FieldHudSaveScope { public: int pad[4]; int state; };
typedef void (FieldHudSaveScope::*FieldHudSaveActionFn)(void);
extern "C" FieldHudSaveActionFn g_FieldHud_SaveStateHandlers[];

class FieldHudPartyMenuScope { public: int pad[3]; int state; };
typedef void (FieldHudPartyMenuScope::*FieldHudPartyMenuActionFn)(void);
extern "C" FieldHudPartyMenuActionFn g_FieldHud_PartyMenuStateHandlers[];
#endif

#endif /* PSZ_OV004_H */
