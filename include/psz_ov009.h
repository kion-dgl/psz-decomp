/* Readable-layer structs, constants, and symbol bridges for overlay ov009
 * (OptionMenu — online/wireless lobby, mode-select, filter, and dialog submenus).
 */
#ifndef PSZ_OV009_H
#define PSZ_OV009_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Sub-engine BG3 control register (0x0400100E) */
#define OV_REG_SUB_BG3CNT            OV_REG_U16_PTR(0x0400100eu)

/* Enum-typed boolean materialization for mwccarm parity */
typedef enum OptionMenuBool {
    OV9_BOOL_FALSE = 0,
    OV9_BOOL_TRUE  = 1
} OptionMenuBool;
#define OV9_ENUM_TEST(expr)          ((expr) ? OV9_BOOL_TRUE : OV9_BOOL_FALSE)

/* ---- Established ARM9 symbol bridges (arm9_bridges.json) ---- */
#define crt_construct_array          FUN_0200c394
#define crt_destroy_array            FUN_0200c4d4
#define crt_register_atexit          FUN_0200c594
#define FbMem_ZeroBytes              FUN_0200c938
#define NNS_G2dPushMtx               FUN_020144f0
#define NNS_G2dPopMtx                FUN_02014714
#define G10_GxSubBg0ScrPtr           FUN_0205e070
#define G10_GxSubBg1ScrPtr           FUN_0205e0c4
#define G2_GetBG0CharPtr             FUN_0205e260
#define G10_GxSubBg1CharPtr          FUN_0205e35c
#define G2_GetBG0ScrPtr              FUN_0205e464
#define AT1_MI_CpuFillFast           FUN_0206557c
#define vec16_zero                   FUN_02071d0c
#define NetSession_GetMaxPeerCount   FUN_0207315c
#define G8Lobby_GetCurrentSlot       FUN_02073198
#define ZoneCard_GetGlobalTable      FUN_020734f4
#define NetSession_GetLobbyParams    FUN_02073974
#define NetSession_GetLastErrorCode  FUN_02073bfc
#define NetSession_GetLastErrorMode  FUN_02073c08
#define PartyMgr_ResetGlobal         FUN_02084d98
#define EquipBag_GetInstance         FUN_02086e3c
#define SaveMgr_GetActiveRecord      FUN_020870c4
#define SaveSlot_CopySummaryRecord   FUN_020870e8
#define G8SaveMgr_HasLoadedProfile   FUN_02087138
#define G8Minimap_CopyBasePos        FUN_0208971c
#define ListCursor_StepDefault       FUN_0208e6b4
#define SubHudMgr_Create             FUN_020907d4
#define SubHudMgr_Destroy            FUN_020907f8
#define SubHudMgr_GetOrCreate        FUN_0209081c
#define SubHudMgr_Exists             FUN_02090834
#define G8Audio_ConfigureMode        FUN_02090848
#define FieldHudPrompt_RenderOverlays FUN_02090a28
#define G10_IconApplyDefaults        FUN_02090b44
#define SubHudSlot_SubmitSprite      FUN_02090b54
#define MsgTable_LookupPair          FUN_02093b2c
#define MsgTableMgr_GetSlot          FUN_02093c00
#define MsgTableMgr_LookupEntry      FUN_02093c1c
#define HudMgr_DestroySingleton      FUN_020a4420
#define HudSys_GetGlobalState        FUN_020a4448
#define LobbyPreview_SpawnMember     FUN_020a46c4
#define HudSlotGroup_ClearSlot       FUN_020a47bc
#define PartyHud_IsSlotOccupied      FUN_020a47f0
#define PictoChatSys_ResetSession    FUN_020a4b64
#define MenuMgr_ReleaseInactiveOwner FUN_020a4ba8
#define TouchMenu_QueueTransition    FUN_020a5000
#define PictoMode_SpawnActiveUi      FUN_020a5034
#define TouchMenuMgr_Shutdown        FUN_020a5130
#define ItemCatalog_GetCategoryLabel FUN_020ae5d8
#define ShopRangeCursor_Ctor         FUN_020af01c
#define SubBgMenu_Ctor               FUN_020b1fd8
#define SubBgMenu_DtorB              FUN_020b2194
#define TouchPad_ReadActiveSample    FUN_020b2200
#define G8PairSlot_Copy8             FUN_020b2234
#define TouchPad_ReadReleaseSample   FUN_020b2248
#define SubMapHud_RenderStatusIcons  FUN_020b2298
#define SubMapText_DrawCentered      FUN_020b2330
#define PairSlotTable_CopyEntry      FUN_020b236c
#define RoomBudget_Init              FUN_020b2380
#define G8SoundSubHandler_Init       FUN_020b3044
#define SpriteMgr_AttachObject       FUN_020b3074
#define UiV6_PromptSpriteSetVisible  FUN_020b3088
#define ZoneCard_IsEmpty             FUN_020b3bc8
#define ZoneCard_ResolveOrDefault    FUN_020b3cbc
#define psz_new                      FUN_020ba894
#define psz_delete                   FUN_020ba8ac
#define WifiRoster_GetStatusBlockPtr FUN_020c0788
#define StageAudio_PlayCue           FUN_020c193c
#define G2dResMgr_GetInstance        FUN_020c1fc8
#define G10_GfxLoadSubAsset          FUN_020c2438
#define G2dResMgr_ReleaseHandle      FUN_020c2624
#define G2dBgLayer_Ctor              FUN_020c2b50
#define UiV6_TouchMenuBaseDtor       FUN_020c2b68
#define G2dBgLayer_LoadSync          FUN_020c2b84
#define SubHudSprite_Submit          FUN_020c32b4
#define PaletteFade_Ctor             FUN_020c3564
#define PaletteFade_NullCallback     FUN_020c3578
#define PaletteFade_Reset            FUN_020c3588
#define PaletteFade_UploadBlackPltt  FUN_020c35ac
#define TextCanvas_InitFromDesc      FUN_020c35d4
#define TextLayer_DrawControlStr     FUN_020c3788
#define TextBox_CalcTileSpan         FUN_020c38c8
#define TextBoxCanvas_ClearSurface   FUN_020c38f0
#define PSZ_StrCopyPadControl1       FUN_020c3f00
#define TextFmt_Printf               FUN_020c3f90
#define PSZ_Str16_Init               FUN_020c4434

/* ---- ov009 (OptionMenu) function bridges ---- */
#define OptionMenu_GetState                    FUN_overlay_9__0211e640
#define OptionMenu_GetActiveDialogIndex        FUN_overlay_9__0211e64c
#define OptionMenu_GetDialogRecord             FUN_overlay_9__0211e670
#define OptionMenu_GetActionCode               FUN_overlay_9__0211e690
#define OptionMenu_SetFilterMasks              FUN_overlay_9__0211e6a8
#define OptionMenu_SetCursorIndex              FUN_overlay_9__0211e6b4
#define OptionMenu_IsStateReady                FUN_overlay_9__0211e6c0
#define OptionMenu_CheckReadyState             FUN_overlay_9__0211e6d0
#define OptionMenu_ResetController             FUN_overlay_9__0211e70c
#define OptionMenu_ReleaseActiveMenu           FUN_overlay_9__0211e734
#define OptionMenu_ControllerCtor              FUN_overlay_9__0211f508
#define OptionMenu_ControllerDtor              FUN_overlay_9__0211f538
#define OptionMenu_CreateStatusPromptMode2     FUN_overlay_9__0211f548
#define OptionMenu_CreateErrorDialog           FUN_overlay_9__0211f55c
#define OptionMenu_CreateFilterMenu            FUN_overlay_9__0211f574
#define OptionMenu_CreateLobbyWaitActive       FUN_overlay_9__0211f58c
#define OptionMenu_CreateLobbyWaitGuest        FUN_overlay_9__0211f5ac
#define OptionMenu_CreateLobbyWaitHost         FUN_overlay_9__0211f5c0
#define OptionMenu_CreateJoinModeMenu          FUN_overlay_9__0211f5d4
#define OptionMenu_CreateModeSelectMenu        FUN_overlay_9__0211f5ec
#define OptionMenu_CreateStatusPromptMode1     FUN_overlay_9__0211f604
#define OptionMenu_CreateStatusPromptMode0     FUN_overlay_9__0211f618
#define OptionMenu_CreateConfirmDialog         FUN_overlay_9__0211f62c
#define OptionMenu_StatusPromptCtor            FUN_overlay_9__0211f66c
#define OptionMenu_StatusPromptDtor            FUN_overlay_9__0211f6f8
#define OptionMenu_StatusPromptDeletingDtor    FUN_overlay_9__0211f70c
#define OptionMenu_StatusPromptUpdate          FUN_overlay_9__0211f728
#define OptionMenu_StatusPromptCanTransition   FUN_overlay_9__0211f790
#define OptionMenu_ModeSelectCtor              FUN_overlay_9__0211f830
#define OptionMenu_ModeSelectDtor              FUN_overlay_9__0211f870
#define OptionMenu_ModeSelectDeletingDtor      FUN_overlay_9__0211f88c
#define OptionMenu_ModeSelectConfirm           FUN_overlay_9__0211f8ac
#define OptionMenu_ModeSelectCancel            FUN_overlay_9__0211f8e0
#define OptionMenu_ModeSelectDraw              FUN_overlay_9__0211f8f0
#define OptionMenu_ConfirmDialogCtor           FUN_overlay_9__0211f968
#define OptionMenu_ConfirmDialogDtor           FUN_overlay_9__0211f99c
#define OptionMenu_ConfirmDialogDeletingDtor   FUN_overlay_9__0211f9b0
#define OptionMenu_ConfirmDialogOnTouchPress   FUN_overlay_9__0211f9cc
#define OptionMenu_ConfirmDialogOnTouchRelease FUN_overlay_9__0211fa10
#define OptionMenu_ConfirmDialogUpdate         FUN_overlay_9__0211fa54
#define OptionMenu_ConfirmDialogLoadRecord     FUN_overlay_9__0211fb18
#define OptionMenu_ConfirmDialogNeedsSwitch    FUN_overlay_9__0211fc40
#define OptionMenu_JoinModeCtor                FUN_overlay_9__0211fc58
#define OptionMenu_JoinModeDtor                FUN_overlay_9__0211fce4
#define OptionMenu_JoinModeDeletingDtor        FUN_overlay_9__0211fd00
#define OptionMenu_JoinModeConfirm             FUN_overlay_9__0211fd20
#define OptionMenu_JoinModeCancel              FUN_overlay_9__0211fd40
#define OptionMenu_JoinModeDraw                FUN_overlay_9__0211fd54
#define OptionMenu_LobbyWaitCtor               FUN_overlay_9__0211fdcc
#define OptionMenu_LobbyWaitDtor               FUN_overlay_9__0211fe78
#define OptionMenu_LobbyWaitDeletingDtor       FUN_overlay_9__0211feb4
#define OptionMenu_LobbyWaitCanStart           FUN_overlay_9__0211fef4
#define OptionMenu_LobbyWaitConfirmStart       FUN_overlay_9__0211ff14
#define OptionMenu_LobbyWaitUpdate             FUN_overlay_9__0211ff34
#define OptionMenu_LobbyWaitGetExpectedKey     FUN_overlay_9__02120110
#define OptionMenu_LobbyWaitDrawMessage        FUN_overlay_9__02120128
#define OptionMenu_LobbyWaitSelectMessage      FUN_overlay_9__02120164
#define OptionMenu_ReturnZero                  FUN_overlay_9__02120220
#define OptionMenu_SetSubBg3Control            FUN_overlay_9__02120224
#define OptionMenu_TestFlagBit                 FUN_overlay_9__02120248
#define OptionMenu_FilterMenuCtor              FUN_overlay_9__02120294
#define OptionMenu_FilterMenuDtor              FUN_overlay_9__0212046c
#define OptionMenu_FilterMenuDeletingDtor      FUN_overlay_9__021204e0
#define OptionMenu_FilterMenuConfirm           FUN_overlay_9__0212055c
#define OptionMenu_FilterMenuCancel            FUN_overlay_9__021205e0
#define OptionMenu_FilterMenuHandleInput       FUN_overlay_9__02120608
#define OptionMenu_FilterMenuDraw              FUN_overlay_9__02120670
#define OptionMenu_FilterMenuGetCell           FUN_overlay_9__021209d4
#define OptionMenu_FilterMenuDrawHeader        FUN_overlay_9__02120a04
#define OptionMenu_FilterMenuSetPhase          FUN_overlay_9__02120a38
#define OptionMenu_FilterMenuGetDiffSpriteId   FUN_overlay_9__02120a9c
#define OptionMenu_FilterMenuGetAreaSpriteId   FUN_overlay_9__02120ab8
#define OptionMenu_ErrorDialogCtor             FUN_overlay_9__02120adc
#define OptionMenu_ErrorDialogDtor             FUN_overlay_9__02120b88
#define OptionMenu_ErrorDialogDeletingDtor     FUN_overlay_9__02120b9c
#define OptionMenu_ErrorDialogUpdate           FUN_overlay_9__02120bb8
#define OptionMenu_StaticInit                  FUN_overlay_9__02120f9c

/* ---- ov009 (OptionMenu) global symbol bridges ---- */
#define g_OptionMenu_ControllerDtorThumb       DAT_overlay_9__0211f539
#define g_OptionMenu_ControllerDefaults        DAT_overlay_9__02120bd0
#define g_OptionMenu_EmptySlotHeader           DAT_overlay_9__02120bec
#define g_OptionMenu_FallbackDialogRecord      DAT_overlay_9__02120bf4
#define g_OptionMenu_ActionCodeTable           DAT_overlay_9__02120c24
#define g_OptionMenu_DialogRecordTable         DAT_overlay_9__02120c70
#define g_OptionMenu_ModeSelectGlyphs          DAT_overlay_9__02120de0
#define g_OptionMenu_EmptyPairSlot             DAT_overlay_9__02120de8
#define g_OptionMenu_JoinModeGlyphs            DAT_overlay_9__02120df4
#define g_OptionMenu_GuestWaitMsgPairs         DAT_overlay_9__02120df8
#define g_OptionMenu_HostWaitMsgPairs          DAT_overlay_9__02120e08
#define g_OptionMenu_HostPhaseMsgIds           DAT_overlay_9__02120e18
#define g_OptionMenu_GuestPhaseMsgIds          DAT_overlay_9__02120e38
#define g_OptionMenu_LobbyCanvasDesc           DAT_overlay_9__02120e58
#define g_OptionMenu_DiffSpriteIds             DAT_overlay_9__02120e90
#define g_OptionMenu_AreaDetailPos             DAT_overlay_9__02120e98
#define g_OptionMenu_AreaIconBasePos           DAT_overlay_9__02120ea0
#define g_OptionMenu_FallbackFilterCell        DAT_overlay_9__02120eb0
#define g_OptionMenu_DefaultAreaBits           DAT_overlay_9__02120eb8
#define g_OptionMenu_FilterCanvasDesc          DAT_overlay_9__02120ec4
#define g_OptionMenu_AreaSpriteBaseIds         DAT_overlay_9__02120ee4
#define g_OptionMenu_FilterGroupLayouts        DAT_overlay_9__02120f04
#define g_OptionMenu_FilterCellGrid            DAT_overlay_9__02120f34
#define g_OptionMenu_ErrorDialogKeys           DAT_overlay_9__02120f94
#define g_OptionMenu_StatusPromptVtable        DAT_overlay_9__02120fe8
#define g_OptionMenu_ModeSelectVtable          DAT_overlay_9__02121008
#define g_OptionMenu_ConfirmDialogVtable       DAT_overlay_9__02121028
#define g_OptionMenu_JoinModeVtable            DAT_overlay_9__02121048
#define g_OptionMenu_LobbyWaitVtable           DAT_overlay_9__02121068
#define g_OptionMenu_FilterAssetIds            DAT_overlay_9__02121080
#define g_OptionMenu_FilterMenuVtable          DAT_overlay_9__021210c8
#define g_OptionMenu_ErrorDialogVtable         DAT_overlay_9__021210e8
#define g_OptionMenu_ErrorFmtStr               DAT_overlay_9__02121100
#define g_OptionMenu_AtExitNode                DAT_overlay_9__02121128
#define g_OptionMenu_Controller                DAT_overlay_9__02121134
#define g_OptionMenu_ReadyContext              DAT_overlay_9__02121164

/* ---- Data structures ---- */
typedef struct OptionMenuChildVtable {
    int  reserved[5];
    void (*destroy)(void *);
} OptionMenuChildVtable;

typedef struct OptionMenuSlotHolder {
    int                    slot_mode;
    OptionMenuChildVtable **active_menu;
    int                    pair_lo;
    int                    pair_hi;
    int                    busy_flag;
} OptionMenuSlotHolder;

typedef struct OptionMenuSpriteDraw {
    unsigned short glyph_id;
    unsigned short attr_a;
    unsigned short attr_b;
    unsigned short pad;
    int            pos_x;
    int            pos_y;
} OptionMenuSpriteDraw;

typedef struct OptionMenuPromptEntry {
    short        kind;
    short        key;
    unsigned int value;
} OptionMenuPromptEntry;

typedef struct OptionMenuMsgPair {
    int group;
    int index;
} OptionMenuMsgPair;

typedef struct OptionMenuCanvasDesc {
    int words[8];
} OptionMenuCanvasDesc;

typedef struct OptionMenuWideName {
    unsigned short chars[8];
} OptionMenuWideName;

typedef struct OptionMenuAppearance {
    OptionMenuWideName char_name;
    OptionMenuWideName nick_name;
    signed char        tags[4];
    unsigned char      attrs[8];
    unsigned char      reserved[42];
    unsigned char      tail_flag;
    unsigned char      pad[13];
} OptionMenuAppearance;

typedef struct OptionMenuZoneRecord {
    unsigned char      header[20];
    OptionMenuWideName char_name;
    OptionMenuWideName nick_name;
    signed char        tags[4];
    unsigned char      attrs[8];
    unsigned char      tail_flag;
    unsigned char      pad[15];
} OptionMenuZoneRecord;

typedef struct OptionMenuFlagBitset {
    int          header[9];
    unsigned int words[8];
} OptionMenuFlagBitset;

typedef struct OptionMenuFilterCell {
    int group;
    int bit;
} OptionMenuFilterCell;

typedef struct OptionMenuFilterLayout {
    int x;
    int y;
    int dx;
    int dy;
} OptionMenuFilterLayout;

typedef struct OptionMenuFilterState {
    unsigned int header[8];
    unsigned int selected[2];
    unsigned int reserved;
    unsigned int available[2];
    unsigned int body[17];
    unsigned int phase;
} OptionMenuFilterState;

/* ---- ARM9 extern declarations ---- */
extern void  crt_construct_array(void *, int, int, void *, void *);
extern void  crt_destroy_array(void *, int, int, void (*)(void *));
extern void  crt_register_atexit(void *, void *, void *);
extern void  FbMem_ZeroBytes(void *, int);

#ifdef OV9_ARM_G2D_MTX
#pragma thumb off
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#pragma thumb on
#else
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#endif

extern void *G10_GxSubBg0ScrPtr(void);
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G2_GetBG0CharPtr(void);
extern void *G10_GxSubBg1CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
extern void  AT1_MI_CpuFillFast(int, void *, unsigned int);
extern void  vec16_zero(void *);
extern int   NetSession_GetMaxPeerCount(void);
extern int   G8Lobby_GetCurrentSlot(void);
extern const OptionMenuZoneRecord *ZoneCard_GetGlobalTable(void);
extern int   NetSession_GetLobbyParams(int *, int *, unsigned short *);
extern int   NetSession_GetLastErrorCode(void);
extern int   NetSession_GetLastErrorMode(void);
extern void  PartyMgr_ResetGlobal(void);
extern void *EquipBag_GetInstance(void);
extern unsigned char *SaveMgr_GetActiveRecord(void *);
extern int   SaveSlot_CopySummaryRecord(void *, void *);
extern int   G8SaveMgr_HasLoadedProfile(void *);
extern void  G8Minimap_CopyBasePos(void *, const void *);
extern int   ListCursor_StepDefault(void *, void *, int);
extern void  SubHudMgr_Create(void);
extern void  SubHudMgr_Destroy(void);
extern void *SubHudMgr_GetOrCreate(void);
extern int   SubHudMgr_Exists(void);
extern void  G8Audio_ConfigureMode(int);
extern void  FieldHudPrompt_RenderOverlays(void *);
extern void  G10_IconApplyDefaults(void *);
extern void  SubHudSlot_SubmitSprite(void *, void *, int);
extern void *MsgTable_LookupPair(void *, int, int);
extern void *MsgTableMgr_GetSlot(int);
extern char *MsgTableMgr_LookupEntry(int, int, int);
extern void  HudMgr_DestroySingleton(void);
extern void *HudSys_GetGlobalState(void);
extern void  LobbyPreview_SpawnMember(void *, int, void *, void *);
extern void  HudSlotGroup_ClearSlot(void *, int);
extern int   PartyHud_IsSlotOccupied(void *, int);
extern void  PictoChatSys_ResetSession(void);
extern void  MenuMgr_ReleaseInactiveOwner(void);
extern void  TouchMenu_QueueTransition(int);
extern void  PictoMode_SpawnActiveUi(void);
extern void  TouchMenuMgr_Shutdown(void);
extern char *ItemCatalog_GetCategoryLabel(int, int, int);
extern void *ShopRangeCursor_Ctor(void *, int, int);
extern void *SubBgMenu_Ctor(void *, int);
extern void  SubBgMenu_DtorB(void *);
extern int   TouchPad_ReadActiveSample(void *, void *);
extern void  G8PairSlot_Copy8(void *, const void *);
extern int   TouchPad_ReadReleaseSample(void *, void *);
extern int   SubMapHud_RenderStatusIcons(void *, void *);
extern void  SubMapText_DrawCentered(void *, const void *);
extern void  PairSlotTable_CopyEntry(void *, int, const void *);
extern void  RoomBudget_Init(void *, int, int);
extern void *G8SoundSubHandler_Init(void *);
extern void  SpriteMgr_AttachObject(void *);
extern void  UiV6_PromptSpriteSetVisible(void *, int);
extern int   ZoneCard_IsEmpty(const void *);
extern void *ZoneCard_ResolveOrDefault(const void *, int);
extern void *psz_new(unsigned int);
extern void  psz_delete(void *);
extern void *WifiRoster_GetStatusBlockPtr(void);
extern void  StageAudio_PlayCue(int, int, int, int, int);
extern void *G2dResMgr_GetInstance(void);
extern int   G10_GfxLoadSubAsset(void *, int, int, int);
extern void  G2dResMgr_ReleaseHandle(void *, void *);
extern void  G2dBgLayer_Ctor(void *);
extern void  UiV6_TouchMenuBaseDtor(void *);
extern void  G2dBgLayer_LoadSync(void *, int, int, int, int);
extern void  SubHudSprite_Submit(void *, void *);
extern void *PaletteFade_Ctor(void *);
extern void  PaletteFade_NullCallback(void *);
extern void  PaletteFade_Reset(void *);
extern void  PaletteFade_UploadBlackPltt(void *, int);
extern void  TextCanvas_InitFromDesc(void *, void *);
extern void  TextLayer_DrawControlStr(void *, const void *, int, int, int);
extern void  TextBox_CalcTileSpan(void *, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
extern char *PSZ_StrCopyPadControl1(char *, const char *, unsigned int);
extern int   TextFmt_Printf(char *, unsigned int, const char *, ...);
extern void  PSZ_Str16_Init(void *);

/* ---- ov009 extern declarations (guarded per defining file) ---- */
#ifndef OV_SELF_0211E640
extern int OptionMenu_GetState(void);
#endif
#ifndef OV_SELF_0211E64C
extern int OptionMenu_GetActiveDialogIndex(void);
#endif
#ifndef OV_SELF_0211E670
extern int *OptionMenu_GetDialogRecord(int);
#endif
#ifndef OV_SELF_0211E690
extern int OptionMenu_GetActionCode(int);
#endif
#ifndef OV_SELF_0211E6A8
extern void OptionMenu_SetFilterMasks(unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211E6B4
extern void OptionMenu_SetCursorIndex(int);
#endif
#ifndef OV_SELF_0211E6C0
extern int OptionMenu_IsStateReady(void);
#endif
extern int OptionMenu_CheckReadyState(void *);
#ifndef OV_SELF_0211E70C
extern void OptionMenu_ResetController(void *);
#endif
#ifndef OV_SELF_0211E734
extern void OptionMenu_ReleaseActiveMenu(void *);
#endif
#ifndef OV_SELF_0211F508
extern void *OptionMenu_ControllerCtor(void *);
#endif
#ifndef OV_SELF_0211F66C
extern void *OptionMenu_StatusPromptCtor(void *, int);
#endif
#ifndef OV_SELF_0211F790
extern int OptionMenu_StatusPromptCanTransition(void *, int);
#endif
#ifndef OV_SELF_0211F830
extern void *OptionMenu_ModeSelectCtor(void *, int);
#endif
#ifndef OV_SELF_0211F968
extern void *OptionMenu_ConfirmDialogCtor(void *, int);
#endif
#ifndef OV_SELF_0211FB18
extern void OptionMenu_ConfirmDialogLoadRecord(void *, int);
#endif
#ifndef OV_SELF_0211FC40
extern int OptionMenu_ConfirmDialogNeedsSwitch(void *, int);
#endif
#ifndef OV_SELF_0211FC58
extern void *OptionMenu_JoinModeCtor(void *, int);
#endif
#ifndef OV_SELF_0211FDCC
extern void *OptionMenu_LobbyWaitCtor(void *, int);
#endif
#ifndef OV_SELF_02120110
extern int OptionMenu_LobbyWaitGetExpectedKey(void *);
#endif
#ifndef OV_SELF_02120128
extern void OptionMenu_LobbyWaitDrawMessage(void *, int, int);
#endif
#ifndef OV_SELF_02120164
extern void OptionMenu_LobbyWaitSelectMessage(void *, int);
#endif
#ifndef OV_SELF_02120224
extern void OptionMenu_SetSubBg3Control(unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120248
extern int OptionMenu_TestFlagBit(void *, int);
#endif
#ifndef OV_SELF_02120294
extern void *OptionMenu_FilterMenuCtor(void *, int);
#endif
#ifndef OV_SELF_021209D4
extern const OptionMenuFilterCell *OptionMenu_FilterMenuGetCell(void *);
#endif
#ifndef OV_SELF_02120A04
extern void OptionMenu_FilterMenuDrawHeader(void *, int, const void *);
#endif
#ifndef OV_SELF_02120A38
extern void OptionMenu_FilterMenuSetPhase(void *, int);
#endif
#ifndef OV_SELF_02120A9C
extern unsigned int OptionMenu_FilterMenuGetDiffSpriteId(void *, int);
#endif
#ifndef OV_SELF_02120AB8
extern unsigned int OptionMenu_FilterMenuGetAreaSpriteId(void *, int, unsigned int);
#endif
#ifndef OV_SELF_02120ADC
extern void *OptionMenu_ErrorDialogCtor(void *, int);
#endif

/* ---- ov009 global data extern declarations ---- */
extern unsigned char             g_OptionMenu_ControllerDtorThumb[];
extern const int                 g_OptionMenu_ControllerDefaults[];
extern void                     *g_OptionMenu_EmptySlotHeader;
extern char                      g_OptionMenu_FallbackDialogRecord[];
extern void                     *g_OptionMenu_ActionCodeTable[];
extern char                      g_OptionMenu_DialogRecordTable[];
extern unsigned short            g_OptionMenu_ModeSelectGlyphs[];
extern const int                 g_OptionMenu_EmptyPairSlot[];
extern unsigned short            g_OptionMenu_JoinModeGlyphs[];
extern const OptionMenuMsgPair   g_OptionMenu_GuestWaitMsgPairs[];
extern const OptionMenuMsgPair   g_OptionMenu_HostWaitMsgPairs[];
extern const int                 g_OptionMenu_HostPhaseMsgIds[4][2];
extern const int                 g_OptionMenu_GuestPhaseMsgIds[4][2];
extern const OptionMenuCanvasDesc g_OptionMenu_LobbyCanvasDesc;
extern const unsigned short      g_OptionMenu_DiffSpriteIds[];
extern const int                 g_OptionMenu_AreaDetailPos[];
extern const int                 g_OptionMenu_AreaIconBasePos[];
extern OptionMenuFilterCell      g_OptionMenu_FallbackFilterCell;
extern const unsigned int        g_OptionMenu_DefaultAreaBits[];
extern const OptionMenuCanvasDesc g_OptionMenu_FilterCanvasDesc;
extern const unsigned int        g_OptionMenu_AreaSpriteBaseIds[];
extern const OptionMenuFilterLayout g_OptionMenu_FilterGroupLayouts[];
extern OptionMenuFilterCell      g_OptionMenu_FilterCellGrid[4][3];
extern short                     g_OptionMenu_ErrorDialogKeys[];
extern unsigned char             g_OptionMenu_StatusPromptVtable[];
extern unsigned char             g_OptionMenu_ModeSelectVtable[];
extern unsigned char             g_OptionMenu_ConfirmDialogVtable[];
extern unsigned char             g_OptionMenu_JoinModeVtable[];
extern unsigned char             g_OptionMenu_LobbyWaitVtable[];
extern const int                 g_OptionMenu_FilterAssetIds[];
extern unsigned char             g_OptionMenu_FilterMenuVtable[];
extern unsigned char             g_OptionMenu_ErrorDialogVtable[];
extern char                      g_OptionMenu_ErrorFmtStr[];
extern unsigned char             g_OptionMenu_AtExitNode[];
extern unsigned int              g_OptionMenu_Controller[];
extern unsigned char             g_OptionMenu_ReadyContext[];

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV009_H */
