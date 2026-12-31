/* Readable-layer structs, constants, and symbol bridges for overlay ov013
 * (MpLobby — Multi-Play lobby, mode selection, room browser, and wait room).
 */
#ifndef PSZ_OV013_H
#define PSZ_OV013_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Hardware registers ---- */
#define OV_REG_DISPCNT_MAIN_PTR   OV_REG_U32_PTR(0x04000000u)
#define OV_REG_BG0CNT_MAIN        OV_REG_U16(0x04000008u)
#define OV_REG_BG1CNT_MAIN        OV_REG_U16(0x0400000au)

/* Safe delete helpers matching mwccarm C++ `if (p) { delete p; p = 0; }` null-check lowering */
#define MP_SAFE_DELETE(field, dtor_fn) \
    do { \
        void *_mp_obj = (field); \
        if (_mp_obj) { \
            if (_mp_obj) { \
                (dtor_fn)(_mp_obj); \
                psz_delete(_mp_obj); \
            } \
            (field) = 0; \
        } \
    } while (0)

#define MP_SAFE_VDELETE(field, vslot) \
    do { \
        void *_mp_obj = (field); \
        if (_mp_obj) { \
            if (_mp_obj) { \
                OV_VCALL0_VOID(_mp_obj, (vslot)); \
            } \
            (field) = 0; \
        } \
    } while (0)

/* ---- Callback and factory function pointer types ---- */
typedef void *(*MpCtorFn)(void *);
typedef void  (*MpDtorFn)(void *);
typedef void *(*MpSubMenuFactoryFn)(int);
typedef struct MpLobbySceneCore *(*MpSceneCoreDtorFn)(struct MpLobbySceneCore *);

/* ---- Overlay 13 data structures ---- */
typedef struct MpTextCanvasDesc {
    int tile_base;
    int attr_a;
    int attr_b;
    int attr_c;
    int pos_y;
    int attr_e;
    int attr_f;
    int attr_g;
} MpTextCanvasDesc;

typedef struct MpTextCanvas {
    char data[60];
} MpTextCanvas;

typedef struct MpSubHudMgr {
    int reserved[5];
    int layout_id;
} MpSubHudMgr;

typedef struct MpMenuEvent {
    unsigned short event_type;
    unsigned short sub_code;
    int payload;
} MpMenuEvent;

typedef struct MpSpriteItem {
    unsigned short glyph;
    unsigned short palette;
    unsigned short priority;
    unsigned short pad;
    unsigned int x;
    unsigned int y;
} MpSpriteItem;

typedef struct MpWirelessParentInfo {
    char header[80];
    char zone_card[1];
} MpWirelessParentInfo;

typedef struct MpRoomListMenu {
    void *vtable;
    int selected;
    int item_count;
    int cursor_flags;
    int room_count;
    MpTextCanvas room_slots[4];
    MpTextCanvas status_box;
} MpRoomListMenu;

typedef struct MpModeSelectMenu {
    void *vtable;
    int selected;
    int item_count;
    int cursor_flags;
} MpModeSelectMenu;

typedef struct MpWaitRoomMenu {
    void *vtable;
    int role_mode;
    int wait_state;
    int need_clear_slot0;
    MpTextCanvas status_box;
    void *prompt_sprite;
    int banner_timer;
    int banner_page;
} MpWaitRoomMenu;

typedef struct MpWideName8 {
    unsigned short chars[8];
} MpWideName8;

typedef struct MpLobbyPreviewRecord {
    MpWideName8 player_name;
    MpWideName8 greeting_name;
    unsigned char appearance[0x44];
} MpLobbyPreviewRecord;

typedef struct MpZoneCardSlot {
    unsigned char header[0x14];
    MpWideName8 player_name;
    MpWideName8 greeting_name;
    signed char class_info[4];
    unsigned char visual_params[8];
    unsigned char race_flags;
    unsigned char tail_pad[0x0f];
} MpZoneCardSlot;

typedef struct MpCameraCreateDesc {
    unsigned int words[6];
} MpCameraCreateDesc;

typedef struct MpStageCameraMgr {
    char pad_00[64];
    void *camera_slots[9];
    unsigned int active_slot_index;
} MpStageCameraMgr;

typedef struct MpLobbyEventPair {
    unsigned short event_type;
    unsigned short event_sub_code;
    unsigned int event_param;
} MpLobbyEventPair;

typedef struct MpLobbyMenuHolder {
    unsigned int menu_index;
    void *active_menu;
    MpLobbyEventPair pending_event;
    int fade_mode;
} MpLobbyMenuHolder;

typedef struct MpLobbySceneCore {
    unsigned int net_phase;
    int selected_mode;
    int selected_room;
    int reserved_a;
    int reserved_b;
    int active_slot;
    int reserved_c;
    int reserved_d;
    MpLobbyMenuHolder holder;
} MpLobbySceneCore;

typedef struct MpLobbyGlobalState {
    unsigned int atexit_node[3];
    MpLobbySceneCore core;
} MpLobbyGlobalState;

/* ---- Shared ARM9 function bridges (arm9_bridges.json) ---- */
#define crt_construct_array          FUN_0200c394
#define crt_destroy_array            FUN_0200c4d4
#define crt_register_atexit          FUN_0200c594
#define NNS_G2dPushMtx               FUN_020144f0
#define NNS_G2dPopMtx                FUN_02014714
#define Camera3D_Create              FUN_02033b9c
#define PlayerManager_Create         FUN_0203e6d8
#define MagMgr_Startup               FUN_0204f298
#define G10_GxSubBg0ScrPtr           FUN_0205e070
#define G10_GxSubBg1ScrPtr           FUN_0205e0c4
#define G10_GxSubBg1CharPtr          FUN_0205e35c
#define AT1_MI_CpuFillFast           FUN_0206557c
#define NetManager_InitMode          FUN_02072fec
#define NetSession_GetActivePeerCount FUN_02073120
#define NetSession_GetMaxPeerCount   FUN_0207315c
#define NetSession_GetSubMode        FUN_02073310
#define ZoneCard_GetGlobalTable      FUN_020734f4
#define AreaCam_ApplyPresetMode      FUN_020841d0
#define PartyIdHolder_Reset          FUN_02084bc4
#define PartyMgr_ResetGlobal         FUN_02084d98
#define EquipBag_GetInstance         FUN_02086e3c
#define SaveSlot_CopySummaryRecord   FUN_020870e8
#define G8SaveMgr_HasLoadedProfile   FUN_02087138
#define SaveBufMgr_AllocSlots        FUN_020876c8
#define SubHudMgr_Create             FUN_020907d4
#define SubHudMgr_Destroy            FUN_020907f8
#define SubHudMgr_GetOrCreate        FUN_0209081c
#define SubHudMgr_Exists             FUN_02090834
#define FieldHudPrompt_RenderOverlays FUN_02090a28
#define G10_IconApplyDefaults        FUN_02090b44
#define SubHudSlot_SubmitSprite      FUN_02090b54
#define SubHudMgr_EnsureInit         FUN_02090ba8
#define MsgTable_LookupPair          FUN_02093b2c
#define MsgTableMgr_Create           FUN_02093b50
#define MsgTableMgr_GetSlot          FUN_02093c00
#define HudMgr_CreateSingleton       FUN_020a43fc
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
#define ShopRangeCursor_Ctor         FUN_020af01c
#define ZarcTable_ExtractAll         FUN_020afe0c
#define G8PairSlot_Copy8             FUN_020b2234
#define G8SoundSubHandler_Init       FUN_020b3044
#define SpriteMgr_AttachObject       FUN_020b3074
#define UiV6_PromptSpriteSetVisible  FUN_020b3088
#define ZoneCard_IsEmpty             FUN_020b3bc8
#define ZoneCard_ResolveOrDefault    FUN_020b3cbc
#define psz_new                      FUN_020ba894
#define psz_delete                   FUN_020ba8ac
#define Wireless_GetParentCount      FUN_020bb0bc
#define Wireless_GetParentInfo       FUN_020bb0c8
#define WifiRoster_GetStatusBlockPtr FUN_020c0788
#define SoundMgr_PlayBgm             FUN_020c18d8
#define AudioMgr_SetTrackParam       FUN_020c1a78
#define SoundMgr_LoadSeq             FUN_020c1aac
#define ScreenFade_Start             FUN_020c2d94
#define ScreenFade_IsAnyActive       FUN_020c2e38
#define PaletteFade_Ctor             FUN_020c3564
#define PaletteFade_NullCallback     FUN_020c3578
#define PaletteFade_Reset            FUN_020c3588
#define PaletteFade_UploadBlackPltt  FUN_020c35ac
#define TextCanvas_InitFromDesc      FUN_020c35d4
#define TextLayer_DrawControlStr     FUN_020c3788
#define TextLayer_DrawWideStr        FUN_020c3864
#define TextBox_CalcTileSpan         FUN_020c38c8
#define TextBoxCanvas_ClearSurface   FUN_020c38f0
#define PSZ_Str16_Init               FUN_020c4434

/* ---- Shared ARM9 global bridges ---- */
#define g_StageCameraMgr             DAT_02108c84
#define g_NetSession                 DAT_0211a210
#define g_GameConfig                 DAT_0211a51c
#define g_ZarcTableState             DAT_0211a9c4

/* ---- Overlay 13 function bridges ---- */
#define MpRoomListMenu_Ctor          FUN_overlay_13__0211e640
#define MpRoomListMenu_Dtor          FUN_overlay_13__0211e750
#define MpRoomListMenu_DeletingDtor  FUN_overlay_13__0211e7b4
#define MpRoomListMenu_OnConfirm     FUN_overlay_13__0211e81c
#define MpRoomListMenu_OnCancel      FUN_overlay_13__0211e838
#define MpRoomListMenu_Update        FUN_overlay_13__0211e848
#define MpRoomListMenu_SetStatusText FUN_overlay_13__0211e950
#define MpModeSelectMenu_Ctor        FUN_overlay_13__0211e990
#define MpModeSelectMenu_Dtor        FUN_overlay_13__0211ea14
#define MpModeSelectMenu_DeletingDtor FUN_overlay_13__0211ea18
#define MpModeSelectMenu_OnConfirm   FUN_overlay_13__0211ea24
#define MpModeSelectMenu_OnCancel    FUN_overlay_13__0211ea48
#define MpModeSelectMenu_Update      FUN_overlay_13__0211ea54
#define MpModeSelectMenu_Create      FUN_overlay_13__0211eb28
#define MpLobby_CreateSubMenu        FUN_overlay_13__0211eb40
#define MpWaitRoomMenu_Ctor          FUN_overlay_13__0211eb5c
#define MpWaitRoomMenu_Dtor          FUN_overlay_13__0211ec2c
#define MpWaitRoomMenu_DeletingDtor  FUN_overlay_13__0211ec78
#define MpWaitRoomMenu_OnConfirm     FUN_overlay_13__0211ecc8
#define MpWaitRoomMenu_OnCancel      FUN_overlay_13__0211ed10
#define MpWaitRoomMenu_Update        FUN_overlay_13__0211ed38
#define MpWaitRoomMenu_SetStatusText FUN_overlay_13__0211eef4
#define MpWaitRoomMenu_SetBanner     FUN_overlay_13__0211ef30
#define MpLobby_ReturnZero           FUN_overlay_13__0211efb8
#define MpLobby_SetSelectedMode      FUN_overlay_13__0211efbc
#define MpLobby_SetSelectedRoom      FUN_overlay_13__0211efc8
#define MpLobby_DisableMainBgLayers  FUN_overlay_13__0211efd4
#define MpLobby_ResetSceneCore       FUN_overlay_13__0211effc
#define MpLobby_CleanupMenuHolder    FUN_overlay_13__0211f01c
#define MpLobby_HasEnoughPeers       FUN_overlay_13__0211f198
#define MpLobby_EnterScene           FUN_overlay_13__0211f1ac
#define MpLobby_CtorSceneCore        FUN_overlay_13__0211f904
#define MpLobby_DtorSceneCore        FUN_overlay_13__0211f92c
#define MpLobby_StaticInit           FUN_overlay_13__0211fa30

/* ---- Overlay 13 global data bridges ---- */
#define g_MpLobby_StatusCanvasDesc     DAT_overlay_13__0211f93c
#define g_MpLobby_RoomRowCanvasDesc    DAT_overlay_13__0211f95c
#define g_MpLobby_ModeGlyphTable       DAT_overlay_13__0211f97c
#define g_MpLobby_SubMenuFactories     DAT_overlay_13__0211f98c
#define g_MpLobby_HostWaitBannerIds    DAT_overlay_13__0211f9a0
#define g_MpLobby_WaitBannerCanvasDesc DAT_overlay_13__0211f9a8
#define g_MpLobby_GuestBannerIds       DAT_overlay_13__0211f9c8
#define g_MpLobby_HostBannerIds        DAT_overlay_13__0211f9e8
#define g_MpLobby_DefaultEventTable    DAT_overlay_13__0211fa08
#define g_MpLobby_ResetEventPair       DAT_overlay_13__0211fa10
#define g_MpLobby_CameraCreateDesc     DAT_overlay_13__0211fa18
#define g_MpLobby_RoomListVtable       DAT_overlay_13__0211fa68
#define g_MpLobby_ModeSelectVtable     DAT_overlay_13__0211fa88
#define g_MpLobby_WaitRoomVtable       DAT_overlay_13__0211faa8
#define g_MpLobby_State                DAT_overlay_13__0211fac0
#define g_MpLobby_SceneCore            DAT_overlay_13__0211facc
#define g_MpLobby_ZarcWorkBuf          DAT_overlay_13__0211fb00

/* ---- ARM9 external declarations ---- */
extern MpStageCameraMgr *g_StageCameraMgr;
extern signed char g_NetSession[];
extern int g_GameConfig;
extern int g_ZarcTableState;

#ifdef OV013_ARM_INTERWORK_DECLS
#pragma thumb off
#endif
extern void crt_construct_array(void *base, unsigned int count, unsigned int elem_size, MpCtorFn ctor, MpDtorFn dtor);
extern void NNS_G2dPushMtx(void);
extern void NNS_G2dPopMtx(void);
extern void *G10_GxSubBg1ScrPtr(void);
extern void AT1_MI_CpuFillFast(unsigned int fill_value, void *dst, unsigned int size);
#ifdef OV013_ARM_INTERWORK_DECLS
#pragma thumb on
#endif

extern void crt_destroy_array(void *base, int count, int elem_size, MpDtorFn dtor);
extern void crt_register_atexit(void *obj, MpSceneCoreDtorFn dtor, void *node);
extern void *Camera3D_Create(const MpCameraCreateDesc *desc);
extern void *PlayerManager_Create(unsigned int flags);
extern void MagMgr_Startup(void);
extern void *G10_GxSubBg0ScrPtr(void);
extern void *G10_GxSubBg1CharPtr(void);
extern int NetManager_InitMode(unsigned int mode);
extern int NetSession_GetActivePeerCount(void);
extern int NetSession_GetMaxPeerCount(void);
extern int NetSession_GetSubMode(void);
extern MpZoneCardSlot *ZoneCard_GetGlobalTable(void);
extern void AreaCam_ApplyPresetMode(void *cam, int preset_mode);
extern void PartyIdHolder_Reset(void *cfg);
extern void PartyMgr_ResetGlobal(void);
extern void *EquipBag_GetInstance(void);
extern int SaveSlot_CopySummaryRecord(void *save_mgr, void *out_record);
extern int G8SaveMgr_HasLoadedProfile(void *save_mgr);
extern void SaveBufMgr_AllocSlots(void);
extern void SubHudMgr_Create(void);
extern void SubHudMgr_Destroy(void);
extern MpSubHudMgr *SubHudMgr_GetOrCreate(void);
extern int SubHudMgr_Exists(void);
extern void FieldHudPrompt_RenderOverlays(void *renderer);
extern void G10_IconApplyDefaults(MpSpriteItem *item);
extern void SubHudSlot_SubmitSprite(void *renderer, MpSpriteItem *item, unsigned int priority);
extern void SubHudMgr_EnsureInit(void);
extern void *MsgTable_LookupPair(void *msg_mgr, int group_id, int entry_id);
extern void MsgTableMgr_Create(void);
extern void *MsgTableMgr_GetSlot(int slot_index);
extern void HudMgr_CreateSingleton(void);
extern void HudMgr_DestroySingleton(void *owner);
extern void *HudSys_GetGlobalState(void);
extern void LobbyPreview_SpawnMember(void *hud_sys, int slot_index, void *record, void *status_ptr);
extern void HudSlotGroup_ClearSlot(void *hud_sys, int slot_index);
extern int PartyHud_IsSlotOccupied(void *hud_sys, int slot_index);
extern void PictoChatSys_ResetSession(void);
extern void MenuMgr_ReleaseInactiveOwner(void);
extern void TouchMenu_QueueTransition(unsigned int menu_id);
extern void PictoMode_SpawnActiveUi(void);
extern void TouchMenuMgr_Shutdown(void);
extern void *ShopRangeCursor_Ctor(void *menu, int item_count, int mode);
extern void ZarcTable_ExtractAll(void *zarc_state, void *work_buf, unsigned int buf_size);
extern void G8PairSlot_Copy8(void *dst, const void *src);
extern void *G8SoundSubHandler_Init(void *obj);
extern void SpriteMgr_AttachObject(void *obj);
extern void UiV6_PromptSpriteSetVisible(void *sprite, int visible);
extern int ZoneCard_IsEmpty(void *card);
extern void *ZoneCard_ResolveOrDefault(void *card, unsigned int flags);
extern void *psz_new(unsigned int size);
extern void psz_delete(void *ptr);
extern int Wireless_GetParentCount(void);
extern MpWirelessParentInfo *Wireless_GetParentInfo(int index);
extern void *WifiRoster_GetStatusBlockPtr(void);
extern void SoundMgr_PlayBgm(int seq_id, int bank_id);
extern void AudioMgr_SetTrackParam(int track_id, int param);
extern void SoundMgr_LoadSeq(int seq_id, int bank_id);
extern void ScreenFade_Start(int fade_mode, int direction, int speed);
extern int ScreenFade_IsAnyActive(void);
extern void *PaletteFade_Ctor(void *canvas);
extern void PaletteFade_NullCallback(void *canvas);
extern void PaletteFade_Reset(void *canvas);
extern void PaletteFade_UploadBlackPltt(void *canvas, unsigned int engine);
extern void TextCanvas_InitFromDesc(void *canvas, const MpTextCanvasDesc *desc);
extern void TextLayer_DrawControlStr(void *canvas, void *text, int x, int y, int align);
extern void TextLayer_DrawWideStr(void *canvas, void *text, int x, int y, int align);
extern int TextBox_CalcTileSpan(void *canvas, int width, int height);
extern void TextBoxCanvas_ClearSurface(void *canvas, unsigned int clear_val);
extern void PSZ_Str16_Init(void *str);

/* ---- Overlay 13 external data declarations ---- */
extern const MpTextCanvasDesc g_MpLobby_StatusCanvasDesc;
extern const MpTextCanvasDesc g_MpLobby_RoomRowCanvasDesc;
extern const unsigned short g_MpLobby_ModeGlyphTable[];
extern const MpSubMenuFactoryFn g_MpLobby_SubMenuFactories[];
extern const int g_MpLobby_HostWaitBannerIds[];
extern const MpTextCanvasDesc g_MpLobby_WaitBannerCanvasDesc;
extern const int g_MpLobby_GuestBannerIds[4][2];
extern const int g_MpLobby_HostBannerIds[4][2];
extern const MpLobbyEventPair g_MpLobby_DefaultEventTable[];
extern unsigned char g_MpLobby_ResetEventPair[];
extern const MpCameraCreateDesc g_MpLobby_CameraCreateDesc;
extern unsigned char g_MpLobby_RoomListVtable[];
extern unsigned char g_MpLobby_ModeSelectVtable[];
extern unsigned char g_MpLobby_WaitRoomVtable[];
extern MpLobbyGlobalState g_MpLobby_State;
extern MpLobbySceneCore g_MpLobby_SceneCore;
extern int g_MpLobby_ZarcWorkBuf;

/* ---- Overlay 13 function declarations ---- */
#ifndef OV_SELF_0211e640
extern MpRoomListMenu *MpRoomListMenu_Ctor(MpRoomListMenu *menu);
#endif
#ifndef OV_SELF_0211e750
extern MpRoomListMenu *MpRoomListMenu_Dtor(MpRoomListMenu *menu);
#endif
#ifndef OV_SELF_0211e7b4
extern MpRoomListMenu *MpRoomListMenu_DeletingDtor(MpRoomListMenu *menu);
#endif
#ifndef OV_SELF_0211e81c
extern int MpRoomListMenu_OnConfirm(MpRoomListMenu *menu, MpMenuEvent *out_event);
#endif
#ifndef OV_SELF_0211e838
extern int MpRoomListMenu_OnCancel(MpRoomListMenu *menu, MpMenuEvent *out_event);
#endif
#ifndef OV_SELF_0211e848
extern int MpRoomListMenu_Update(MpRoomListMenu *menu);
#endif
#ifndef OV_SELF_0211e950
extern void MpRoomListMenu_SetStatusText(MpRoomListMenu *menu, int msg_group, int msg_index);
#endif
#ifndef OV_SELF_0211e990
extern MpModeSelectMenu *MpModeSelectMenu_Ctor(MpModeSelectMenu *menu, int initial_mode);
#endif
#ifndef OV_SELF_0211ea14
extern void MpModeSelectMenu_Dtor(void);
#endif
#ifndef OV_SELF_0211ea18
extern MpModeSelectMenu *MpModeSelectMenu_DeletingDtor(MpModeSelectMenu *menu);
#endif
#ifndef OV_SELF_0211ea24
extern int MpModeSelectMenu_OnConfirm(MpModeSelectMenu *menu, MpMenuEvent *out_event);
#endif
#ifndef OV_SELF_0211ea48
extern int MpModeSelectMenu_OnCancel(MpModeSelectMenu *menu, MpMenuEvent *out_event);
#endif
#ifndef OV_SELF_0211ea54
extern int MpModeSelectMenu_Update(MpModeSelectMenu *menu);
#endif
#ifndef OV_SELF_0211eb28
extern MpModeSelectMenu *MpModeSelectMenu_Create(int initial_mode);
#endif
#ifndef OV_SELF_0211eb40
extern void *MpLobby_CreateSubMenu(unsigned int menu_index, int context);
#endif
#ifndef OV_SELF_0211eb5c
extern MpWaitRoomMenu *MpWaitRoomMenu_Ctor(MpWaitRoomMenu *menu, unsigned int role_mode);
#endif
#ifndef OV_SELF_0211ec2c
extern MpWaitRoomMenu *MpWaitRoomMenu_Dtor(MpWaitRoomMenu *menu);
#endif
#ifndef OV_SELF_0211ec78
extern MpWaitRoomMenu *MpWaitRoomMenu_DeletingDtor(MpWaitRoomMenu *menu);
#endif
#ifndef OV_SELF_0211ecc8
extern int MpWaitRoomMenu_OnConfirm(MpWaitRoomMenu *menu, MpMenuEvent *out_event);
#endif
#ifndef OV_SELF_0211ed10
extern int MpWaitRoomMenu_OnCancel(MpWaitRoomMenu *menu, MpMenuEvent *out_event);
#endif
#ifndef OV_SELF_0211ed38
extern int MpWaitRoomMenu_Update(MpWaitRoomMenu *menu);
#endif
#ifndef OV_SELF_0211eef4
extern void MpWaitRoomMenu_SetStatusText(MpWaitRoomMenu *menu, int msg_group, int msg_index);
#endif
#ifndef OV_SELF_0211ef30
extern void MpWaitRoomMenu_SetBanner(MpWaitRoomMenu *menu, int banner_page);
#endif
#ifndef OV_SELF_0211efb8
extern int MpLobby_ReturnZero(void);
#endif
#ifndef OV_SELF_0211efbc
extern void MpLobby_SetSelectedMode(int selected_mode);
#endif
#ifndef OV_SELF_0211efc8
extern void MpLobby_SetSelectedRoom(int selected_room);
#endif
#ifndef OV_SELF_0211efd4
extern void MpLobby_DisableMainBgLayers(unsigned int layer_mask);
#endif
#ifndef OV_SELF_0211effc
extern void MpLobby_ResetSceneCore(MpLobbySceneCore *core);
#endif
#ifndef OV_SELF_0211f01c
extern void MpLobby_CleanupMenuHolder(MpLobbyMenuHolder *holder);
#endif
#ifndef OV_SELF_0211f198
extern int MpLobby_HasEnoughPeers(void);
#endif
#ifndef OV_SELF_0211f1ac
extern void MpLobby_EnterScene(void);
#endif
#ifndef OV_SELF_0211f904
extern MpLobbySceneCore *MpLobby_CtorSceneCore(MpLobbySceneCore *core);
#endif
#ifndef OV_SELF_0211f92c
extern MpLobbySceneCore *MpLobby_DtorSceneCore(MpLobbySceneCore *core);
#endif
#ifndef OV_SELF_0211fa30
extern void MpLobby_StaticInit(void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV013_H */
