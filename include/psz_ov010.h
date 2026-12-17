/* Readable-layer structs, constants, and symbol bridges for overlay ov010
 * (WifiMenu — Wi-Fi Friend Code, software keyboard, and WFC roster UI).
 */
#ifndef PSZ_OV010_H
#define PSZ_OV010_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Main/Sub engine BG control registers */
#define OV10_REG_MAIN_BG1CNT         OV_REG_U16_PTR(0x0400000au)
#define OV10_REG_MAIN_BG3CNT         OV_REG_U16_PTR(0x0400000eu)
#define OV10_REG_SUB_BG3CNT          OV_REG_U16_PTR(0x0400100eu)

/* Enum-typed boolean materialization for mwccarm parity */
typedef enum WifiMenuBool {
    OV10_BOOL_FALSE = 0,
    OV10_BOOL_TRUE  = 1
} WifiMenuBool;
#define OV10_ENUM_TEST(expr)         ((expr) ? OV10_BOOL_TRUE : OV10_BOOL_FALSE)

/* Character and key-code constants */
#define WIFI_KB_BOTTOM_KEY_BIAS      0xffc9u
#define WIFI_FULLWIDTH_DIGIT_ZERO    0xff10
#define WIFI_KB_WIDE_MODE_MASK       11u

typedef void (*WifiMenuObjCb)(void *);

/* ---- Established ARM9 symbol bridges (arm9_bridges.json) ---- */
#define crt_construct_array                  FUN_0200c394
#define crt_destroy_array                    FUN_0200c4d4
#define crt_register_atexit                  FUN_0200c594
#define FbMem_ZeroBytes                      FUN_0200c938
#define NNS_G2dPushMtx                       FUN_020144f0
#define NNS_G2dPopMtx                        FUN_02014714
#define G10_GxMainBg1ScrPtr                  FUN_0205e090
#define G10_GxSubBg1ScrPtr                   FUN_0205e0c4
#define G2_GetBG3ScrPtr                      FUN_0205e1dc
#define G2_GetBG0CharPtr                     FUN_0205e260
#define G10_GxMainBg1CharPtr                 FUN_0205e328
#define G10_GxMainBg3CharPtr                 FUN_0205e40c
#define G2_GetBG0ScrPtr                      FUN_0205e464
#define AT1_MI_CpuFill16                     FUN_020654b4
#define AT1_MI_CpuFillFast                   FUN_0206557c
#define AT1_MI_CpuFill8                      FUN_020656b8
#define vec16_zero                           FUN_02071d0c
#define SelfProfile_CopyOut                  FUN_02074504
#define GameConfig_GetMode                   FUN_02084bd4
#define G8Minimap_CopyBasePos                FUN_0208971c
#define G10_IconApplyDefaults                FUN_02090b44
#define MsgTable_LookupPair                  FUN_02093b2c
#define MsgTableMgr_GetSlot                  FUN_02093c00
#define MsgTableMgr_LookupEntry              FUN_02093c1c
#define G2_SetVisiblePlaneMask               FUN_020a45a4
#define TextLayout_CountLines                FUN_020ae5a8
#define ScrollListUi_Ctor                    FUN_020aef80
#define ShopRangeCursor_Ctor                 FUN_020af01c
#define UiDialogPanel_DtorB                  FUN_020af120
#define ScrollListUi_Update                  FUN_020af1ec
#define G8PairSlot_Copy8                     FUN_020b2234
#define G8SoundSubHandler_Init               FUN_020b3044
#define SpriteMgr_AttachObject               FUN_020b3074
#define UiV6_PromptSpriteSetVisible          FUN_020b3088
#define psz_new                              FUN_020ba894
#define psz_new_array                        FUN_020ba8a0
#define psz_delete                           FUN_020ba8ac
#define psz_delete_buf                       FUN_020ba8b4
#define Pad_IsRepeatPressed                  FUN_020bbf6c
#define WifiRoster_GetStatusBlockPtr         FUN_020c0788
#define FriendMgr_CopySelfProfile            FUN_020c0790
#define FriendMgr_BuildLocalFriendData       FUN_020c0c78
#define FriendList_RegisterByText            FUN_020c0cc0
#define FriendRoster_CountActive             FUN_020c10ec
#define WifiRoster_GetRecordByIndex          FUN_020c1138
#define WifiRoster_GetActiveRecordByOrdinal  FUN_020c1154
#define StageAudio_PlayCue                   FUN_020c193c
#define G2dResMgr_GetInstance                FUN_020c1fc8
#define SpriteBank_PurgeKey                  FUN_020c212c
#define Res2d_LoadIndexedPalette             FUN_020c23bc
#define G10_GfxLoadSubAsset                  FUN_020c2438
#define G2dResMgr_ReleaseHandle              FUN_020c2624
#define G2dBgLayer_Ctor                      FUN_020c2b50
#define UiV6_TouchMenuBaseDtor               FUN_020c2b68
#define G2dBgLayer_LoadSync                  FUN_020c2b84
#define SubHudSprite_Submit                  FUN_020c32b4
#define PaletteFade_Ctor                     FUN_020c3564
#define PaletteFade_NullCallback             FUN_020c3578
#define PaletteFade_Reset                    FUN_020c3588
#define TextCanvas_InitFromDesc              FUN_020c35d4
#define TextLayer_DrawControlStr             FUN_020c3788
#define TextLayer_DrawWideStr                FUN_020c3864
#define TextBox_CalcTileSpan                 FUN_020c38c8
#define TextBoxCanvas_ClearSurface           FUN_020c38f0
#define DWC_FriendKeyToData                  FUN_020dd468
#define G10_DwcStringToFriendKey             FUN_020dd47c

#define g_GameConfig                         DAT_0211a51c

/* ---- Cross-overlay dtor symbol bridges referenced by SoftwareKeyboard Dtor ---- */
#define WifiMenu_KbTablesDtor_Ov11           FUN_overlay_11__0211e734
#define WifiMenu_KbCursorDtor_Ov11           FUN_overlay_11__0211e7c8
#define WifiMenu_KbKeyGridDtor_Ov11          FUN_overlay_11__0211e868
#define WifiMenu_KbPageSlotDtor_Ov11         FUN_overlay_11__0211e9b0

/* ---- ov010 (WifiMenu) function bridges ---- */
#define WifiMenu_KbTables_Ctor               FUN_overlay_10__0211e640
#define WifiMenu_KbTables_Dtor               FUN_overlay_10__0211e734
#define WifiMenu_KbTables_CopyPage           FUN_overlay_10__0211e784
#define WifiMenu_KbCursor_Ctor               FUN_overlay_10__0211e7b4
#define WifiMenu_KbCursor_Dtor               FUN_overlay_10__0211e7c8
#define WifiMenu_KbCursor_DeletingDtor       FUN_overlay_10__0211e7cc
#define WifiMenu_KbCursor_SetBounds          FUN_overlay_10__0211e7d8
#define WifiMenu_KbCursor_MoveUp             FUN_overlay_10__0211e7e4
#define WifiMenu_KbCursor_MoveDown           FUN_overlay_10__0211e7f4
#define WifiMenu_KbCursor_MoveLeft           FUN_overlay_10__0211e808
#define WifiMenu_KbCursor_MoveRight          FUN_overlay_10__0211e818
#define WifiMenu_KbKeyGrid_Ctor              FUN_overlay_10__0211e82c
#define WifiMenu_KbKeyGrid_Dtor              FUN_overlay_10__0211e868
#define WifiMenu_KbKeyGrid_SetCell           FUN_overlay_10__0211e880
#define WifiMenu_KbKeyGrid_GetCell           FUN_overlay_10__0211e8ac
#define WifiMenu_KbCharMap_Dtor              FUN_overlay_10__0211e8e4
#define WifiMenu_KbCharMap_GetAt             FUN_overlay_10__0211e8e8
#define WifiMenu_KbCharMap_GetKeyChar        FUN_overlay_10__0211e904
#define WifiMenu_KbCharMap_FindChar          FUN_overlay_10__0211e914
#define WifiMenu_Kb_CreateSingleton          FUN_overlay_10__0211e93c
#define WifiMenu_Kb_DestroySingleton         FUN_overlay_10__0211e964
#define WifiMenu_KbPageSlot_Ctor             FUN_overlay_10__0211e988
#define WifiMenu_KbPageSlot_Dtor             FUN_overlay_10__0211e9b0
#define WifiMenu_Kb_Ctor                     FUN_overlay_10__0211e9b4
#define WifiMenu_KbCursor_DefaultCtor        FUN_overlay_10__0211eb8c
#define WifiMenu_Kb_Dtor                     FUN_overlay_10__0211eb98
#define WifiMenu_Kb_GetOrCreate              FUN_overlay_10__0211ec64
#define WifiMenu_Kb_ResetInput               FUN_overlay_10__0211ec8c
#define WifiMenu_Kb_SetWideText              FUN_overlay_10__0211ed1c
#define WifiMenu_Kb_CopyWideText             FUN_overlay_10__0211eda4
#define WifiMenu_Kb_Update                   FUN_overlay_10__0211ee28
#define WifiMenu_Kb_GetFinishStatus          FUN_overlay_10__0211ef10
#define WifiMenu_Kb_GetActiveKeyGrid         FUN_overlay_10__0211ef18
#define WifiMenu_Kb_GetActiveCharMap         FUN_overlay_10__0211ef48
#define WifiMenu_Kb_GetActiveCursor          FUN_overlay_10__0211efd8
#define WifiMenu_Kb_GetSelectedKeyCode       FUN_overlay_10__0211f02c
#define WifiMenu_Kb_GetPageSpriteHandle      FUN_overlay_10__0211f054
#define WifiMenu_Kb_ConfirmKey               FUN_overlay_10__0211f0c4
#define WifiMenu_Kb_CancelOrBackspace        FUN_overlay_10__0211f288
#define WifiMenu_Kb_SwitchPage               FUN_overlay_10__0211f2b4
#define WifiMenu_Kb_MoveCursor               FUN_overlay_10__0211f328
#define WifiMenu_Kb_JumpToOkButton           FUN_overlay_10__0211f3c4
#define WifiMenu_KbCursor_SetX               FUN_overlay_10__0211f3e8
#define WifiMenu_KbCursor_SetY               FUN_overlay_10__0211f3f8
#define WifiMenu_Kb_IsSelectableKey          FUN_overlay_10__0211f408
#define WifiMenu_Kb_GetCurrentCharsetId      FUN_overlay_10__0211f43c
#define WifiMenu_Kb_ConvertCharVariant       FUN_overlay_10__0211f46c
#define WifiMenu_Kb_GetTextOffsetX           FUN_overlay_10__0211f4b0
#define WifiMenu_Kb_HandleWrapUp             FUN_overlay_10__0211f4d0
#define WifiMenu_Kb_HandleWrapDown           FUN_overlay_10__0211f5a8
#define WifiMenu_Kb_HasNonSpaceText          FUN_overlay_10__0211f680
#define WifiMenu_Kb_InitGraphics             FUN_overlay_10__0211f70c
#define WifiMenu_Kb_ReloadPageSprite         FUN_overlay_10__0211f824
#define WifiMenu_Kb_ReleaseGraphics          FUN_overlay_10__0211f878
#define WifiMenu_Kb_Render                   FUN_overlay_10__0211f8e8
#define WifiMenu_Panel_Ctor                  FUN_overlay_10__0211fc88
#define WifiMenu_Panel_Dtor                  FUN_overlay_10__0211fe40
#define WifiMenu_Panel_DrawRowButtons        FUN_overlay_10__0211feb8
#define WifiMenu_Panel_DrawPromptBox         FUN_overlay_10__0211ff08
#define WifiMenu_Panel_DrawTitleText         FUN_overlay_10__0211ff68
#define WifiMenu_Panel_DrawBodyText          FUN_overlay_10__0211ff88
#define WifiMenu_Panel_DrawCenteredBody      FUN_overlay_10__0211ffa8
#define WifiMenu_Panel_InitGraphics          FUN_overlay_10__0211fff0
#define WifiMenu_Panel_SetMainBg1Control     FUN_overlay_10__0212008c
#define WifiMenu_Panel_InitTextCanvas        FUN_overlay_10__021200b8
#define WifiMenu_Panel_ReleaseGraphics       FUN_overlay_10__02120128
#define WifiMenu_StatusPanel_GetInterface    FUN_overlay_10__0212016c
#define WifiMenu_StatusPanel_GetInstance     FUN_overlay_10__0212017c
#define WifiMenu_StatusPanel_Create          FUN_overlay_10__02120188
#define WifiMenu_StatusPanel_Destroy         FUN_overlay_10__021201ac
#define WifiMenu_StatusPanel_Render          FUN_overlay_10__021201cc
#define WifiMenu_StatusPanel_Ctor            FUN_overlay_10__0212020c
#define WifiMenu_StatusPanel_Dtor            FUN_overlay_10__02120244
#define WifiMenu_StatusPanel_DeletingDtor    FUN_overlay_10__02120250
#define WifiMenu_StatusPanel_SetTitle        FUN_overlay_10__02120264
#define WifiMenu_StatusPanel_SetBody         FUN_overlay_10__02120284
#define WifiMenu_StatusPanel_FreeInterface   FUN_overlay_10__021202e4
#define WifiMenu_FriendAction_Ctor           FUN_overlay_10__02120348
#define WifiMenu_FriendAction_Dtor           FUN_overlay_10__021203c8
#define WifiMenu_FriendAction_DeletingDtor   FUN_overlay_10__021203d4
#define WifiMenu_FriendAction_ShowOptions    FUN_overlay_10__021203e8
#define WifiMenu_FriendAction_ShowDelete     FUN_overlay_10__02120468
#define WifiMenu_FriendAction_Confirm        FUN_overlay_10__02120520
#define WifiMenu_FriendAction_Cancel         FUN_overlay_10__0212057c
#define WifiMenu_FriendAction_Update         FUN_overlay_10__021205a4
#define WifiMenu_FcInput_SetSubBg3Control    FUN_overlay_10__021206ac
#define WifiMenu_FcInput_Ctor                FUN_overlay_10__021206d0
#define WifiMenu_FcInput_Dtor                FUN_overlay_10__021207a8
#define WifiMenu_FcInput_DeletingDtor        FUN_overlay_10__0212081c
#define WifiMenu_FcInput_MoveCursor          FUN_overlay_10__02120898
#define WifiMenu_FcInput_ConfirmKey          FUN_overlay_10__02120930
#define WifiMenu_FcInput_CancelOrBackspace   FUN_overlay_10__02120a74
#define WifiMenu_FcInput_Render              FUN_overlay_10__02120aa0
#define WifiMenu_FcInput_ValidateCode        FUN_overlay_10__02120b7c
#define WifiMenu_FcInput_ClearDigits         FUN_overlay_10__02120bbc
#define WifiMenu_FcInput_RedrawDigits        FUN_overlay_10__02120bd0
#define WifiMenu_FcInput_RefreshPrompt       FUN_overlay_10__02120c20
#define WifiMenu_NameEntry_Ctor              FUN_overlay_10__02120c78
#define WifiMenu_NameEntry_Dtor              FUN_overlay_10__02120cec
#define WifiMenu_NameEntry_DeletingDtor      FUN_overlay_10__02120d00
#define WifiMenu_NameEntry_MoveCursor        FUN_overlay_10__02120d1c
#define WifiMenu_NameEntry_Confirm           FUN_overlay_10__02120d3c
#define WifiMenu_NameEntry_Cancel            FUN_overlay_10__02120d94
#define WifiMenu_NameEntry_Update            FUN_overlay_10__02120db0
#define WifiMenu_NameEntry_RefreshPrompt     FUN_overlay_10__02120ef4
#define WifiMenu_RequestReturnMain           FUN_overlay_10__02120f68
#define WifiMenu_RequestReturnFriendList     FUN_overlay_10__02120f78
#define WifiMenu_SaveLocalNickname           FUN_overlay_10__02120f88
#define WifiMenu_CopyWideName10              FUN_overlay_10__02120fb4
#define WifiMenu_SaveNewFriendName           FUN_overlay_10__02120fd4
#define WifiMenu_SaveFriendNickname          FUN_overlay_10__02121010
#define WifiMenu_IsRosterDirty               FUN_overlay_10__0212104c
#define WifiMenu_SetPendingFriendCode        FUN_overlay_10__02121060
#define WifiMenu_GetPendingFriendCode        FUN_overlay_10__0212106c
#define WifiMenu_SetSelectedFriendIndex      FUN_overlay_10__02121078
#define WifiMenu_SetSubmenuCursor            FUN_overlay_10__02121084
#define WifiMenu_RequestSortToggle           FUN_overlay_10__02121090
#define WifiMenu_Controller_Reset            FUN_overlay_10__021210d8
#define WifiMenu_Controller_ReleaseMenu      FUN_overlay_10__02121110
#define WifiMenu_Controller_Ctor             FUN_overlay_10__021217a4
#define WifiMenu_Controller_Dtor             FUN_overlay_10__021217d0
#define WifiMenu_FriendList_Ctor             FUN_overlay_10__021217e0
#define WifiMenu_FriendList_Dtor             FUN_overlay_10__02121800
#define WifiMenu_FriendList_DeletingDtor     FUN_overlay_10__0212180c
#define WifiMenu_FriendList_Confirm          FUN_overlay_10__02121820
#define WifiMenu_FriendList_Cancel           FUN_overlay_10__02121854
#define WifiMenu_FriendList_Update           FUN_overlay_10__02121860
#define WifiMenu_ProfileMenu_Ctor            FUN_overlay_10__021218a4
#define WifiMenu_ProfileMenu_Dtor            FUN_overlay_10__02121930
#define WifiMenu_ProfileMenu_DeletingDtor    FUN_overlay_10__0212193c
#define WifiMenu_ProfileMenu_Confirm         FUN_overlay_10__02121950
#define WifiMenu_ProfileMenu_Cancel          FUN_overlay_10__02121994
#define WifiMenu_ProfileMenu_Update          FUN_overlay_10__021219f4
#define WifiMenu_InfoCard_GetPtr             FUN_overlay_10__02121ac8
#define WifiMenu_InfoCard_GetInstance        FUN_overlay_10__02121ad4
#define WifiMenu_InfoCard_Create             FUN_overlay_10__02121ae0
#define WifiMenu_InfoCard_Destroy            FUN_overlay_10__02121b04
#define WifiMenu_InfoCard_Render             FUN_overlay_10__02121b24
#define WifiMenu_InfoCard_ShowLocal          FUN_overlay_10__02121bb8
#define WifiMenu_InfoCard_ShowFriend         FUN_overlay_10__02121ca0
#define WifiMenu_InfoCard_FormatCode         FUN_overlay_10__02121d64
#define WifiMenu_InfoCard_SetSubBg3Control   FUN_overlay_10__02121d94
#define WifiMenu_InfoCard_Ctor               FUN_overlay_10__02121db8
#define WifiMenu_CreateLocalNameEntry        FUN_overlay_10__02121fd4
#define WifiMenu_CreateNewFriendNameEntry    FUN_overlay_10__02121fec
#define WifiMenu_CreateFriendCodeInput       FUN_overlay_10__02122004
#define WifiMenu_CreateEditFriendNameEntry   FUN_overlay_10__0212201c
#define WifiMenu_CreateFriendActionMenu      FUN_overlay_10__02122034
#define WifiMenu_CreateFriendListMenu        FUN_overlay_10__02122050
#define WifiMenu_CreateProfileMenu           FUN_overlay_10__02122068
#define WifiMenu_DispatchFactory             FUN_overlay_10__02122084
#define WifiMenu_DispatchCleanup             FUN_overlay_10__021220bc
#define WifiMenu_StaticInit                  FUN_overlay_10__02122438

/* ---- ov010 global data bridges ---- */
#define g_WifiMenu_KbCursorDtorThumb         DAT_overlay_10__0211e7c9
#define g_WifiMenu_KbAssetDir                DAT_overlay_10__02122118
#define g_WifiMenu_KbBottomBarKeys           DAT_overlay_10__02122124
#define g_WifiMenu_KbSpriteNamesDefault      DAT_overlay_10__02122138
#define g_WifiMenu_KbSpriteNamesWide         DAT_overlay_10__02122178
#define g_WifiMenu_KbPageCharCounts          DAT_overlay_10__02122198
#define g_WifiMenu_KbPageTableSet            DAT_overlay_10__021221b0
#define g_WifiMenu_KbCanvasDesc              DAT_overlay_10__021221c8
#define g_WifiMenu_KbSideColumnKeys          DAT_overlay_10__021221e8
#define g_WifiMenu_PanelCanvasDesc           DAT_overlay_10__02122228
#define g_WifiMenu_FriendActionLabels        DAT_overlay_10__02122248
#define g_WifiMenu_FcPromptModes             DAT_overlay_10__02122268
#define g_WifiMenu_FcPromptMsgIds            DAT_overlay_10__02122278
#define g_WifiMenu_FcCanvasDesc              DAT_overlay_10__02122288
#define g_WifiMenu_NameEntryPromptModes      DAT_overlay_10__021222a8
#define g_WifiMenu_NameEntryTitleMsgIds      DAT_overlay_10__021222b0
#define g_WifiMenu_NameEntryDescMsgIds       DAT_overlay_10__021222bc
#define g_WifiMenu_ControllerDefaults        DAT_overlay_10__021222d4
#define g_WifiMenu_EmptyPairSlot             DAT_overlay_10__0212234c
#define g_WifiMenu_ProfileMenuLabels         DAT_overlay_10__02122354
#define g_WifiMenu_InfoCardIconPos1          DAT_overlay_10__02122370
#define g_WifiMenu_InfoCardIconPos2          DAT_overlay_10__02122378
#define g_WifiMenu_InfoCardIconPos0          DAT_overlay_10__02122380
#define g_WifiMenu_InfoCardCodeCanvasDesc    DAT_overlay_10__02122388
#define g_WifiMenu_InfoCardNameCanvasDesc    DAT_overlay_10__021223a8
#define g_WifiMenu_CleanupTable              DAT_overlay_10__021223c8
#define g_WifiMenu_FactoryTable              DAT_overlay_10__02122400
#define g_WifiMenu_KbFallbackBlock           DAT_overlay_10__02122460
#define g_WifiMenu_KbFallbackCharMap         DAT_overlay_10__02122464
#define g_WifiMenu_KbFallbackCursor          DAT_overlay_10__0212247c
#define g_WifiMenu_KbModeConfigTable         DAT_overlay_10__02122490
#define g_WifiMenu_KbModeCharsetTable        DAT_overlay_10__02122494
#define g_WifiMenu_KbCursorVtable            DAT_overlay_10__021224c8
#define g_WifiMenu_PanelAssetDir             DAT_overlay_10__02122b08
#define g_WifiMenu_PanelSpriteNames          DAT_overlay_10__02122b0c
#define g_WifiMenu_PanelVtable               DAT_overlay_10__02122b1c
#define g_WifiMenu_PanelBgName               DAT_overlay_10__02122b7c
#define g_WifiMenu_StatusPanelBaseIfaceVtbl  DAT_overlay_10__02122ba4
#define g_WifiMenu_StatusPanelVtable         DAT_overlay_10__02122bb8
#define g_WifiMenu_StatusPanelIfaceVtable    DAT_overlay_10__02122bcc
#define g_WifiMenu_FriendActionVtable        DAT_overlay_10__02122be0
#define g_WifiMenu_FriendActionCursorVtable  DAT_overlay_10__02122bfc
#define g_WifiMenu_FcAssetName               DAT_overlay_10__02122c14
#define g_WifiMenu_FcKeypadMap               DAT_overlay_10__02122c18
#define g_WifiMenu_FcInputVtable             DAT_overlay_10__02122c50
#define g_WifiMenu_FcBgName                  DAT_overlay_10__02122c68
#define g_WifiMenu_NameEntryVtable           DAT_overlay_10__02122c8c
#define g_WifiMenu_FriendListVtable          DAT_overlay_10__02122cac
#define g_WifiMenu_ProfileMenuVtable         DAT_overlay_10__02122cd8
#define g_WifiMenu_ProfileMenuCursorVtable   DAT_overlay_10__02122cf4
#define g_WifiMenu_InfoCardAssetName         DAT_overlay_10__02122d0c
#define g_WifiMenu_InfoCardVtable            DAT_overlay_10__02122d18
#define g_WifiMenu_InfoCardBgName            DAT_overlay_10__02122d40
#define g_WifiMenu_KbGlobals                 DAT_overlay_10__02122d60
#define g_WifiMenu_KbCharMapAtExitNode       DAT_overlay_10__02122d6c
#define g_WifiMenu_KbCursorAtExitNode        DAT_overlay_10__02122d78
#define g_WifiMenu_StatusPanel               DAT_overlay_10__02122d84
#define g_WifiMenu_ControllerAtExitNode      DAT_overlay_10__02122d98
#define g_WifiMenu_Controller                DAT_overlay_10__02122da4
#define g_WifiMenu_InfoCard                  DAT_overlay_10__02122e00

/* ---- Typed domain structs ---- */
typedef struct WifiMenuSpriteDesc {
    unsigned short glyph;
    unsigned short attr;
    unsigned short priority;
    unsigned short pad;
    unsigned int   x;
    unsigned int   y;
} WifiMenuSpriteDesc;

typedef struct WifiMenuCanvasDesc {
    unsigned int words[8];
} WifiMenuCanvasDesc;

typedef struct WifiMenuEvent {
    unsigned short type;
    unsigned short kind;
    unsigned int   payload;
} WifiMenuEvent;

typedef struct WifiMenuKbTableSet {
    unsigned int *pages[6];
} WifiMenuKbTableSet;

typedef struct WifiMenuKbTables {
    void *keyGrids[6];
    void *charMaps[6][4];
} WifiMenuKbTables;

typedef struct WifiMenuKbCursor {
    unsigned int vtable;
    int          width;
    int          height;
    int          curX;
    int          curY;
} WifiMenuKbCursor;

typedef struct WifiMenuKbKeyGrid {
    unsigned short *cells;
    int             width;
    int             height;
} WifiMenuKbKeyGrid;

typedef struct WifiMenuKbCharMap {
    unsigned short *chars;
    int             count;
} WifiMenuKbCharMap;

typedef struct WifiMenuKbPageSlot {
    void *keyGrid;
    void *charMaps[4];
    int   activeVariant;
} WifiMenuKbPageSlot;

typedef struct WifiMenuKbFallbackBlock {
    void *bgAssetName;
    int   fallbackChars;
    int   fallbackCount;
} WifiMenuKbFallbackBlock;

typedef struct WifiMenuKbGlobals {
    unsigned int cursorGuard;
    void        *instance;
    unsigned int charMapGuard;
} WifiMenuKbGlobals;

typedef struct WifiMenuBgLayerRes {
    unsigned char pad[0x50];
    OvVu32        charSize;
    OvVu32        screenSize;
} WifiMenuBgLayerRes;

typedef struct WifiMenuVtableDestroy1 WifiMenuVtableDestroy1;
typedef struct WifiMenuObjDestroy1 {
    WifiMenuVtableDestroy1 *vtable;
} WifiMenuObjDestroy1;
struct WifiMenuVtableDestroy1 {
    void                *reserved[1];
    WifiMenuObjDestroy1 *(*destroy)(WifiMenuObjDestroy1 *);
};

typedef struct WifiMenuVtableDestroy2 WifiMenuVtableDestroy2;
typedef struct WifiMenuObjDestroy2 {
    WifiMenuVtableDestroy2 *vtable;
} WifiMenuObjDestroy2;
struct WifiMenuVtableDestroy2 {
    void                *reserved[2];
    WifiMenuObjDestroy2 *(*destroy)(WifiMenuObjDestroy2 *);
};

typedef struct WifiMenuVtableDestroy5 WifiMenuVtableDestroy5;
typedef struct WifiMenuObjDestroy5 {
    WifiMenuVtableDestroy5 *vtable;
} WifiMenuObjDestroy5;
struct WifiMenuVtableDestroy5 {
    void                *reserved[5];
    WifiMenuObjDestroy5 *(*destroy)(WifiMenuObjDestroy5 *);
};

typedef struct WifiMenuWideName9 {
    unsigned short chars[9];
} WifiMenuWideName9;

typedef struct WifiMenuNameEntry {
    unsigned int vtable;
    int          state;
    int          mode;
    int          friendIndex;
    int          inputHandled;
} WifiMenuNameEntry;

typedef struct WifiMenuFcInput {
    unsigned char padHead[0x48];
    int           phase;
    int           digitCount;
    short         cursorX;
    short         cursorY;
    int           caretTimer;
    signed char   digits[12];
} WifiMenuFcInput;

typedef struct WifiMenuActiveSlot {
    int   menuId;
    void *menuObj;
    int   pairLo;
    int   pairHi;
    int   reserved;
} WifiMenuActiveSlot;

typedef struct WifiMenuController {
    int                state;
    int                submenuCursor;
    int                prevState;
    int                rosterDirty;
    int                actionFlags;
    int                selectedFriendIndex;
    int                activeDialogIndex;
    char               localFriendData[16];
    unsigned long long pendingFriendCode;
    int                returnTarget;
    int                returnRequested;
    int                pendingParamA;
    int                pendingParamB;
    int                sortToggleRequested;
    WifiMenuActiveSlot activeMenu;
} WifiMenuController;

typedef void *(*WifiMenuFactoryFn)(unsigned int);
typedef void  (*WifiMenuCleanupFn)(void);

/* ---- ARM9 extern declarations ---- */
#ifdef OV10_ARM_CALLS
#pragma thumb off
extern void  crt_construct_array(void *, unsigned int, unsigned int, void (*)(void *), void (*)(void *));
extern void  crt_register_atexit(void *, void (*)(void *), void *);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
extern void *G10_GxMainBg1ScrPtr(void);
extern void *G10_GxSubBg1ScrPtr(void);
#ifdef OV10_BG0_WITH_ARG
extern void *G2_GetBG0CharPtr(void *);
extern void *G2_GetBG0ScrPtr(void *);
#else
extern void *G2_GetBG0CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
#endif
extern void *G10_GxMainBg1CharPtr(void);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
#pragma thumb on
#else
extern void  crt_construct_array(void *, unsigned int, unsigned int, void (*)(void *), void (*)(void *));
extern void  crt_register_atexit(void *, void (*)(void *), void *);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
extern void *G10_GxMainBg1ScrPtr(void);
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G2_GetBG0CharPtr(void);
extern void *G10_GxMainBg1CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
#endif

extern void  crt_destroy_array(void *, unsigned int, unsigned int, void (*)(void *));
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
extern void  vec16_zero(void *);
extern void  SelfProfile_CopyOut(void *, const void *);
extern unsigned int GameConfig_GetMode(void *);
extern void  G8Minimap_CopyBasePos(void *, const void *);
extern void  G10_IconApplyDefaults(void *);
extern void *MsgTable_LookupPair(void *, int, int);
extern void *MsgTableMgr_GetSlot(int);
extern void *MsgTableMgr_LookupEntry(int, int, int);
extern void  G2_SetVisiblePlaneMask(unsigned int);
extern int   TextLayout_CountLines(void *);
extern void *ScrollListUi_Ctor(void *, unsigned int, unsigned int);
extern void *ShopRangeCursor_Ctor(void *, int, int);
extern void  UiDialogPanel_DtorB(void *);
extern int   ScrollListUi_Update(void *, unsigned int);
extern void  G8PairSlot_Copy8(void *, const void *);
extern void *G8SoundSubHandler_Init(void *);
extern void *SpriteMgr_AttachObject(void *);
extern void  UiV6_PromptSpriteSetVisible(void *, unsigned int);
extern void *psz_new(unsigned int);
extern void *psz_new_array(unsigned int);
extern void  psz_delete(void *);
extern void  psz_delete_buf(void *);
extern int   Pad_IsRepeatPressed(unsigned int);
extern const unsigned short *WifiRoster_GetStatusBlockPtr(void);
extern int   FriendMgr_CopySelfProfile(const void *);
extern int   FriendMgr_BuildLocalFriendData(void *);
extern int   FriendList_RegisterByText(void *, int);
extern int   FriendRoster_CountActive(void);
extern char *WifiRoster_GetRecordByIndex(int);
extern char *WifiRoster_GetActiveRecordByOrdinal(int);
extern void  StageAudio_PlayCue(int, int, int, int, int);
extern void *G2dResMgr_GetInstance(void);
extern void  SpriteBank_PurgeKey(void *, int);
extern void  Res2d_LoadIndexedPalette(void *, void *, int);
extern int   G10_GfxLoadSubAsset(void *, const void *, const void *, int);
extern void  G2dResMgr_ReleaseHandle(void *, void *);
extern void *G2dBgLayer_Ctor(void *);
extern void *UiV6_TouchMenuBaseDtor(void *);
extern void  G2dBgLayer_LoadSync(void *, const void *, unsigned int, unsigned int, unsigned int);
extern void  SubHudSprite_Submit(void *, unsigned int);
extern void *PaletteFade_Ctor(void *);
extern void  PaletteFade_NullCallback(void *);
extern void  PaletteFade_Reset(void *);
extern void  TextCanvas_InitFromDesc(void *, const void *);
extern void  TextLayer_DrawControlStr(void *, const void *, int, int, int);
extern void  TextLayer_DrawWideStr(void *, const void *, int, int, int);
extern int   TextBox_CalcTileSpan(void *, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
#ifdef OV10_FRIENDKEY_SPLIT
extern void  DWC_FriendKeyToData(void *, int, int);
#else
extern unsigned int DWC_FriendKeyToData(void *, unsigned long long);
#endif
extern unsigned long long G10_DwcStringToFriendKey(char *);

extern char g_GameConfig[];

/* ---- Cross-overlay dtor extern declarations ---- */
extern void *WifiMenu_KbTablesDtor_Ov11(void *);
extern void  WifiMenu_KbCursorDtor_Ov11(void *);
extern void *WifiMenu_KbKeyGridDtor_Ov11(void *);
extern void  WifiMenu_KbPageSlotDtor_Ov11(void *);

/* ---- ov010 function extern declarations (guarded per defining file) ---- */
#ifndef OV_SELF_0211E640
extern void *WifiMenu_KbTables_Ctor(void *);
#endif
#ifndef OV_SELF_0211E734
extern void *WifiMenu_KbTables_Dtor(void *);
#endif
#ifndef OV_SELF_0211E784
extern void  WifiMenu_KbTables_CopyPage(void *, void *, int);
#endif
#ifndef OV_SELF_0211E7B4
extern void *WifiMenu_KbCursor_Ctor(void *, unsigned int, unsigned int);
#endif
extern void  WifiMenu_KbCursor_Dtor(void *);
#ifndef OV_SELF_0211E7CC
extern void *WifiMenu_KbCursor_DeletingDtor(void *);
#endif
#ifndef OV_SELF_0211E7D8
extern void *WifiMenu_KbCursor_SetBounds(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211E7E4
extern void  WifiMenu_KbCursor_MoveUp(void *);
#endif
#ifndef OV_SELF_0211E7F4
extern void *WifiMenu_KbCursor_MoveDown(void *);
#endif
#ifndef OV_SELF_0211E808
extern void  WifiMenu_KbCursor_MoveLeft(void *);
#endif
#ifndef OV_SELF_0211E818
extern void *WifiMenu_KbCursor_MoveRight(void *);
#endif
#ifndef OV_SELF_0211E82C
extern void *WifiMenu_KbKeyGrid_Ctor(void *, int, int, void *);
#endif
#ifndef OV_SELF_0211E868
extern void *WifiMenu_KbKeyGrid_Dtor(void *);
#endif
#ifndef OV_SELF_0211E880
extern void  WifiMenu_KbKeyGrid_SetCell(void *, int, int, unsigned int);
#endif
#ifndef OV_SELF_0211E8AC
extern unsigned short WifiMenu_KbKeyGrid_GetCell(void *, int, int);
#endif
extern void  WifiMenu_KbCharMap_Dtor(void *);
#ifndef OV_SELF_0211E8E8
extern unsigned int WifiMenu_KbCharMap_GetAt(void *, int);
#endif
#ifndef OV_SELF_0211E904
extern unsigned int WifiMenu_KbCharMap_GetKeyChar(void *, unsigned int);
#endif
#ifndef OV_SELF_0211E914
extern int   WifiMenu_KbCharMap_FindChar(void *, unsigned short);
#endif
#ifndef OV_SELF_0211E93C
extern void  WifiMenu_Kb_CreateSingleton(const void *);
#endif
#ifndef OV_SELF_0211E964
extern void  WifiMenu_Kb_DestroySingleton(void);
#endif
#ifndef OV_SELF_0211E988
extern void *WifiMenu_KbPageSlot_Ctor(void *);
#endif
extern void  WifiMenu_KbPageSlot_Dtor(void *);
#ifndef OV_SELF_0211E9B4
extern void *WifiMenu_Kb_Ctor(void *, const void *);
#endif
extern void  WifiMenu_KbCursor_DefaultCtor(void *);
#ifndef OV_SELF_0211EB98
extern void *WifiMenu_Kb_Dtor(void *);
#endif
#ifndef OV_SELF_0211EC64
extern void *WifiMenu_Kb_GetOrCreate(void);
#endif
#ifndef OV_SELF_0211EC8C
extern void  WifiMenu_Kb_ResetInput(void *, int);
#endif
#ifndef OV_SELF_0211ED1C
extern void  WifiMenu_Kb_SetWideText(void *, void *, int);
#endif
#ifndef OV_SELF_0211EDA4
extern int   WifiMenu_Kb_CopyWideText(void *, void *, int);
#endif
#ifndef OV_SELF_0211EE28
extern int   WifiMenu_Kb_Update(void *);
#endif
#ifndef OV_SELF_0211EF10
extern unsigned int WifiMenu_Kb_GetFinishStatus(void *);
#endif
#ifndef OV_SELF_0211EF18
extern void *WifiMenu_Kb_GetActiveKeyGrid(void *);
#endif
#ifndef OV_SELF_0211EF48
extern void *WifiMenu_Kb_GetActiveCharMap(void *, int);
#endif
#ifndef OV_SELF_0211EFD8
extern WifiMenuKbCursor *WifiMenu_Kb_GetActiveCursor(void *);
#endif
#ifndef OV_SELF_0211F02C
extern unsigned int WifiMenu_Kb_GetSelectedKeyCode(void *);
#endif
#ifndef OV_SELF_0211F054
extern int   WifiMenu_Kb_GetPageSpriteHandle(void *);
#endif
#ifndef OV_SELF_0211F0C4
extern int   WifiMenu_Kb_ConfirmKey(void *);
#endif
#ifndef OV_SELF_0211F288
extern int   WifiMenu_Kb_CancelOrBackspace(void *);
#endif
#ifndef OV_SELF_0211F2B4
extern int   WifiMenu_Kb_SwitchPage(void *, int);
#endif
#ifndef OV_SELF_0211F328
extern int   WifiMenu_Kb_MoveCursor(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F3C4
extern void  WifiMenu_Kb_JumpToOkButton(void *);
#endif
#ifndef OV_SELF_0211F3E8
extern void  WifiMenu_KbCursor_SetX(void *, int);
#endif
#ifndef OV_SELF_0211F3F8
extern void  WifiMenu_KbCursor_SetY(void *, int);
#endif
#ifndef OV_SELF_0211F408
extern int   WifiMenu_Kb_IsSelectableKey(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F43C
extern int   WifiMenu_Kb_GetCurrentCharsetId(void *);
#endif
extern unsigned int WifiMenu_Kb_ConvertCharVariant(void *, unsigned int, int, int);
#ifndef OV_SELF_0211F4B0
extern int   WifiMenu_Kb_GetTextOffsetX(void *);
#endif
#ifndef OV_SELF_0211F4D0
extern int   WifiMenu_Kb_HandleWrapUp(void *, int, int);
#endif
#ifndef OV_SELF_0211F5A8
extern int   WifiMenu_Kb_HandleWrapDown(void *, int, int);
#endif
#ifndef OV_SELF_0211F680
extern int   WifiMenu_Kb_HasNonSpaceText(void *);
#endif
#ifndef OV_SELF_0211F70C
extern void  WifiMenu_Kb_InitGraphics(void *);
#endif
#ifndef OV_SELF_0211F824
extern void  WifiMenu_Kb_ReloadPageSprite(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211F878
extern void  WifiMenu_Kb_ReleaseGraphics(void *);
#endif
#ifndef OV_SELF_0211F8E8
extern void  WifiMenu_Kb_Render(void *);
#endif
#ifndef OV_SELF_0211FC88
extern void *WifiMenu_Panel_Ctor(void *, int);
#endif
#ifndef OV_SELF_0211FE40
extern void *WifiMenu_Panel_Dtor(void *);
#endif
#ifndef OV_SELF_0211FEB8
extern void  WifiMenu_Panel_DrawRowButtons(void *, int, int);
#endif
#ifndef OV_SELF_0211FF08
extern void  WifiMenu_Panel_DrawPromptBox(void *, int);
#endif
#ifndef OV_SELF_0211FF68
extern void  WifiMenu_Panel_DrawTitleText(void *, const void *, int, int);
#endif
#ifndef OV_SELF_0211FF88
extern void  WifiMenu_Panel_DrawBodyText(void *, const void *, int, int);
#endif
#ifndef OV_SELF_0211FFA8
extern void  WifiMenu_Panel_DrawCenteredBody(void *, void *, int);
#endif
#ifndef OV_SELF_0211FFF0
extern void  WifiMenu_Panel_InitGraphics(void *);
#endif
#ifndef OV_SELF_0212008C
extern void  WifiMenu_Panel_SetMainBg1Control(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021200B8
extern void  WifiMenu_Panel_InitTextCanvas(void *, void *, int, int, int, int, int);
#endif
#ifndef OV_SELF_02120128
extern void  WifiMenu_Panel_ReleaseGraphics(void *);
#endif
#ifndef OV_SELF_0212016C
extern void *WifiMenu_StatusPanel_GetInterface(void);
#endif
#ifndef OV_SELF_0212017C
extern void *WifiMenu_StatusPanel_GetInstance(void);
#endif
#ifndef OV_SELF_02120188
extern void  WifiMenu_StatusPanel_Create(void);
#endif
#ifndef OV_SELF_021201AC
extern void  WifiMenu_StatusPanel_Destroy(void);
#endif
#ifndef OV_SELF_021201CC
extern void  WifiMenu_StatusPanel_Render(void *);
#endif
#ifndef OV_SELF_0212020C
extern void *WifiMenu_StatusPanel_Ctor(void *);
#endif
#ifndef OV_SELF_02120244
extern void *WifiMenu_StatusPanel_Dtor(void *);
#endif
#ifndef OV_SELF_02120250
extern void *WifiMenu_StatusPanel_DeletingDtor(void *);
#endif
#ifndef OV_SELF_02120264
extern void  WifiMenu_StatusPanel_SetTitle(void *, const void *);
#endif
#ifndef OV_SELF_02120284
extern void  WifiMenu_StatusPanel_SetBody(void *, void *);
#endif
#ifndef OV_SELF_021202E4
extern void *WifiMenu_StatusPanel_FreeInterface(void *);
#endif
#ifndef OV_SELF_02120348
extern void *WifiMenu_FriendAction_Ctor(void *, int);
#endif
#ifndef OV_SELF_021203C8
extern void *WifiMenu_FriendAction_Dtor(void *);
#endif
#ifndef OV_SELF_021203D4
extern void *WifiMenu_FriendAction_DeletingDtor(void *);
#endif
#ifndef OV_SELF_021203E8
extern void  WifiMenu_FriendAction_ShowOptions(void *);
#endif
#ifndef OV_SELF_02120468
extern void  WifiMenu_FriendAction_ShowDelete(void *);
#endif
#ifndef OV_SELF_021205A4
extern int   WifiMenu_FriendAction_Update(void *);
#endif
#ifndef OV_SELF_021206AC
extern void  WifiMenu_FcInput_SetSubBg3Control(unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021206D0
extern void *WifiMenu_FcInput_Ctor(void *, unsigned int);
#endif
#ifndef OV_SELF_021207A8
extern void *WifiMenu_FcInput_Dtor(void *);
#endif
#ifndef OV_SELF_0212081C
extern void *WifiMenu_FcInput_DeletingDtor(void *);
#endif
#ifndef OV_SELF_02120898
extern int   WifiMenu_FcInput_MoveCursor(void *, int, unsigned int);
#endif
#ifndef OV_SELF_02120930
extern int   WifiMenu_FcInput_ConfirmKey(void *, void *);
#endif
#ifndef OV_SELF_02120A74
extern int   WifiMenu_FcInput_CancelOrBackspace(void *, void *);
#endif
#ifndef OV_SELF_02120AA0
extern int   WifiMenu_FcInput_Render(void *);
#endif
#ifndef OV_SELF_02120B7C
extern int   WifiMenu_FcInput_ValidateCode(void *, void *);
#endif
#ifndef OV_SELF_02120BBC
extern void *WifiMenu_FcInput_ClearDigits(void *);
#endif
#ifndef OV_SELF_02120BD0
extern void  WifiMenu_FcInput_RedrawDigits(void *);
#endif
#ifndef OV_SELF_02120C20
extern void  WifiMenu_FcInput_RefreshPrompt(void *);
#endif
#ifndef OV_SELF_02120C78
extern void *WifiMenu_NameEntry_Ctor(void *, int, int);
#endif
#ifndef OV_SELF_02120CEC
extern void *WifiMenu_NameEntry_Dtor(void *);
#endif
#ifndef OV_SELF_02120D00
extern void *WifiMenu_NameEntry_DeletingDtor(void *);
#endif
#ifndef OV_SELF_02120D1C
extern int   WifiMenu_NameEntry_MoveCursor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120D3C
extern int   WifiMenu_NameEntry_Confirm(void *, void *);
#endif
#ifndef OV_SELF_02120D94
extern int   WifiMenu_NameEntry_Cancel(void *);
#endif
#ifndef OV_SELF_02120DB0
extern int   WifiMenu_NameEntry_Update(void *, void *);
#endif
#ifndef OV_SELF_02120EF4
extern void  WifiMenu_NameEntry_RefreshPrompt(void *);
#endif
#ifndef OV_SELF_02120F68
#ifdef OV10_RETURN_MAIN_ARG
extern void  WifiMenu_RequestReturnMain(int);
#else
extern void *WifiMenu_RequestReturnMain(void);
#endif
#endif
#ifndef OV_SELF_02120F78
extern void *WifiMenu_RequestReturnFriendList(void);
#endif
#ifndef OV_SELF_02120F88
extern void  WifiMenu_SaveLocalNickname(const void *);
#endif
#ifndef OV_SELF_02120FB4
extern void *WifiMenu_CopyWideName10(void *, const void *);
#endif
#ifndef OV_SELF_02120FD4
extern void  WifiMenu_SaveNewFriendName(const void *, int);
#endif
#ifndef OV_SELF_02121010
extern void  WifiMenu_SaveFriendNickname(const void *, int);
#endif
#ifndef OV_SELF_0212104C
extern int   WifiMenu_IsRosterDirty(void);
#endif
#ifndef OV_SELF_02121060
extern void  WifiMenu_SetPendingFriendCode(unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0212106C
extern unsigned long long WifiMenu_GetPendingFriendCode(void);
#endif
#ifndef OV_SELF_02121078
extern void  WifiMenu_SetSelectedFriendIndex(int);
#endif
#ifndef OV_SELF_02121084
extern void  WifiMenu_SetSubmenuCursor(int);
#endif
#ifndef OV_SELF_02121090
extern void  WifiMenu_RequestSortToggle(void);
#endif
#ifndef OV_SELF_021210D8
extern void  WifiMenu_Controller_Reset(void *);
#endif
#ifndef OV_SELF_02121110
extern void  WifiMenu_Controller_ReleaseMenu(void *);
#endif
#ifndef OV_SELF_021217A4
extern void *WifiMenu_Controller_Ctor(void *);
#endif
#ifndef OV_SELF_021217D0
extern void *WifiMenu_Controller_Dtor(void *);
#endif
#ifndef OV_SELF_021217E0
extern void *WifiMenu_FriendList_Ctor(void *, unsigned int);
#endif
#ifndef OV_SELF_02121800
extern void *WifiMenu_FriendList_Dtor(void *);
#endif
#ifndef OV_SELF_0212180C
extern void *WifiMenu_FriendList_DeletingDtor(void *);
#endif
#ifndef OV_SELF_02121820
extern int   WifiMenu_FriendList_Confirm(void *, void *);
#endif
#ifndef OV_SELF_02121854
extern int   WifiMenu_FriendList_Cancel(void *, void *);
#endif
#ifndef OV_SELF_02121860
extern int   WifiMenu_FriendList_Update(void *, unsigned int);
#endif
#ifndef OV_SELF_021218A4
extern void *WifiMenu_ProfileMenu_Ctor(void *, int);
#endif
#ifndef OV_SELF_02121930
extern void *WifiMenu_ProfileMenu_Dtor(void *);
#endif
#ifndef OV_SELF_0212193C
extern void *WifiMenu_ProfileMenu_DeletingDtor(void *);
#endif
#ifndef OV_SELF_02121994
extern int   WifiMenu_ProfileMenu_Cancel(void *, void *);
#endif
#ifndef OV_SELF_021219F4
extern int   WifiMenu_ProfileMenu_Update(void *);
#endif
#ifndef OV_SELF_02121AC8
extern void *WifiMenu_InfoCard_GetPtr(void);
#endif
#ifndef OV_SELF_02121AD4
extern void *WifiMenu_InfoCard_GetInstance(void);
#endif
#ifndef OV_SELF_02121AE0
extern void  WifiMenu_InfoCard_Create(void);
#endif
#ifndef OV_SELF_02121B04
extern void  WifiMenu_InfoCard_Destroy(void);
#endif
#ifndef OV_SELF_02121B24
extern void  WifiMenu_InfoCard_Render(void *);
#endif
#ifndef OV_SELF_02121BB8
extern void  WifiMenu_InfoCard_ShowLocal(void *);
#endif
#ifndef OV_SELF_02121CA0
extern void  WifiMenu_InfoCard_ShowFriend(void *, int);
#endif
#ifndef OV_SELF_02121D64
extern void  WifiMenu_InfoCard_FormatCode(void *, unsigned short *, const signed char *);
#endif
#ifndef OV_SELF_02121D94
extern void  WifiMenu_InfoCard_SetSubBg3Control(unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02121DB8
extern void *WifiMenu_InfoCard_Ctor(void *);
#endif
#ifndef OV_SELF_02121FD4
extern void *WifiMenu_CreateLocalNameEntry(void);
#endif
#ifndef OV_SELF_02121FEC
extern void *WifiMenu_CreateNewFriendNameEntry(unsigned int);
#endif
#ifndef OV_SELF_02122004
extern void *WifiMenu_CreateFriendCodeInput(unsigned int);
#endif
#ifndef OV_SELF_0212201C
extern void *WifiMenu_CreateEditFriendNameEntry(unsigned int);
#endif
#ifndef OV_SELF_02122034
extern void *WifiMenu_CreateFriendActionMenu(int);
#endif
#ifndef OV_SELF_02122050
extern void *WifiMenu_CreateFriendListMenu(unsigned int);
#endif
#ifndef OV_SELF_02122068
extern void *WifiMenu_CreateProfileMenu(int);
#endif
#ifndef OV_SELF_02122084
extern void *WifiMenu_DispatchFactory(int, unsigned int);
#endif
#ifndef OV_SELF_021220BC
extern void  WifiMenu_DispatchCleanup(int);
#endif
#ifndef OV_SELF_02122438
extern void  WifiMenu_StaticInit(void);
#endif

/* ---- ov010 global data extern declarations ---- */
extern unsigned char             g_WifiMenu_KbCursorDtorThumb[];
extern void                     *g_WifiMenu_KbAssetDir;
extern char                      g_WifiMenu_KbBottomBarKeys[];
extern void                     *g_WifiMenu_KbSpriteNamesDefault[];
extern void                     *g_WifiMenu_KbSpriteNamesWide[];
extern int                       g_WifiMenu_KbPageCharCounts[6];
extern WifiMenuKbTableSet        g_WifiMenu_KbPageTableSet;
extern const WifiMenuCanvasDesc  g_WifiMenu_KbCanvasDesc;
extern unsigned short            g_WifiMenu_KbSideColumnKeys[6][5];
extern const WifiMenuCanvasDesc  g_WifiMenu_PanelCanvasDesc;
extern unsigned int              g_WifiMenu_FriendActionLabels[];
extern int                       g_WifiMenu_FcPromptModes[];
extern int                       g_WifiMenu_FcPromptMsgIds[];
extern const WifiMenuCanvasDesc  g_WifiMenu_FcCanvasDesc;
extern int                       g_WifiMenu_NameEntryPromptModes[];
extern int                       g_WifiMenu_NameEntryTitleMsgIds[];
extern int                       g_WifiMenu_NameEntryDescMsgIds[][2];
extern const int                 g_WifiMenu_ControllerDefaults[];
extern unsigned char             g_WifiMenu_EmptyPairSlot[];
extern int                       g_WifiMenu_ProfileMenuLabels[];
extern unsigned char             g_WifiMenu_InfoCardIconPos1[];
extern unsigned char             g_WifiMenu_InfoCardIconPos2[];
extern unsigned char             g_WifiMenu_InfoCardIconPos0[];
extern const WifiMenuCanvasDesc  g_WifiMenu_InfoCardCodeCanvasDesc;
extern const WifiMenuCanvasDesc  g_WifiMenu_InfoCardNameCanvasDesc;
extern WifiMenuCleanupFn         g_WifiMenu_CleanupTable[];
extern WifiMenuFactoryFn         g_WifiMenu_FactoryTable[];
extern WifiMenuKbFallbackBlock   g_WifiMenu_KbFallbackBlock;
extern unsigned char             g_WifiMenu_KbFallbackCharMap[];
extern unsigned char             g_WifiMenu_KbFallbackCursor[];
extern int                       g_WifiMenu_KbModeConfigTable[][3];
extern int                       g_WifiMenu_KbModeCharsetTable[4][3];
extern unsigned char             g_WifiMenu_KbCursorVtable[];
extern void                     *g_WifiMenu_PanelAssetDir;
extern void                     *g_WifiMenu_PanelSpriteNames[];
extern unsigned char             g_WifiMenu_PanelVtable[];
extern const char                g_WifiMenu_PanelBgName[];
extern unsigned char             g_WifiMenu_StatusPanelBaseIfaceVtbl[];
extern unsigned char             g_WifiMenu_StatusPanelVtable[];
extern unsigned char             g_WifiMenu_StatusPanelIfaceVtable[];
extern unsigned char             g_WifiMenu_FriendActionVtable[];
extern unsigned char             g_WifiMenu_FriendActionCursorVtable[];
extern void                     *g_WifiMenu_FcAssetName;
extern const signed char         g_WifiMenu_FcKeypadMap[6][3];
extern unsigned char             g_WifiMenu_FcInputVtable[];
extern const int                 g_WifiMenu_FcBgName[];
extern unsigned char             g_WifiMenu_NameEntryVtable[];
extern unsigned char             g_WifiMenu_FriendListVtable[];
extern unsigned char             g_WifiMenu_ProfileMenuVtable[];
extern unsigned char             g_WifiMenu_ProfileMenuCursorVtable[];
extern void                     *g_WifiMenu_InfoCardAssetName;
extern unsigned char             g_WifiMenu_InfoCardVtable[];
extern char                      g_WifiMenu_InfoCardBgName[];
extern WifiMenuKbGlobals         g_WifiMenu_KbGlobals;
extern unsigned char             g_WifiMenu_KbCharMapAtExitNode[];
extern unsigned char             g_WifiMenu_KbCursorAtExitNode[];
extern void                     *g_WifiMenu_StatusPanel;
extern unsigned char             g_WifiMenu_ControllerAtExitNode[];
extern WifiMenuController        g_WifiMenu_Controller;
extern void                     *g_WifiMenu_InfoCard;

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV010_H */
