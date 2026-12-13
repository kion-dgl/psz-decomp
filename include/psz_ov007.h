/* Readable-layer structs, hardware register helpers, and symbol bridges for
 * Phantasy Star Zero overlay ov007 (ResultScreen — mission result / roster summary).
 */
#ifndef PSZ_OV007_H
#define PSZ_OV007_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Hardware MMIO display control registers ---- */
#define OV007_REG_MAIN_BG1CNT_PTR   OV_REG_U16_PTR(0x0400000au)
#define OV007_REG_MAIN_BG3CNT       OV_REG_U16(0x0400000eu)
#define OV007_REG_SUB_BG3CNT_PTR    OV_REG_U16_PTR(0x0400100eu)

/* ---- ARM9 symbol bridges (reusing established ARM9 bridge names) ---- */
#define crt_register_atexit         FUN_0200c594
#define FbMem_ZeroBytes             FUN_0200c938
#define GameStateManager_GetInstance FUN_0200d16c
#define NNS_G2dPushMtx              FUN_020144f0
#define NNS_G2dPopMtx               FUN_02014714
#define G10_GxMainBg1ScrPtr         FUN_0205e090
#define G10_GxSubBg1ScrPtr          FUN_0205e0c4
#define G2_GetBG3ScrPtr             FUN_0205e1dc
#define G10_GxMainBg1CharPtr        FUN_0205e328
#define G10_GxMainBg3CharPtr        FUN_0205e40c
#define AT1_MI_CpuFillFast          FUN_0206557c
#define vec16_zero                  FUN_02071d0c
#define G10_IconApplyDefaults       FUN_02090b44
#define MsgTable_LookupPair         FUN_02093b2c
#define MsgTableMgr_GetSlot         FUN_02093c00
#define G2_SetVisiblePlaneMask      FUN_020a45a4
#define ScrollListUi_Ctor           FUN_020aef80
#define ShopRangeCursor_Ctor        FUN_020af01c
#define UiDialogPanel_DtorB         FUN_020af120
#define ScrollListUi_Update         FUN_020af1ec
#define G8PairSlot_Copy8            FUN_020b2234
#define G8SoundSubHandler_Init      FUN_020b3044
#define psz_new                     FUN_020ba894
#define psz_delete                  FUN_020ba8ac
#define Pad_IsRepeatPressed         FUN_020bbf6c
#define WifiRoster_GetRecordByIndex FUN_020c1138
#define G2dResMgr_GetInstance       FUN_020c1fc8
#define SpriteBank_PurgeKey         FUN_020c212c
#define G10_GfxLoadSubAsset         FUN_020c2438
#define G2dResMgr_ReleaseHandle     FUN_020c2624
#define G2dBgLayer_Ctor             FUN_020c2b50
#define UiV6_TouchMenuBaseDtor      FUN_020c2b68
#define G2dBgLayer_LoadSync         FUN_020c2b84
#define SubHudSprite_Submit         FUN_020c32b4
#define PaletteFade_Ctor            FUN_020c3564
#define PaletteFade_NullCallback    FUN_020c3578
#define PaletteFade_Reset           FUN_020c3588
#define TextCanvas_InitFromDesc     FUN_020c35d4
#define TextLayer_DrawControlStr    FUN_020c3788
#define TextLayer_DrawWideStr       FUN_020c3864
#define TextBox_CalcTileSpan        FUN_020c38c8
#define TextBoxCanvas_ClearSurface  FUN_020c38f0
#define DWC_FriendKeyToData         FUN_020dd468

/* ---- ov007 (ResultScreen) function bridges ---- */
#define ResultScreen_SetRosterCursor          FUN_overlay_7__0211e640
#define ResultScreen_SetActionCursor          FUN_overlay_7__0211e64c
#define ResultScreen_RequestToggleFlagA       FUN_overlay_7__0211e658
#define ResultScreen_RequestToggleFlagB       FUN_overlay_7__0211e664
#define ResultScreen_GetRosterRecord          FUN_overlay_7__0211e670
#define ResultScreen_GetEntryKind             FUN_overlay_7__0211e694
#define ResultScreen_GetEntryFlags            FUN_overlay_7__0211e6b0
#define ResultScreen_GetEntryCount            FUN_overlay_7__0211e6cc
#define ResultScreen_ResetSession             FUN_overlay_7__0211e700
#define ResultScreen_ReleaseSubState          FUN_overlay_7__0211e750
#define ResultScreen_SessionCtor              FUN_overlay_7__0211ee58
#define ResultScreen_SessionDtor              FUN_overlay_7__0211ee94
#define ResultScreen_ListWidgetCtor           FUN_overlay_7__0211eea8
#define ResultScreen_ListWidgetDtor           FUN_overlay_7__0211eec8
#define ResultScreen_ListWidgetDelete         FUN_overlay_7__0211eed4
#define ResultScreen_ListWidgetOnConfirm      FUN_overlay_7__0211eee8
#define ResultScreen_ListWidgetOnCancel       FUN_overlay_7__0211ef34
#define ResultScreen_ListWidgetUpdate         FUN_overlay_7__0211ef48
#define ResultScreen_ListWidgetGetRecord      FUN_overlay_7__0211efac
#define ResultScreen_ListWidgetGetEntryPair   FUN_overlay_7__0211efb8
#define ResultScreen_ListWidgetGetCount       FUN_overlay_7__0211efd0
#define ResultScreen_GetDetailPanelA          FUN_overlay_7__0211efd8
#define ResultScreen_GetDetailPanel           FUN_overlay_7__0211efe4
#define ResultScreen_CreateDetailPanel        FUN_overlay_7__0211eff0
#define ResultScreen_DestroyDetailPanel       FUN_overlay_7__0211f014
#define ResultScreen_DetailPanelShowEntry     FUN_overlay_7__0211f040
#define ResultScreen_FormatFriendCodeWide     FUN_overlay_7__0211f0c8
#define ResultScreen_SetSubBg3Control         FUN_overlay_7__0211f0f8
#define ResultScreen_DetailPanelCtor          FUN_overlay_7__0211f11c
#define ResultScreen_CreateActionMenu         FUN_overlay_7__0211f2fc
#define ResultScreen_CreateListWidget         FUN_overlay_7__0211f314
#define ResultScreen_RunCleanupHook           FUN_overlay_7__0211f364
#define ResultScreen_ActionMenuCtor           FUN_overlay_7__0211f3c0
#define ResultScreen_ActionMenuDtor           FUN_overlay_7__0211f4c8
#define ResultScreen_ActionMenuDelete         FUN_overlay_7__0211f540
#define ResultScreen_ActionMenuShowRoot       FUN_overlay_7__0211f5c0
#define ResultScreen_ActionMenuShowConfirmA   FUN_overlay_7__0211f680
#define ResultScreen_ActionMenuShowConfirmB   FUN_overlay_7__0211f7a0
#define ResultScreen_ActionMenuOnConfirm      FUN_overlay_7__0211f8c0
#define ResultScreen_ActionMenuOnCancel       FUN_overlay_7__0211f940
#define ResultScreen_ActionMenuUpdate         FUN_overlay_7__0211f964
#define ResultScreen_ActionMenuDrawButtons    FUN_overlay_7__0211fa0c
#define ResultScreen_ActionMenuDrawDialog     FUN_overlay_7__0211fa5c
#define ResultScreen_ActionMenuInitGfx        FUN_overlay_7__0211fabc
#define ResultScreen_SetMainBg1Control        FUN_overlay_7__0211fb58
#define ResultScreen_ActionMenuInitCanvas     FUN_overlay_7__0211fb84
#define ResultScreen_ActionMenuCleanupGfx     FUN_overlay_7__0211fbf4
#define ResultScreen_ActionMenuCountOptions   FUN_overlay_7__0211fc38
#define ResultScreen_ActionMenuGetOptionIndex FUN_overlay_7__0211fc58
#define ResultScreen_StaticInit               FUN_overlay_7__0211fd84

/* ---- ov007 (ResultScreen) global data bridges ---- */
#define g_ResultScreen_DtorThumb              DAT_overlay_7__0211ee95
#define g_ResultScreen_DefaultDescTable       DAT_overlay_7__0211fc80
#define g_ResultScreen_EmptyEventDesc         DAT_overlay_7__0211fce4
#define g_ResultScreen_CodeTextDesc           DAT_overlay_7__0211fcfc
#define g_ResultScreen_NameTextDesc           DAT_overlay_7__0211fd1c
#define g_ResultScreen_CleanupTable           DAT_overlay_7__0211fd3c
#define g_ResultScreen_ActionMsgIds           DAT_overlay_7__0211fd5c
#define g_ResultScreen_MenuTextDesc           DAT_overlay_7__0211fd64
#define g_ResultScreen_ListVtable             DAT_overlay_7__0211fdc8
#define g_ResultScreen_DetailVtable           DAT_overlay_7__0211fdf4
#define g_ResultScreen_DetailBgPath           DAT_overlay_7__0211fe00
#define g_ResultScreen_SpriteBankId           DAT_overlay_7__0211fe1c
#define g_ResultScreen_SpriteAssetIds         DAT_overlay_7__0211fe20
#define g_ResultScreen_ActionMenuVtable       DAT_overlay_7__0211fe88
#define g_ResultScreen_ActionMenuBgPath       DAT_overlay_7__0211fea0
#define g_ResultScreen_AtExitNode             DAT_overlay_7__0211fecc
#define g_ResultScreen_Session                DAT_overlay_7__0211fed8
#define g_ResultScreen_RosterIds              DAT_overlay_7__0211fef4
#define g_ResultScreen_EntryKinds             DAT_overlay_7__0211fff4
#define g_ResultScreen_EntryFlags             DAT_overlay_7__021200f4
#define g_ResultScreen_InputFlags             DAT_overlay_7__021201d8
#define g_ResultScreen_DetailPanel            DAT_overlay_7__02120218

/* ---- Data structures ---- */
typedef struct {
    unsigned int lo;
    unsigned int hi;
} ResultScreenPair;

typedef struct {
    int words[8]; /* 0x00..0x1f */
} ResultScreenTextDesc;

typedef struct {
    unsigned short attr[4]; /* 0x00..0x07 */
    int            pos[2];  /* 0x08..0x0f */
} ResultScreenSpriteDesc;

typedef struct {
    int mode;            /* 0x00 */
    int action_cursor;   /* 0x04 */
    int roster_cursor;   /* 0x08 */
    int reserved_0c;     /* 0x0c */
    int reserved_10;     /* 0x10 */
    int active_slot;     /* 0x14 */
    int entry_count;     /* 0x18 */
    int roster_ids[64];  /* 0x1c..0x11b */
    int entry_kinds[64]; /* 0x11c..0x21b */
    int entry_flags[64]; /* 0x21c..0x31b */
    int toggle_state[4]; /* 0x31c..0x32b */
    int sub_state_head;  /* 0x32c */
} ResultScreenSession;

typedef struct {
    void *vtbl;             /* 0x00 */
    char  header_pad[12];   /* 0x04..0x0f */
    char  bg_layer[4];      /* 0x10..0x13 */
    char  header_canvas[60];/* 0x14..0x4f */
    char  prompt_canvas[60];/* 0x50..0x8b */
    int   sprite_ids[2];    /* 0x8c..0x93 */
} ResultScreenActionMenuRes;

typedef struct {
    char         pad_00[0x50]; /* 0x00..0x4f */
    unsigned int bg3_scr_size; /* 0x50 */
    unsigned int bg3_chr_size; /* 0x54 */
} ResultScreenVramInfo;

typedef struct {
    char                  pad_00[0x10]; /* 0x00..0x0f */
    ResultScreenVramInfo *vram_info;    /* 0x10 */
} ResultScreenGfxOwner;

typedef void (*ResultScreenCleanupFn)(void);

/* ---- ARM9 extern declarations ---- */
extern void  crt_register_atexit(void *, void *, void *);
extern void  FbMem_ZeroBytes(void *, unsigned int);
extern void *GameStateManager_GetInstance(void);
extern void  NNS_G2dPushMtx(void);
extern void  NNS_G2dPopMtx(void);
extern void  vec16_zero(void *);
extern void  G10_IconApplyDefaults(void *);
extern const signed char *MsgTable_LookupPair(void *, unsigned int, unsigned int);
extern void *MsgTableMgr_GetSlot(int);
extern void  G2_SetVisiblePlaneMask(int);
extern void *ScrollListUi_Ctor(void *, unsigned int, unsigned int);
extern void  ShopRangeCursor_Ctor(void *, int, int);
extern void  UiDialogPanel_DtorB(void *);
extern int   ScrollListUi_Update(void *, void *);
extern void *G8PairSlot_Copy8(void *, const void *);
extern void  G8SoundSubHandler_Init(void *);
extern void *psz_new(unsigned int);
extern void  psz_delete(void *);
extern int   Pad_IsRepeatPressed(int);
extern void *WifiRoster_GetRecordByIndex(int);
extern void *G2dResMgr_GetInstance(void);
extern void  SpriteBank_PurgeKey(void *, int);
extern int   G10_GfxLoadSubAsset(void *, unsigned int, unsigned int, unsigned int);
extern void  G2dResMgr_ReleaseHandle(void *, void *);
extern void  G2dBgLayer_Ctor(void *);
extern void  UiV6_TouchMenuBaseDtor(void *);
extern void  G2dBgLayer_LoadSync(void *, const void *, int, int, int);
extern void  SubHudSprite_Submit(void *, unsigned int);
extern void  PaletteFade_Ctor(void *);
extern void  PaletteFade_NullCallback(void *);
extern void  PaletteFade_Reset(void *);
extern void  TextCanvas_InitFromDesc(void *, void *);
extern void  TextLayer_DrawControlStr(void *, const signed char *, int, int, int);
extern void  TextLayer_DrawWideStr(void *, const unsigned short *, int, int, unsigned int);
extern int   TextBox_CalcTileSpan(void *, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
extern unsigned int DWC_FriendKeyToData(char *, unsigned long long);

#ifdef OV007_ARM_HELPERS
#pragma thumb off
extern void *G10_GxMainBg1ScrPtr(void);
extern void *G10_GxSubBg1ScrPtr(void);
extern void *G10_GxMainBg1CharPtr(void);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#pragma thumb on
#else
extern void *G2_GetBG3ScrPtr(void);
extern void *G10_GxMainBg3CharPtr(void);
extern void  AT1_MI_CpuFillFast(unsigned int, void *, unsigned int);
#endif

/* ---- ov007 global data declarations ---- */
extern char                  g_ResultScreen_DtorThumb[];
extern unsigned int          g_ResultScreen_DefaultDescTable[];
extern unsigned int          g_ResultScreen_EmptyEventDesc[];
extern ResultScreenTextDesc  g_ResultScreen_CodeTextDesc;
extern ResultScreenTextDesc  g_ResultScreen_NameTextDesc;
extern ResultScreenCleanupFn g_ResultScreen_CleanupTable[];
extern unsigned int          g_ResultScreen_ActionMsgIds[];
extern ResultScreenTextDesc  g_ResultScreen_MenuTextDesc;
extern unsigned char         g_ResultScreen_ListVtable[];
extern char                  g_ResultScreen_DetailVtable[];
extern const char            g_ResultScreen_DetailBgPath[];
extern unsigned int          g_ResultScreen_SpriteBankId;
extern unsigned int          g_ResultScreen_SpriteAssetIds[];
extern unsigned int          g_ResultScreen_ActionMenuVtable[];
extern const char            g_ResultScreen_ActionMenuBgPath[];
extern char                  g_ResultScreen_AtExitNode[];
extern int                   g_ResultScreen_Session[];
extern int                   g_ResultScreen_RosterIds[];
extern unsigned int          g_ResultScreen_EntryKinds[];
extern unsigned int          g_ResultScreen_EntryFlags[];
extern int                   g_ResultScreen_InputFlags[];
extern void                 *g_ResultScreen_DetailPanel;

/* ---- ov007 function declarations (guarded by OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_0211E640
extern void ResultScreen_SetRosterCursor(int);
#endif
#ifndef OV_SELF_0211E64C
extern void ResultScreen_SetActionCursor(int);
#endif
#ifndef OV_SELF_0211E658
extern void ResultScreen_RequestToggleFlagA(void);
#endif
#ifndef OV_SELF_0211E664
extern void ResultScreen_RequestToggleFlagB(void);
#endif
#ifndef OV_SELF_0211E670
extern void *ResultScreen_GetRosterRecord(int);
#endif
#ifndef OV_SELF_0211E694
extern unsigned int ResultScreen_GetEntryKind(int);
#endif
#ifndef OV_SELF_0211E6B0
extern unsigned int ResultScreen_GetEntryFlags(int);
#endif
#ifndef OV_SELF_0211E6CC
#ifdef OV007_ENTRY_COUNT_THUNK
extern void ResultScreen_GetEntryCount(void *);
#else
extern int ResultScreen_GetEntryCount(void);
#endif
#endif
#ifndef OV_SELF_0211E700
extern void ResultScreen_ResetSession(void *);
#endif
#ifndef OV_SELF_0211E750
extern void ResultScreen_ReleaseSubState(void *);
#endif
#ifndef OV_SELF_0211EE58
extern void *ResultScreen_SessionCtor(void *);
#endif
#ifndef OV_SELF_0211EE94
extern void *ResultScreen_SessionDtor(void *);
#endif
#ifndef OV_SELF_0211EEA8
extern void *ResultScreen_ListWidgetCtor(void *, unsigned int);
#endif
#ifndef OV_SELF_0211EEC8
extern char *ResultScreen_ListWidgetDtor(void *);
#endif
#ifndef OV_SELF_0211EED4
extern char *ResultScreen_ListWidgetDelete(void *);
#endif
#ifndef OV_SELF_0211EF34
extern int ResultScreen_ListWidgetOnCancel(void *, unsigned short *);
#endif
#ifndef OV_SELF_0211EF48
extern int ResultScreen_ListWidgetUpdate(void *, void *);
#endif
#ifndef OV_SELF_0211EFAC
extern void *ResultScreen_ListWidgetGetRecord(void *, int);
#endif
#ifndef OV_SELF_0211EFB8
extern void ResultScreen_ListWidgetGetEntryPair(void *, unsigned int *, int);
#endif
#ifndef OV_SELF_0211EFD0
extern void ResultScreen_ListWidgetGetCount(void *);
#endif
#ifndef OV_SELF_0211EFD8
extern void *ResultScreen_GetDetailPanelA(void);
#endif
#ifndef OV_SELF_0211EFE4
extern void *ResultScreen_GetDetailPanel(void);
#endif
#ifndef OV_SELF_0211EFF0
extern void ResultScreen_CreateDetailPanel(void);
#endif
#ifndef OV_SELF_0211F014
extern void ResultScreen_DestroyDetailPanel(void);
#endif
#ifndef OV_SELF_0211F040
extern void ResultScreen_DetailPanelShowEntry(void *, int);
#endif
#ifndef OV_SELF_0211F0C8
extern void ResultScreen_FormatFriendCodeWide(void *, unsigned short *, const signed char *);
#endif
#ifndef OV_SELF_0211F0F8
extern void ResultScreen_SetSubBg3Control(unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211F11C
extern void *ResultScreen_DetailPanelCtor(void *);
#endif
#ifndef OV_SELF_0211F2FC
extern void *ResultScreen_CreateActionMenu(int);
#endif
#ifndef OV_SELF_0211F314
extern void *ResultScreen_CreateListWidget(int);
#endif
#ifndef OV_SELF_0211F364
extern void ResultScreen_RunCleanupHook(int);
#endif
#ifndef OV_SELF_0211F3C0
extern void *ResultScreen_ActionMenuCtor(void *, int);
#endif
#ifndef OV_SELF_0211F4C8
extern void *ResultScreen_ActionMenuDtor(void *);
#endif
#ifndef OV_SELF_0211F540
extern void *ResultScreen_ActionMenuDelete(void *);
#endif
#ifndef OV_SELF_0211F5C0
extern void ResultScreen_ActionMenuShowRoot(void *);
#endif
#ifndef OV_SELF_0211F680
extern void ResultScreen_ActionMenuShowConfirmA(void *);
#endif
#ifndef OV_SELF_0211F7A0
extern void ResultScreen_ActionMenuShowConfirmB(void *);
#endif
#ifndef OV_SELF_0211F8C0
extern int ResultScreen_ActionMenuOnConfirm(void *, void *);
#endif
#ifndef OV_SELF_0211F940
extern int ResultScreen_ActionMenuOnCancel(void *, void *);
#endif
#ifndef OV_SELF_0211F964
extern int ResultScreen_ActionMenuUpdate(void *);
#endif
#ifndef OV_SELF_0211FA0C
extern void ResultScreen_ActionMenuDrawButtons(void *, int, int);
#endif
#ifndef OV_SELF_0211FA5C
extern void ResultScreen_ActionMenuDrawDialog(void *, int);
#endif
#ifndef OV_SELF_0211FABC
extern void ResultScreen_ActionMenuInitGfx(void *);
#endif
#ifndef OV_SELF_0211FB58
extern void ResultScreen_SetMainBg1Control(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0211FB84
extern void ResultScreen_ActionMenuInitCanvas(void *, void *, int, int, int, int, int);
#endif
#ifndef OV_SELF_0211FBF4
extern void ResultScreen_ActionMenuCleanupGfx(void *);
#endif
#ifndef OV_SELF_0211FC38
extern int ResultScreen_ActionMenuCountOptions(void *);
#endif
#ifndef OV_SELF_0211FC58
extern int ResultScreen_ActionMenuGetOptionIndex(void *);
#endif
#ifndef OV_SELF_0211FD84
extern void ResultScreen_StaticInit(void);
#endif

enum {
    OV007_FALSE = 0,
    OV007_TRUE  = 1
};
#define OV007_ENUM_TEST(expr) ((expr) ? OV007_TRUE : OV007_FALSE)

static inline void ResultScreen_DrawOrClearText(void *canvas, const signed char *label, int pos_x, int pos_y)
{
    if (label != 0)
        TextLayer_DrawControlStr(canvas, label, pos_x, pos_y, 2);
    else
        TextBoxCanvas_ClearSurface(canvas, 0);
}

#ifdef __cplusplus
}

struct ResultScreenListInterface {
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual char *get_record(int entry_id);
};
#endif

#endif /* PSZ_OV007_H */
