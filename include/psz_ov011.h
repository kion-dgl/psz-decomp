/* Readable-layer structs, constants, and symbol bridges for overlay 11
 * (CharCreate: Character Creation and Dressing Room customization UI,
 * soft keyboard, 2D-in-3D banner animation player, race/class selector,
 * appearance customizer, 3D preview stage, and save confirmation panel).
 */
#ifndef PSZ_OV011_H
#define PSZ_OV011_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Hardware MMIO registers & volatile helpers used by ov011 ---- */
#define OV011_REG_DISPCNT_MAIN     OV_REG_U32_PTR(0x04000000u)
#define OV011_REG_BG0CNT_MAIN      OV_REG_U16_PTR(0x04000008u)
#define OV011_REG_BG3CNT_MAIN      OV_REG_U16_PTR(0x0400000eu)
#define OV011_REG_GX_MTX_MODE      OV_REG_U32_PTR(0x04000440u)
#define OV011_REG_DISPCNT_SUB      OV_REG_U32_PTR(0x04001000u)
#define OV011_REG_BG3CNT_SUB       OV_REG_U16_PTR(0x0400100eu)
#define OV011_BG_CHAR_SIZE(ctx)    (*(OvVs32 *)((char *)(ctx) + 0x50))
#define OV011_BG_SCR_SIZE(ctx)     (*(OvVs32 *)((char *)(ctx) + 0x54))
#define OV011_BG_CHAR_SIZE_U(ctx)  (((OvVu32 *)(ctx))[20])
#define OV011_BG_SCR_SIZE_U(ctx)   (((OvVu32 *)(ctx))[21])

typedef enum { OV011_BOOL_FALSE = 0, OV011_BOOL_TRUE = 1 } CharCreateBoolEnum;
#define OV011_ENUM_TEST(expr)      (((expr) ? OV011_BOOL_TRUE : OV011_BOOL_FALSE))
#define OV011_IS_ZERO_ENUM(v)      ((((v) != 0) ? OV011_BOOL_TRUE : OV011_BOOL_FALSE) == 0)
#define OV011_VCALL_SLOT(obj, idx) ((*(CharCreateVcallFn **)(obj))[(idx)](obj))
#define OV011_SLOT_VPTR_VOL(p, off) (*(void *volatile *)((char *)(p) + (off)))
#define OV011_ANIM_TEX_VRAM(p)     (*(unsigned int *)((p) + 0x2bd8))
#define OV011_ANIM_PLTT_VRAM(p)    (*(unsigned int *)((p) + 0x2bdc))

/* ---- Keyboard & UI constants ---- */
#define CHARCREATE_KB_WIDE_MODE_MASK 11u
#define CHARCREATE_KB_KEY_NONE       0xffffu
#define CHARCREATE_KB_KEY_SPACE      50
#define CHARCREATE_KB_KEY_BACKSPACE  51
#define CHARCREATE_KB_KEY_DAKUTEN    52
#define CHARCREATE_KB_KEY_HANDAKUTEN 53
#define CHARCREATE_KB_KEY_SHIFT      54
#define CHARCREATE_KB_KEY_CONFIRM    55
#define CHARCREATE_KB_KEY_CANCEL     56
#define CHARCREATE_KB_ACTION_WRAP    0xffc9u

#define CHARCREATE_ANIM_SLOT_COUNT   32u
#define CHARCREATE_ANIM_DMA_CHUNK    0xa000u
#define CHARCREATE_ANIM_CMD_HEADER   0x292b2a17u
#define CHARCREATE_ANIM_NODE_HIDDEN  0x8000u
#define CHARCREATE_ANIM_HIDDEN_Z     8192
#define CHARCREATE_CLASS_COUNT       14
#define CHARCREATE_VOICE_COUNT       8
#define CHARCREATE_MAG_COLOR_COUNT   5
#define CHARCREATE_STARTER_MESETA    300u

/* ---- Callback typedefs ---- */
typedef void  (*CharCreateCtorFn)(void *);
typedef void  (*CharCreateDtorFn)(void *);
typedef void  (*CharCreateVoidFn)(void);
typedef void  (*CharCreateVramTransferFn)(void *, unsigned int, unsigned int);
typedef void *(*CharCreateVcallFn)(void *);

/* ---- Shared structs ---- */
typedef struct {
    unsigned int *tables[6];
} CharCreateKbTableSet;

typedef struct {
    void *grids[6];
    void *char_tables[6][4];
} CharCreateKbKeyBank;

typedef struct {
    void *vtable;
    int   width;
    int   height;
    int   col;
    int   row;
} CharCreateKbCursor;

typedef struct {
    unsigned short *cells;
    int             width;
    int             height;
} CharCreateKbGrid;

typedef struct {
    unsigned short *glyphs;
    int             count;
} CharCreateKbCharTable;

typedef struct {
    void *grid;
    void *char_tables[4];
    int   variant_idx;
} CharCreateKbPageEntry;

typedef struct {
    unsigned int          input_mode;       /* +0x00 */
    int                   initial_page_id;  /* +0x04 */
    void                 *key_bank;         /* +0x08 */
    CharCreateKbPageEntry page_entries[2];  /* +0x0c */
    CharCreateKbPageEntry action_bar_entry; /* +0x3c */
    CharCreateKbGrid      action_bar_grid;  /* +0x54 */
    CharCreateKbCursor    cursors[2];       /* +0x60 */
    unsigned short       *wide_buf;         /* +0x88 */
    signed char          *ascii_buf;        /* +0x8c */
    int                   max_len;          /* +0x90 */
    int                   active_zone;      /* +0x94 */
    int                   active_page;      /* +0x98 */
    int                   reserved_state;   /* +0x9c */
    unsigned short        pending_char;     /* +0xa0 */
    short                 cursor_pos;       /* +0xa2 */
    unsigned int          pending_action;   /* +0xa4 */
    unsigned int          close_status;     /* +0xa8 */
    unsigned char        *bg_layer_ctx;     /* +0xac */
    unsigned char         text_canvas[60];  /* +0xb0 */
    int                   sprite_handles[4];/* +0xec */
    short                 page_arrow_anim;  /* +0xfc */
    short                 caret_blink;      /* +0xfe */
    void                 *prompt_sprite;    /* +0x100 */
} CharCreateKb;

typedef struct {
    unsigned int cursor_init_flags;
    void        *kb_instance;
    unsigned int table_init_flags;
} CharCreateKbGlobals;

typedef struct {
    unsigned short glyph;
    unsigned short flip_flags;
    unsigned short z_order;
    unsigned short pad;
    unsigned int   x;
    unsigned int   y;
} CharCreateSpriteDraw;

typedef struct {
    unsigned int words[8];
} CharCreateCanvasDesc;

typedef struct {
    unsigned short words[8];
} CharCreateTaggedName;

/* ---- 2D-in-3D banner animation player structs ---- */
typedef struct {
    int m[6];
} CharCreateAffine2D;

typedef struct {
    int m[4];
} CharCreateMat2x2;

typedef struct {
    CharCreateAffine2D affine;
    CharCreateMat2x2   rot;
    CharCreateMat2x2   scale;
} CharCreateAnimMatrix;

typedef struct {
    unsigned short interp : 1;
    unsigned short frame : 15;
    short          value;
} CharCreateAnimScalarKey;

typedef struct {
    unsigned short interp : 1;
    unsigned short frame : 15;
    unsigned short value;
} CharCreateAnimRgb555Key;

typedef struct {
    unsigned short interp : 1;
    unsigned short frame : 15;
    unsigned short pad;
    unsigned int   value;
} CharCreateAnimRgbaKey;

typedef struct {
    unsigned short interp : 1;
    unsigned short frame : 15;
    unsigned short pad;
    unsigned int   tex_param;
    unsigned int   pltt_base;
    short          u0;
    short          v0;
    short          u1;
    short          v1;
} CharCreateAnimUvKey;

typedef struct CharCreateAnimNode {
    struct CharCreateAnimNode *child;
    struct CharCreateAnimNode *next;
    int                        x;
    int                        y;
    unsigned short             angle;
    unsigned short             pad;
    int                        scale_x;
    int                        scale_y;
    int                        pivot_x;
    int                        pivot_y;
    unsigned int               color;
    unsigned int               flags;
} CharCreateAnimNode;

typedef struct {
    unsigned int quad_count;
    char        *root_node;
    char        *quad_cmds;
} CharCreateAnimPart;

typedef struct {
    unsigned short part_count;
    unsigned short track_set_count;
    int            track_stride;
    void         **parts;
    void         **tracks;
} CharCreateAnimClip;

typedef struct {
    void *header;
    void *clips[32];
} CharCreateAnimArchive;

typedef struct {
    unsigned int words[40];
} CharCreateAnimCmdSlot;

typedef struct {
    unsigned int kind;
    unsigned int vram_offset;
    unsigned int src_addr;
    unsigned int size;
    unsigned int reserved;
} CharCreateAnimVramReq;

typedef struct {
    unsigned int kind;
    unsigned int vram_offset;
    void        *src_ptr;
    unsigned int size;
} CharCreateAnimVramTransfer;

/* ---- Customization, Race/Class, Banner, Preview, Draft & Panel structs ---- */
typedef struct {
    unsigned int value;
    unsigned int max_val;
} CharCreateSpinner;

typedef struct {
    unsigned int       selected;
    unsigned int       count;
    CharCreateSpinner *rows;
} CharCreateRowList;

typedef struct {
    void             *vtable;
    unsigned char    *bg_layer_ctx;
    unsigned char     text_canvas[60];
    int               sprite_handle;
    CharCreateRowList rows;
    int               arrow_anim;
    unsigned int      text_dirty;
    int               visible_row_count;
} CharCreateCustomizePanel;

typedef struct {
    unsigned short glyphs[4];
} CharCreateRowLabel;

typedef struct {
    void          *vtable;
    int            cursor_idx;
    int            option_count;
    int            wrap_flag;
    unsigned char *bg_layer_ctx;
    int            sprite_handles[4];
    int            stage_step;
} CharCreateRaceClassPanel;

typedef struct {
    unsigned int first;
    unsigned int second;
} CharCreateScenePair;

typedef struct {
    void               *active_panel_id;
    void               *active_panel;
    CharCreateScenePair transition_pair;
    unsigned int        flags;
} CharCreateSceneState;

typedef struct {
    const void *anim_path;
    const void *tex_path;
    const void *pltt_path;
} CharCreateBannerAnimPaths;

typedef struct {
    void          *vtable;
    unsigned char *bg_layer_ctx;
    unsigned int   state;
    int            bg_anim_slot;
    int            class_anim_slot;
    int            cur_category;
    int            cur_frame;
} CharCreateBanner;

typedef struct {
    unsigned char pad[0x40];
    void         *cameras[9];
    int           active_idx;
} CharCreateCameraMgr;

typedef struct {
    int x;
    int y;
    int z;
} CharCreateVec3;

typedef struct {
    CharCreateTaggedName name_primary;      /* +0x00 */
    CharCreateTaggedName name_backup;       /* +0x10 */
    signed char          race_class[4];     /* +0x20: [0]=race, [1]=gender, [2]=class_group */
    unsigned char        appearance[8];     /* +0x24: [0]=class, [1..4]=hair/color/face/skin, [5]=voice_id, [6]=voice_idx */
    unsigned char        mag_and_pad[8];    /* +0x2c: [0]=mag_color */
    unsigned int         meseta;            /* +0x34 */
    unsigned char        pad38[0x1f];       /* +0x38 */
    unsigned char        cast_trap_flag;    /* +0x57 */
    unsigned char        pad58[0xc];        /* +0x58 */
    unsigned char        initialized_flag;  /* +0x64 */
    unsigned char        pad65[0xc93];      /* +0x65 */
    struct {
        unsigned int active;
        unsigned int action_id;
    } action_palette[2][3];                 /* +0xcf8 */
} CharCreateDraft;

typedef volatile CharCreateDraft CharCreateVolDraft;

typedef struct {
    CharCreateTaggedName name_primary;
    CharCreateTaggedName name_backup;
    signed char          race_class[4];
    unsigned char        appearance[8];
    unsigned char        tail[56];
} CharCreateActorSpawnDesc;

typedef struct {
    int voice_id;
    int sound_cue;
} CharCreateVoiceEntry;

typedef struct {
    short type;
    short id;
    int   data;
} CharCreatePanelEvent;

typedef struct {
    unsigned char return_mode;
    unsigned char is_dressing_room;
} CharCreateModeFlags;

/* ---- Shared ARM9 symbol bridges (from arm9_bridges.json + Nitro SDK) ---- */
#define MI_SendGXCommand               FUN_01ff8138
#define Mem_FillZeroBytes              FUN_02001540
#define G10_HeapAllocArray             FUN_0200c2dc
#define crt_construct_array            FUN_0200c394
#define crt_destroy_array              FUN_0200c4d4
#define crt_register_atexit            FUN_0200c594
#define FbMem_ZeroBytes                FUN_0200c938
#define NNS_G2dPushMtx                 FUN_020144f0
#define NNS_G2dPopMtx                  FUN_02014714
#define NNS_G3dGeFlushBuffer           FUN_0201c8a0
#define EntityObj_ResetAndSeedTemplate FUN_020381d0
#define G9Model_SetAnimFrame           FUN_0204248c
#define Model_GetAnimFrame             FUN_020424b4
#define G10_ModelGetJointTransform     FUN_0204260c
#define MagParamDB_GetAttachOffset     FUN_020461f8
#define WeaponArchive_Acquire          FUN_0204641c
#define AuraFxBase_Create              FUN_0204ad84
#define AuraFxBase_SetAllAnimFrames    FUN_0204b49c
#define G10_GxSubBg1ScrPtr             FUN_0205e0c4
#define G2_GetBG3ScrPtr                FUN_0205e1dc
#define G2_GetBG0CharPtr               FUN_0205e260
#define G10_GxMainBg3CharPtr           FUN_0205e40c
#define G2_GetBG0ScrPtr                FUN_0205e464
#define G3_LoadMtx44                   FUN_0205e534
#define AT1_MI_CpuFill16               FUN_020654b4
#define AT1_MI_CpuFillFast             FUN_0206557c
#define MI_CpuCopyFast                 FUN_020655d8
#define AT1_MI_CpuFill8                FUN_020656b8
#define OS_SetIrqMask                  FUN_02065dd4
#define DC_FlushAll                    FUN_020673a0
#define DC_StoreRange                  FUN_020673f0
#define OS_GetTick                     FUN_02067e0c
#define OS_WaitVBlankIntr              FUN_02068450
#define StageDataMgr_LoadFromZarc      FUN_0206e7a0
#define LevelDataMgr_ReleaseTable      FUN_0206e8c0
#define LevelDataMgr_InitLevel1Stats   FUN_0206e8e8
#define vec16_zero                     FUN_02071d0c
#define QuestActorFx_Spawn             FUN_02078dac
#define QuestActorFx_SetSlotModel      FUN_02078f48
#define FieldNpcObj_SelectModelVariant FUN_02078f88
#define QuestCamCtrl_ResetPresets      FUN_0207944c
#define QuestCamera_ResetAndRefresh    FUN_020794d4
#define QuestHud_SetScaledParam        FUN_02079504
#define GameConfig_GetMode             FUN_02084bd4
#define EquipBag_GetInstance           FUN_02086e3c
#define SaveMgr_GetActiveRecord        FUN_020870c4
#define G8SaveMgr_HasLoadedProfile     FUN_02087138
#define SaveMgr_StartSlotRead          FUN_02087254
#define Gp3_SaveMgrIsBusy              FUN_020872c4
#define G10_IconApplyDefaults          FUN_02090b44
#define SubHud_GetGlobalContext        FUN_02090c20
#define UiMenuTable_GetEntry           FUN_02091028
#define MsgTable_LookupPair            FUN_02093b2c
#define MsgTableMgr_GetSlot            FUN_02093c00
#define MsgTableMgr_LookupEntry        FUN_02093c1c
#define FieldHud_SubtractTierBase      FUN_0209e390
#define FieldHud_GetAdjustedTierHalf   FUN_0209e3ac
#define G2_SetVisiblePlaneMask         FUN_020a45a4
#define G8Item_InitBaseParams          FUN_020a7800
#define ShopRangeCursor_Ctor           FUN_020af01c
#define ShopStateArray_Get             FUN_020afe98
#define G8Inventory_AddItem            FUN_020b028c
#define SlotTable_ActivateEntry        FUN_020b054c
#define G8ActionMgr_RecordPrimary      FUN_020b05bc
#define EquipBag_EquipMag              FUN_020b0648
#define SubBgMenu_Ctor                 FUN_020b1fd8
#define SubBgMenu_DtorB                FUN_020b2194
#define G8PairSlot_Copy8               FUN_020b2234
#define SubMapHud_RenderStatusIcons    FUN_020b2298
#define SubMapText_DrawCentered        FUN_020b2330
#define PairSlotTable_CopyEntry        FUN_020b236c
#define G8SoundSubHandler_Init         FUN_020b3044
#define SpriteMgr_AttachObject         FUN_020b3074
#define UiV6_PromptSpriteSetVisible    FUN_020b3088
#define File_LoadSync                  FUN_020ba374
#define psz_new                        FUN_020ba894
#define psz_new_array                  FUN_020ba8a0
#define psz_delete                     FUN_020ba8ac
#define psz_delete_buf                 FUN_020ba8b4
#define psz_delete_array               FUN_020ba8c4
#define Pad_IsRepeatPressed            FUN_020bbf6c
#define SoundMgr_PopMainHeapLevel      FUN_020c183c
#define StageAudio_PlayCue             FUN_020c193c
#define G2dResMgr_GetInstance          FUN_020c1fc8
#define SpriteBank_PurgeKey            FUN_020c212c
#define Res2d_LoadIndexedPalette       FUN_020c23bc
#define G10_GfxLoadSubAsset            FUN_020c2438
#define G2dResMgr_ReleaseHandle        FUN_020c2624
#define G2dBgLayer_Ctor                FUN_020c2b50
#define UiV6_TouchMenuBaseDtor         FUN_020c2b68
#define G2dBgLayer_LoadSync            FUN_020c2b84
#define ScreenFade_Start               FUN_020c2d94
#define ScreenFade_IsChannelIdle       FUN_020c2e14
#define ScreenFade_IsAnyActive         FUN_020c2e38
#define SubHudSprite_Submit            FUN_020c32b4
#define PaletteFade_Ctor               FUN_020c3564
#define PaletteFade_NullCallback       FUN_020c3578
#define PaletteFade_Reset              FUN_020c3588
#define TextCanvas_InitFromDesc        FUN_020c35d4
#define TextLayer_DrawControlStr       FUN_020c3788
#define TextLayer_DrawWideStr          FUN_020c3864
#define TextBoxCanvas_ClearSurface     FUN_020c38f0
#define PSZ_Str16_Init                 FUN_020c4434
#define TaggedName_InitAscii           FUN_020c4470
#define TaggedName_InitUtf16           FUN_020c44a8
#define TaggedName_Copy                FUN_020c44e4
#define TaskSlot_IsRecordEmpty         FUN_020c4578

/* ---- ARM9 global symbol bridges ---- */
#define g_CharCreate_SinCosTable       DAT_020ed83c
#define g_CharCreate_RaceClassBase     DAT_020f4b04
#define g_CharCreate_RaceClassCount    DAT_020f4b10
#define g_CharCreate_DefaultMagReq     DAT_020f9220
#define g_CharCreate_GxDmaChannel      D_020f96e4
#define g_CharCreate_LevelDataMgr      DAT_0211a1f4
#define g_CharCreate_GameConfig        DAT_0211a51c
#define g_CharCreate_ClassModelTable   DAT_0211a9c4

#ifdef OV011_CAMMGR_DATA_SYM
#define g_CharCreate_CameraMgr         data_02108c84
#else
#define g_CharCreate_CameraMgr         DAT_02108c84
#endif

#if defined(OV011_MODEFLAGS_LOWER)
#define g_CharCreate_ModeFlags         data_0211a208
#elif defined(OV011_MODEFLAGS_UPPER)
#define g_CharCreate_ModeFlags         G_0211A208
#else
#define g_CharCreate_ModeFlags         DAT_0211a208
#endif

/* ---- ov011 function bridges: Soft Keyboard ---- */
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E640)
#define CharCreate_KbKeyBankCtor       FUN_overlay_10__0211e640
#else
#define CharCreate_KbKeyBankCtor       FUN_overlay_11__0211e640
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E784)
#define CharCreate_KbKeyBankCopyPage   FUN_overlay_10__0211e784
#else
#define CharCreate_KbKeyBankCopyPage   FUN_overlay_11__0211e784
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E7C8)
#define CharCreate_KbCursorDtor        FUN_overlay_10__0211e7c8
#else
#define CharCreate_KbCursorDtor        FUN_overlay_11__0211e7c8
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E7D8)
#define CharCreate_KbCursorSetBounds   FUN_overlay_10__0211e7d8
#else
#define CharCreate_KbCursorSetBounds   FUN_overlay_11__0211e7d8
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E82C)
#define CharCreate_KbGridCtor          FUN_overlay_10__0211e82c
#else
#define CharCreate_KbGridCtor          FUN_overlay_11__0211e82c
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E868)
#define CharCreate_KbGridDtor          FUN_overlay_10__0211e868
#else
#define CharCreate_KbGridDtor          FUN_overlay_11__0211e868
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E880)
#define CharCreate_KbGridSetCell       FUN_overlay_10__0211e880
#else
#define CharCreate_KbGridSetCell       FUN_overlay_11__0211e880
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E8E4)
#define CharCreate_KbCharTableDtor     FUN_overlay_10__0211e8e4
#else
#define CharCreate_KbCharTableDtor     FUN_overlay_11__0211e8e4
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E988)
#define CharCreate_KbPageEntryCtor     FUN_overlay_10__0211e988
#else
#define CharCreate_KbPageEntryCtor     FUN_overlay_11__0211e988
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211E9B0)
#define CharCreate_KbPageEntryDtor     FUN_overlay_10__0211e9b0
#else
#define CharCreate_KbPageEntryDtor     FUN_overlay_11__0211e9b0
#endif
#if defined(OV011_USE_OV10_KB_SYMS) && !defined(OV_SELF_0211EB8C)
#define CharCreate_KbCursorDefaultCtor FUN_overlay_10__0211eb8c
#else
#define CharCreate_KbCursorDefaultCtor FUN_overlay_11__0211eb8c
#endif

#define CharCreate_KbKeyBankDtor       FUN_overlay_11__0211e734
#define CharCreate_KbCursorCtor        FUN_overlay_11__0211e7b4
#define CharCreate_KbCursorDelDtor     FUN_overlay_11__0211e7cc
#define CharCreate_KbCursorMoveUp      FUN_overlay_11__0211e7e4
#define CharCreate_KbCursorMoveDown    FUN_overlay_11__0211e7f4
#define CharCreate_KbCursorMoveLeft    FUN_overlay_11__0211e808
#define CharCreate_KbCursorMoveRight   FUN_overlay_11__0211e818
#define CharCreate_KbGridGetCell       FUN_overlay_11__0211e8ac
#define CharCreate_KbCharTableGet      FUN_overlay_11__0211e8e8
#define CharCreate_KbCharTableGetGlyph FUN_overlay_11__0211e904
#define CharCreate_KbCharTableFind     FUN_overlay_11__0211e914
#define CharCreate_KbCreate            FUN_overlay_11__0211e93c
#define CharCreate_KbDestroy           FUN_overlay_11__0211e964
#define CharCreate_KbCtor              FUN_overlay_11__0211e9b4
#define CharCreate_KbDtor              FUN_overlay_11__0211eb98
#define CharCreate_KbGetInstance       FUN_overlay_11__0211ec64
#define CharCreate_KbResetInput        FUN_overlay_11__0211ec8c
#define CharCreate_KbSetWideText       FUN_overlay_11__0211ed1c
#define CharCreate_KbSetAsciiText      FUN_overlay_11__0211eda4
#define CharCreate_KbSetTaggedName     FUN_overlay_11__0211ee2c
#define CharCreate_KbGetWideText       FUN_overlay_11__0211ee64
#define CharCreate_KbGetAsciiText      FUN_overlay_11__0211eee8
#define CharCreate_KbExportTaggedName  FUN_overlay_11__0211ef68
#define CharCreate_KbUpdate            FUN_overlay_11__0211efcc
#define CharCreate_KbGetCloseStatus    FUN_overlay_11__0211f0b4
#define CharCreate_KbGetActiveGrid     FUN_overlay_11__0211f0bc
#define CharCreate_KbGetActiveCharTable FUN_overlay_11__0211f0ec
#define CharCreate_KbGetActiveCursor   FUN_overlay_11__0211f17c
#define CharCreate_KbGetSelectedKeyCode FUN_overlay_11__0211f1d0
#define CharCreate_KbGetActiveSprite   FUN_overlay_11__0211f1f8
#define CharCreate_KbPressSelectedKey  FUN_overlay_11__0211f268
#define CharCreate_KbBackspaceOrCancel FUN_overlay_11__0211f42c
#define CharCreate_KbSwitchPage        FUN_overlay_11__0211f458
#define CharCreate_KbMoveCursor        FUN_overlay_11__0211f4cc
#define CharCreate_KbJumpToConfirm     FUN_overlay_11__0211f568
#define CharCreate_KbCursorSetCol      FUN_overlay_11__0211f58c
#define CharCreate_KbCursorSetRow      FUN_overlay_11__0211f59c
#define CharCreate_KbIsValidKeyCode    FUN_overlay_11__0211f5ac
#define CharCreate_KbGetLayoutId       FUN_overlay_11__0211f5e0
#define CharCreate_KbTransformChar     FUN_overlay_11__0211f610
#define CharCreate_KbGetTextXOffset    FUN_overlay_11__0211f654
#define CharCreate_KbHandleUpEdge      FUN_overlay_11__0211f674
#define CharCreate_KbHandleDownEdge    FUN_overlay_11__0211f74c
#define CharCreate_KbHasNonSpaceChar   FUN_overlay_11__0211f824
#define CharCreate_KbInitGraphics      FUN_overlay_11__0211f8b0
#define CharCreate_KbSwapPageSprite    FUN_overlay_11__0211f9c8
#define CharCreate_KbReleaseGraphics   FUN_overlay_11__0211fa1c
#define CharCreate_KbRender            FUN_overlay_11__0211fa8c

/* ---- ov011 function bridges: 2D-in-3D Banner Animation Player ---- */
#define CharCreate_AnimCreate          FUN_overlay_11__0211fe2c
#define CharCreate_AnimDestroy         FUN_overlay_11__0211ff04
#define CharCreate_AnimGetSlot         FUN_overlay_11__0211ff28
#define CharCreate_AnimPlayerCtor      FUN_overlay_11__0211ff3c
#define CharCreate_AnimPlayerDtor      FUN_overlay_11__0211ff5c
#define CharCreate_AnimPlayerDelDtor   FUN_overlay_11__0211ff84
#define CharCreate_AnimLoadFile        FUN_overlay_11__0211ffb0
#define CharCreate_AnimFreeFile        FUN_overlay_11__0211ffcc
#define CharCreate_AnimSetClip         FUN_overlay_11__0211ffe4
#define CharCreate_AnimSetTrack        FUN_overlay_11__02120030
#define CharCreate_AnimInitMatrix      FUN_overlay_11__02120064
#define CharCreate_AnimPushMatrix      FUN_overlay_11__021200a8
#define CharCreate_AnimTranslate       FUN_overlay_11__021200c4
#define CharCreate_AnimRotate          FUN_overlay_11__0212013c
#define CharCreate_AnimScale           FUN_overlay_11__02120310
#define CharCreate_AnimMulRgba         FUN_overlay_11__0212041c
#define CharCreate_AnimLerpRgb555      FUN_overlay_11__02120464
#define CharCreate_AnimEvalScalarKeys  FUN_overlay_11__021204d8
#define CharCreate_AnimEvalRgb555Keys  FUN_overlay_11__0212057c
#define CharCreate_AnimEvalRgbaKeys    FUN_overlay_11__0212061c
#define CharCreate_AnimApplyUvKey      FUN_overlay_11__0212074c
#define CharCreate_AnimEvalUvKeys      FUN_overlay_11__02120780
#define CharCreate_AnimEvalNode        FUN_overlay_11__021208e4
#define CharCreate_AnimEvalClip        FUN_overlay_11__02120d28
#define CharCreate_AnimCopyPartCmds    FUN_overlay_11__02120d7c
#define CharCreate_AnimCopyClipCmds    FUN_overlay_11__02120da4
#define CharCreate_AnimInitCmdSlots    FUN_overlay_11__02120dc4
#define CharCreate_AnimFixupNodeTree   FUN_overlay_11__02120df0
#define CharCreate_AnimFixupPart       FUN_overlay_11__02120e2c
#define CharCreate_AnimFixupTrack      FUN_overlay_11__02120ebc
#define CharCreate_AnimFixupClip       FUN_overlay_11__02120f08
#define CharCreate_AnimFixupArchive    FUN_overlay_11__02120f58
#define CharCreate_AnimBeginRender     FUN_overlay_11__02120f78
#define CharCreate_AnimBeginVramUpload FUN_overlay_11__02120fb4
#define CharCreate_AnimEndVramUpload   FUN_overlay_11__02120fc8
#define CharCreate_AnimExecVramUpload  FUN_overlay_11__02120fdc
#define CharCreate_AnimSubmitVramDma   FUN_overlay_11__02120ffc
#define CharCreate_AnimUploadTex       FUN_overlay_11__02121090
#define CharCreate_AnimUploadPltt      FUN_overlay_11__021210c8
#define CharCreate_AnimBaseCtor        FUN_overlay_11__02121100
#define CharCreate_AnimBaseDelDtor     FUN_overlay_11__021211a4
#define CharCreate_AnimBindArchive     FUN_overlay_11__021211b0
#define CharCreate_AnimRender          FUN_overlay_11__02121200
#define CharCreate_AnimStepFrame       FUN_overlay_11__021212b8

/* ---- ov011 function bridges: Panel Factories & Scene Exit Hooks ---- */
#define CharCreate_CreateConfirmPanel  FUN_overlay_11__021212d4
#define CharCreate_CreateNamePanel     FUN_overlay_11__021212e8
#define CharCreate_CreateCustomizePanel FUN_overlay_11__021212fc
#define CharCreate_CreateRaceClassPanel FUN_overlay_11__02121310
#define CharCreate_RunSceneExitHook    FUN_overlay_11__0212135c

/* ---- ov011 function bridges: Appearance Customization Panel ---- */
#define CharCreate_SpinnerInit         FUN_overlay_11__021213c0
#define CharCreate_SpinnerNext         FUN_overlay_11__021213d0
#define CharCreate_SpinnerPrev         FUN_overlay_11__021213e4
#define CharCreate_RowListCtor         FUN_overlay_11__021213f8
#define CharCreate_RowListDtor         FUN_overlay_11__02121404
#define CharCreate_RowListAlloc        FUN_overlay_11__0212141c
#define CharCreate_RowListGetRow       FUN_overlay_11__0212146c
#define CharCreate_RowListMoveDown     FUN_overlay_11__02121484
#define CharCreate_RowListMoveUp       FUN_overlay_11__021214b0
#define CharCreate_CustomizeOnMove     FUN_overlay_11__021214dc
#define CharCreate_CustomizeOnConfirm  FUN_overlay_11__02121568
#define CharCreate_CustomizeOnCancel   FUN_overlay_11__02121580
#define CharCreate_CustomizeUpdate     FUN_overlay_11__021215a8
#define CharCreate_CustomizeCtor       FUN_overlay_11__021215f0
#define CharCreate_CustomizeDtor       FUN_overlay_11__021216b4
#define CharCreate_CustomizeDelDtor    FUN_overlay_11__021216f4
#define CharCreate_CustomizeApplyToDraft FUN_overlay_11__02121738
#define CharCreate_CustomizeRender     FUN_overlay_11__021217c4
#define CharCreate_CustomizeDrawArrows FUN_overlay_11__02121888
#define CharCreate_CustomizeDrawLabels FUN_overlay_11__02121940
#define CharCreate_CustomizeDrawRowIcon FUN_overlay_11__021219c8
#define CharCreate_CustomizeLoadFromDraft FUN_overlay_11__02121a24
#define CharCreate_CustomizeInitGraphics FUN_overlay_11__02121aec
#define CharCreate_CustomizeReleaseGraphics FUN_overlay_11__02121b68
#define CharCreate_CustomizeSetupTextCanvas FUN_overlay_11__02121bb4
#define CharCreate_CustomizePlayVoicePreview FUN_overlay_11__02121c08

/* ---- ov011 function bridges: Race & Class Selection Panel ---- */
#define CharCreate_RaceClassOnConfirm  FUN_overlay_11__02121c3c
#define CharCreate_RaceClassOnCancel   FUN_overlay_11__02121c80
#define CharCreate_RaceClassUpdate     FUN_overlay_11__02121cc0
#define CharCreate_RaceClassCtor       FUN_overlay_11__02121cdc
#define CharCreate_RaceClassDtor       FUN_overlay_11__02121d70
#define CharCreate_RaceClassDelDtor    FUN_overlay_11__02121ddc
#define CharCreate_RaceClassApplyToDraft FUN_overlay_11__02121e4c
#define CharCreate_RaceClassRender     FUN_overlay_11__02121e8c
#define CharCreate_RaceClassInitGraphics FUN_overlay_11__02121f84

/* ---- ov011 function bridges: Scene Manager & Top-Screen Banner ---- */
#define CharCreate_SceneCleanup        FUN_overlay_11__0212216c
#define CharCreate_SceneCtor           FUN_overlay_11__02122574
#define CharCreate_SceneDtor           FUN_overlay_11__02122598
#define CharCreate_BannerGetInstance   FUN_overlay_11__021225a4
#define CharCreate_BannerGetInstanceAlt FUN_overlay_11__021225b0
#define CharCreate_BannerCreate        FUN_overlay_11__021225bc
#define CharCreate_BannerDestroy       FUN_overlay_11__021225e0
#define CharCreate_BannerCtor          FUN_overlay_11__02122600
#define CharCreate_BannerDtor          FUN_overlay_11__0212262c
#define CharCreate_BannerDelDtor       FUN_overlay_11__02122660
#define CharCreate_BannerInitDisplay   FUN_overlay_11__02122698
#define CharCreate_BannerLoadBgAnim    FUN_overlay_11__021226c8
#define CharCreate_BannerLoadClassAnim FUN_overlay_11__02122718
#define CharCreate_BannerSetClassFrame FUN_overlay_11__021227b4
#define CharCreate_BannerStop          FUN_overlay_11__021227d0
#define CharCreate_BannerUpdate        FUN_overlay_11__021227d8
#define CharCreate_BannerResolveClassAnim FUN_overlay_11__021228c8

/* ---- ov011 function bridges: 3D Character & Mag Preview Stage ---- */
#define CharCreate_PreviewGetInstance  FUN_overlay_11__0212290c
#define CharCreate_PreviewGetInstanceAlt FUN_overlay_11__02122918
#define CharCreate_PreviewCreate       FUN_overlay_11__02122924
#define CharCreate_PreviewDestroy      FUN_overlay_11__02122948
#define CharCreate_PreviewEnterNameCamera FUN_overlay_11__02122968
#define CharCreate_PreviewExitNameCamera FUN_overlay_11__021229b4
#define CharCreate_AppearanceEquals    FUN_overlay_11__021229e8
#define CharCreate_AppearanceSnapshotCopy FUN_overlay_11__02122a38
#define CharCreate_AppearanceCopyBytes8 FUN_overlay_11__02122a4c
#define CharCreate_PreviewCtor         FUN_overlay_11__02122a70
#define CharCreate_PreviewSetupBg      FUN_overlay_11__02122b94
#define CharCreate_PreviewReleaseVram  FUN_overlay_11__02122c14
#define CharCreate_PreviewSyncActor    FUN_overlay_11__02122c54
#define CharCreate_PreviewSyncMag      FUN_overlay_11__02122d2c
#define CharCreate_PreviewApplyCameraScale FUN_overlay_11__02122e94
#define CharCreate_PreviewSetClassWeapons FUN_overlay_11__02122ec0

/* ---- ov011 function bridges: Draft Record, Name Panel, Confirm Panel, Init ---- */
#define CharCreate_DraftResetAppearance FUN_overlay_11__02122f98
#define CharCreate_DraftSyncGenderAndClass FUN_overlay_11__02122fc8
#define CharCreate_DraftBuildStarterMag FUN_overlay_11__02122ff4
#define CharCreate_DraftLookupVoiceId  FUN_overlay_11__02123008
#define CharCreate_DraftLookupVoiceCue FUN_overlay_11__02123030
#define CharCreate_DraftPreloadVoices  FUN_overlay_11__02123058
#define CharCreate_DraftCommitToSave   FUN_overlay_11__02123084
#define CharCreate_DraftInit           FUN_overlay_11__021232b8
#define CharCreate_NamePanelCtor       FUN_overlay_11__021232cc
#define CharCreate_NamePanelDtor       FUN_overlay_11__02123310
#define CharCreate_NamePanelDelDtor    FUN_overlay_11__02123324
#define CharCreate_NamePanelOnMove     FUN_overlay_11__02123340
#define CharCreate_NamePanelOnConfirm  FUN_overlay_11__02123360
#define CharCreate_NamePanelOnCancel   FUN_overlay_11__02123398
#define CharCreate_NamePanelUpdate     FUN_overlay_11__021233b4
#define CharCreate_ConfirmPanelCtor    FUN_overlay_11__021234f0
#define CharCreate_ConfirmPanelDtor    FUN_overlay_11__02123570
#define CharCreate_ConfirmPanelDelDtor FUN_overlay_11__0212357c
#define CharCreate_ConfirmPanelOnConfirm FUN_overlay_11__02123590
#define CharCreate_ConfirmPanelUpdate  FUN_overlay_11__021235e4
#define CharCreate_StaticInitScene     FUN_overlay_11__02123eb0
#define CharCreate_StaticInitDraft     FUN_overlay_11__02123ed0

/* ---- ov011 global data bridges ---- */
#define g_CharCreate_KbCursorDtorThumb DAT_overlay_11__0211e7c9
#define g_CharCreate_SpinnerCtorThumb  DAT_overlay_11__021213b9
#define g_CharCreate_KbDirPath         DAT_overlay_11__02123644
#define g_CharCreate_KbActionBarCells  DAT_overlay_11__02123650
#define g_CharCreate_KbSpritePathsMain DAT_overlay_11__02123664
#define g_CharCreate_KbSpritePathsAlt  DAT_overlay_11__021236a4
#define g_CharCreate_KbPageGlyphCounts DAT_overlay_11__021236c4
#define g_CharCreate_KbPageCharTables  DAT_overlay_11__021236dc
#define g_CharCreate_KbTextCanvasDesc  DAT_overlay_11__021236f4
#define g_CharCreate_KbPageSpecialCols DAT_overlay_11__02123714
#define g_CharCreate_AnimIdentityMtx   DAT_overlay_11__02123754
#define g_CharCreate_AnimOrthoMtx44    DAT_overlay_11__0212378c
#define g_CharCreate_VramBeginFns      DAT_overlay_11__021237cc
#define g_CharCreate_VramEndFns        DAT_overlay_11__02123810
#define g_CharCreate_VramTransferFns   DAT_overlay_11__02123854
#define g_CharCreate_SceneExitHooks    DAT_overlay_11__02123898
#define g_CharCreate_CustomizeResPaths DAT_overlay_11__021238d8
#define g_CharCreate_RowLabelPattern   DAT_overlay_11__021238e4
#define g_CharCreate_RowOptionCounts   DAT_overlay_11__021238ec
#define g_CharCreate_CustomizeCanvasDesc DAT_overlay_11__02123904
#define g_CharCreate_RaceBgPath        DAT_overlay_11__02123924
#define g_CharCreate_ClassItemStepY    DAT_overlay_11__02123928
#define g_CharCreate_ClassItemBaseY    DAT_overlay_11__02123934
#define g_CharCreate_RaceToMenuIdx     DAT_overlay_11__02123940
#define g_CharCreate_RaceSpritePaths   DAT_overlay_11__0212394c
#define g_CharCreate_DefaultScenePair  DAT_overlay_11__0212395c
#define g_CharCreate_BannerRaceFrames  DAT_overlay_11__0212397c
#define g_CharCreate_BannerAnimTable   DAT_overlay_11__02123988
#define g_CharCreate_PreviewBgPaths    DAT_overlay_11__021239c4
#define g_CharCreate_StarterArmorItem  DAT_overlay_11__021239d8
#define g_CharCreate_StarterConsumables DAT_overlay_11__021239e8
#define g_CharCreate_StarterPalettes   DAT_overlay_11__02123a08
#define g_CharCreate_StarterWeapons    DAT_overlay_11__02123a50
#define g_CharCreate_VoiceIdTable      DAT_overlay_11__02123b30
#define g_CharCreate_VoiceCueTable     DAT_overlay_11__02123b34
#define g_CharCreate_KbBgPath          DAT_overlay_11__02123f00
#define g_CharCreate_KbFallbackCharTbl DAT_overlay_11__02123f04
#define g_CharCreate_KbFallbackCursor  DAT_overlay_11__02123f1c
#define g_CharCreate_KbModeConfigTable DAT_overlay_11__02123f30
#define g_CharCreate_KbModeLayoutTable DAT_overlay_11__02123f34
#define g_CharCreate_KbCursorVtable    DAT_overlay_11__02123f68
#define g_CharCreate_AnimPlayerVtable  DAT_overlay_11__021245b0
#define g_CharCreate_AnimBaseVtable    DAT_overlay_11__021245c0
#define g_CharCreate_LastClassId       DAT_overlay_11__021245c8
#define g_CharCreate_CustomizeVtable   DAT_overlay_11__02124634
#define g_CharCreate_RaceClassConfig   DAT_overlay_11__0212464c
#define g_CharCreate_RaceClassVtable   DAT_overlay_11__02124700
#define g_CharCreate_BannerVtable      DAT_overlay_11__02124720
#define g_CharCreate_PreviewVtable     DAT_overlay_11__0212498c
#define g_CharCreate_NamePanelVtable   DAT_overlay_11__02124a20
#define g_CharCreate_ConfirmPanelVtable DAT_overlay_11__02124a40
#define g_CharCreate_KbGlobals         DAT_overlay_11__02124a60
#define g_CharCreate_KbCharTblAtExit   DAT_overlay_11__02124a6c
#define g_CharCreate_KbCursorAtExit    DAT_overlay_11__02124a78
#define g_CharCreate_AnimRenderState   DAT_overlay_11__02124a84
#define g_CharCreate_AnimSlots         DAT_overlay_11__02124a8c
#define g_CharCreate_VoiceChannelIdx   DAT_overlay_11__02124b0c
#define g_CharCreate_SceneAtExit       DAT_overlay_11__02124b10
#define g_CharCreate_SceneInstance     DAT_overlay_11__02124b1c
#define g_CharCreate_BannerSlot        DAT_overlay_11__02156b30
#define g_CharCreate_PreviewSlot       DAT_overlay_11__02156b34
#define g_CharCreate_Draft             DAT_overlay_11__02156b38
#define g_CharCreate_DraftBackupName   DAT_overlay_11__02156b48
#define g_CharCreate_DraftRaceId       DAT_overlay_11__02156b58

/* ---- ARM9 function externs (with exact #pragma thumb off/on matching twins) ---- */
extern void  MI_SendGXCommand(unsigned int, const void *, unsigned int);
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
extern void *G10_HeapAllocArray(unsigned int, unsigned int, unsigned int, CharCreateCtorFn, CharCreateDtorFn);

#ifdef OV011_ARM_CRT_ARRAY
#pragma thumb off
extern void  crt_construct_array(void *, unsigned int, unsigned int, CharCreateCtorFn, CharCreateDtorFn);
#pragma thumb on
#else
extern void  crt_construct_array(void *, unsigned int, unsigned int, CharCreateCtorFn, CharCreateDtorFn);
#endif

extern void  crt_destroy_array(void *, unsigned int, unsigned int, CharCreateDtorFn);

#ifdef OV011_ARM_ATEXIT
#pragma thumb off
extern void  crt_register_atexit(void *, CharCreateDtorFn, void *);
#pragma thumb on
#else
extern void  crt_register_atexit(void *, void *, void *);
#endif

#ifdef OV011_ARM_ZERO_BYTES
#pragma thumb off
extern void  FbMem_ZeroBytes(void *, unsigned int);
#pragma thumb on
#else
extern void  FbMem_ZeroBytes(void *, unsigned int);
#endif

#ifdef OV011_ARM_G2D_MTX
#pragma thumb off
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#pragma thumb on
#else
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
#endif

extern void  NNS_G3dGeFlushBuffer(void);
extern void  EntityObj_ResetAndSeedTemplate(void *, void *);
extern void  G9Model_SetAnimFrame(void *, int, int);
extern int   Model_GetAnimFrame(void *, int);
extern int   G10_ModelGetJointTransform(void *, int, int *, int *);
extern void  MagParamDB_GetAttachOffset(int *, int);
extern void  WeaponArchive_Acquire(void);
extern void *AuraFxBase_Create(void *, void *);
extern void  AuraFxBase_SetAllAnimFrames(void *, void *);

#ifdef OV011_ARM_GX_SUB_BG1
#pragma thumb off
extern void *G10_GxSubBg1ScrPtr(void);
#pragma thumb on
#else
extern void *G10_GxSubBg1ScrPtr(void);
#endif

#ifdef OV011_ARM_GX_MAIN_BG3
#pragma thumb off
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
#pragma thumb on
#else
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
#endif

#ifdef OV011_ARM_GX_BG0_ARG
#pragma thumb off
extern void *G2_GetBG0CharPtr(void *);
extern void *G2_GetBG0ScrPtr(void *);
#pragma thumb on
#else
extern void *G2_GetBG0CharPtr(void);
extern void *G2_GetBG0ScrPtr(void);
#endif

extern void  G3_LoadMtx44(const void *);

#ifdef OV011_ARM_CPU_FILL
#pragma thumb off
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
#pragma thumb on
#else
extern void  AT1_MI_CpuFill16(unsigned int, void *, unsigned int);
extern void  AT1_MI_CpuFill8(void *, unsigned int, unsigned int);
#endif

#ifdef OV011_ARM_CPU_FILL_FAST
#pragma thumb off
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#pragma thumb on
#else
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#endif

extern void  MI_CpuCopyFast(const void *, void *, unsigned int);
extern unsigned int OS_SetIrqMask(unsigned int);
extern void  DC_FlushAll(void);

#ifdef OV011_ARM_DMA_SYNC
#pragma thumb off
extern void  DC_StoreRange(unsigned int, unsigned int);
extern void  OS_WaitVBlankIntr(void);
#pragma thumb on
#else
extern void  DC_StoreRange(unsigned int, unsigned int);
extern void  OS_WaitVBlankIntr(void);
#endif

extern unsigned long long OS_GetTick(void);
extern void  StageDataMgr_LoadFromZarc(void *);
extern int   LevelDataMgr_ReleaseTable(void);
extern int   LevelDataMgr_InitLevel1Stats(void *, void *);
extern void  vec16_zero(void *);
extern void *QuestActorFx_Spawn(void *, int, int);
extern void  QuestActorFx_SetSlotModel(void *, int, void *);
extern void  FieldNpcObj_SelectModelVariant(void *, int);
extern void  QuestCamCtrl_ResetPresets(void *);
extern void  QuestCamera_ResetAndRefresh(void *);
extern void  QuestHud_SetScaledParam(void *, int);
extern unsigned int GameConfig_GetMode(void *);
extern char *EquipBag_GetInstance(void);
extern void *SaveMgr_GetActiveRecord(void *);
extern int   G8SaveMgr_HasLoadedProfile(void *);
extern void  SaveMgr_StartSlotRead(void *);
extern int   Gp3_SaveMgrIsBusy(void *);
extern void  G10_IconApplyDefaults(void *);
extern void *SubHud_GetGlobalContext(void);
extern void  UiMenuTable_GetEntry(void *, unsigned int);
extern void *MsgTable_LookupPair(void *, int, int);
extern void *MsgTableMgr_GetSlot(int);
extern void *MsgTableMgr_LookupEntry(unsigned int, unsigned int, unsigned int);
extern int   FieldHud_SubtractTierBase(int, int);
extern int   FieldHud_GetAdjustedTierHalf(int, int);
extern void  G2_SetVisiblePlaneMask(unsigned int);
extern int   G8Item_InitBaseParams(void *, int, int);
extern void *ShopRangeCursor_Ctor(void *, int, int);
extern void *ShopStateArray_Get(void *, int);
extern int   G8Inventory_AddItem(void *, const void *, int);
extern void  SlotTable_ActivateEntry(void *, int);
extern void  G8ActionMgr_RecordPrimary(void *, int);
extern void  EquipBag_EquipMag(void *, int);
extern void *SubBgMenu_Ctor(void *, int);
extern void  SubBgMenu_DtorB(void *);
extern void  G8PairSlot_Copy8(void *, const void *);
extern int   SubMapHud_RenderStatusIcons(void *, void *);
extern void  SubMapText_DrawCentered(void *, void *);
extern void  PairSlotTable_CopyEntry(void *, int, CharCreatePanelEvent *);
extern void *G8SoundSubHandler_Init(void *);
extern void *SpriteMgr_AttachObject(void *);
extern void  UiV6_PromptSpriteSetVisible(void *, unsigned int);
extern void *File_LoadSync(const void *, unsigned int *, unsigned int);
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
extern void  SubHudSprite_Submit(void *, unsigned int);
extern void *PaletteFade_Ctor(void *);
extern void  PaletteFade_NullCallback(void *);
extern void  PaletteFade_Reset(void *);
extern void  TextCanvas_InitFromDesc(void *, const CharCreateCanvasDesc *);
extern void  TextLayer_DrawControlStr(void *, void *, int, int, int);
extern void  TextLayer_DrawWideStr(void *, void *, int, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
extern void *PSZ_Str16_Init(void *);
extern void *TaggedName_InitAscii(CharCreateTaggedName *, const char *);
extern void *TaggedName_InitUtf16(CharCreateTaggedName *, const unsigned short *);
extern void  TaggedName_Copy(void *, const void *);
extern int   TaskSlot_IsRecordEmpty(void *);

/* ---- ov011 function externs (guarded by OV_SELF_<ADDR8> for mwccarm C99 safety) ---- */
#ifndef OV_SELF_0211E640
extern void *CharCreate_KbKeyBankCtor(void *);
#endif
#ifndef OV_SELF_0211E734
extern void *CharCreate_KbKeyBankDtor(void *);
#endif
#ifndef OV_SELF_0211E784
extern void  CharCreate_KbKeyBankCopyPage(void *, void *, int);
#endif
#ifndef OV_SELF_0211E7B4
extern void *CharCreate_KbCursorCtor(void *, int, int);
#endif
extern void  CharCreate_KbCursorDtor(void *);
#ifndef OV_SELF_0211E7CC
extern char *CharCreate_KbCursorDelDtor(void *);
#endif
#ifndef OV_SELF_0211E7D8
extern void  CharCreate_KbCursorSetBounds(void *, int, int);
#endif
#ifndef OV_SELF_0211E7E4
extern void  CharCreate_KbCursorMoveUp(void *);
#endif
#ifndef OV_SELF_0211E7F4
extern void *CharCreate_KbCursorMoveDown(void *);
#endif
#ifndef OV_SELF_0211E808
extern void  CharCreate_KbCursorMoveLeft(void *);
#endif
#ifndef OV_SELF_0211E818
extern void *CharCreate_KbCursorMoveRight(void *);
#endif
#ifndef OV_SELF_0211E82C
extern void *CharCreate_KbGridCtor(void *, int, int, void *);
#endif
#ifndef OV_SELF_0211E868
#ifdef OV011_KB_GRID_DTOR_VOID
extern void  CharCreate_KbGridDtor(void *);
#else
extern void *CharCreate_KbGridDtor(void *);
#endif
#endif
#ifndef OV_SELF_0211E880
extern void  CharCreate_KbGridSetCell(void *, int, int, unsigned int);
#endif
#ifndef OV_SELF_0211E8AC
extern unsigned int CharCreate_KbGridGetCell(void *, int, int);
#endif
extern void  CharCreate_KbCharTableDtor(void *);
#ifndef OV_SELF_0211E8E8
extern unsigned int CharCreate_KbCharTableGet(void *, unsigned int);
#endif
#ifndef OV_SELF_0211E904
extern unsigned int CharCreate_KbCharTableGetGlyph(void *, unsigned int);
#endif
#ifndef OV_SELF_0211E914
extern int   CharCreate_KbCharTableFind(void *, unsigned short);
#endif
#ifndef OV_SELF_0211E93C
extern void  CharCreate_KbCreate(const void *);
#endif
#ifndef OV_SELF_0211E964
extern void  CharCreate_KbDestroy(void);
#endif
#ifndef OV_SELF_0211E988
extern void  CharCreate_KbPageEntryCtor(void *);
#endif
extern void  CharCreate_KbPageEntryDtor(void *);
#ifndef OV_SELF_0211E9B4
extern void *CharCreate_KbCtor(void *, const void *);
#endif
extern void  CharCreate_KbCursorDefaultCtor(void *);
#ifndef OV_SELF_0211EB98
extern void *CharCreate_KbDtor(void *);
#endif
#ifndef OV_SELF_0211EC64
extern void *CharCreate_KbGetInstance(void);
#endif
#ifndef OV_SELF_0211EC8C
extern void  CharCreate_KbResetInput(void *, int);
#endif
#ifndef OV_SELF_0211ED1C
extern void  CharCreate_KbSetWideText(void *, void *, int);
#endif
#ifndef OV_SELF_0211EDA4
extern void  CharCreate_KbSetAsciiText(void *, void *, int);
#endif
#ifndef OV_SELF_0211EE2C
extern void  CharCreate_KbSetTaggedName(void *, void *);
#endif
#ifndef OV_SELF_0211EE64
extern int   CharCreate_KbGetWideText(void *, unsigned short *, int);
#endif
#ifndef OV_SELF_0211EEE8
extern int   CharCreate_KbGetAsciiText(void *, char *, int);
#endif
#ifndef OV_SELF_0211EF68
extern int   CharCreate_KbExportTaggedName(void *, void *);
#endif
#ifndef OV_SELF_0211EFCC
extern int   CharCreate_KbUpdate(void *);
#endif
#ifndef OV_SELF_0211F0B4
extern int   CharCreate_KbGetCloseStatus(void *);
#endif
#ifndef OV_SELF_0211F0BC
extern void *CharCreate_KbGetActiveGrid(void *);
#endif
#ifndef OV_SELF_0211F0EC
extern void *CharCreate_KbGetActiveCharTable(void *, int);
#endif
#ifndef OV_SELF_0211F17C
extern CharCreateKbCursor *CharCreate_KbGetActiveCursor(void *);
#endif
#ifndef OV_SELF_0211F1D0
extern unsigned int CharCreate_KbGetSelectedKeyCode(void *);
#endif
#ifndef OV_SELF_0211F1F8
extern unsigned int CharCreate_KbGetActiveSprite(void *);
#endif
#ifndef OV_SELF_0211F268
extern int   CharCreate_KbPressSelectedKey(void *);
#endif
#ifndef OV_SELF_0211F42C
extern int   CharCreate_KbBackspaceOrCancel(void *);
#endif
#ifndef OV_SELF_0211F458
extern int   CharCreate_KbSwitchPage(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F4CC
extern int   CharCreate_KbMoveCursor(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F568
extern void  CharCreate_KbJumpToConfirm(void *);
#endif
#ifndef OV_SELF_0211F58C
extern void  CharCreate_KbCursorSetCol(void *, int);
#endif
#ifndef OV_SELF_0211F59C
extern void  CharCreate_KbCursorSetRow(void *, int);
#endif
#ifndef OV_SELF_0211F5AC
extern int   CharCreate_KbIsValidKeyCode(void *, unsigned int);
#endif
#ifndef OV_SELF_0211F5E0
extern int   CharCreate_KbGetLayoutId(void *);
#endif
extern unsigned int CharCreate_KbTransformChar(void *, unsigned int, int, int);
#ifndef OV_SELF_0211F654
extern int   CharCreate_KbGetTextXOffset(void *);
#endif
#ifndef OV_SELF_0211F674
extern int   CharCreate_KbHandleUpEdge(void *, int, int);
#endif
#ifndef OV_SELF_0211F74C
extern int   CharCreate_KbHandleDownEdge(void *, int, int);
#endif
#ifndef OV_SELF_0211F824
extern int   CharCreate_KbHasNonSpaceChar(void *);
#endif
#ifndef OV_SELF_0211F8B0
extern void  CharCreate_KbInitGraphics(void *);
#endif
#ifndef OV_SELF_0211F9C8
extern void  CharCreate_KbSwapPageSprite(void *, int, int);
#endif
#ifndef OV_SELF_0211FA1C
extern void  CharCreate_KbReleaseGraphics(void *);
#endif
#ifndef OV_SELF_0211FA8C
extern void  CharCreate_KbRender(void *);
#endif

/* ---- ov011 externs: 2D-in-3D Animation Player ---- */
#ifndef OV_SELF_0211FE2C
extern unsigned int CharCreate_AnimCreate(unsigned int, unsigned int, const void *, const void *, const void *, unsigned int);
#endif
#ifndef OV_SELF_0211FF04
extern void  CharCreate_AnimDestroy(unsigned int);
#endif
#ifndef OV_SELF_0211FF28
extern void *CharCreate_AnimGetSlot(unsigned int);
#endif
#ifndef OV_SELF_0211FF3C
extern void *CharCreate_AnimPlayerCtor(void *);
#endif
#ifndef OV_SELF_0211FF5C
extern void *CharCreate_AnimPlayerDtor(void *);
#endif
#ifndef OV_SELF_0211FF84
extern void *CharCreate_AnimPlayerDelDtor(void *);
#endif
#ifndef OV_SELF_0211FFB0
extern void  CharCreate_AnimLoadFile(void *, const void *, void **, unsigned int *);
#endif
#ifndef OV_SELF_0211FFCC
extern void  CharCreate_AnimFreeFile(void *, void **);
#endif
#ifndef OV_SELF_0211FFE4
extern void  CharCreate_AnimSetClip(void *, int);
#endif
#ifndef OV_SELF_02120030
extern void  CharCreate_AnimSetTrack(void *, int, int);
#endif
#ifndef OV_SELF_02120064
extern void  CharCreate_AnimInitMatrix(void *, void *);
#endif
#ifndef OV_SELF_021200A8
extern void  CharCreate_AnimPushMatrix(void *);
#endif
#ifndef OV_SELF_021200C4
extern void  CharCreate_AnimTranslate(void *, int, int);
#endif
#ifndef OV_SELF_0212013C
extern void  CharCreate_AnimRotate(void *, int, int);
#endif
#ifndef OV_SELF_02120310
extern void  CharCreate_AnimScale(void *, int, int);
#endif
#ifndef OV_SELF_0212041C
extern unsigned int CharCreate_AnimMulRgba(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02120464
extern unsigned short CharCreate_AnimLerpRgb555(void *, int, int, int, int);
#endif
#ifndef OV_SELF_021204D8
extern int   CharCreate_AnimEvalScalarKeys(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0212057C
extern int   CharCreate_AnimEvalRgb555Keys(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0212061C
extern unsigned int CharCreate_AnimEvalRgbaKeys(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_0212074C
extern void  CharCreate_AnimApplyUvKey(void *, void *, const void *);
#endif
#ifndef OV_SELF_02120780
extern void  CharCreate_AnimEvalUvKeys(void *, void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_021208E4
extern unsigned char *CharCreate_AnimEvalNode(void *, unsigned char *, void *, void *, int, unsigned int, int);
#endif
#ifndef OV_SELF_02120D28
extern void *CharCreate_AnimEvalClip(void *, void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_02120D7C
extern void *CharCreate_AnimCopyPartCmds(void *, void *, void *);
#endif
#ifndef OV_SELF_02120DA4
extern void *CharCreate_AnimCopyClipCmds(void *, void *, void *);
#endif
#ifndef OV_SELF_02120DC4
extern void  CharCreate_AnimInitCmdSlots(void *, void *, unsigned int);
#endif
#ifndef OV_SELF_02120DF0
extern void  CharCreate_AnimFixupNodeTree(void *, void *);
#endif
#ifndef OV_SELF_02120E2C
extern void  CharCreate_AnimFixupPart(void *, void *);
#endif
#ifndef OV_SELF_02120EBC
extern void  CharCreate_AnimFixupTrack(void *, void *);
#endif
#ifndef OV_SELF_02120F08
extern void  CharCreate_AnimFixupClip(void *, void *);
#endif
#ifndef OV_SELF_02120F58
extern void  CharCreate_AnimFixupArchive(void *, void *);
#endif
#ifndef OV_SELF_02120F78
extern void  CharCreate_AnimBeginRender(void *);
#endif
#ifndef OV_SELF_02120FB4
extern void  CharCreate_AnimBeginVramUpload(void *, unsigned int);
#endif
#ifndef OV_SELF_02120FC8
extern void  CharCreate_AnimEndVramUpload(void *, unsigned int);
#endif
#ifndef OV_SELF_02120FDC
extern void  CharCreate_AnimExecVramUpload(void *, void *);
#endif
#ifndef OV_SELF_02120FFC
extern unsigned int CharCreate_AnimSubmitVramDma(void *, const void *);
#endif
#ifndef OV_SELF_02121090
extern unsigned int CharCreate_AnimUploadTex(void *, void *, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021210C8
extern unsigned int CharCreate_AnimUploadPltt(void *, void *, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02121100
extern void  CharCreate_AnimBaseCtor(void *);
#endif
#ifndef OV_SELF_021211B0
extern void  CharCreate_AnimBindArchive(void *);
#endif
#ifndef OV_SELF_02121200
extern void  CharCreate_AnimRender(void *);
#endif
#ifndef OV_SELF_021212B8
extern void  CharCreate_AnimStepFrame(void *);
#endif

/* ---- ov011 externs: Panel Factories, Customize, Race/Class, Scene, Banner, Preview, Draft ---- */
#ifndef OV_SELF_0212135C
extern void  CharCreate_RunSceneExitHook(void *);
#endif
#ifndef OV_SELF_021213C0
extern void  CharCreate_SpinnerInit(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021213D0
extern unsigned int CharCreate_SpinnerNext(void *);
#endif
#ifndef OV_SELF_021213E4
extern unsigned int CharCreate_SpinnerPrev(void *);
#endif
#ifndef OV_SELF_021213F8
extern void  CharCreate_RowListCtor(void *);
#endif
#ifndef OV_SELF_02121404
extern void *CharCreate_RowListDtor(void *);
#endif
#ifndef OV_SELF_0212141C
extern void  CharCreate_RowListAlloc(void *, int, unsigned int);
#endif
#ifndef OV_SELF_0212146C
extern CharCreateSpinner *CharCreate_RowListGetRow(void *, int);
#endif
#ifndef OV_SELF_02121484
extern void  CharCreate_RowListMoveDown(void *);
#endif
#ifndef OV_SELF_021214B0
extern void  CharCreate_RowListMoveUp(void *);
#endif
#ifndef OV_SELF_021215F0
extern void *CharCreate_CustomizeCtor(void *);
#endif
#ifndef OV_SELF_02121738
extern void  CharCreate_CustomizeApplyToDraft(void *, void *);
#endif
#ifndef OV_SELF_021217C4
extern void  CharCreate_CustomizeRender(void *, void *);
#endif
#ifndef OV_SELF_02121888
extern void  CharCreate_CustomizeDrawArrows(void *);
#endif
#ifndef OV_SELF_02121940
extern void  CharCreate_CustomizeDrawLabels(void *, void *);
#endif
#ifndef OV_SELF_021219C8
extern void  CharCreate_CustomizeDrawRowIcon(void *, int, unsigned int);
#endif
#ifndef OV_SELF_02121A24
extern void  CharCreate_CustomizeLoadFromDraft(void *, const void *);
#endif
#ifndef OV_SELF_02121AEC
#ifdef OV011_CUSTOMIZE_INIT_GFX_2ARG
extern void  CharCreate_CustomizeInitGraphics(void *, void *);
#else
extern void  CharCreate_CustomizeInitGraphics(void *);
#endif
#endif
#ifndef OV_SELF_02121B68
extern void  CharCreate_CustomizeReleaseGraphics(void *);
#endif
#ifndef OV_SELF_02121BB4
extern void  CharCreate_CustomizeSetupTextCanvas(void *, int, int, int, int);
#endif
#ifndef OV_SELF_02121C08
extern void  CharCreate_CustomizePlayVoicePreview(void *, int);
#endif
#ifndef OV_SELF_02121CDC
extern void *CharCreate_RaceClassCtor(void *);
#endif
#ifndef OV_SELF_02121E4C
extern void  CharCreate_RaceClassApplyToDraft(void *, void *);
#endif
#ifndef OV_SELF_02121E8C
extern void  CharCreate_RaceClassRender(void *, void *);
#endif
#ifndef OV_SELF_02121F84
extern void  CharCreate_RaceClassInitGraphics(void *);
#endif
#ifndef OV_SELF_0212216C
extern void  CharCreate_SceneCleanup(void *);
#endif
#ifndef OV_SELF_02122574
extern void *CharCreate_SceneCtor(void *);
#endif
#ifndef OV_SELF_02122598
extern void  CharCreate_SceneDtor(void *);
#endif
#ifndef OV_SELF_021225B0
extern void *CharCreate_BannerGetInstanceAlt(void);
#endif
#ifndef OV_SELF_02122600
extern void *CharCreate_BannerCtor(void *);
#endif
#ifndef OV_SELF_02122698
extern void  CharCreate_BannerInitDisplay(void *);
#endif
#ifndef OV_SELF_021226C8
extern void  CharCreate_BannerLoadBgAnim(void *);
#endif
#ifndef OV_SELF_02122718
extern void  CharCreate_BannerLoadClassAnim(void *, void *);
#endif
#ifndef OV_SELF_021227B4
extern void  CharCreate_BannerSetClassFrame(void *, int);
#endif
#ifndef OV_SELF_021227D0
extern void  CharCreate_BannerStop(void *);
#endif
#ifndef OV_SELF_021228C8
extern void  CharCreate_BannerResolveClassAnim(void *, int *, int *, const void *);
#endif
#ifndef OV_SELF_02122918
extern void *CharCreate_PreviewGetInstanceAlt(void);
#endif
#ifndef OV_SELF_02122968
extern void  CharCreate_PreviewEnterNameCamera(void *);
#endif
#ifndef OV_SELF_021229B4
extern void  CharCreate_PreviewExitNameCamera(void *);
#endif
#ifndef OV_SELF_02122A38
extern void  CharCreate_AppearanceSnapshotCopy(void *, const void *);
#endif
#ifndef OV_SELF_02122A4C
extern void *CharCreate_AppearanceCopyBytes8(void *, const void *);
#endif
#ifndef OV_SELF_02122A70
extern void *CharCreate_PreviewCtor(void *);
#endif
#ifndef OV_SELF_02122B94
extern void  CharCreate_PreviewSetupBg(void *, int);
#endif
#ifndef OV_SELF_02122C54
extern void  CharCreate_PreviewSyncActor(void *, void *);
#endif
#ifndef OV_SELF_02122E94
extern void  CharCreate_PreviewApplyCameraScale(void *);
#endif
#ifndef OV_SELF_02122EC0
extern void  CharCreate_PreviewSetClassWeapons(void *, int);
#endif
#ifndef OV_SELF_02122F98
extern void  CharCreate_DraftResetAppearance(void *);
#endif
#ifndef OV_SELF_02122FC8
extern void  CharCreate_DraftSyncGenderAndClass(void *);
#endif
#ifndef OV_SELF_02122FF4
extern void  CharCreate_DraftBuildStarterMag(void *, void *);
#endif
#ifndef OV_SELF_02123008
extern unsigned int CharCreate_DraftLookupVoiceId(const void *, int);
#endif
#ifndef OV_SELF_02123030
extern int   CharCreate_DraftLookupVoiceCue(void *, int);
#endif
#ifndef OV_SELF_02123058
extern void  CharCreate_DraftPreloadVoices(void *);
#endif
#ifndef OV_SELF_02123084
extern void  CharCreate_DraftCommitToSave(void *);
#endif
extern void *CharCreate_DraftInit(void *);
#ifndef OV_SELF_021232CC
extern void *CharCreate_NamePanelCtor(void *);
#endif
#ifndef OV_SELF_021234F0
extern void *CharCreate_ConfirmPanelCtor(void *);
#endif

/* ---- ARM9 global data externs ---- */
extern const short            g_CharCreate_SinCosTable[];
extern unsigned int           g_CharCreate_RaceClassBase[];
extern unsigned int           g_CharCreate_RaceClassCount[];
extern unsigned char          g_CharCreate_DefaultMagReq[];
extern unsigned int           g_CharCreate_GxDmaChannel[];
extern CharCreateCameraMgr   *g_CharCreate_CameraMgr;
extern void                  *g_CharCreate_LevelDataMgr;
#ifdef OV011_MODEFLAGS_STRUCT
extern CharCreateModeFlags    g_CharCreate_ModeFlags;
#else
extern signed char            g_CharCreate_ModeFlags[];
#endif
extern char                   g_CharCreate_GameConfig[];
extern char                   g_CharCreate_ClassModelTable[];

/* ---- ov011 global data externs ---- */
extern unsigned char          g_CharCreate_KbCursorDtorThumb[];
extern unsigned char          g_CharCreate_SpinnerCtorThumb[];
extern void                  *g_CharCreate_KbDirPath;
extern char                   g_CharCreate_KbActionBarCells[];
extern void                  *g_CharCreate_KbSpritePathsMain[];
extern void                  *g_CharCreate_KbSpritePathsAlt[];
extern int                    g_CharCreate_KbPageGlyphCounts[6];
extern CharCreateKbTableSet   g_CharCreate_KbPageCharTables;
extern const CharCreateCanvasDesc g_CharCreate_KbTextCanvasDesc;
extern unsigned short         g_CharCreate_KbPageSpecialCols[6][5];
extern const CharCreateAnimMatrix g_CharCreate_AnimIdentityMtx;
extern unsigned char          g_CharCreate_AnimOrthoMtx44[];
extern CharCreateVoidFn       g_CharCreate_VramBeginFns[];
extern CharCreateVoidFn       g_CharCreate_VramEndFns[];
extern CharCreateVramTransferFn g_CharCreate_VramTransferFns[];
extern CharCreateVoidFn       g_CharCreate_SceneExitHooks[];
extern void                  *g_CharCreate_CustomizeResPaths[3];
extern const CharCreateRowLabel g_CharCreate_RowLabelPattern;
extern const unsigned int     g_CharCreate_RowOptionCounts[];
extern const CharCreateCanvasDesc g_CharCreate_CustomizeCanvasDesc;
extern void * const           g_CharCreate_RaceBgPath[];
extern unsigned int           g_CharCreate_ClassItemStepY[];
extern unsigned int           g_CharCreate_ClassItemBaseY[];
extern int                    g_CharCreate_RaceToMenuIdx[];
extern void * const           g_CharCreate_RaceSpritePaths[];
extern const CharCreateScenePair g_CharCreate_DefaultScenePair;
extern void * const           g_CharCreate_BannerRaceFrames[];
extern const CharCreateBannerAnimPaths g_CharCreate_BannerAnimTable[];
extern void                  *g_CharCreate_PreviewBgPaths[];
extern unsigned char          g_CharCreate_StarterArmorItem[];
extern unsigned char          g_CharCreate_StarterConsumables[][16];
extern unsigned int           g_CharCreate_StarterPalettes[3][2][3];
extern unsigned char          g_CharCreate_StarterWeapons[][16];
extern CharCreateVoiceEntry   g_CharCreate_VoiceIdTable[14][8];
extern CharCreateVoiceEntry   g_CharCreate_VoiceCueTable[14][8];
#ifdef OV011_KB_BG_AS_WORDS
extern int                    g_CharCreate_KbBgPath[3];
#else
extern void                  *g_CharCreate_KbBgPath;
#endif
extern char                   g_CharCreate_KbFallbackCharTbl[];
extern unsigned char          g_CharCreate_KbFallbackCursor[];
extern int                    g_CharCreate_KbModeConfigTable[][3];
extern int                    g_CharCreate_KbModeLayoutTable[4][3];
extern unsigned char          g_CharCreate_KbCursorVtable[];
extern unsigned char          g_CharCreate_AnimPlayerVtable[];
extern unsigned char          g_CharCreate_AnimBaseVtable[];
extern unsigned int           g_CharCreate_LastClassId;
extern unsigned char          g_CharCreate_CustomizeVtable[];
extern void                  *g_CharCreate_RaceClassConfig[];
extern unsigned char          g_CharCreate_RaceClassVtable[];
extern unsigned char          g_CharCreate_BannerVtable[];
extern unsigned char          g_CharCreate_PreviewVtable[];
extern unsigned char          g_CharCreate_NamePanelVtable[];
extern unsigned char          g_CharCreate_ConfirmPanelVtable[];
extern CharCreateKbGlobals    g_CharCreate_KbGlobals;
extern char                   g_CharCreate_KbCharTblAtExit[];
extern unsigned char          g_CharCreate_KbCursorAtExit[];
extern unsigned int           g_CharCreate_AnimRenderState[];
extern void                  *g_CharCreate_AnimSlots[32];
extern int                    g_CharCreate_VoiceChannelIdx;
extern unsigned char          g_CharCreate_SceneAtExit[];
extern unsigned char          g_CharCreate_SceneInstance[];
extern void                  *g_CharCreate_BannerSlot;
extern void                  *g_CharCreate_PreviewSlot;
extern CharCreateDraft        g_CharCreate_Draft;
extern CharCreateTaggedName   g_CharCreate_DraftBackupName;
#ifdef OV011_RACEID_ARRAY
extern unsigned char          g_CharCreate_DraftRaceId[];
#else
extern signed char            g_CharCreate_DraftRaceId;
#endif

#ifdef __cplusplus
}

/* C++ inline deleter wrappers matching mwccarm operator-delete codegen */
#ifndef OV_SELF_0211E734
struct CharCreateKbBankObj {
    inline ~CharCreateKbBankObj() { CharCreate_KbKeyBankDtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};
#endif

struct CharCreatePromptSpriteObj {
    inline ~CharCreatePromptSpriteObj() { SpriteMgr_AttachObject(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

#ifndef OV_SELF_0211E868
struct CharCreateKbGridObj {
    inline ~CharCreateKbGridObj() { CharCreate_KbGridDtor(this); }
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};
#endif

struct CharCreateKbCharTableObj {
    inline ~CharCreateKbCharTableObj() {}
    inline void operator delete(void *ptr) { psz_delete(ptr); }
};

#ifndef OV_SELF_0211E868
struct CharCreateKbKeyBankCpp {
    CharCreateKbGridObj      *grids[6];
    CharCreateKbCharTableObj *char_tables[6][4];
};
#endif

class CharCreateCameraResetIface {
public:
    virtual void ResetCamera(void);
};
#endif

#endif /* PSZ_OV011_H */
