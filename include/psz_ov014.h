/* Readable-layer structs, constants, and symbol bridges for overlay 14
 * (MainMenu: main mode menu, character slot selection, 3D preview stage,
 * confirmation dialogs, and soft keyboard).
 */
#ifndef PSZ_OV014_H
#define PSZ_OV014_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Hardware MMIO registers & volatile helpers used by ov014 ---- */
#define OV014_REG_BG1CNT_MAIN      OV_REG_U16_PTR(0x0400000au)
#define OV014_REG_BG3CNT_MAIN      OV_REG_U16_PTR(0x0400000eu)
#define OV014_REG_BG3CNT_SUB       OV_REG_U16_PTR(0x0400100eu)
#define OV014_BG_CHAR_SIZE(ctx)    (*(OvVs32 *)((char *)(ctx) + 0x50))
#define OV014_BG_SCR_SIZE(ctx)     (*(OvVs32 *)((char *)(ctx) + 0x54))
typedef enum { OV014_BOOL_FALSE = 0, OV014_BOOL_TRUE = 1 } MainMenuBoolEnum;
#define OV014_VCALL_SLOT(obj, idx) ((*(MainMenuVcallFn **)(obj))[(idx)](obj))
#define OV014_ENUM_TEST(expr)      (((expr) ? OV014_BOOL_TRUE : OV014_BOOL_FALSE))
#define OV014_IS_ZERO_ENUM(v)      ((((v) != 0) ? OV014_BOOL_TRUE : OV014_BOOL_FALSE) == 0)

/* ---- Keyboard & menu constants ---- */
#define MAINMENU_KB_WIDE_MODE_MASK 11u   /* modes 0, 1, 3 are wide (UTF-16); mode 2 is ASCII */
#define MAINMENU_KB_KEY_NONE       0xffffu
#define MAINMENU_KB_KEY_SPACE      50
#define MAINMENU_KB_KEY_BACKSPACE  51
#define MAINMENU_KB_KEY_DAKUTEN    52
#define MAINMENU_KB_KEY_HANDAKUTEN 53
#define MAINMENU_KB_KEY_SHIFT      54
#define MAINMENU_KB_KEY_CONFIRM    55
#define MAINMENU_KB_KEY_CANCEL     56
#define MAINMENU_KB_ACTION_WRAP    0xffc9u

#define MAINMENU_KB_IS_WIDE(mode) \
    ((OV_U32(mode) <= 3u) && (((1u << OV_U32(mode)) & MAINMENU_KB_WIDE_MODE_MASK) != 0u))

/* ---- Callback typedefs ---- */
typedef void  (*MainMenuCtorFn)(void *);
typedef void  (*MainMenuDtorFn)(void *);
typedef void *(*MainMenuVcallFn)(void *);

/* ---- Shared ARM9 symbol bridges (from arm9_bridges.json) ---- */
#define crt_construct_array            FUN_0200c394
#define crt_destroy_array              FUN_0200c4d4
#define crt_register_atexit            FUN_0200c594
#define FbMem_ZeroBytes                FUN_0200c938
#define NNS_G2dPushMtx                 FUN_020144f0
#define NNS_G2dPopMtx                  FUN_02014714
#define G10_ActorSetWorldPos           FUN_02038000
#define Participant_SetState           FUN_02038084
#define AT1_FX_Atan2Idx                FUN_0205c9e4
#define G10_GxMainBg1ScrPtr            FUN_0205e090
#define G10_GxSubBg1ScrPtr             FUN_0205e0c4
#define G2_GetBG3ScrPtr                FUN_0205e1dc
#define G2_GetBG0CharPtr               FUN_0205e260
#define G10_GxMainBg1CharPtr           FUN_0205e328
#define G10_GxMainBg3CharPtr           FUN_0205e40c
#define G2_GetBG0ScrPtr                FUN_0205e464
#define AT1_MI_CpuFill16               FUN_020654b4
#define AT1_MI_CpuFillFast             FUN_0206557c
#define AT1_MI_CpuFill8                FUN_020656b8
#define vec16_zero                     FUN_02071d0c
#define QuestActorFx_Spawn             FUN_02078dac
#define QuestActorFx_SetSlotModel      FUN_02078f48
#define FieldNpcObj_SelectModelVariant FUN_02078f88
#define QuestBanner_SetVisible         FUN_02078ff0
#define GameConfig_SetMode             FUN_02084bd0
#define GameConfig_GetMode             FUN_02084bd4
#define GameConfig_SetSubMode          FUN_02084bd8
#define GameConfig_SetLinkState        FUN_02084be0
#define EquipBag_GetInstance           FUN_02086e3c
#define SaveMgr_LoadCharacterSlot      FUN_02086e48
#define SaveMgr_GetActiveRecord        FUN_020870c4
#define SaveMgr_ClearSaveBody          FUN_020870c8
#define G8SaveMgr_HasLoadedProfile     FUN_02087138
#define SaveMgr_StartSlotRead          FUN_02087254
#define Gp3_SaveMgrIsBusy              FUN_020872c4
#define ListCursor_Move                FUN_0208e6c4
#define SubHudMgr_Create               FUN_020907d4
#define SubHudMgr_Destroy              FUN_020907f8
#define SubHudMgr_GetOrCreate          FUN_0209081c
#define FieldHudPrompt_RenderOverlays  FUN_02090a28
#define G10_IconApplyDefaults          FUN_02090b44
#define SubHudSlot_SubmitSprite        FUN_02090b54
#define MsgTable_LookupPair            FUN_02093b2c
#define MsgTableMgr_GetSlot            FUN_02093c00
#define MsgTableMgr_LookupEntry        FUN_02093c1c
#define G2_SetVisiblePlaneMask         FUN_020a45a4
#define TextLayout_FormatDefault       FUN_020ae500
#define TextLayout_Format              FUN_020ae50c
#define TextLayout_CountLines          FUN_020ae5a8
#define ShopRangeCursor_Ctor           FUN_020af01c
#define ShopStateArray_Get             FUN_020afe98
#define G8PairSlot_Copy8               FUN_020b2234
#define G8SoundSubHandler_Init         FUN_020b3044
#define SpriteMgr_AttachObject         FUN_020b3074
#define UiV6_PromptSpriteSetVisible    FUN_020b3088
#define psz_new                        FUN_020ba894
#define psz_new_array                  FUN_020ba8a0
#define psz_delete                     FUN_020ba8ac
#define psz_delete_buf                 FUN_020ba8b4
#define Pad_IsRepeatPressed            FUN_020bbf6c
#define StageAudio_PlayCue             FUN_020c193c
#define G2dResMgr_GetInstance          FUN_020c1fc8
#define SpriteBank_PurgeKey            FUN_020c212c
#define Res2d_LoadIndexedPalette       FUN_020c23bc
#define G10_GfxLoadSubAsset            FUN_020c2438
#define G2dResMgr_ReleaseHandle        FUN_020c2624
#define G2dBgLayer_Ctor                FUN_020c2b50
#define UiV6_TouchMenuBaseDtor         FUN_020c2b68
#define G2dBgLayer_LoadSync            FUN_020c2b84
#define SubHudSprite_Submit            FUN_020c32b4
#define PaletteFade_Ctor               FUN_020c3564
#define PaletteFade_NullCallback       FUN_020c3578
#define PaletteFade_Reset              FUN_020c3588
#define PaletteFade_UploadBlackPltt    FUN_020c35ac
#define TextCanvas_InitFromDesc        FUN_020c35d4
#define TextLayer_DrawControlStr       FUN_020c3788
#define TextLayer_DrawWideStr          FUN_020c3864
#define TextLayer_DispatchStr          FUN_020c38a0
#define TextBox_CalcTileSpan           FUN_020c38c8
#define TextBoxCanvas_ClearSurface     FUN_020c38f0
#define PSZ_Str16_Init                 FUN_020c4434
#define TaggedName_InitAscii           FUN_020c4470
#define TaggedName_InitUtf16           FUN_020c44a8
#define TaggedName_Copy                FUN_020c44e4
#define TaskSlot_ClearRecord           FUN_020c4560
#define TaskSlot_IsRecordEmpty         FUN_020c4578

/* ---- ARM9 global symbol bridges ---- */
#define g_MainMenu_GameConfig          DAT_0211a51c
#define g_MainMenu_GameConfigShort     D_0211a51c
#define g_MainMenu_OptionsFlags        D_0211a208
#define g_MainMenu_ClassModelTable     DAT_0211a9c4

/* ---- ov014 function bridges: Soft Keyboard ---- */
#define MainMenu_KbCreate              FUN_overlay_14__0211e640
#define MainMenu_KbDestroy             FUN_overlay_14__0211e668
#define MainMenu_KbPageEntryCtor       FUN_overlay_14__0211e68c
#define MainMenu_KbPageEntryDtor       FUN_overlay_14__0211e6b4
#define MainMenu_KbCtor                FUN_overlay_14__0211e6b8
#define MainMenu_KbCursorDefaultCtor   FUN_overlay_14__0211e890
#define MainMenu_KbDtor                FUN_overlay_14__0211e89c
#define MainMenu_KbGetInstance         FUN_overlay_14__0211e968
#define MainMenu_KbResetInput          FUN_overlay_14__0211e990
#define MainMenu_KbSetWideText         FUN_overlay_14__0211ea20
#define MainMenu_KbSetAsciiText        FUN_overlay_14__0211eaa8
#define MainMenu_KbSetTaggedName       FUN_overlay_14__0211eb30
#define MainMenu_KbGetWideText         FUN_overlay_14__0211eb68
#define MainMenu_KbGetAsciiText        FUN_overlay_14__0211ebec
#define MainMenu_KbExportTaggedName    FUN_overlay_14__0211ec6c
#define MainMenu_KbUpdate              FUN_overlay_14__0211ecd0
#define MainMenu_KbGetCloseStatus      FUN_overlay_14__0211edb8
#define MainMenu_KbGetActiveGrid       FUN_overlay_14__0211edc0
#define MainMenu_KbGetActiveCharTable  FUN_overlay_14__0211edf0
#define MainMenu_KbGetActiveCursor     FUN_overlay_14__0211ee7c
#define MainMenu_KbGetSelectedKeyCode  FUN_overlay_14__0211eed0
#define MainMenu_KbGetActiveSprite     FUN_overlay_14__0211eef8
#define MainMenu_KbPressSelectedKey    FUN_overlay_14__0211ef68
#define MainMenu_KbBackspaceOrCancel   FUN_overlay_14__0211f12c
#define MainMenu_KbSwitchPage          FUN_overlay_14__0211f158
#define MainMenu_KbMoveCursor          FUN_overlay_14__0211f1cc
#define MainMenu_KbJumpToConfirm       FUN_overlay_14__0211f268
#define MainMenu_KbCursorSetCol        FUN_overlay_14__0211f28c
#define MainMenu_KbCursorSetRow        FUN_overlay_14__0211f29c
#define MainMenu_KbIsValidKeyCode      FUN_overlay_14__0211f2ac
#define MainMenu_KbGetLayoutId         FUN_overlay_14__0211f2e0
#define MainMenu_KbTransformChar       FUN_overlay_14__0211f310
#define MainMenu_KbGetTextXOffset      FUN_overlay_14__0211f354
#define MainMenu_KbHandleUpEdge        FUN_overlay_14__0211f374
#define MainMenu_KbHandleDownEdge      FUN_overlay_14__0211f44c
#define MainMenu_KbHasNonSpaceChar     FUN_overlay_14__0211f524
#define MainMenu_KbInitGraphics        FUN_overlay_14__0211f5b0
#define MainMenu_KbSwapPageSprite      FUN_overlay_14__0211f6c8
#define MainMenu_KbReleaseGraphics     FUN_overlay_14__0211f71c
#define MainMenu_KbRender              FUN_overlay_14__0211f78c
#define MainMenu_KbKeyBankCtor         FUN_overlay_14__0211fb2c
#define MainMenu_KbKeyBankDtor         FUN_overlay_14__0211fc20
#define MainMenu_KbKeyBankCopyPage     FUN_overlay_14__0211fc80
#define MainMenu_KbCursorCtor          FUN_overlay_14__0211fcb0
#define MainMenu_KbCursorDtor          FUN_overlay_14__0211fcc4
#define MainMenu_KbCursorDeletingDtor  FUN_overlay_14__0211fcc8
#define MainMenu_KbCursorSetBounds     FUN_overlay_14__0211fcd4
#define MainMenu_KbCursorMoveUp        FUN_overlay_14__0211fce0
#define MainMenu_KbCursorMoveDown      FUN_overlay_14__0211fcf0
#define MainMenu_KbCursorMoveLeft      FUN_overlay_14__0211fd04
#define MainMenu_KbCursorMoveRight     FUN_overlay_14__0211fd14
#define MainMenu_KbGridCtor            FUN_overlay_14__0211fd28
#define MainMenu_KbGridDtor            FUN_overlay_14__0211fd64
#define MainMenu_KbGridSetCell         FUN_overlay_14__0211fd7c
#define MainMenu_KbGridGetCell         FUN_overlay_14__0211fda8
#define MainMenu_KbCharTableCtor       FUN_overlay_14__0211fde0
#define MainMenu_KbCharTableDtor       FUN_overlay_14__0211fde8
#define MainMenu_KbCharTableGet        FUN_overlay_14__0211fdec
#define MainMenu_KbCharTableGetGlyph   FUN_overlay_14__0211fe08
#define MainMenu_KbCharTableFind       FUN_overlay_14__0211fe18

/* ---- ov014 function bridges: Keyboard Panel ---- */
#define MainMenu_KbPanelCtor           FUN_overlay_14__0211fe40
#define MainMenu_KbPanelDtor           FUN_overlay_14__0211fe8c
#define MainMenu_KbPanelDeletingDtor   FUN_overlay_14__0211fea4
#define MainMenu_KbPanelOnMove         FUN_overlay_14__0211fec4
#define MainMenu_KbPanelOnConfirm      FUN_overlay_14__0211fee0
#define MainMenu_KbPanelOnCancel       FUN_overlay_14__0211fef8
#define MainMenu_KbPanelUpdate         FUN_overlay_14__0211ff10

/* ---- ov014 function bridges: Character Preview & Record Helpers ---- */
#define MainMenu_PreviewDestroy        FUN_overlay_14__02120050
#define MainMenu_PreviewGetInstance    FUN_overlay_14__02120078
#define MainMenu_PreviewCtor           FUN_overlay_14__02120084
#define MainMenu_CharRecInitNames      FUN_overlay_14__021200f0
#define MainMenu_PreviewDtor           FUN_overlay_14__02120108
#define MainMenu_PreviewSetupBg3       FUN_overlay_14__02120138
#define MainMenu_PreviewReleaseVram    FUN_overlay_14__02120180
#define MainMenu_SetMainBg1Control     FUN_overlay_14__021201cc
#define MainMenu_PreviewPositionActor  FUN_overlay_14__021201f8
#define MainMenu_PreviewDrawInfo       FUN_overlay_14__0212026c
#define MainMenu_PreviewSetupTextLayer FUN_overlay_14__0212049c
#define MainMenu_PreviewStageSlot      FUN_overlay_14__021204ec
#define MainMenu_PreviewClearStaged    FUN_overlay_14__02120574
#define MainMenu_PreviewSpawnActor     FUN_overlay_14__02120584
#define MainMenu_PreviewDestroyActors  FUN_overlay_14__021205c8
#define MainMenu_PreviewSetActorVis    FUN_overlay_14__021205ec
#define MainMenu_PreviewSetClassModels FUN_overlay_14__02120608
#define MainMenu_PreviewUpdate         FUN_overlay_14__02120654
#define MainMenu_PreviewShowDeleteHint FUN_overlay_14__02120700
#define MainMenu_PreviewHideDeleteHint FUN_overlay_14__02120718
#define MainMenu_CharRecClear          FUN_overlay_14__0212072c
#define MainMenu_CharRecPackFromSave   FUN_overlay_14__02120764
#define MainMenu_CharRecCopyIdentity   FUN_overlay_14__02120798
#define MainMenu_CharRecCopyAppearance FUN_overlay_14__021207ec
#define MainMenu_CharRecUnpackToSave   FUN_overlay_14__02120810

/* ---- ov014 function bridges: Character Slot Card ---- */
#define MainMenu_SlotCardCtor          FUN_overlay_14__02120840
#define MainMenu_SlotCardDtor          FUN_overlay_14__02120860
#define MainMenu_SlotCardDrawText      FUN_overlay_14__0212089c
#define MainMenu_SlotCardRebuildCanvas FUN_overlay_14__02120908
#define MainMenu_SlotCardRender        FUN_overlay_14__021209b8
#define MainMenu_SlotCardSetRecord     FUN_overlay_14__02120d68

/* ---- ov014 function bridges: Confirmation / Save Dialog Panel ---- */
#define MainMenu_ConfirmPanelCtor      FUN_overlay_14__02120a04
#define MainMenu_ConfirmPanelDtor      FUN_overlay_14__02120a74
#define MainMenu_ConfirmPanelDelDtor   FUN_overlay_14__02120aa0
#define MainMenu_ConfirmPanelOnConfirm FUN_overlay_14__02120ad0
#define MainMenu_ConfirmPanelOnCancel  FUN_overlay_14__02120b78
#define MainMenu_ConfirmPanelOnMove    FUN_overlay_14__02120bb0
#define MainMenu_ConfirmPanelUpdate    FUN_overlay_14__02120bc8
#define MainMenu_ConfirmPanelSetupBg   FUN_overlay_14__02120cf4
#define MainMenu_ConfirmPanelSetMsg    FUN_overlay_14__02120d34

/* ---- ov014 function bridges: Character Select Panel ---- */
#define MainMenu_CharSelectCtor        FUN_overlay_14__02120dc4
#define MainMenu_CharSelectDtor        FUN_overlay_14__02120ea8
#define MainMenu_CharSelectDelDtor     FUN_overlay_14__02120ec0
#define MainMenu_CharSelectOnConfirm   FUN_overlay_14__02120ee0
#define MainMenu_CharSelectOnCancel    FUN_overlay_14__02120f70
#define MainMenu_CharSelectUpdate      FUN_overlay_14__02120f7c
#define MainMenu_CharSelectCreate      FUN_overlay_14__02121234

/* ---- ov014 function bridges: Main Mode Select Panel ---- */
#define MainMenu_ModeSelectCtor        FUN_overlay_14__02121070
#define MainMenu_ModeSelectOnConfirm   FUN_overlay_14__02121090
#define MainMenu_ModeSelectOnCancel    FUN_overlay_14__0212110c
#define MainMenu_ModeSelectUpdate      FUN_overlay_14__02121118
#define MainMenu_ModeSelectDelDtor     FUN_overlay_14__021211d0
#define MainMenu_ModeSelectNoOp        FUN_overlay_14__021211dc
#define MainMenu_ModeSelectCreate      FUN_overlay_14__02121208

/* ---- ov014 function bridges: Main Menu Scene Controller ---- */
#define MainMenu_SceneReset            FUN_overlay_14__02121414
#define MainMenu_SceneCtor             FUN_overlay_14__02121770
#define MainMenu_SceneDtor             FUN_overlay_14__02121794
#define MainMenu_SceneStaticInit       FUN_overlay_14__021219c0

/* ---- ov014 global data bridges ---- */
#define g_MainMenu_KbCursorDtorThumb   DAT_overlay_14__0211fcc5
#define g_MainMenu_SceneDtorThumb      DAT_overlay_14__02121795
#define g_MainMenu_KbAssetPaths        DAT_overlay_14__021217a0
#define g_MainMenu_KbActionBarCells    DAT_overlay_14__021217a8
#define g_MainMenu_KbSpritePathsAlt    DAT_overlay_14__021217b0
#define g_MainMenu_KbSpritePathsMain   DAT_overlay_14__021217c0
#define g_MainMenu_KbTextCanvasDesc    DAT_overlay_14__021217d0
#define g_MainMenu_KbPageGlyphCounts   DAT_overlay_14__02121840
#define g_MainMenu_KbPageCharTables    DAT_overlay_14__02121858
#define g_MainMenu_KbPageSpecialCols   DAT_overlay_14__02121870
#define g_MainMenu_PreviewCanvasDesc   DAT_overlay_14__021218e0
#define g_MainMenu_DeleteHintText      DAT_overlay_14__02121900
#define g_MainMenu_SlotCardCanvasDesc  DAT_overlay_14__02121934
#define g_MainMenu_ConfirmBtnGlyphs    DAT_overlay_14__02121954
#define g_MainMenu_ConfirmCanvasDesc   DAT_overlay_14__02121958
#define g_MainMenu_CharSelectBtnGlyphs DAT_overlay_14__02121978
#define g_MainMenu_ModeSelectBtnGlyphs DAT_overlay_14__02121980
#define g_MainMenu_DefaultScenePair    DAT_overlay_14__021219a0
#define g_MainMenu_KbBgPath            DAT_overlay_14__02121a00
#define g_MainMenu_KbFallbackCharTbl   DAT_overlay_14__02121a04
#define g_MainMenu_KbFallbackCursor    DAT_overlay_14__02121a0c
#define g_MainMenu_KbModeConfigTable   DAT_overlay_14__02121a20
#define g_MainMenu_KbModeLayoutTable   DAT_overlay_14__02121a24
#define g_MainMenu_KbCursorVtable      DAT_overlay_14__021220a0
#define g_MainMenu_KbPanelVtable       DAT_overlay_14__021220b0
#define g_MainMenu_PreviewBgPath       DAT_overlay_14__021220c8
#define g_MainMenu_ConfirmPanelVtable  DAT_overlay_14__021220ec
#define g_MainMenu_CharSelectVtable    DAT_overlay_14__0212210c
#define g_MainMenu_ModeSelectVtable    DAT_overlay_14__0212212c
#define g_MainMenu_KbGlobals           DAT_overlay_14__02122160
#define g_MainMenu_KbCursorAtExitNode  DAT_overlay_14__0212216c
#define g_MainMenu_KbCharTblAtExitNode DAT_overlay_14__02122178
#define g_MainMenu_PreviewSlot         DAT_overlay_14__02122184
#define g_MainMenu_SlotCardTileCursor  DAT_overlay_14__02122188
#define g_MainMenu_SceneAtExitNode     DAT_overlay_14__0212218c
#define g_MainMenu_SceneInstance       DAT_overlay_14__02122198

/* ---- Data structures ---- */
typedef struct MainMenuVirtualObj MainMenuVirtualObj;
struct MainMenuVirtualObj {
    MainMenuVirtualObj *(**vtable)(MainMenuVirtualObj *); /* 0x00 */
};

typedef struct {
    unsigned int words[8]; /* 0x00..0x1f */
} MainMenuCanvasDesc;

typedef struct {
    unsigned short glyph; /* 0x00 */
    unsigned short attr;  /* 0x02 */
    unsigned short prio;  /* 0x04 */
    unsigned short pad;   /* 0x06 */
    unsigned int   x;     /* 0x08 */
    unsigned int   y;     /* 0x0c */
} MainMenuSpriteDraw;

typedef struct {
    unsigned short glyph; /* 0x00 */
    unsigned short attr;  /* 0x02 */
    unsigned short prio;  /* 0x04 */
    unsigned short pad;   /* 0x06 */
    int            x;     /* 0x08 */
    int            y;     /* 0x0c */
} MainMenuSpriteDrawSigned;

typedef struct {
    unsigned short words[8]; /* 0x00..0x0f */
} MainMenuTaggedName;

typedef struct {
    unsigned short words[18]; /* 0x00..0x23 */
} MainMenuIdentityWords;

typedef struct {
    unsigned char bytes[8]; /* 0x00..0x07 */
} MainMenuAppearanceBytes;

typedef struct {
    unsigned char text[0x2c]; /* 0x00..0x2b */
} MainMenuHintBuf;

typedef struct {
    unsigned int word_a; /* 0x00 */
    unsigned int word_b; /* 0x04 */
} MainMenuScenePair;

typedef struct {
    short type;    /* 0x00 */
    short id;      /* 0x02 */
    int   payload; /* 0x04 */
} MainMenuEvent;

typedef struct {
    unsigned int year_offset : 7; /* bits 0..6: years since 2000 */
    unsigned int month       : 4; /* bits 7..10 */
    unsigned int day         : 5; /* bits 11..15 */
    unsigned int hour        : 8; /* bits 16..23 */
    unsigned int minute      : 8; /* bits 24..31 */
} MainMenuSaveTimestamp;

typedef struct {
    unsigned char           slot_idx;        /* 0x00 */
    unsigned char           card_x;          /* 0x01 */
    unsigned char           card_y;          /* 0x02 */
    unsigned char           has_character;   /* 0x03 */
    unsigned char           level;           /* 0x04 */
    unsigned char           reserved[3];     /* 0x05..0x07 */
    MainMenuTaggedName      primary_name;    /* 0x08..0x17 */
    MainMenuTaggedName      secondary_name;  /* 0x18..0x27 */
    unsigned char           name_flags[4];   /* 0x28..0x2b */
    unsigned char           class_id;        /* 0x2c */
    unsigned char           appearance[7];   /* 0x2d..0x33 */
    unsigned int            play_time_sec;   /* 0x34 */
    MainMenuSaveTimestamp   timestamp;       /* 0x38 */
} MainMenuCharRecord;

typedef struct {
    unsigned short *cells;  /* 0x00 */
    int             width;  /* 0x04 */
    int             height; /* 0x08 */
} MainMenuKbGrid;

typedef struct {
    unsigned short *glyphs; /* 0x00 */
    int             count;  /* 0x04 */
} MainMenuKbCharTable;

typedef struct {
    unsigned int vtable; /* 0x00 */
    int          width;  /* 0x04 */
    int          height; /* 0x08 */
    int          col;    /* 0x0c */
    int          row;    /* 0x10 */
} MainMenuKbCursor;

typedef struct {
    void *grid;           /* 0x00 */
    void *char_tables[4]; /* 0x04..0x13 */
    int   variant_idx;    /* 0x14 */
} MainMenuKbPageEntry;

typedef struct {
    unsigned int *tables[6]; /* 0x00..0x17 */
} MainMenuKbPageTableSet;

typedef struct {
    void *grids[6];          /* 0x00..0x17 */
    void *char_tables[6][4]; /* 0x18..0x77 */
} MainMenuKbKeyBank;

typedef struct {
    unsigned int        input_mode;       /* 0x00 */
    int                 initial_page_id;  /* 0x04 */
    void               *key_bank;         /* 0x08 */
    MainMenuKbPageEntry page_entries[2];  /* 0x0c..0x3b */
    MainMenuKbPageEntry action_bar_entry; /* 0x3c..0x53 */
    MainMenuKbGrid      action_bar_grid;  /* 0x54..0x5f */
    MainMenuKbCursor    cursors[2];       /* 0x60..0x87 */
    unsigned short     *wide_buf;         /* 0x88 */
    signed char        *ascii_buf;        /* 0x8c */
    int                 max_len;          /* 0x90 */
    int                 active_zone;      /* 0x94 */
    int                 active_page;      /* 0x98 */
    int                 reserved_state;   /* 0x9c */
    unsigned short      pending_char;     /* 0xa0 */
    short               cursor_pos;       /* 0xa2 */
    unsigned int        pending_action;   /* 0xa4 */
    unsigned int        close_status;     /* 0xa8 */
    unsigned char      *bg_layer_ctx;     /* 0xac */
    unsigned char       text_canvas[60];  /* 0xb0..0xeb */
    int                 sprite_handles[4];/* 0xec..0xfb */
    short               page_arrow_anim;  /* 0xfc */
    short               caret_blink;      /* 0xfe */
    void               *prompt_sprite;    /* 0x100 */
} MainMenuKb;

typedef struct {
    unsigned int cursor_fallback_guard;     /* 0x00 */
    unsigned int char_table_fallback_guard; /* 0x04 */
    void        *kb_instance;               /* 0x08 */
} MainMenuKbGlobals;

typedef struct {
    MainMenuVirtualObj *text_box;     /* 0x00 */
    MainMenuCharRecord  record;       /* 0x04..0x3f */
    unsigned int        tile_count;   /* 0x40 */
    int                 text_drawn;   /* 0x44 */
} MainMenuSlotCard;

typedef struct {
    unsigned int     vtable;         /* 0x00 */
    int              selected_idx;   /* 0x04 */
    int              option_count;   /* 0x08 */
    int              cursor_flags;   /* 0x0c */
    MainMenuSlotCard cards[3];       /* 0x10..0xe7 */
    int              prev_selected;  /* 0xe8 */
} MainMenuCharSelect;

typedef struct {
    unsigned int  vtable;       /* 0x00 */
    int           selected_idx; /* 0x04 */
    int           option_count; /* 0x08 */
    int           cursor_flags; /* 0x0c */
    int           dialog_state; /* 0x10 */
    unsigned char text_canvas[60]; /* 0x14..0x4f */
} MainMenuConfirmPanel;

typedef struct {
    unsigned char      *bg_layer_ctx;     /* 0x00 */
    unsigned char       text_canvas[60];  /* 0x04..0x3f */
    void               *actors[3];        /* 0x40..0x4b */
    int                 current_slot;     /* 0x4c */
    int                 staged_slot;      /* 0x50 */
    MainMenuCharRecord  staged_record;    /* 0x54..0x8f */
    int                 info_dirty;       /* 0x90 */
    int                 delete_hint_mode; /* 0x94 */
} MainMenuPreview;

typedef struct {
    void *preview_slot; /* 0x00 */
} MainMenuPreviewGlobal;

typedef struct {
    unsigned int pad_words[5]; /* 0x00..0x13 */
    int          hud_mode;     /* 0x14 */
} MainMenuSubHudMgr;

typedef struct {
    unsigned int vtable; /* 0x00 */
    int          closed; /* 0x04 */
} MainMenuKbPanel;

typedef struct {
    unsigned int vtable;       /* 0x00 */
    int          selected_idx; /* 0x04 */
    int          option_count; /* 0x08 */
    int          cursor_flags; /* 0x0c */
} MainMenuModeSelect;

typedef struct {
    void              *reserved;     /* 0x00 */
    void              *active_panel; /* 0x04 */
    MainMenuScenePair  state_pair;   /* 0x08..0x0f */
    void              *status_word;  /* 0x10 */
} MainMenuScene;

/* ---- ARM9 extern declarations (with per-file ARM-mode pragma guards) ---- */
#ifdef OV014_ARM_CRT_MEM
#pragma thumb off
extern void  crt_construct_array(void *, unsigned int, unsigned int, MainMenuCtorFn, MainMenuDtorFn);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
#pragma thumb on
#elif defined(OV014_ARM_ZERO_FILL_BG1)
#pragma thumb off
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
extern void *G10_GxMainBg1CharPtr(void);
#pragma thumb on
#else
extern void  crt_construct_array(void *, int, int, void *, void *);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, int, int);
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
extern void *G10_GxMainBg1CharPtr(void);
#endif

#ifdef OV014_ARM_ATEXIT
#pragma thumb off
extern void  crt_register_atexit(void *, MainMenuDtorFn, void *);
#pragma thumb on
#else
extern void  crt_register_atexit(void *, void *, void *);
#endif

#ifdef OV014_ARM_G2D_MTX
#pragma thumb off
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#pragma thumb on
#else
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#endif

#ifdef OV014_ARM_SUBBG1_FILL
#pragma thumb off
extern void *G10_GxSubBg1ScrPtr(void);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#pragma thumb on
#elif defined(OV014_ARM_BG0_FILL)
#pragma thumb off
extern void *G2_GetBG0CharPtr(void *);
extern void *G2_GetBG0ScrPtr(void *);
extern void  AT1_MI_CpuFillFast(int, void *, int);
#pragma thumb on
#else
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G2_GetBG0CharPtr(void *);
extern void *G2_GetBG0ScrPtr(void *);
#ifndef OV014_ARM_ZERO_FILL_BG1
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#endif
#endif

#ifdef OV014_DESTROY_ARR_FN
extern void  crt_destroy_array(void *, unsigned int, unsigned int, MainMenuDtorFn);
#else
extern void  crt_destroy_array(void *, unsigned int, unsigned int, void *);
#endif

extern void  G10_ActorSetWorldPos(void *, int, int, int);
extern void  Participant_SetState(void *, unsigned short);
extern unsigned short AT1_FX_Atan2Idx(int, int);
extern void *G10_GxMainBg1ScrPtr(void);
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
extern void  vec16_zero(void *);
extern void *QuestActorFx_Spawn(void *, int, int);
extern void  QuestActorFx_SetSlotModel(void *, int, void *);
extern void  FieldNpcObj_SelectModelVariant(void *, int);
extern void  QuestBanner_SetVisible(void *, unsigned int);
extern void  GameConfig_SetMode(void *, int);
extern unsigned int GameConfig_GetMode(void *);
extern void  GameConfig_SetSubMode(void *, int);
extern void  GameConfig_SetLinkState(void *, int);
extern void *EquipBag_GetInstance(void);
extern int   SaveMgr_LoadCharacterSlot(void *, int);
extern void *SaveMgr_GetActiveRecord(void *);
extern void  SaveMgr_ClearSaveBody(void *);
extern int   G8SaveMgr_HasLoadedProfile(void *);
extern int   SaveMgr_StartSlotRead(void *);
extern int   Gp3_SaveMgrIsBusy(void *);
extern int   ListCursor_Move(void *, unsigned int, int, int);
extern void  SubHudMgr_Create(void);
extern void  SubHudMgr_Destroy(void);
extern MainMenuSubHudMgr *SubHudMgr_GetOrCreate(void);
extern void  FieldHudPrompt_RenderOverlays(void *);
extern void  G10_IconApplyDefaults(void *);
extern void  SubHudSlot_SubmitSprite(void *, void *, int);
extern void *MsgTable_LookupPair(void *, int, int);
extern void *MsgTableMgr_GetSlot(int);
extern void *MsgTableMgr_LookupEntry(int, int, int);
extern void  G2_SetVisiblePlaneMask(int);
extern int   TextLayout_FormatDefault(void *, int, int);
extern int   TextLayout_Format(void *, int, int, int);
extern int   TextLayout_CountLines(const char *);
extern void *ShopRangeCursor_Ctor(void *, unsigned int, unsigned int);
extern void *ShopStateArray_Get(void *, int);
extern void  G8PairSlot_Copy8(void *, const void *);
extern void *G8SoundSubHandler_Init(void *);
extern void *SpriteMgr_AttachObject(void *);
extern void  UiV6_PromptSpriteSetVisible(void *, unsigned int);
extern void *psz_new(unsigned int);
extern void *psz_new_array(unsigned int);
extern void  psz_delete(void *);
extern void  psz_delete_buf(void *);
extern int   Pad_IsRepeatPressed(unsigned int);
extern void  StageAudio_PlayCue(unsigned int, unsigned int, unsigned int, unsigned int, int);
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
extern void *PaletteFade_NullCallback(void *);
extern void  PaletteFade_Reset(void *);
extern void  PaletteFade_UploadBlackPltt(void *, int);
extern void  TextCanvas_InitFromDesc(void *, const void *);
extern void  TextLayer_DrawControlStr(void *, const void *, int, int, int);
extern void  TextLayer_DrawWideStr(void *, const void *, int, int, int);
extern void  TextLayer_DispatchStr(void *, const void *, int, int, int);
extern int   TextBox_CalcTileSpan(void *, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
extern void *PSZ_Str16_Init(void *);
extern void *TaggedName_InitAscii(MainMenuTaggedName *, const char *);
extern void *TaggedName_InitUtf16(MainMenuTaggedName *, const unsigned short *);
extern void  TaggedName_Copy(void *, const void *);
extern void  TaskSlot_ClearRecord(void *);
extern int   TaskSlot_IsRecordEmpty(void *);

/* ---- ARM9 global externs ---- */
extern char          g_MainMenu_GameConfig[];
extern char          g_MainMenu_GameConfigShort[];
extern unsigned char g_MainMenu_OptionsFlags[];
extern unsigned char g_MainMenu_ClassModelTable[];

/* ---- ov014 extern declarations (guarded by OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_0211E640
extern void  MainMenu_KbCreate(const void *);
#endif
#ifndef OV_SELF_0211E668
extern void  MainMenu_KbDestroy(void);
#endif
#ifndef OV_SELF_0211E68C
#ifdef OV014_KB_CTOR_CB
extern void  MainMenu_KbPageEntryCtor(void *);
#else
extern void *MainMenu_KbPageEntryCtor(void *);
#endif
#endif
extern void  MainMenu_KbPageEntryDtor(void *);
#ifndef OV_SELF_0211E6B8
extern void *MainMenu_KbCtor(void *, const void *);
#endif
extern void  MainMenu_KbCursorDefaultCtor(void *);
#ifndef OV_SELF_0211E89C
extern void *MainMenu_KbDtor(void *);
#endif
#ifndef OV_SELF_0211E968
extern void *MainMenu_KbGetInstance(void);
#endif
#ifndef OV_SELF_0211E990
extern void  MainMenu_KbResetInput(void *, int);
#endif
#ifndef OV_SELF_0211EA20
extern void  MainMenu_KbSetWideText(void *, void *, int);
#endif
#ifndef OV_SELF_0211EAA8
extern void  MainMenu_KbSetAsciiText(void *, void *, int);
#endif
#ifndef OV_SELF_0211EB30
extern void  MainMenu_KbSetTaggedName(void *, void *);
#endif
#ifndef OV_SELF_0211EB68
extern int   MainMenu_KbGetWideText(void *, unsigned short *, int);
#endif
#ifndef OV_SELF_0211EBEC
extern int   MainMenu_KbGetAsciiText(void *, char *, int);
#endif
#ifndef OV_SELF_0211EC6C
extern int   MainMenu_KbExportTaggedName(void *, void *);
#endif
#ifndef OV_SELF_0211ECD0
extern int   MainMenu_KbUpdate(void *);
#endif
#ifndef OV_SELF_0211EDB8
extern unsigned int MainMenu_KbGetCloseStatus(void *);
#endif
#ifndef OV_SELF_0211EDC0
extern void *MainMenu_KbGetActiveGrid(void *);
#endif
#ifndef OV_SELF_0211EDF0
extern void *MainMenu_KbGetActiveCharTable(void *, int);
#endif
#ifndef OV_SELF_0211EE7C
extern MainMenuKbCursor *MainMenu_KbGetActiveCursor(void *);
#endif
#ifndef OV_SELF_0211EED0
extern unsigned int MainMenu_KbGetSelectedKeyCode(void *);
#endif
#ifndef OV_SELF_0211EEF8
extern unsigned int MainMenu_KbGetActiveSprite(void *);
#endif
#ifndef OV_SELF_0211EF68
extern int   MainMenu_KbPressSelectedKey(void *);
#endif
#ifndef OV_SELF_0211F12C
extern int   MainMenu_KbBackspaceOrCancel(void *);
#endif
#ifndef OV_SELF_0211F158
extern int   MainMenu_KbSwitchPage(void *, int);
#endif
#ifndef OV_SELF_0211F1CC
extern int   MainMenu_KbMoveCursor(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F268
extern void  MainMenu_KbJumpToConfirm(void *);
#endif
#ifndef OV_SELF_0211F28C
extern void  MainMenu_KbCursorSetCol(void *, int);
#endif
#ifndef OV_SELF_0211F29C
extern void  MainMenu_KbCursorSetRow(void *, int);
#endif
#ifndef OV_SELF_0211F2AC
extern int   MainMenu_KbIsValidKeyCode(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F2E0
extern int   MainMenu_KbGetLayoutId(void *);
#endif
extern unsigned int MainMenu_KbTransformChar(void *, unsigned int, int, int);
#ifndef OV_SELF_0211F354
extern int   MainMenu_KbGetTextXOffset(void *);
#endif
#ifndef OV_SELF_0211F374
extern int   MainMenu_KbHandleUpEdge(void *, int, int);
#endif
#ifndef OV_SELF_0211F44C
extern int   MainMenu_KbHandleDownEdge(void *, int, int);
#endif
#ifndef OV_SELF_0211F524
extern int   MainMenu_KbHasNonSpaceChar(void *);
#endif
#ifndef OV_SELF_0211F5B0
extern void  MainMenu_KbInitGraphics(void *);
#endif
#ifndef OV_SELF_0211F6C8
extern void  MainMenu_KbSwapPageSprite(void *, int, int);
#endif
#ifndef OV_SELF_0211F71C
extern void  MainMenu_KbReleaseGraphics(void *);
#endif
#ifndef OV_SELF_0211F78C
extern void  MainMenu_KbRender(void *);
#endif
#ifndef OV_SELF_0211FB2C
extern void *MainMenu_KbKeyBankCtor(void *);
#endif
#ifndef OV_SELF_0211FC20
extern void *MainMenu_KbKeyBankDtor(void *);
#endif
#ifndef OV_SELF_0211FC80
extern void  MainMenu_KbKeyBankCopyPage(void *, void *, int);
#endif
#ifndef OV_SELF_0211FCB0
extern void *MainMenu_KbCursorCtor(void *, int, int);
#endif
extern void  MainMenu_KbCursorDtor(void *);
#ifndef OV_SELF_0211FCD4
extern void *MainMenu_KbCursorSetBounds(void *, int, int);
#endif
#ifndef OV_SELF_0211FCE0
extern void  MainMenu_KbCursorMoveUp(void *);
#endif
#ifndef OV_SELF_0211FCF0
extern void *MainMenu_KbCursorMoveDown(void *);
#endif
#ifndef OV_SELF_0211FD04
extern void  MainMenu_KbCursorMoveLeft(void *);
#endif
#ifndef OV_SELF_0211FD14
extern void  MainMenu_KbCursorMoveRight(void *);
#endif
#ifndef OV_SELF_0211FD28
extern void *MainMenu_KbGridCtor(void *, int, int, void *);
#endif
#ifndef OV_SELF_0211FD64
extern void *MainMenu_KbGridDtor(void *);
#endif
#ifndef OV_SELF_0211FD7C
extern void  MainMenu_KbGridSetCell(void *, int, int, unsigned int);
#endif
#ifndef OV_SELF_0211FDA8
extern unsigned int MainMenu_KbGridGetCell(void *, int, int);
#endif
#ifndef OV_SELF_0211FDE0
extern unsigned int *MainMenu_KbCharTableCtor(void *, unsigned int, int);
#endif
#ifndef OV_SELF_0211FDE8
#ifdef OV014_CHARTBL_DTOR_PTR
extern void *MainMenu_KbCharTableDtor(void *);
#else
extern void  MainMenu_KbCharTableDtor(void *);
#endif
#endif
#ifndef OV_SELF_0211FDEC
extern unsigned int MainMenu_KbCharTableGet(void *, int);
#endif
#ifndef OV_SELF_0211FE08
extern unsigned int MainMenu_KbCharTableGetGlyph(void *, unsigned int);
#endif

#ifndef OV_SELF_02120050
#ifdef OV014_PREVIEW_DESTROY_ARG
extern void  MainMenu_PreviewDestroy(void *);
#else
extern void  MainMenu_PreviewDestroy(void);
#endif
#endif
#ifndef OV_SELF_02120078
extern MainMenuPreview *MainMenu_PreviewGetInstance(void);
#endif
#ifndef OV_SELF_021200F0
extern void *MainMenu_CharRecInitNames(void *);
#endif
#ifndef OV_SELF_02120108
extern void *MainMenu_PreviewDtor(void *);
#endif
#ifndef OV_SELF_02120138
extern void  MainMenu_PreviewSetupBg3(void *);
#endif
#ifndef OV_SELF_02120180
extern void  MainMenu_PreviewReleaseVram(void *);
#endif
#ifndef OV_SELF_021201CC
extern void  MainMenu_SetMainBg1Control(int, int, int, int, int);
#endif
#ifndef OV_SELF_021201F8
extern void  MainMenu_PreviewPositionActor(void *, int);
#endif
#ifndef OV_SELF_0212026C
extern void  MainMenu_PreviewDrawInfo(void *, void *);
#endif
#ifndef OV_SELF_0212049C
extern void  MainMenu_PreviewSetupTextLayer(void *);
#endif
#ifndef OV_SELF_021204EC
extern void  MainMenu_PreviewStageSlot(void *, int, const void *);
#endif
#ifndef OV_SELF_02120574
extern void  MainMenu_PreviewClearStaged(void *);
#endif
#ifndef OV_SELF_02120584
extern void  MainMenu_PreviewSpawnActor(void *, int, void *);
#endif
#ifndef OV_SELF_021205C8
extern void  MainMenu_PreviewDestroyActors(void *);
#endif
#ifndef OV_SELF_021205EC
extern void  MainMenu_PreviewSetActorVis(void *, int, int);
#endif
#ifndef OV_SELF_02120608
extern void  MainMenu_PreviewSetClassModels(void *, int, int);
#endif
#ifndef OV_SELF_02120700
extern void  MainMenu_PreviewShowDeleteHint(void *);
#endif
#ifndef OV_SELF_02120718
extern void  MainMenu_PreviewHideDeleteHint(void *);
#endif
#ifndef OV_SELF_0212072C
extern void  MainMenu_CharRecClear(void *);
#endif
#ifndef OV_SELF_02120764
extern void  MainMenu_CharRecPackFromSave(void *, const void *);
#endif
#ifndef OV_SELF_02120798
extern void  MainMenu_CharRecCopyIdentity(void *, const void *);
#endif
#ifndef OV_SELF_021207EC
extern void  MainMenu_CharRecCopyAppearance(void *, const void *);
#endif
#ifndef OV_SELF_02120810
extern void  MainMenu_CharRecUnpackToSave(void *, void *);
#endif
#ifndef OV_SELF_02120840
extern void  MainMenu_SlotCardCtor(void);
#endif
#ifndef OV_SELF_02120860
extern void  MainMenu_SlotCardDtor(void);
#endif
#ifndef OV_SELF_0212089C
extern void  MainMenu_SlotCardDrawText(void *);
#endif
#ifndef OV_SELF_02120908
extern void  MainMenu_SlotCardRebuildCanvas(void *);
#endif
#ifndef OV_SELF_021209B8
extern void  MainMenu_SlotCardRender(void *, int);
#endif
#ifndef OV_SELF_02120CF4
extern void  MainMenu_ConfirmPanelSetupBg(void *);
#endif
#ifndef OV_SELF_02120D34
extern void  MainMenu_ConfirmPanelSetMsg(void *, const void *);
#endif
#ifndef OV_SELF_02120D68
extern void  MainMenu_SlotCardSetRecord(void *, const void *);
#endif
#ifndef OV_SELF_02120DC4
extern void *MainMenu_CharSelectCtor(void *, int);
#endif
#ifndef OV_SELF_02121070
extern void *MainMenu_ModeSelectCtor(void *, int);
#endif
#ifndef OV_SELF_02121414
extern void *MainMenu_SceneReset(void *);
#endif
#ifndef OV_SELF_02121770
extern void *MainMenu_SceneCtor(void *);
#endif

/* ---- ov014 global data externs ---- */
extern char                   g_MainMenu_KbCursorDtorThumb[];
extern unsigned char          g_MainMenu_SceneDtorThumb[];
extern void                  *g_MainMenu_KbAssetPaths[];
extern char                   g_MainMenu_KbActionBarCells[];
extern void                  *g_MainMenu_KbSpritePathsAlt[];
extern void                  *g_MainMenu_KbSpritePathsMain[];
extern const MainMenuCanvasDesc g_MainMenu_KbTextCanvasDesc;
extern int                    g_MainMenu_KbPageGlyphCounts[6];
extern MainMenuKbPageTableSet g_MainMenu_KbPageCharTables;
extern unsigned short         g_MainMenu_KbPageSpecialCols[6][5];
extern const MainMenuCanvasDesc g_MainMenu_PreviewCanvasDesc;
extern const MainMenuHintBuf  g_MainMenu_DeleteHintText;
extern const MainMenuCanvasDesc g_MainMenu_SlotCardCanvasDesc;
extern const unsigned short   g_MainMenu_ConfirmBtnGlyphs[];
extern const MainMenuCanvasDesc g_MainMenu_ConfirmCanvasDesc;
extern const unsigned short   g_MainMenu_CharSelectBtnGlyphs[];
extern unsigned short         g_MainMenu_ModeSelectBtnGlyphs[];
extern const MainMenuScenePair g_MainMenu_DefaultScenePair;
extern void                  *g_MainMenu_KbBgPath;
extern unsigned char          g_MainMenu_KbFallbackCharTbl[];
extern char                   g_MainMenu_KbFallbackCursor[];
extern int                    g_MainMenu_KbModeConfigTable[][3];
extern int                    g_MainMenu_KbModeLayoutTable[4][3];
extern unsigned char          g_MainMenu_KbCursorVtable[];
extern unsigned char          g_MainMenu_KbPanelVtable[];
extern unsigned char          g_MainMenu_PreviewBgPath[];
extern unsigned char          g_MainMenu_ConfirmPanelVtable[];
extern unsigned char          g_MainMenu_CharSelectVtable[];
extern unsigned char          g_MainMenu_ModeSelectVtable[];
extern MainMenuKbGlobals      g_MainMenu_KbGlobals;
extern char                   g_MainMenu_KbCursorAtExitNode[];
extern unsigned char          g_MainMenu_KbCharTblAtExitNode[];
extern MainMenuPreviewGlobal  g_MainMenu_PreviewSlot;
extern unsigned int           g_MainMenu_SlotCardTileCursor;
extern unsigned char          g_MainMenu_SceneAtExitNode[];
extern unsigned char          g_MainMenu_SceneInstance[];

#ifdef __cplusplus
}

/* C++ inline deleter wrappers matching mwccarm operator-delete codegen */
#ifndef OV_SELF_0211FC20
struct MainMenuKbBankObj {
    inline ~MainMenuKbBankObj() { MainMenu_KbKeyBankDtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};
#endif

struct MainMenuPromptSpriteObj {
    inline ~MainMenuPromptSpriteObj() { SpriteMgr_AttachObject(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

#ifndef OV_SELF_0211FD64
struct MainMenuKbGridObj {
    inline ~MainMenuKbGridObj() { MainMenu_KbGridDtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};
#endif

#ifndef OV_SELF_0211FDE8
struct MainMenuKbCharTableObj {
    inline ~MainMenuKbCharTableObj() { MainMenu_KbCharTableDtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};
#endif

#if !defined(OV_SELF_0211FD64) && !defined(OV_SELF_0211FDE8)
struct MainMenuKbKeyBankCpp {
    MainMenuKbGridObj      *grids[6];
    MainMenuKbCharTableObj *char_tables[6][4];
};
#endif
#endif

#endif /* PSZ_OV014_H */
