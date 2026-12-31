/* Readable-layer structs, constants, and symbol bridges for overlay ov003
 * (NetConn — Wi-Fi / wireless connection setup prompt and progress UI).
 */
#ifndef PSZ_OV003_H
#define PSZ_OV003_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void *(*NetConnLifecycleFn)(void *);

/* ---- Input bitmasks, state IDs, audio cues, and layout constants ---- */
#define NETCONN_BTN_A                1u
#define NETCONN_BTN_B                2u
#define NETCONN_BTN_UP               64u
#define NETCONN_BTN_DOWN             128u

#define NETCONN_STATE_PROMPT_PRIMARY 0
#define NETCONN_STATE_PROMPT_ALT     1
#define NETCONN_STATE_START_CONNECT  2
#define NETCONN_STATE_WAIT_CONNECT   3
#define NETCONN_STATE_RESULT_CONFIRM 4
#define NETCONN_STATE_EXIT           5

#define NETCONN_SE_CONFIRM           0
#define NETCONN_SE_CANCEL            1
#define NETCONN_SE_CURSOR            2

#define NETCONN_FLOAT_HALF           0x3f000000u

/* ---- Data structures ---- */
typedef struct {
    int fn_or_delta; /* 0x00 */
    int offset;      /* 0x04 */
} NetConnCallbackPair;

typedef struct {
    NetConnCallbackPair update_cb;         /* 0x00..0x07 */
    NetConnCallbackPair draw_cb;           /* 0x08..0x0f */
    int                 state;             /* 0x10 */
    int                 bg_layers[2];      /* 0x14..0x1b */
    int                 sprite_handles[2]; /* 0x1c..0x23 */
    int                 selection;         /* 0x24 */
    void               *text_box;          /* 0x28 */
    int                 msg_archive_id;    /* 0x2c */
    int                 anim_tick;         /* 0x30 */
} NetConnContext;

typedef struct {
    unsigned short header[4]; /* 0x00..0x07 */
    int            pos[2];    /* 0x08..0x0f */
} NetConnSpriteCmd;

/* ---- ARM9 symbol bridges (established names from arm9_bridges.json) ---- */
#define SoftFloat_Mul                FUN_0200923c
#define SoftFloat_ToInt              FUN_02009c50
#define SoftFloat_FromInt            FUN_02009c84
#define SoftFloat_Div                FUN_02009f00
#define crt_construct_array          FUN_0200c394
#define crt_register_atexit          FUN_0200c594
#define FbMem_ZeroBytes              FUN_0200c938
#define vec16_zero                   FUN_02071d0c
#define ResourceTable_LookupEntry    FUN_0208efa8
#define Gp2_MsgMgrGetInstance        FUN_0208f068
#define FaBoot_SetInitialMode        FUN_02095f90
#define Pad_IsRepeatPressed          FUN_020bbf6c
#define StageAudio_PlayCue           FUN_020c193c
#define G2dBgLayer_Ctor              FUN_020c2b50
#define UiV6_TouchMenuBaseDtor       FUN_020c2b68
#define ScreenFade_Start             FUN_020c2d94
#define SubHudSprite_Submit          FUN_020c32b4
#define TextLayer_DrawControlStr     FUN_020c3788
#define TextBoxCanvas_ClearSurface   FUN_020c38f0
#define SaveCardMgr_IsAvailable      FUN_020c4848

#define g_StaticZeroPair64           DAT_020ebb98

/* ---- ov003 (NetConn) function & data bridges ---- */
#define NetConn_Ctor                    FUN_overlay_3__0211e684
#define NetConn_HandleMenuInput         FUN_overlay_3__0211e934
#define NetConn_UpdateConnectProgress   FUN_overlay_3__0211e9c4
#define NetConn_WaitConfirmInput        FUN_overlay_3__0211ea04
#define NetConn_DrawPromptCursorPrimary FUN_overlay_3__0211ea3c
#define NetConn_DrawBusyIndicator       FUN_overlay_3__0211eb10
#define NetConn_DrawPromptCursorAlt     FUN_overlay_3__0211eb68
#define NetConn_SetState                FUN_overlay_3__0211ec3c
#define NetConn_DrawPromptText          FUN_overlay_3__0211ed68
#define NetConn_StaticInit              FUN_overlay_3__0211ee1c

#define g_NetConn_DtorThumb             DAT_overlay_3__0211eda9
#define g_NetConn_CursorPosX            DAT_overlay_3__0211ede4
#define g_NetConn_CursorPosY            DAT_overlay_3__0211edf0
#define g_NetConn_StateCallbacks        DAT_overlay_3__0211ee60
#define g_NetConn_AtExitNode            DAT_overlay_3__0211ef60
#define g_NetConn_Instance              DAT_overlay_3__0211ef6c

/* ---- ARM9 extern declarations ---- */
#pragma thumb off
extern unsigned int SoftFloat_FromInt(int);
extern unsigned int SoftFloat_Mul(unsigned int, unsigned int);
extern unsigned int SoftFloat_Div(unsigned int, unsigned int);
extern int          SoftFloat_ToInt(unsigned int);
#pragma thumb on

extern void  crt_construct_array(void *, int, int, NetConnLifecycleFn, NetConnLifecycleFn);
extern void  crt_register_atexit(void *, void *, void *);
extern void  FbMem_ZeroBytes(void *, int);
extern void  vec16_zero(NetConnSpriteCmd *);
extern void *ResourceTable_LookupEntry(void *, int, int, int);
extern void *Gp2_MsgMgrGetInstance(void);
extern void  FaBoot_SetInitialMode(void);
extern int   Pad_IsRepeatPressed(unsigned int);
extern void  StageAudio_PlayCue(int, int, int, int, int);
extern void *G2dBgLayer_Ctor(void *);
extern void *UiV6_TouchMenuBaseDtor(void *);
extern void  ScreenFade_Start(int, int, int);
extern void  SubHudSprite_Submit(NetConnSpriteCmd *, int);
extern void  TextLayer_DrawControlStr(void *, void *, int, int, int);
extern void  TextBoxCanvas_ClearSurface(void *, int);
extern int   SaveCardMgr_IsAvailable(void);

extern NetConnCallbackPair g_StaticZeroPair64;

/* ---- ov003 extern declarations (self-guarded for mwccarm ABI safety) ---- */
#ifndef OV_SELF_0211E684
extern NetConnContext *NetConn_Ctor(NetConnContext *);
#endif
#ifndef OV_SELF_0211EC3C
extern void NetConn_SetState(NetConnContext *, unsigned int);
#endif
#ifndef OV_SELF_0211ED68
extern void NetConn_DrawPromptText(NetConnContext *, int);
#endif

extern unsigned char       g_NetConn_DtorThumb[];
extern int                 g_NetConn_CursorPosX[];
extern int                 g_NetConn_CursorPosY[];
extern NetConnCallbackPair g_NetConn_StateCallbacks[];
extern unsigned char       g_NetConn_AtExitNode[];
extern NetConnContext      g_NetConn_Instance;

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV003_H */
