/* Readable-layer structs, constants, codegen-neutral helpers, and symbol
 * bridges for overlay ov020 (BossReyburn: Reyburn dragon boss AI state
 * machine, flight splines, breath/dive attacks, fireball/flame-pillar
 * pools, meteor trails, and shockwave controllers).
 */
#ifndef PSZ_OV020_H
#define PSZ_OV020_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Fixed-point & gameplay constants ---- */
#define BOSSREYBURN_ENEMY_ID            61
#define BOSSREYBURN_FX_ONE              4096
#define BOSSREYBURN_FX_HALF             2048
#define BOSSREYBURN_DEG_TO_FX16_BITS    0x43360b60u
#define BOSSREYBURN_ENRAGED_FLAG        64
#define BOSSREYBURN_HORN_BROKEN_FLAG    128
#define BOSSREYBURN_POOL_SLOTS          6
#define BOSSREYBURN_SEQ_COUNT           16
#define BOSSREYBURN_CMD_SIZE            48

/* ---- Shared structs & callback typedefs ---- */
typedef void (*BossReyburnInitCb)(void *);
typedef void *(*BossReyburnDtorFn)(void *);
typedef void *(*BossReyburnRecvFn)(void *, const void *);
typedef void (*BossReyburnStateDtorFn)(void *);

typedef struct BossReyburnVec3 {
    int x;
    int y;
    int z;
} BossReyburnVec3;

typedef struct BossReyburnUVec3 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
} BossReyburnUVec3;

typedef struct BossReyburnMat33 {
    int m[9];
} BossReyburnMat33;

typedef struct BossReyburnMat43 {
    int v[12];
} BossReyburnMat43;

typedef struct BossReyburnCopy4 {
    unsigned char data[4];
} BossReyburnCopy4;

typedef struct BossReyburnCopy8 {
    unsigned char data[8];
} BossReyburnCopy8;

typedef struct BossReyburnPayload {
    signed char flags;
    signed char action;
    signed char sub_a;
    signed char sub_b;
    int target_id;
    unsigned short param_h0;
    unsigned short param_h1;
    unsigned char bytes4[4];
    unsigned char bytes8[8];
    unsigned short param_h2;
    unsigned short param_h3;
    unsigned char more4[4];
    unsigned short param_h4;
    unsigned short param_h5;
    BossReyburnVec3 vector;
} BossReyburnPayload;

typedef struct BossReyburnActionPacket {
    int header[3];
    BossReyburnPayload payload;
} BossReyburnActionPacket;

typedef struct BossReyburnTargetMsg {
    OvVu8 length;
    OvVu8 zero;
    OvVu8 type;
    OvVu8 reserved;
    int sender;
    OvVu8 opcode;
    unsigned char padding[3];
    OvVs32 target_id;
} BossReyburnTargetMsg;

typedef struct BossReyburnSequence {
    void **items;
    int count;
} BossReyburnSequence;

typedef struct BossReyburnStateObj BossReyburnStateObj;
struct BossReyburnStateObj {
    void (**vtable)(BossReyburnStateObj *);
};

typedef struct BossReyburnRangeQuery {
    int target_id;
    int min_dist_sq;
    int max_dist_sq;
    BossReyburnVec3 origin;
    unsigned short yaw;
    unsigned short half_angle;
    unsigned int flags;
} BossReyburnRangeQuery;

typedef struct BossReyburnFireballSlot {
    int collider_handle;
    int effect_handle;
    int phase;
    BossReyburnVec3 pos;
    BossReyburnVec3 vel;
    unsigned short heading;
    unsigned short pad_yaw;
    int timer;
    int target_id;
    int param_a;
    int param_b;
    int param_c;
    int active;
    int mode;
    int scale_fx;
} BossReyburnFireballSlot;

typedef struct BossReyburnFlameSlot {
    int collider_handle;
    int effect_handle;
    int timer;
    BossReyburnVec3 pos;
    int active;
} BossReyburnFlameSlot;

typedef struct BossReyburnAiTimerCfg {
    int pad[3];
    int target_refresh_fx;
} BossReyburnAiTimerCfg;


typedef struct BossReyburnFxVal {
    int v;
} BossReyburnFxVal;

typedef struct BossReyburnVec3Arr {
    int v[3];
} BossReyburnVec3Arr;

typedef struct BossReyburnIntroSubFx {
    char pad0[0x24];
    BossReyburnFxVal x;
    BossReyburnFxVal z;
} BossReyburnIntroSubFx;

typedef struct BossReyburnDiveFrame {
    int length;
    int scaled;
    int delta;
} BossReyburnDiveFrame;

typedef struct BossReyburnDirFrame {
    BossReyburnVec3 direction;
    BossReyburnVec3 target;
} BossReyburnDirFrame;

typedef struct BossReyburnMeteorFrame {
    BossReyburnVec3 difference;
    BossReyburnVec3 position;
} BossReyburnMeteorFrame;

typedef struct BossReyburnFireballRec {
    int collider_handle;
    int effect_handle;
    int state_word;
    BossReyburnVec3 pos;
    BossReyburnVec3 vel;
    unsigned short heading;
    unsigned short pad_heading;
    int flight_param;
    int target_val;
    unsigned short dur_short;
    unsigned short pad_dur;
    int counter;
    int aux_param;
    int active;
    int kind;
    int scale_fx;
} BossReyburnFireballRec;

typedef struct BossReyburnFireballHost {
    int pad[54];
    BossReyburnFireballRec *entries;
} BossReyburnFireballHost;

typedef struct BossReyburnFlameHost {
    int pad[55];
    BossReyburnFlameSlot *entries;
} BossReyburnFlameHost;

typedef struct BossReyburnEffectChild {
    unsigned char pad[0x5c];
    BossReyburnVec3 pos;
} BossReyburnEffectChild;

typedef struct BossReyburnStageCenter {
    char pad[0x9c];
    int x;
    int y;
    int z;
} BossReyburnStageCenter;

typedef struct BossReyburnLandingState {
    int vtable_pad;
    int *owner;
    int pad[4];
    BossReyburnVec3 pos;
} BossReyburnLandingState;

typedef struct BossReyburnFireBreathCmd {
    int header_word;
    int target_id;
    int param_a;
    int param_b;
    signed char mode_a[2];
    signed char mode_b[2];
    signed char shot_idx;
} BossReyburnFireBreathCmd;

typedef struct BossReyburnMtx43T {
    int m[9];
    int tx;
    int ty;
    int tz;
} BossReyburnMtx43T;

typedef struct BossReyburnMtx43Vec {
    int m[9];
    BossReyburnVec3 t;
} BossReyburnMtx43Vec;

typedef struct BossReyburnActorPos {
    unsigned char pad0[0x38];
    BossReyburnVec3 pos;
    unsigned short yaw;
} BossReyburnActorPos;

typedef struct BossReyburnSweepBreathState {
    unsigned char pad0[4];
    BossReyburnActorPos *actor;
    void *owner;
    int q1;
    int q2;
    int phase;
    int timer;
    int start;
    int end;
    int duration;
    int elapsed;
    unsigned short speed;
    unsigned char pad_speed[2];
    void *target_obj;
} BossReyburnSweepBreathState;

typedef struct BossReyburnWalkState {
    unsigned char pad0[4];
    BossReyburnActorPos *actor;
    unsigned char *host;
} BossReyburnWalkState;

typedef struct BossReyburnBarrageState {
    int pad0;
    unsigned char *actor;
    void *owner;
    int phase;
    int shot_timer;
    int shot_idx;
    int burst_limit;
} BossReyburnBarrageState;

typedef struct BossReyburnFlightHost {
    char pad[0xd4];
    int *flight_ctrl;
} BossReyburnFlightHost;

typedef struct BossReyburnHostBufEntry {
    void *pointer;
    int other;
} BossReyburnHostBufEntry;

typedef enum BossReyburnBoolEnum {
    OV020_BOOL_FALSE = 0,
    OV020_BOOL_TRUE  = 1
} BossReyburnBoolEnum;

/* ---- Codegen-neutral access & scheduling helpers ---- */
#define OV020_VEC3_AT(p, off)         (*(BossReyburnVec3 *)((char *)(p) + (off)))
#define OV020_UVEC3_AT(p, off)        (*(BossReyburnUVec3 *)((char *)(p) + (off)))
#define OV020_COPY4_AT(p, off)        (*(BossReyburnCopy4 *)((char *)(p) + (off)))
#define OV020_COPY8_AT(p, off)        (*(BossReyburnCopy8 *)((char *)(p) + (off)))
#define OV020_CONST_COPY4_AT(p, off)  (*(const BossReyburnCopy4 *)((const char *)(p) + (off)))
#define OV020_CONST_COPY8_AT(p, off)  (*(const BossReyburnCopy8 *)((const char *)(p) + (off)))
#define OV020_CONST_VEC3_AT(p, off)   (*(const BossReyburnVec3 *)((const char *)(p) + (off)))
#define OV020_VOL_S32(v)              (*(OvVs32 *)&(v))
#define OV020_VOL_S32_AT(p, idx)      (((OvVs32 *)(p))[(idx)])
#define OV020_VOL_U32_AT(p, idx)      (((OvVu32 *)(p))[(idx)])
#define OV020_VOL_CPTR_AT(p, off)     (*(char *volatile *)((char *)(p) + (off)))
#define OV020_VOL_PAYLOAD(p)          ((volatile BossReyburnPayload *)(p))
#define OV020_IS_NONZERO(expr)        ((expr) != 0)
#define OV020_ENUM_NZ(expr)           ((((expr) != 0) ? OV020_BOOL_TRUE : OV020_BOOL_FALSE) != 0)
#define OV020_ENUM_Z(expr)            ((((expr) != 0) ? OV020_BOOL_TRUE : OV020_BOOL_FALSE) == 0)
#define OV020_ENUM_RAW(expr)          (((expr) ? OV020_BOOL_TRUE : OV020_BOOL_FALSE) != 0)
#define OV020_FX_MUL_ROUND(a, b)      ((int)(((long long)(a) * (b) + 2048) >> 12))
#define OV020_VCALL_SLOT1(obj)        (((BossReyburnDtorFn)(*(unsigned int **)(obj))[1])(obj))
#define OV020_VCALL_STATE_DTOR(obj)   (((BossReyburnStateObj *)(obj))->vtable[4]((BossReyburnStateObj *)(obj)))
#define OV020_CALL_RECV_THUNK(a0, a1) (((BossReyburnRecvFn)((unsigned int)g_BossReyburn_RecvCommandThunk + 0u))((a0), (a1)))
#define OV020_INIT_CB(sym)            ((BossReyburnInitCb)((unsigned int)(sym)))
#define OV020_ADDR_U32(sym)           ((unsigned int)(sym))
#define OV020_SIN_FX(angle)           (g_BossReyburn_SinCosTable[(((int)(angle)) >> 4) * 2])
#define OV020_COS_FX(angle)           (g_BossReyburn_SinCosTable[(((int)(angle)) >> 4) * 2 + 1])
#define OV020_VOL_S32_PTR_AT(p, off)  (*(OvVs32 *)((char *)(p) + (off)))
#define OV020_VOL_U16_PTR(expr)       ((OvVu16 *)&(expr))
#define OV020_CONST_VEC3(g)           (*(const BossReyburnVec3 *)&(g))
#define OV020_CONST_VEC3_PTR(g)       ((const BossReyburnVec3 *)&(g))
#define OV020_AI_TIMER_CFG            (*(BossReyburnAiTimerCfg *)g_BossReyburn_AiTimerParams)
#define OV020_FX_GT(a, b)             (((a) > (b)) ? 1 : 0)
#define OV020_FX_LT(a, b)             (((a) < (b)) ? 1 : 0)
#define OV020_FX_LE(a, b)             (((a) <= (b)) ? 1 : 0)
#define OV020_VEC3_ZERO_RAW           (*(const BossReyburnVec3 *)((unsigned int)g_BossReyburn_ZeroVec3Raw))
#define OV020_U32_RAW(g)              (*(const unsigned int *)(g))
#define OV020_S32_RAW(g)              (*(const int *)(g))
#define OV020_PTR_CONST_VEC3(p)       ((const BossReyburnVec3 *)(p))
#define OV020_PTR_VEC3(p)             ((BossReyburnVec3 *)(p))
#define OV020_PTR_UVEC3(p)            ((BossReyburnUVec3 *)(p))
#define OV020_PTR_SEQ(p)              ((BossReyburnSequence *)(p))
#define OV020_PTR_STATE_OBJ(p)        ((BossReyburnStateObj *)(p))
#define OV020_PTR_ACTOR_POS(p)        ((BossReyburnActorPos *)(p))
#define OV020_PTR_EFFECT_CHILD(p)     ((BossReyburnEffectChild *)(p))
#define OV020_PTR_STAGE_CENTER(p)     ((BossReyburnStageCenter *)(p))
#define OV020_PTR_INTRO_SUBFX(p)      ((BossReyburnIntroSubFx *)(p))
#define OV020_PTR_FIREBALL_REC(p)     ((BossReyburnFireballRec *)(p))
#define OV020_PTR_BREATH_CMD(p)       ((BossReyburnFireBreathCmd *)(p))
#define OV020_BIT1_SET(actor)         (!!(OV_S32_AT((actor), 236) & 1))
#ifdef OV020_WITH_STATE_DTOR
static inline void BossReyburn_DestroyStateObj(BossReyburnStateObj *obj) { if (obj) obj->vtable[4](obj); }
#endif
#ifdef OV020_WITH_FX_CMP
static inline int BossReyburn_GtFx(const int *a, const int *b) { return !(*a <= *b); }
static inline int BossReyburn_LtFx(const int *a, const int *b) { return !(*a >= *b); }
#endif
#ifdef OV020_FX_STRUCT_FROM_INT
#define SoftFloat_FromFx FUN_02009c84
#endif

/* ---- Established ARM9 function bridges ---- */
#define Mem_FillZeroBytes                    FUN_02001540
#define SoftFloat_Mul                        FUN_0200923c
#define SoftFloat_ToInt                      FUN_02009c50
#define SoftFloat_FromInt                    FUN_02009c84
#define SoftFloat_MulF32                     FUN_02009d14
#define SoftFloat_Div                        FUN_02009f00
#define G10_HeapAllocArray                   FUN_0200c2dc
#define G10_FloorCheckValid                  FUN_02034b8c
#define FieldActorMgr_FindSlot               FUN_020352a4
#define EnemyActor_Ctor                      FUN_020352dc
#define vec3_set                             FUN_02035408
#define StageActor_BaseDtorV5                FUN_02035518
#define StageActorTable_BindSlotAnim         FUN_02035880
#define StageActor_SetModelSlot              FUN_020358e8
#define FieldRand_Mod                        FUN_02035b60
#define G10_Vec3Sub                          FUN_02036348
#define G8Vec3_NormalizeInPlace              FUN_02036368
#define G8EnemyActor_SetPos                  FUN_02036384
#define G10_Vec3Add                          FUN_0203647c
#define G10_Vec3AddInPlace                   FUN_02036848
#define StageActor_SetScaleAndRefresh        FUN_02036b24
#define G8EnemyActor_GetSpeed                FUN_02036c34
#define G9AnimSys_GetBaseDelta               FUN_02036c64
#define G9Actor_GetModelSlot                 FUN_02036c88
#define StageActor_UnlockFxBit               FUN_02036ed0
#define StageActor_LockFxBit                 FUN_02036f08
#define G10_Vec3Length                       FUN_02037390
#define StageStateHost_CtorA                 FUN_02037760
#define StageStateHost_DtorB                 FUN_02037848
#define StageStateCtrl_BindOwner             FUN_0203786c
#define StageStateMachine_QueueNext          FUN_02037910
#define StageStateMachine_QueueDefault       FUN_02037924
#define ActorReg_GetPlayer                   FUN_02039200
#define EnemyResourceCache_GetHeaderParam    FUN_02040004
#define StageEvent_StartTrack                FUN_02040c0c
#define StageEventCtrl_SetTrackParam         FUN_02040c94
#define StageEventCtrl_GetTrackId            FUN_02040cd4
#define StageEvent_TestTrackBit              FUN_02040ce8
#define StageEvent_ClearTrackBit             FUN_02040d0c
#define StageEvent_IsTrackEmpty              FUN_02040d2c
#define Model_GetAnimFrame                   FUN_020424b4
#define G10_ModelGetJointTransform           FUN_0204260c
#define Upper4_StaticFxParam_Init            FUN_02042960
#define ModelPartList_SetPartVisible         FUN_02043ea4
#define ModelPartList_SetPartOffset          FUN_02043f30
#define ModelPartList_SetPartRotX            FUN_02043f74
#define ModelPartList_SetPartRotZ            FUN_02043fb4
#define G9EnemyPart_SetHitFlag               FUN_02044570
#define ColliderList_SetSlotActive           FUN_020445a8
#define EffectNode_RefreshTransform          FUN_0204bf88
#define EnemyPoolMgr_UnlockPartyActors       FUN_02051128
#define FbMtx33_RotX                         FUN_0205ab90
#define G10_MtxRotY33                        FUN_0205abac
#define FbMtx33_Concat                       FUN_0205aed0
#define AT1_FX_Div                           FUN_0205c520
#define VecFx32_LengthV5                     FUN_0205c86c
#define StageVec3_NormalizeHw                FUN_0205c8cc
#define FX_AcosIdx                           FUN_0205cc08
#define EffectPool_AllocSlot                 FUN_02072650
#define ColliderPool_ReleaseSlot             FUN_02072724
#define ColliderPool_SetSlotPos              FUN_02072750
#define ColliderPool_SetSlotYaw              FUN_0207278c
#define ColliderPool_GetSlotState            FUN_0207281c
#define FieldPropMgr_SpawnActor              FUN_02074e9c
#define HandleTable_ResolveObject            FUN_02075040
#define FieldHandleTable_ReleaseEntry        FUN_02075068
#define G8Vec3_ScaleFixed                    FUN_02083a70
#define VecFx32_Scale                        FUN_02083d30
#define G8NetMode_CanRecruitNpc              FUN_02084be8
#define G8NetMode_GetLocalSlot               FUN_02084cc0
#define GameConfig_IsLocalPlayerContext      FUN_02084d00
#define PartyMgr_GetMemberState              FUN_020855bc
#define TargetQuery_TestRangeCone            FUN_020865fc
#define G10_ActorGetWorldPos                 FUN_020866b4
#define ActorQuery_GetDistanceFx             FUN_020867a4
#define PartyCam_CalcRelativeYaw             FUN_020869a0
#define G8Party_GetSlotActor                 FUN_02086a1c
#define EnemyAI_SelectBestTarget             FUN_02086a90
#define SaveUtil_RandInRange                 FUN_02086d60
#define FieldRng_RollPercentChance           FUN_02086d8c
#define SubHud_GetGlobalContext              FUN_02090c20
#define SubHud_CalcSpatialAudio              FUN_02090f74
#define CurveMeshBuf_CopyVertices            FUN_02091a7c
#define SplinePath_ComputeStepScale          FUN_02091aec
#define CurveSpline_SampleVec3               FUN_02091c20
#define AreaLight_InitBase                   FUN_02091d98
#define CurveSpline_ScaleVec3InPlace         FUN_02092654
#define G10_AiMgrGetInstance                 FUN_02096488
#define FieldChatMgr_ForwardDefault          FUN_02096b08
#define psz_new                              FUN_020ba894
#define psz_new_array                        FUN_020ba8a0
#define psz_delete                           FUN_020ba8ac
#define psz_delete_buf                       FUN_020ba8b4
#define Fx32_MulToDst                        FUN_020bc5cc
#define Fx32_MulInPlace                      FUN_020bc5e8
#define Fx32_DivPtr                          FUN_020bc610
#define Fx32_AbsToDst                        FUN_020bc658
#define NetSession_SendPacket                FUN_020bce3c
#define StageAudio_PlayCue                   FUN_020c193c
#define AudioMgr_PlayStreamSlot              FUN_020c1d7c

/* ---- ARM9 & shared global symbol bridges ---- */
#define g_BossReyburn_InvalidHandleA           DAT_020ed09c
#define g_BossReyburn_InvalidHandleB           DAT_020ed0a0
#define g_BossReyburn_SinCosTable              DAT_020ed83c
#define g_BossReyburn_AiStateBaseVtable        DAT_020f6fb0
#define g_BossReyburn_ZeroVec3                 DAT_020fc958
#define g_BossReyburn_ZeroFx                   DAT_020fc988
#define g_BossReyburn_FieldActorMgr            DAT_02108cf4
#define g_BossReyburn_StageContext             DAT_02108d04
#define g_BossReyburn_EnemyResCache            DAT_02108d5c
#define g_BossReyburn_EnemyPoolMgr             DAT_0210e24c
#define g_BossReyburn_GameConfig               DAT_0211a51c
#define g_BossReyburn_FlybyVelScaleSym         DAT_0219fc1c
#define g_BossReyburn_ZeroFxSym                D_020fc988
#define g_BossReyburn_InvalidHandleARaw        G_020ED09C
#define g_BossReyburn_InvalidHandleBRaw        G_020ED0A0
#define g_BossReyburn_ZeroVec3Raw              G_020FC958
#define g_BossReyburn_ZeroFxRaw                G_020FC988

/* ---- ov020 global data symbol bridges ---- */
#define g_BossReyburn_RecvCommandThunk         DAT_overlay_20__0219a0c9
#define g_BossReyburn_FireballCtorThunk        DAT_overlay_20__0219bcdd
#define g_BossReyburn_FlamePillarCtorThunk     DAT_overlay_20__0219d479
#define g_BossReyburn_ActorParams              DAT_overlay_20__0219f8a0
#define g_BossReyburn_ActorParam_F8A4          DAT_overlay_20__0219f8a4
#define g_BossReyburn_WindMaxDistFx            DAT_overlay_20__0219f8a8
#define g_BossReyburn_ActorParam_F8AC          DAT_overlay_20__0219f8ac
#define g_BossReyburn_ActorParam_F8B0          DAT_overlay_20__0219f8b0
#define g_BossReyburn_ActorParam_F8B4          DAT_overlay_20__0219f8b4
#define g_BossReyburn_ActorParam_F8B8          DAT_overlay_20__0219f8b8
#define g_BossReyburn_ActorParam_F8BC          DAT_overlay_20__0219f8bc
#define g_BossReyburn_DefaultBoundsVec         DAT_overlay_20__0219f8c0
#define g_BossReyburn_ActorVtable              DAT_overlay_20__0219f8d4
#define g_BossReyburn_NetDispatchTable         DAT_overlay_20__0219f928
#define g_BossReyburn_FlightParams             DAT_overlay_20__0219f940
#define g_BossReyburn_FlightYawDampFx          DAT_overlay_20__0219f944
#define g_BossReyburn_FlightParam_F948         DAT_overlay_20__0219f948
#define g_BossReyburn_FlightParam_F94C         DAT_overlay_20__0219f94c
#define g_BossReyburn_FlightPitchMaxFx         DAT_overlay_20__0219f950
#define g_BossReyburn_FlightPitchSpringFx      DAT_overlay_20__0219f954
#define g_BossReyburn_FlightPitchDampFx        DAT_overlay_20__0219f958
#define g_BossReyburn_FlightPitchGainFx        DAT_overlay_20__0219f95c
#define g_BossReyburn_FlightRollMaxFx          DAT_overlay_20__0219f960
#define g_BossReyburn_FlightRollSpringFx       DAT_overlay_20__0219f964
#define g_BossReyburn_FlightRollDampFx         DAT_overlay_20__0219f968
#define g_BossReyburn_FlightRollGainFx         DAT_overlay_20__0219f96c
#define g_BossReyburn_FlightParam_F970         DAT_overlay_20__0219f970
#define g_BossReyburn_FlightParam_F974         DAT_overlay_20__0219f974
#define g_BossReyburn_FlightVelDragFx          DAT_overlay_20__0219f978
#define g_BossReyburn_FlightParam_F97C         DAT_overlay_20__0219f97c
#define g_BossReyburn_FlightParam_F980         DAT_overlay_20__0219f980
#define g_BossReyburn_AiTimerParams            DAT_overlay_20__0219f984
#define g_BossReyburn_AiTimerParam_F988        DAT_overlay_20__0219f988
#define g_BossReyburn_AiTimerParam_F98C        DAT_overlay_20__0219f98c
#define g_BossReyburn_AiTimerParam_F990        DAT_overlay_20__0219f990
#define g_BossReyburn_AiHostVtable             DAT_overlay_20__0219f99c
#define g_BossReyburn_IntroFlyVtable           DAT_overlay_20__0219f9c0
#define g_BossReyburn_IntroPt0                 DAT_overlay_20__0219f9d4
#define g_BossReyburn_IntroPt1                 DAT_overlay_20__0219f9e0
#define g_BossReyburn_IntroPt2                 DAT_overlay_20__0219f9ec
#define g_BossReyburn_IntroPt3                 DAT_overlay_20__0219f9f8
#define g_BossReyburn_IntroPt4                 DAT_overlay_20__0219fa04
#define g_BossReyburn_IntroPt5                 DAT_overlay_20__0219fa10
#define g_BossReyburn_StaggerVtable            DAT_overlay_20__0219fa24
#define g_BossReyburn_DeathParams              DAT_overlay_20__0219fa38
#define g_BossReyburn_DeathParam_FA40          DAT_overlay_20__0219fa40
#define g_BossReyburn_DeathAirDragFx           DAT_overlay_20__0219fa44
#define g_BossReyburn_DeathGravityFx           DAT_overlay_20__0219fa48
#define g_BossReyburn_DeathFallDragFx          DAT_overlay_20__0219fa4c
#define g_BossReyburn_DeathVtable              DAT_overlay_20__0219fa58
#define g_BossReyburn_TakeoffParams            DAT_overlay_20__0219fa6c
#define g_BossReyburn_TakeoffParam_FA70        DAT_overlay_20__0219fa70
#define g_BossReyburn_TakeoffParam_FA74        DAT_overlay_20__0219fa74
#define g_BossReyburn_TakeoffParam_FA78        DAT_overlay_20__0219fa78
#define g_BossReyburn_TakeoffParam_FA7C        DAT_overlay_20__0219fa7c
#define g_BossReyburn_TakeoffParam_FA80        DAT_overlay_20__0219fa80
#define g_BossReyburn_TakeoffParam_FA84        DAT_overlay_20__0219fa84
#define g_BossReyburn_TakeoffParam_FA88        DAT_overlay_20__0219fa88
#define g_BossReyburn_TakeoffPt1               DAT_overlay_20__0219fa8c
#define g_BossReyburn_TakeoffPt2               DAT_overlay_20__0219fa98
#define g_BossReyburn_TakeoffPt3               DAT_overlay_20__0219faa4
#define g_BossReyburn_TakeoffPt0               DAT_overlay_20__0219fab0
#define g_BossReyburn_TakeoffPtStart           DAT_overlay_20__0219fabc
#define g_BossReyburn_TakeoffVtable            DAT_overlay_20__0219fad0
#define g_BossReyburn_StandIdleVtable          DAT_overlay_20__0219faec
#define g_BossReyburn_DiveParams               DAT_overlay_20__0219fb00
#define g_BossReyburn_DiveParam_FB04           DAT_overlay_20__0219fb04
#define g_BossReyburn_DiveParam_FB08           DAT_overlay_20__0219fb08
#define g_BossReyburn_DiveParam_FB10           DAT_overlay_20__0219fb10
#define g_BossReyburn_DiveParam_FB14           DAT_overlay_20__0219fb14
#define g_BossReyburn_DiveParam_FB18           DAT_overlay_20__0219fb18
#define g_BossReyburn_DiveParam_FB1C           DAT_overlay_20__0219fb1c
#define g_BossReyburn_DiveParam_FB20           DAT_overlay_20__0219fb20
#define g_BossReyburn_DiveParam_FB24           DAT_overlay_20__0219fb24
#define g_BossReyburn_DiveParam_FB28           DAT_overlay_20__0219fb28
#define g_BossReyburn_DiveParam_FB30           DAT_overlay_20__0219fb30
#define g_BossReyburn_DiveParam_FB34           DAT_overlay_20__0219fb34
#define g_BossReyburn_DiveParam_FB38           DAT_overlay_20__0219fb38
#define g_BossReyburn_DiveFxScaleVec           DAT_overlay_20__0219fb3c
#define g_BossReyburn_DiveImpactScaleVec       DAT_overlay_20__0219fb48
#define g_BossReyburn_DivePt0                  DAT_overlay_20__0219fb54
#define g_BossReyburn_DivePt1                  DAT_overlay_20__0219fb60
#define g_BossReyburn_DivePt2                  DAT_overlay_20__0219fb6c
#define g_BossReyburn_SwoopDiveVtable          DAT_overlay_20__0219fb80
#define g_BossReyburn_SkyOrbitParams           DAT_overlay_20__0219fb94
#define g_BossReyburn_SkyOrbitParam_FBA0       DAT_overlay_20__0219fba0
#define g_BossReyburn_SkyOrbitVertGainFx       DAT_overlay_20__0219fba4
#define g_BossReyburn_SkyOrbitParam_FBA8       DAT_overlay_20__0219fba8
#define g_BossReyburn_SkyOrbitParam_FBB0       DAT_overlay_20__0219fbb0
#define g_BossReyburn_SkyOrbitParam_FBB4       DAT_overlay_20__0219fbb4
#define g_BossReyburn_SkyOrbitParam_FBB8       DAT_overlay_20__0219fbb8
#define g_BossReyburn_SkyOrbitParam_FBBC       DAT_overlay_20__0219fbbc
#define g_BossReyburn_SkyOrbitStartVec         DAT_overlay_20__0219fbc0
#define g_BossReyburn_SkyOrbitVtable           DAT_overlay_20__0219fbd4
#define g_BossReyburn_FireballParams           DAT_overlay_20__0219fbe8
#define g_BossReyburn_FireballParam_FBEC       DAT_overlay_20__0219fbec
#define g_BossReyburn_FireballParam_FBF0       DAT_overlay_20__0219fbf0
#define g_BossReyburn_FireballParam_FBF4       DAT_overlay_20__0219fbf4
#define g_BossReyburn_FireballParam_FBF8       DAT_overlay_20__0219fbf8
#define g_BossReyburn_FireballParam_FBFC       DAT_overlay_20__0219fbfc
#define g_BossReyburn_FireballParam_FC00       DAT_overlay_20__0219fc00
#define g_BossReyburn_FireballParam_FC04       DAT_overlay_20__0219fc04
#define g_BossReyburn_FireballParam_FC08       DAT_overlay_20__0219fc08
#define g_BossReyburn_FireballParam_FC0C       DAT_overlay_20__0219fc0c
#define g_BossReyburn_FireballParam_FC10       DAT_overlay_20__0219fc10
#define g_BossReyburn_FireballParam_FC14       DAT_overlay_20__0219fc14
#define g_BossReyburn_FireballParam_FC18       DAT_overlay_20__0219fc18
#define g_BossReyburn_FlybyParams              DAT_overlay_20__0219fc1c
#define g_BossReyburn_FlybyParam_FC20          DAT_overlay_20__0219fc20
#define g_BossReyburn_FlybyParam_FC24          DAT_overlay_20__0219fc24
#define g_BossReyburn_FlybyParam_FC28          DAT_overlay_20__0219fc28
#define g_BossReyburn_FlybyParam_FC2C          DAT_overlay_20__0219fc2c
#define g_BossReyburn_FlybyParam_FC30          DAT_overlay_20__0219fc30
#define g_BossReyburn_FlybyParam_FC34          DAT_overlay_20__0219fc34
#define g_BossReyburn_FlybyParam_FC38          DAT_overlay_20__0219fc38
#define g_BossReyburn_FlybyParam_FC3C          DAT_overlay_20__0219fc3c
#define g_BossReyburn_FlybyParam_FC40          DAT_overlay_20__0219fc40
#define g_BossReyburn_FlybyParam_FC44          DAT_overlay_20__0219fc44
#define g_BossReyburn_FlybyParam_FC48          DAT_overlay_20__0219fc48
#define g_BossReyburn_FlybyParam_FC4C          DAT_overlay_20__0219fc4c
#define g_BossReyburn_FlybyParam_FC50          DAT_overlay_20__0219fc50
#define g_BossReyburn_FlybyParam_FC54          DAT_overlay_20__0219fc54
#define g_BossReyburn_FlybyParam_FC58          DAT_overlay_20__0219fc58
#define g_BossReyburn_AerialFlybyVtable        DAT_overlay_20__0219fc64
#define g_BossReyburn_LandingParams            DAT_overlay_20__0219fc78
#define g_BossReyburn_LandingParam_FC7C        DAT_overlay_20__0219fc7c
#define g_BossReyburn_LandingParam_FC80        DAT_overlay_20__0219fc80
#define g_BossReyburn_LandingParam_FC84        DAT_overlay_20__0219fc84
#define g_BossReyburn_LandingParam_FC88        DAT_overlay_20__0219fc88
#define g_BossReyburn_LandingParam_FC8C        DAT_overlay_20__0219fc8c
#define g_BossReyburn_LandingParam_FC90        DAT_overlay_20__0219fc90
#define g_BossReyburn_LandingVtable            DAT_overlay_20__0219fc9c
#define g_BossReyburn_FireBreathParam_FCB0     DAT_overlay_20__0219fcb0
#define g_BossReyburn_FireBreathParam_FCB4     DAT_overlay_20__0219fcb4
#define g_BossReyburn_FireBreathParam_FCB8     DAT_overlay_20__0219fcb8
#define g_BossReyburn_FireBreathParam_FCBC     DAT_overlay_20__0219fcbc
#define g_BossReyburn_FireBreathParam_FCC0     DAT_overlay_20__0219fcc0
#define g_BossReyburn_FireBreathVtable         DAT_overlay_20__0219fccc
#define g_BossReyburn_SweepBreathParams        DAT_overlay_20__0219fce0
#define g_BossReyburn_SweepBreathParam_FCE4    DAT_overlay_20__0219fce4
#define g_BossReyburn_SweepBreathParam_FCE8    DAT_overlay_20__0219fce8
#define g_BossReyburn_SweepBreathParam_FCEC    DAT_overlay_20__0219fcec
#define g_BossReyburn_SweepBreathParam_FCF0    DAT_overlay_20__0219fcf0
#define g_BossReyburn_SweepBreathParam_FCF4    DAT_overlay_20__0219fcf4
#define g_BossReyburn_SweepBreathParam_FCF8    DAT_overlay_20__0219fcf8
#define g_BossReyburn_SweepBreathParam_FCFC    DAT_overlay_20__0219fcfc
#define g_BossReyburn_SweepBreathParam_FD00    DAT_overlay_20__0219fd00
#define g_BossReyburn_SweepBreathVtable        DAT_overlay_20__0219fd0c
#define g_BossReyburn_FlamePillarParams        DAT_overlay_20__0219fd20
#define g_BossReyburn_FlamePillarParam_FD24    DAT_overlay_20__0219fd24
#define g_BossReyburn_FlamePillarParam_FD28    DAT_overlay_20__0219fd28
#define g_BossReyburn_FlamePillarScaleVec      DAT_overlay_20__0219fd2c
#define g_BossReyburn_RushChargeParams         DAT_overlay_20__0219fd38
#define g_BossReyburn_RushAccelScaleFx         DAT_overlay_20__0219fd3c
#define g_BossReyburn_RushDecelRangeFx         DAT_overlay_20__0219fd40
#define g_BossReyburn_RushChargeParam_FD44     DAT_overlay_20__0219fd44
#define g_BossReyburn_RushChargeParam_FD48     DAT_overlay_20__0219fd48
#define g_BossReyburn_RushChargeParam_FD4C     DAT_overlay_20__0219fd4c
#define g_BossReyburn_RushChargeParam_FD50     DAT_overlay_20__0219fd50
#define g_BossReyburn_RushChargeParam_FD54     DAT_overlay_20__0219fd54
#define g_BossReyburn_RushChargeParam_FD58     DAT_overlay_20__0219fd58
#define g_BossReyburn_RushChargeVtable         DAT_overlay_20__0219fd64
#define g_BossReyburn_StompParam_FD78          DAT_overlay_20__0219fd78
#define g_BossReyburn_StompParam_FD80          DAT_overlay_20__0219fd80
#define g_BossReyburn_StompParam_FD84          DAT_overlay_20__0219fd84
#define g_BossReyburn_StompParam_FD88          DAT_overlay_20__0219fd88
#define g_BossReyburn_StompParam_FD8C          DAT_overlay_20__0219fd8c
#define g_BossReyburn_StompParam_FD90          DAT_overlay_20__0219fd90
#define g_BossReyburn_StompBiteVtable          DAT_overlay_20__0219fd9c
#define g_BossReyburn_RoarParam_FDB0           DAT_overlay_20__0219fdb0
#define g_BossReyburn_RoarParam_FDB4           DAT_overlay_20__0219fdb4
#define g_BossReyburn_RoarParam_FDB8           DAT_overlay_20__0219fdb8
#define g_BossReyburn_RoarParam_FDBC           DAT_overlay_20__0219fdbc
#define g_BossReyburn_RoarParam_FDC0           DAT_overlay_20__0219fdc0
#define g_BossReyburn_RoarVtable               DAT_overlay_20__0219fdcc
#define g_BossReyburn_WalkParams               DAT_overlay_20__0219fde0
#define g_BossReyburn_WalkMinDurFx             DAT_overlay_20__0219fde4
#define g_BossReyburn_WalkParam_FDE8           DAT_overlay_20__0219fde8
#define g_BossReyburn_WalkMaxDurFx             DAT_overlay_20__0219fdec
#define g_BossReyburn_WalkProbeDistFx          DAT_overlay_20__0219fdf0
#define g_BossReyburn_WalkParam_FDF4           DAT_overlay_20__0219fdf4
#define g_BossReyburn_WalkParam_FDF8           DAT_overlay_20__0219fdf8
#define g_BossReyburn_WalkParam_FDFC           DAT_overlay_20__0219fdfc
#define g_BossReyburn_WalkParam_FE00           DAT_overlay_20__0219fe00
#define g_BossReyburn_WalkStalkVtable          DAT_overlay_20__0219fe0c
#define g_BossReyburn_MeteorParams             DAT_overlay_20__0219fe20
#define g_BossReyburn_MeteorParam_FE24         DAT_overlay_20__0219fe24
#define g_BossReyburn_MeteorParam_FE28         DAT_overlay_20__0219fe28
#define g_BossReyburn_MeteorParam_FE2C         DAT_overlay_20__0219fe2c
#define g_BossReyburn_MeteorParam_FE30         DAT_overlay_20__0219fe30
#define g_BossReyburn_BarrageSpeedFx           DAT_overlay_20__0219fe34
#define g_BossReyburn_BarrageParam_FE38        DAT_overlay_20__0219fe38
#define g_BossReyburn_BarrageParam_FE3C        DAT_overlay_20__0219fe3c
#define g_BossReyburn_BarrageParam_FE40        DAT_overlay_20__0219fe40
#define g_BossReyburn_BarrageParam_FE44        DAT_overlay_20__0219fe44
#define g_BossReyburn_BarrageParam_FE48        DAT_overlay_20__0219fe48
#define g_BossReyburn_AerialBarrageVtable      DAT_overlay_20__0219fe54
#define g_BossReyburn_TurnParam_FE68           DAT_overlay_20__0219fe68
#define g_BossReyburn_TurnParam_FE6C           DAT_overlay_20__0219fe6c
#define g_BossReyburn_TurnParam_FE70           DAT_overlay_20__0219fe70
#define g_BossReyburn_TurnParam_FE74           DAT_overlay_20__0219fe74
#define g_BossReyburn_TurnParam_FE78           DAT_overlay_20__0219fe78
#define g_BossReyburn_TurnToTargetVtable       DAT_overlay_20__0219fe84
#define g_BossReyburn_FlinchVtable             DAT_overlay_20__0219fea0
#define g_BossReyburn_ShockwaveParams          DAT_overlay_20__0219feb4
#define g_BossReyburn_ShockwaveParam_FEB8      DAT_overlay_20__0219feb8
#define g_BossReyburn_ShockwaveParam_FEBC      DAT_overlay_20__0219febc
#define g_BossReyburn_ShockwaveParam_FEC0      DAT_overlay_20__0219fec0
#define g_BossReyburn_LeapSlamParam_FEC4       DAT_overlay_20__0219fec4
#define g_BossReyburn_LeapSlamParam_FEC8       DAT_overlay_20__0219fec8
#define g_BossReyburn_LeapSlamParam_FECC       DAT_overlay_20__0219fecc
#define g_BossReyburn_LeapSlamParam_FED0       DAT_overlay_20__0219fed0
#define g_BossReyburn_LeapSlamParam_FED4       DAT_overlay_20__0219fed4
#define g_BossReyburn_LeapSlamVtable           DAT_overlay_20__0219fee0
#define g_BossReyburn_TailWhipParams           DAT_overlay_20__0219fef4
#define g_BossReyburn_TailWhipParam_FEF8       DAT_overlay_20__0219fef8
#define g_BossReyburn_TailWhipParam_FEFC       DAT_overlay_20__0219fefc
#define g_BossReyburn_TailWhipParam_FF00       DAT_overlay_20__0219ff00
#define g_BossReyburn_TailWhipParam_FF04       DAT_overlay_20__0219ff04
#define g_BossReyburn_TailWhipFxScaleVec       DAT_overlay_20__0219ff08
#define g_BossReyburn_TailWhipVtable           DAT_overlay_20__0219ff1c
#define g_BossReyburn_BoundsInitGuard          DAT_overlay_20__0219ff40
#define g_BossReyburn_FlightInitGuard          DAT_overlay_20__0219ff44
#define g_BossReyburn_IntroInitGuard           DAT_overlay_20__0219ff48
#define g_BossReyburn_DeathInitGuards          DAT_overlay_20__0219ff4c
#define g_BossReyburn_DeathParam_FF54          DAT_overlay_20__0219ff54
#define g_BossReyburn_DiveInitGuards           DAT_overlay_20__0219ff58
#define g_BossReyburn_SkyOrbitInitGuards       DAT_overlay_20__0219ff68
#define g_BossReyburn_FireballInitGuard        DAT_overlay_20__0219ff74
#define g_BossReyburn_FlamePillarInitGuard     DAT_overlay_20__0219ff78
#define g_BossReyburn_WalkInitGuard            DAT_overlay_20__0219ff80
#define g_BossReyburn_BarrageInitGuard         DAT_overlay_20__0219ff84
#define g_BossReyburn_TailWhipInitGuard        DAT_overlay_20__0219ff88

/* ---- ov020 BossReyburn function bridges ---- */
#define BossReyburn_CreateActor                FUN_overlay_20__02197f80
#define BossReyburn_CreateAiHost               FUN_overlay_20__02197f98
#define BossReyburn_ActorCtor                  FUN_overlay_20__02197fac
#define BossReyburn_ActorDtor                  FUN_overlay_20__02198020
#define BossReyburn_ActorDeletingDtor          FUN_overlay_20__02198054
#define BossReyburn_InitCollisionBounds        FUN_overlay_20__0219808c
#define BossReyburn_ActorUpdate                FUN_overlay_20__021980c8
#define BossReyburn_OnEventCommand             FUN_overlay_20__02198234
#define BossReyburn_GetPartWorldHeight         FUN_overlay_20__0219829c
#define BossReyburn_ApplyEnrageDamageScale     FUN_overlay_20__02198300
#define BossReyburn_UpdateWindPushback         FUN_overlay_20__02198398
#define BossReyburn_HideHornPart               FUN_overlay_20__02198518
#define BossReyburn_ActorNoopA                 FUN_overlay_20__02198534
#define BossReyburn_ActorNoopB                 FUN_overlay_20__02198538
#define BossReyburn_ActorNoopC                 FUN_overlay_20__0219853c
#define BossReyburn_DispatchNetPacket          FUN_overlay_20__02198540
#define BossReyburn_RecvCommandPacket          FUN_overlay_20__02198584
#define BossReyburn_SendActionPacket           FUN_overlay_20__021985a8
#define BossReyburn_PacketInitBase             FUN_overlay_20__02198664
#define BossReyburn_PacketSetHeader            FUN_overlay_20__02198674
#define BossReyburn_SendTargetPacket           FUN_overlay_20__0219868c
#define BossReyburn_SendHitSyncPacket          FUN_overlay_20__021986bc
#define BossReyburn_FlightCtrlAlloc            FUN_overlay_20__021986e0
#define BossReyburn_FlightCtrlReset            FUN_overlay_20__021986fc
#define BossReyburn_FlightCtrlFree             FUN_overlay_20__02198794
#define BossReyburn_FlightCtrlUpdate           FUN_overlay_20__021987d0
#define BossReyburn_FlightUpdateVelocity       FUN_overlay_20__02198898
#define BossReyburn_FlightUpdatePitchRoll      FUN_overlay_20__02198a38
#define BossReyburn_FlightUpdateYaw            FUN_overlay_20__02198d10
#define BossReyburn_FlightSetSplinePath        FUN_overlay_20__02198e78
#define BossReyburn_FlightSetTargetSpeed       FUN_overlay_20__02198f08
#define BossReyburn_FlightSetSpeedImmediate    FUN_overlay_20__02198f10
#define BossReyburn_FlightSetAccel             FUN_overlay_20__02198f20
#define BossReyburn_FlightGetSplineLength      FUN_overlay_20__02198f28
#define BossReyburn_FlightGetSplineProgress    FUN_overlay_20__02198f3c
#define BossReyburn_FlightSetPathOffset        FUN_overlay_20__02198f7c
#define BossReyburn_FlightClearSplinePath      FUN_overlay_20__02198f90
#define BossReyburn_FlightSetAutoYaw           FUN_overlay_20__02198fc0
#define BossReyburn_FlightSetRollLimit         FUN_overlay_20__02198fe0
#define BossReyburn_FlightSetPitchLimit        FUN_overlay_20__02198fe8
#define BossReyburn_FlightSetAutoPitch         FUN_overlay_20__02198ff0
#define BossReyburn_FlightSetAutoRoll          FUN_overlay_20__02199010
#define BossReyburn_SetAirborneFlag            FUN_overlay_20__02199030
#define BossReyburn_FlightHasSplinePath        FUN_overlay_20__02199054
#define BossReyburn_FlightGetVelocityPtr       FUN_overlay_20__02199068
#define BossReyburn_FlightSetVelocity          FUN_overlay_20__02199070
#define BossReyburn_FlightResetState           FUN_overlay_20__02199084
#define BossReyburn_FlightSetPitchBias         FUN_overlay_20__021990b0
#define BossReyburn_FlightGetPitchBias         FUN_overlay_20__021990bc
#define BossReyburn_FlightSetRollBias          FUN_overlay_20__021990c8
#define BossReyburn_FlightGetRollBias          FUN_overlay_20__021990d4
#define BossReyburn_CommandClear               FUN_overlay_20__021990e0
#define BossReyburn_AiHostCtor                 FUN_overlay_20__021990f8
#define BossReyburn_IntroFlyStateCtor          FUN_overlay_20__02199594
#define BossReyburn_AiStateBaseCtor            FUN_overlay_20__021995a8
#define BossReyburn_StandIdleStateCtor         FUN_overlay_20__021995b8
#define BossReyburn_StaggerStateCtor           FUN_overlay_20__021995cc
#define BossReyburn_DeathStateCtor             FUN_overlay_20__021995e0
#define BossReyburn_TakeoffStateCtor           FUN_overlay_20__021995f4
#define BossReyburn_SkyOrbitStateCtor          FUN_overlay_20__02199608
#define BossReyburn_LandingStateCtor           FUN_overlay_20__0219961c
#define BossReyburn_SwoopDiveStateCtor         FUN_overlay_20__02199630
#define BossReyburn_AerialFlybyStateCtor       FUN_overlay_20__02199644
#define BossReyburn_FireBreathStateCtor        FUN_overlay_20__02199658
#define BossReyburn_SweepBreathStateCtor       FUN_overlay_20__0219966c
#define BossReyburn_RushChargeStateCtor        FUN_overlay_20__02199680
#define BossReyburn_RoarStateCtor              FUN_overlay_20__02199694
#define BossReyburn_StompBiteStateCtor         FUN_overlay_20__021996a8
#define BossReyburn_WalkStalkStateCtor         FUN_overlay_20__021996bc
#define BossReyburn_AerialBarrageStateCtor     FUN_overlay_20__021996d0
#define BossReyburn_TurnToTargetStateCtor      FUN_overlay_20__021996e4
#define BossReyburn_FlinchStateCtor            FUN_overlay_20__021996f8
#define BossReyburn_LeapSlamStateCtor          FUN_overlay_20__0219970c
#define BossReyburn_TailWhipStateCtor          FUN_overlay_20__02199720
#define BossReyburn_AiHostDtor                 FUN_overlay_20__02199734
#define BossReyburn_AiHostDeletingDtor         FUN_overlay_20__021999a0
#define BossReyburn_AiHostBindOwner            FUN_overlay_20__02199c10
#define BossReyburn_AiHostUpdate               FUN_overlay_20__02199c98
#define BossReyburn_CommandCopy                FUN_overlay_20__02199fc4
#define BossReyburn_AiUpdateTarget             FUN_overlay_20__0219a054
#define BossReyburn_AiCanIssueCommand          FUN_overlay_20__0219a0d4
#define BossReyburn_AiOnDamage                 FUN_overlay_20__0219a114
#define BossReyburn_AiTriggerDeath             FUN_overlay_20__0219a2a4
#define BossReyburn_AiPickCooldownAction       FUN_overlay_20__0219a2bc
#define BossReyburn_AiPickProximityAction      FUN_overlay_20__0219a3ec
#define BossReyburn_RangeQueryInit             FUN_overlay_20__0219a798
#define BossReyburn_RangeQuerySetMinDist       FUN_overlay_20__0219a7c4
#define BossReyburn_RangeQuerySetMaxDist       FUN_overlay_20__0219a7f0
#define BossReyburn_IntroFlyEnter              FUN_overlay_20__0219a874
#define BossReyburn_IntroFlyUpdate             FUN_overlay_20__0219a9c4
#define BossReyburn_IntroFlyDeletingDtor       FUN_overlay_20__0219a9fc
#define BossReyburn_StaggerEnter               FUN_overlay_20__0219aa08
#define BossReyburn_StaggerUpdate              FUN_overlay_20__0219aa1c
#define BossReyburn_StaggerDeletingDtor        FUN_overlay_20__0219aa3c
#define BossReyburn_DeathEnter                 FUN_overlay_20__0219aa48
#define BossReyburn_DeathUpdate                FUN_overlay_20__0219aab4
#define BossReyburn_DeathBeginAirFall          FUN_overlay_20__0219aad4
#define BossReyburn_DeathUpdateAirFall         FUN_overlay_20__0219ab24
#define BossReyburn_DeathBeginGround           FUN_overlay_20__0219ad1c
#define BossReyburn_DeathUpdateGround          FUN_overlay_20__0219ad44
#define BossReyburn_DeathDeletingDtor          FUN_overlay_20__0219ae38
#define BossReyburn_TakeoffEnter               FUN_overlay_20__0219ae44
#define BossReyburn_TakeoffBeginLiftoff        FUN_overlay_20__0219ae94
#define BossReyburn_TakeoffBuildSpline         FUN_overlay_20__0219aec4
#define BossReyburn_TakeoffWaitSpline          FUN_overlay_20__0219b020
#define BossReyburn_TakeoffBeginClimbOut       FUN_overlay_20__0219b03c
#define BossReyburn_TakeoffUpdateClimbOut      FUN_overlay_20__0219b088
#define BossReyburn_TakeoffDeletingDtor        FUN_overlay_20__0219b1c8
#define BossReyburn_StandIdleEnter             FUN_overlay_20__0219b1d4
#define BossReyburn_StandIdleDeletingDtor      FUN_overlay_20__0219b1f4
#define BossReyburn_SwoopDiveEnter             FUN_overlay_20__0219b200
#define BossReyburn_SwoopDiveExit              FUN_overlay_20__0219b298
#define BossReyburn_SwoopDiveBuildSpline       FUN_overlay_20__0219b2b0
#define BossReyburn_SwoopDiveUpdateApproach    FUN_overlay_20__0219b378
#define BossReyburn_SwoopDiveCalcImpactTime    FUN_overlay_20__0219b4fc
#define BossReyburn_SwoopDiveUpdatePlunge      FUN_overlay_20__0219b574
#define BossReyburn_SwoopDiveDeletingDtor      FUN_overlay_20__0219b9e8
#define BossReyburn_SkyOrbitEnter              FUN_overlay_20__0219b9f4
#define BossReyburn_SkyOrbitUpdate             FUN_overlay_20__0219ba80
#define BossReyburn_SkyOrbitDeletingDtor       FUN_overlay_20__0219bc34
#define BossReyburn_FireballPoolAlloc          FUN_overlay_20__0219bc40
#define BossReyburn_FireballSlotReset          FUN_overlay_20__0219bc7c
#define BossReyburn_FireballPoolUpdate         FUN_overlay_20__0219bce0
#define BossReyburn_FireballPoolFree           FUN_overlay_20__0219c1e8
#define BossReyburn_FireballSpawnAimed         FUN_overlay_20__0219c23c
#define BossReyburn_FireballSpawnDirected      FUN_overlay_20__0219c2e8
#define BossReyburn_FireballPoolHasActive      FUN_overlay_20__0219c3a4
#define BossReyburn_AerialFlybyEnter           FUN_overlay_20__0219c3dc
#define BossReyburn_AerialFlybyBuildEntry      FUN_overlay_20__0219c7a4
#define BossReyburn_AerialFlybyBuildTurn       FUN_overlay_20__0219c868
#define BossReyburn_AerialFlybyGetCenterPos    FUN_overlay_20__0219ca7c
#define BossReyburn_AerialFlybyUpdateOffset    FUN_overlay_20__0219cac0
#define BossReyburn_AerialFlybyUpdatePitch     FUN_overlay_20__0219cb98
#define BossReyburn_AerialFlybyDeletingDtor    FUN_overlay_20__0219cc84
#define BossReyburn_LandingEnter               FUN_overlay_20__0219cc90
#define BossReyburn_LandingUpdate              FUN_overlay_20__0219cce4
#define BossReyburn_LandingBuildSpline         FUN_overlay_20__0219cd04
#define BossReyburn_LandingWaitSpline          FUN_overlay_20__0219cd68
#define BossReyburn_LandingBeginTouchdown      FUN_overlay_20__0219cd84
#define BossReyburn_LandingUpdateTouchdown     FUN_overlay_20__0219cdbc
#define BossReyburn_LandingDeletingDtor        FUN_overlay_20__0219cec8
#define BossReyburn_FireBreathEnter            FUN_overlay_20__0219ced4
#define BossReyburn_FireBreathUpdate           FUN_overlay_20__0219cf80
#define BossReyburn_FireBreathDeletingDtor     FUN_overlay_20__0219d1ac
#define BossReyburn_SweepBreathUpdate          FUN_overlay_20__0219d1d4
#define BossReyburn_SweepBreathDeletingDtor    FUN_overlay_20__0219d3f4
#define BossReyburn_FlamePillarPoolAlloc       FUN_overlay_20__0219d400
#define BossReyburn_FlamePillarSlotReset       FUN_overlay_20__0219d43c
#define BossReyburn_FlamePillarPoolFree        FUN_overlay_20__0219d47c
#define BossReyburn_FlamePillarPoolUpdate      FUN_overlay_20__0219d4d8
#define BossReyburn_FlamePillarSpawn           FUN_overlay_20__0219d59c
#define BossReyburn_RushChargeEnter            FUN_overlay_20__0219d68c
#define BossReyburn_RushChargeUpdate           FUN_overlay_20__0219d708
#define BossReyburn_RushChargeExit             FUN_overlay_20__0219d9a0
#define BossReyburn_RushChargeDtor             FUN_overlay_20__0219d9a4
#define BossReyburn_RushChargeDeletingDtor     FUN_overlay_20__0219d9a8
#define BossReyburn_StompBiteEnter             FUN_overlay_20__0219d9b4
#define BossReyburn_StompBiteDeletingDtor      FUN_overlay_20__0219dcb8
#define BossReyburn_RoarEnter                  FUN_overlay_20__0219dcc4
#define BossReyburn_RoarUpdate                 FUN_overlay_20__0219dcd8
#define BossReyburn_RoarDeletingDtor           FUN_overlay_20__0219dcf8
#define BossReyburn_WalkStalkEnter             FUN_overlay_20__0219dd04
#define BossReyburn_WalkStalkUpdate            FUN_overlay_20__0219dd38
#define BossReyburn_WalkStalkDeletingDtor      FUN_overlay_20__0219df10
#define BossReyburn_MeteorCtrlAlloc            FUN_overlay_20__0219df1c
#define BossReyburn_MeteorCtrlReset            FUN_overlay_20__0219df38
#define BossReyburn_MeteorCtrlFree             FUN_overlay_20__0219df74
#define BossReyburn_MeteorCtrlUpdate           FUN_overlay_20__0219df8c
#define BossReyburn_Vec3MagSqFx                FUN_overlay_20__0219e154
#define BossReyburn_MeteorCtrlLaunch           FUN_overlay_20__0219e1bc
#define BossReyburn_AerialBarrageUpdate        FUN_overlay_20__0219e27c
#define BossReyburn_AerialBarrageDeletingDtor  FUN_overlay_20__0219e434
#define BossReyburn_TurnToTargetEnter          FUN_overlay_20__0219e440
#define BossReyburn_TurnToTargetUpdate         FUN_overlay_20__0219e49c
#define BossReyburn_TurnToTargetDeletingDtor   FUN_overlay_20__0219e5e4
#define BossReyburn_FlinchEnter                FUN_overlay_20__0219e5f0
#define BossReyburn_FlinchUpdate               FUN_overlay_20__0219e604
#define BossReyburn_FlinchExit                 FUN_overlay_20__0219e61c
#define BossReyburn_FlinchDtor                 FUN_overlay_20__0219e620
#define BossReyburn_FlinchDeletingDtor         FUN_overlay_20__0219e624
#define BossReyburn_ShockwaveCtrlAlloc         FUN_overlay_20__0219e630
#define BossReyburn_ShockwaveCtrlReset         FUN_overlay_20__0219e64c
#define BossReyburn_ShockwaveCtrlUpdate        FUN_overlay_20__0219e68c
#define BossReyburn_ShockwaveCtrlFree          FUN_overlay_20__0219e7b4
#define BossReyburn_ShockwaveCtrlTrigger       FUN_overlay_20__0219e7e8
#define BossReyburn_LeapSlamUpdate             FUN_overlay_20__0219e994
#define BossReyburn_LeapSlamDeletingDtor       FUN_overlay_20__0219eb78
#define BossReyburn_TailWhipEnter              FUN_overlay_20__0219eb84
#define BossReyburn_TailWhipUpdate             FUN_overlay_20__0219ec24
#define BossReyburn_TailWhipDeletingDtor       FUN_overlay_20__0219ed1c
#define BossReyburn_StaticInitActorParams      FUN_overlay_20__0219eda8
#define BossReyburn_StaticInitFlightParams     FUN_overlay_20__0219ee1c
#define BossReyburn_StaticInitAiHostParams     FUN_overlay_20__0219eefc
#define BossReyburn_StaticInitDeathParams      FUN_overlay_20__0219ef40
#define BossReyburn_StaticInitTakeoffParams    FUN_overlay_20__0219ef8c
#define BossReyburn_StaticInitDiveParams       FUN_overlay_20__0219f060
#define BossReyburn_StaticInitSkyOrbitParams   FUN_overlay_20__0219f154
#define BossReyburn_StaticInitFireballParams   FUN_overlay_20__0219f1e0
#define BossReyburn_StaticInitFlybyParams      FUN_overlay_20__0219f28c
#define BossReyburn_StaticInitLandingParams    FUN_overlay_20__0219f370
#define BossReyburn_StaticInitFireBreathParams FUN_overlay_20__0219f3d8
#define BossReyburn_StaticInitSweepBreathParams FUN_overlay_20__0219f424
#define BossReyburn_StaticInitFlamePillarParams FUN_overlay_20__0219f4a4
#define BossReyburn_StaticInitRushChargeParams FUN_overlay_20__0219f4d4
#define BossReyburn_StaticInitStompParams      FUN_overlay_20__0219f558
#define BossReyburn_StaticInitRoarParams       FUN_overlay_20__0219f5b4
#define BossReyburn_StaticInitWalkParams       FUN_overlay_20__0219f600
#define BossReyburn_StaticInitMeteorParams     FUN_overlay_20__0219f674
#define BossReyburn_StaticInitAerialBarrageParams FUN_overlay_20__0219f6c0
#define BossReyburn_StaticInitTurnParams       FUN_overlay_20__0219f70c
#define BossReyburn_StaticInitShockwaveParams  FUN_overlay_20__0219f758
#define BossReyburn_StaticInitLeapSlamParams   FUN_overlay_20__0219f7a0
#define BossReyburn_StaticInitTailWhipParams   FUN_overlay_20__0219f7ec

/* ---- ARM9 global declarations ---- */
extern const int g_BossReyburn_InvalidHandleA;
extern const int g_BossReyburn_InvalidHandleB;
extern short g_BossReyburn_SinCosTable[];
extern unsigned char g_BossReyburn_AiStateBaseVtable[];
#ifndef OV020_ZERO_VEC_RAW_DECL
extern BossReyburnVec3 g_BossReyburn_ZeroVec3;
#endif
#ifndef OV020_ZERO_FX_RAW_DECL
extern int g_BossReyburn_ZeroFx;
#endif
extern void *g_BossReyburn_FieldActorMgr;
extern int *g_BossReyburn_StageContext;
extern void *g_BossReyburn_EnemyResCache;
extern void *g_BossReyburn_EnemyPoolMgr;
extern unsigned char g_BossReyburn_GameConfig[];
#ifndef OV020_FX_OP_FUNCS
extern int g_BossReyburn_FlybyVelScaleSym;
#endif
extern int g_BossReyburn_ZeroFxSym;
extern unsigned char g_BossReyburn_InvalidHandleARaw[];
extern unsigned char g_BossReyburn_InvalidHandleBRaw[];
extern unsigned char g_BossReyburn_ZeroVec3Raw[];
extern unsigned char g_BossReyburn_ZeroFxRaw[];

/* ---- ov020 global declarations ---- */
extern unsigned char g_BossReyburn_RecvCommandThunk[];
extern unsigned char g_BossReyburn_FireballCtorThunk[];
extern unsigned char g_BossReyburn_FlamePillarCtorThunk[];
extern int g_BossReyburn_ActorParams[];
extern unsigned char g_BossReyburn_ActorParam_F8A4[];
extern int g_BossReyburn_WindMaxDistFx;
extern unsigned char g_BossReyburn_ActorParam_F8AC[];
extern unsigned char g_BossReyburn_ActorParam_F8B0[];
extern unsigned char g_BossReyburn_ActorParam_F8B4[];
extern unsigned char g_BossReyburn_ActorParam_F8B8[];
extern unsigned char g_BossReyburn_ActorParam_F8BC[];
extern BossReyburnVec3 g_BossReyburn_DefaultBoundsVec;
extern unsigned char g_BossReyburn_ActorVtable[];
extern int g_BossReyburn_FlightParams[];
extern int g_BossReyburn_FlightYawDampFx;
extern unsigned char g_BossReyburn_FlightParam_F948[];
extern unsigned char g_BossReyburn_FlightParam_F94C[];
extern int g_BossReyburn_FlightPitchMaxFx;
extern int g_BossReyburn_FlightPitchSpringFx;
extern int g_BossReyburn_FlightPitchDampFx;
extern int g_BossReyburn_FlightPitchGainFx;
extern int g_BossReyburn_FlightRollMaxFx;
extern int g_BossReyburn_FlightRollSpringFx;
extern int g_BossReyburn_FlightRollDampFx;
extern int g_BossReyburn_FlightRollGainFx;
extern unsigned char g_BossReyburn_FlightParam_F970[];
extern unsigned char g_BossReyburn_FlightParam_F974[];
extern int g_BossReyburn_FlightVelDragFx;
extern unsigned char g_BossReyburn_FlightParam_F97C[];
extern unsigned char g_BossReyburn_FlightParam_F980[];
extern int g_BossReyburn_AiTimerParams[];
extern unsigned char g_BossReyburn_AiTimerParam_F988[];
extern unsigned char g_BossReyburn_AiTimerParam_F98C[];
extern unsigned char g_BossReyburn_AiTimerParam_F990[];
extern unsigned char g_BossReyburn_AiHostVtable[];
extern unsigned char g_BossReyburn_IntroFlyVtable[];
extern BossReyburnVec3 g_BossReyburn_IntroPt0;
extern BossReyburnVec3 g_BossReyburn_IntroPt1;
extern BossReyburnVec3 g_BossReyburn_IntroPt2;
extern BossReyburnVec3 g_BossReyburn_IntroPt3;
extern BossReyburnVec3 g_BossReyburn_IntroPt4;
extern BossReyburnVec3 g_BossReyburn_IntroPt5;
extern unsigned char g_BossReyburn_StaggerVtable[];
extern int g_BossReyburn_DeathParams[];
extern unsigned char g_BossReyburn_DeathParam_FA40[];
extern int g_BossReyburn_DeathAirDragFx;
extern int g_BossReyburn_DeathGravityFx;
extern int g_BossReyburn_DeathFallDragFx;
extern unsigned char g_BossReyburn_DeathVtable[];
extern int g_BossReyburn_TakeoffParams[];
extern unsigned char g_BossReyburn_TakeoffParam_FA70[];
extern unsigned char g_BossReyburn_TakeoffParam_FA74[];
extern unsigned char g_BossReyburn_TakeoffParam_FA78[];
extern unsigned char g_BossReyburn_TakeoffParam_FA7C[];
extern unsigned char g_BossReyburn_TakeoffParam_FA80[];
extern unsigned char g_BossReyburn_TakeoffParam_FA84[];
extern unsigned char g_BossReyburn_TakeoffParam_FA88[];
extern BossReyburnVec3 g_BossReyburn_TakeoffPt1;
extern BossReyburnVec3 g_BossReyburn_TakeoffPt2;
extern BossReyburnVec3 g_BossReyburn_TakeoffPt3;
extern BossReyburnVec3 g_BossReyburn_TakeoffPt0;
extern BossReyburnVec3 g_BossReyburn_TakeoffPtStart;
extern unsigned char g_BossReyburn_TakeoffVtable[];
extern unsigned char g_BossReyburn_StandIdleVtable[];
extern int g_BossReyburn_DiveParams[];
extern unsigned char g_BossReyburn_DiveParam_FB04[];
extern unsigned char g_BossReyburn_DiveParam_FB08[];
extern unsigned char g_BossReyburn_DiveParam_FB10[];
extern unsigned char g_BossReyburn_DiveParam_FB14[];
extern unsigned char g_BossReyburn_DiveParam_FB18[];
extern unsigned char g_BossReyburn_DiveParam_FB1C[];
extern unsigned char g_BossReyburn_DiveParam_FB20[];
extern unsigned char g_BossReyburn_DiveParam_FB24[];
extern unsigned char g_BossReyburn_DiveParam_FB28[];
extern unsigned char g_BossReyburn_DiveParam_FB30[];
extern unsigned char g_BossReyburn_DiveParam_FB34[];
extern unsigned char g_BossReyburn_DiveParam_FB38[];
extern BossReyburnVec3 g_BossReyburn_DiveFxScaleVec;
extern BossReyburnVec3 g_BossReyburn_DiveImpactScaleVec;
extern BossReyburnVec3 g_BossReyburn_DivePt0;
extern BossReyburnVec3 g_BossReyburn_DivePt1;
extern BossReyburnVec3 g_BossReyburn_DivePt2;
extern unsigned char g_BossReyburn_SwoopDiveVtable[];
extern int g_BossReyburn_SkyOrbitParams[];
extern unsigned char g_BossReyburn_SkyOrbitParam_FBA0[];
extern int g_BossReyburn_SkyOrbitVertGainFx;
extern unsigned char g_BossReyburn_SkyOrbitParam_FBA8[];
extern unsigned char g_BossReyburn_SkyOrbitParam_FBB0[];
extern unsigned char g_BossReyburn_SkyOrbitParam_FBB4[];
extern unsigned char g_BossReyburn_SkyOrbitParam_FBB8[];
extern unsigned char g_BossReyburn_SkyOrbitParam_FBBC[];
extern BossReyburnVec3 g_BossReyburn_SkyOrbitStartVec;
extern unsigned char g_BossReyburn_SkyOrbitVtable[];
extern int g_BossReyburn_FireballParams[];
extern unsigned char g_BossReyburn_FireballParam_FBEC[];
extern unsigned char g_BossReyburn_FireballParam_FBF0[];
extern unsigned char g_BossReyburn_FireballParam_FBF4[];
extern unsigned char g_BossReyburn_FireballParam_FBF8[];
extern unsigned char g_BossReyburn_FireballParam_FBFC[];
extern unsigned char g_BossReyburn_FireballParam_FC00[];
extern unsigned char g_BossReyburn_FireballParam_FC04[];
extern unsigned char g_BossReyburn_FireballParam_FC08[];
extern unsigned char g_BossReyburn_FireballParam_FC0C[];
extern unsigned char g_BossReyburn_FireballParam_FC10[];
extern unsigned char g_BossReyburn_FireballParam_FC14[];
extern unsigned char g_BossReyburn_FireballParam_FC18[];
#ifndef OV020_FX_OP_FUNCS
extern int g_BossReyburn_FlybyParams[];
#endif
extern unsigned char g_BossReyburn_FlybyParam_FC20[];
extern unsigned char g_BossReyburn_FlybyParam_FC24[];
extern unsigned char g_BossReyburn_FlybyParam_FC28[];
extern unsigned char g_BossReyburn_FlybyParam_FC2C[];
extern unsigned char g_BossReyburn_FlybyParam_FC30[];
extern unsigned char g_BossReyburn_FlybyParam_FC34[];
extern unsigned char g_BossReyburn_FlybyParam_FC38[];
extern unsigned char g_BossReyburn_FlybyParam_FC3C[];
extern unsigned char g_BossReyburn_FlybyParam_FC40[];
extern unsigned char g_BossReyburn_FlybyParam_FC44[];
extern unsigned char g_BossReyburn_FlybyParam_FC48[];
extern unsigned char g_BossReyburn_FlybyParam_FC4C[];
extern unsigned char g_BossReyburn_FlybyParam_FC50[];
extern unsigned char g_BossReyburn_FlybyParam_FC54[];
extern unsigned char g_BossReyburn_FlybyParam_FC58[];
extern unsigned char g_BossReyburn_AerialFlybyVtable[];
extern int g_BossReyburn_LandingParams[];
extern unsigned char g_BossReyburn_LandingParam_FC7C[];
extern unsigned char g_BossReyburn_LandingParam_FC80[];
extern unsigned char g_BossReyburn_LandingParam_FC84[];
extern unsigned char g_BossReyburn_LandingParam_FC88[];
extern unsigned char g_BossReyburn_LandingParam_FC8C[];
extern unsigned char g_BossReyburn_LandingParam_FC90[];
extern unsigned char g_BossReyburn_LandingVtable[];
extern unsigned char g_BossReyburn_FireBreathParam_FCB0[];
extern unsigned char g_BossReyburn_FireBreathParam_FCB4[];
extern unsigned char g_BossReyburn_FireBreathParam_FCB8[];
extern unsigned char g_BossReyburn_FireBreathParam_FCBC[];
extern unsigned char g_BossReyburn_FireBreathParam_FCC0[];
extern unsigned char g_BossReyburn_FireBreathVtable[];
extern int g_BossReyburn_SweepBreathParams[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCE4[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCE8[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCEC[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCF0[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCF4[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCF8[];
extern unsigned char g_BossReyburn_SweepBreathParam_FCFC[];
extern unsigned char g_BossReyburn_SweepBreathParam_FD00[];
extern unsigned char g_BossReyburn_SweepBreathVtable[];
extern int g_BossReyburn_FlamePillarParams[];
extern unsigned char g_BossReyburn_FlamePillarParam_FD24[];
extern unsigned char g_BossReyburn_FlamePillarParam_FD28[];
extern BossReyburnVec3 g_BossReyburn_FlamePillarScaleVec;
extern int g_BossReyburn_RushChargeParams[];
extern int g_BossReyburn_RushAccelScaleFx;
extern int g_BossReyburn_RushDecelRangeFx;
extern unsigned char g_BossReyburn_RushChargeParam_FD44[];
extern unsigned char g_BossReyburn_RushChargeParam_FD48[];
extern unsigned char g_BossReyburn_RushChargeParam_FD4C[];
extern unsigned char g_BossReyburn_RushChargeParam_FD50[];
extern unsigned char g_BossReyburn_RushChargeParam_FD54[];
extern unsigned char g_BossReyburn_RushChargeParam_FD58[];
extern unsigned char g_BossReyburn_RushChargeVtable[];
extern unsigned char g_BossReyburn_StompParam_FD78[];
extern unsigned char g_BossReyburn_StompParam_FD80[];
extern unsigned char g_BossReyburn_StompParam_FD84[];
extern unsigned char g_BossReyburn_StompParam_FD88[];
extern unsigned char g_BossReyburn_StompParam_FD8C[];
extern unsigned char g_BossReyburn_StompParam_FD90[];
extern unsigned char g_BossReyburn_StompBiteVtable[];
extern unsigned char g_BossReyburn_RoarParam_FDB0[];
extern unsigned char g_BossReyburn_RoarParam_FDB4[];
extern unsigned char g_BossReyburn_RoarParam_FDB8[];
extern unsigned char g_BossReyburn_RoarParam_FDBC[];
extern unsigned char g_BossReyburn_RoarParam_FDC0[];
extern unsigned char g_BossReyburn_RoarVtable[];
extern int g_BossReyburn_WalkParams[];
extern int g_BossReyburn_WalkMinDurFx;
extern unsigned char g_BossReyburn_WalkParam_FDE8[];
extern int g_BossReyburn_WalkMaxDurFx;
extern int g_BossReyburn_WalkProbeDistFx;
extern unsigned char g_BossReyburn_WalkParam_FDF4[];
extern unsigned char g_BossReyburn_WalkParam_FDF8[];
extern unsigned char g_BossReyburn_WalkParam_FDFC[];
extern unsigned char g_BossReyburn_WalkParam_FE00[];
extern unsigned char g_BossReyburn_WalkStalkVtable[];
extern int g_BossReyburn_MeteorParams[];
extern unsigned char g_BossReyburn_MeteorParam_FE24[];
extern unsigned char g_BossReyburn_MeteorParam_FE28[];
extern unsigned char g_BossReyburn_MeteorParam_FE2C[];
extern unsigned char g_BossReyburn_MeteorParam_FE30[];
extern int g_BossReyburn_BarrageSpeedFx;
extern unsigned char g_BossReyburn_BarrageParam_FE38[];
extern unsigned char g_BossReyburn_BarrageParam_FE3C[];
extern unsigned char g_BossReyburn_BarrageParam_FE40[];
extern unsigned char g_BossReyburn_BarrageParam_FE44[];
extern unsigned char g_BossReyburn_BarrageParam_FE48[];
extern unsigned char g_BossReyburn_AerialBarrageVtable[];
extern unsigned char g_BossReyburn_TurnParam_FE68[];
extern unsigned char g_BossReyburn_TurnParam_FE6C[];
extern unsigned char g_BossReyburn_TurnParam_FE70[];
extern unsigned char g_BossReyburn_TurnParam_FE74[];
extern unsigned char g_BossReyburn_TurnParam_FE78[];
extern unsigned char g_BossReyburn_TurnToTargetVtable[];
extern unsigned char g_BossReyburn_FlinchVtable[];
extern int g_BossReyburn_ShockwaveParams[];
extern unsigned char g_BossReyburn_ShockwaveParam_FEB8[];
extern unsigned char g_BossReyburn_ShockwaveParam_FEBC[];
extern unsigned char g_BossReyburn_ShockwaveParam_FEC0[];
extern unsigned char g_BossReyburn_LeapSlamParam_FEC4[];
extern unsigned char g_BossReyburn_LeapSlamParam_FEC8[];
extern unsigned char g_BossReyburn_LeapSlamParam_FECC[];
extern unsigned char g_BossReyburn_LeapSlamParam_FED0[];
extern unsigned char g_BossReyburn_LeapSlamParam_FED4[];
extern unsigned char g_BossReyburn_LeapSlamVtable[];
extern int g_BossReyburn_TailWhipParams[];
extern unsigned char g_BossReyburn_TailWhipParam_FEF8[];
extern unsigned char g_BossReyburn_TailWhipParam_FEFC[];
extern unsigned char g_BossReyburn_TailWhipParam_FF00[];
extern unsigned char g_BossReyburn_TailWhipParam_FF04[];
extern BossReyburnVec3 g_BossReyburn_TailWhipFxScaleVec;
extern unsigned char g_BossReyburn_TailWhipVtable[];
extern unsigned int g_BossReyburn_BoundsInitGuard;
extern unsigned int g_BossReyburn_FlightInitGuard;
extern unsigned int g_BossReyburn_IntroInitGuard;
extern int g_BossReyburn_DeathInitGuards[];
extern unsigned char g_BossReyburn_DeathParam_FF54[];
extern unsigned int g_BossReyburn_DiveInitGuards[];
extern unsigned int g_BossReyburn_SkyOrbitInitGuards[];
extern unsigned int g_BossReyburn_FireballInitGuard;
extern unsigned int g_BossReyburn_FlamePillarInitGuard;
extern unsigned int g_BossReyburn_WalkInitGuard;
extern unsigned int g_BossReyburn_BarrageInitGuard;
extern unsigned int g_BossReyburn_TailWhipInitGuard;

/* ---- ARM9 ARM-mode function declarations ---- */
#pragma thumb off
extern void Mem_FillZeroBytes(void *, int, unsigned int);
extern unsigned int SoftFloat_Mul(unsigned int, unsigned int);
extern int SoftFloat_ToInt(unsigned int);
#ifndef OV020_FX_STRUCT_FROM_INT
extern unsigned int SoftFloat_FromInt(int);
#else
extern unsigned int SoftFloat_FromFx(BossReyburnFxVal);
#endif
extern unsigned int SoftFloat_MulF32(unsigned int, unsigned int);
extern unsigned int SoftFloat_Div(unsigned int, unsigned int);
extern void FbMtx33_Concat(void *, const void *, const void *);
extern int AT1_FX_Div(int, int);
extern int VecFx32_LengthV5(const void *);
extern void StageVec3_NormalizeHw(const void *, void *);
extern unsigned short FX_AcosIdx(int);
#pragma thumb on

/* ---- ARM9 Thumb-mode function declarations ---- */
extern void *G10_HeapAllocArray(unsigned int, unsigned int, unsigned int, BossReyburnInitCb, BossReyburnInitCb);
extern int G10_FloorCheckValid(const void *, int);
extern void *FieldActorMgr_FindSlot(void *, int);
extern void EnemyActor_Ctor(void *, int, int);
extern void *vec3_set(void *, int, int, int);
extern void *StageActor_BaseDtorV5(void *);
extern void StageActorTable_BindSlotAnim(void *, int, int, int, int);
extern void StageActor_SetModelSlot(void *, unsigned int, int, void *);
extern int FieldRand_Mod(int);
extern void G10_Vec3Sub(void *, const void *, const void *);
extern void G8Vec3_NormalizeInPlace(void *);
extern void G8EnemyActor_SetPos(void *, const void *);
extern void G10_Vec3Add(void *, const void *, const void *);
extern void G10_Vec3AddInPlace(void *, const void *);
extern void StageActor_SetScaleAndRefresh(void *, int);
extern int G8EnemyActor_GetSpeed(void *);
extern int G9AnimSys_GetBaseDelta(void *);
extern void *G9Actor_GetModelSlot(void *, int);
extern void StageActor_UnlockFxBit(void *, int);
extern void StageActor_LockFxBit(void *, int);
extern void G10_Vec3Length(int *, const void *);
extern void StageStateHost_CtorA(void *);
extern void StageStateHost_DtorB(void *);
extern void StageStateCtrl_BindOwner(void *, void *);
extern void StageStateMachine_QueueNext(void *, void *);
extern void StageStateMachine_QueueDefault(void *);
extern void *ActorReg_GetPlayer(void *);
extern short *EnemyResourceCache_GetHeaderParam(void *, int);
extern void StageEvent_StartTrack(void *, int, int, int, int);
extern void StageEventCtrl_SetTrackParam(void *, int, int);
extern int StageEventCtrl_GetTrackId(void *, int);
extern int StageEvent_TestTrackBit(void *, int, int);
extern void StageEvent_ClearTrackBit(void *, int, int);
extern int StageEvent_IsTrackEmpty(void *, int);
extern int Model_GetAnimFrame(void *, int);
extern int G10_ModelGetJointTransform(void *, int, void *, int);
extern void Upper4_StaticFxParam_Init(void *, int);
extern void ModelPartList_SetPartVisible(void *, int, int);
extern void ModelPartList_SetPartOffset(void *, int, const void *);
extern void ModelPartList_SetPartRotX(void *, int, unsigned short);
extern void ModelPartList_SetPartRotZ(void *, int, unsigned short);
extern void G9EnemyPart_SetHitFlag(void *, int, int);
extern void ColliderList_SetSlotActive(void *, int, int);
extern void EffectNode_RefreshTransform(void *);
extern void *EnemyPoolMgr_UnlockPartyActors(void *);
extern void FbMtx33_RotX(void *, int, int);
extern void G10_MtxRotY33(void *, int, int);
extern int EffectPool_AllocSlot(void *, int, int, int);
extern void ColliderPool_ReleaseSlot(void *, int);
extern void ColliderPool_SetSlotPos(void *, int, const void *);
extern void ColliderPool_SetSlotYaw(void *, int, unsigned short);
extern int ColliderPool_GetSlotState(void *, int);
extern int FieldPropMgr_SpawnActor(void *, int, int, int);
extern void *HandleTable_ResolveObject(void *, int);
extern void FieldHandleTable_ReleaseEntry(void *, int);
extern void G8Vec3_ScaleFixed(void *, int);
extern void VecFx32_Scale(void *, const void *, const void *);
extern int G8NetMode_CanRecruitNpc(void *);
extern int G8NetMode_GetLocalSlot(void *);
extern int GameConfig_IsLocalPlayerContext(void *);
extern int PartyMgr_GetMemberState(int);
extern int TargetQuery_TestRangeCone(const void *);
extern int G10_ActorGetWorldPos(int, void *);
extern int ActorQuery_GetDistanceFx(void *, int, int);
extern unsigned short PartyCam_CalcRelativeYaw(const void *, int, const void *);
extern void *G8Party_GetSlotActor(int);
extern int EnemyAI_SelectBestTarget(void *);
extern void SaveUtil_RandInRange(void *, const void *, const void *);
extern int FieldRng_RollPercentChance(int);
extern void *SubHud_GetGlobalContext(void);
extern void SubHud_CalcSpatialAudio(short *, void *, const void *, int);
extern int CurveMeshBuf_CopyVertices(void *, const void *, int);
extern int SplinePath_ComputeStepScale(void *);
extern void CurveSpline_SampleVec3(void *, void *, const void *);
extern void *AreaLight_InitBase(void *, int, int, int, int, int);
extern void CurveSpline_ScaleVec3InPlace(void *, const void *);
extern void *G10_AiMgrGetInstance(void *);
extern void FieldChatMgr_ForwardDefault(void *, int);
extern void *psz_new(unsigned int);
extern void *psz_new_array(unsigned int);
extern void psz_delete(void *);
extern void psz_delete_buf(void *);
extern void Fx32_MulToDst(void *, const void *, const void *);
#ifndef OV020_FX_OP_FUNCS
extern void *Fx32_MulInPlace(void *, const void *);
#endif
#ifndef OV020_FX_RET_DIV
extern void Fx32_DivPtr(void *, const void *, const void *);
#endif
#ifndef OV020_FX_OP_FUNCS
extern void Fx32_AbsToDst(void *, const void *);
#endif
extern void NetSession_SendPacket(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);
extern void AudioMgr_PlayStreamSlot(int, int, int, int, int);

/* ---- ov020 internal function declarations ---- */
#ifndef OV_SELF_02197FAC
extern void *BossReyburn_ActorCtor(void *, void *);
#endif
#ifndef OV_SELF_02198398
extern void BossReyburn_UpdateWindPushback(void *);
#endif
#ifndef OV_SELF_021985A8
extern void BossReyburn_SendActionPacket(void *, const void *);
#endif
#ifndef OV_SELF_02198664
extern void BossReyburn_PacketInitBase(void *);
#endif
#ifndef OV_SELF_02198674
extern void *BossReyburn_PacketSetHeader(void *, unsigned char, int);
#endif
#ifndef OV_SELF_0219868C
extern void BossReyburn_SendTargetPacket(void *, int);
#endif
#ifndef OV_SELF_021986BC
extern void BossReyburn_SendHitSyncPacket(void *);
#endif
#ifndef OV_SELF_021986E0
extern void BossReyburn_FlightCtrlAlloc(void *);
#endif
#ifndef OV_SELF_021986FC
extern void BossReyburn_FlightCtrlReset(void *);
#endif
#ifndef OV_SELF_02198794
extern void BossReyburn_FlightCtrlFree(void *);
#endif
#ifndef OV_SELF_021987D0
extern void BossReyburn_FlightCtrlUpdate(void *);
#endif
#ifndef OV_SELF_02198898
extern void BossReyburn_FlightUpdateVelocity(void *);
#endif
#ifndef OV_SELF_02198A38
extern void BossReyburn_FlightUpdatePitchRoll(void *);
#endif
#ifndef OV_SELF_02198D10
extern void BossReyburn_FlightUpdateYaw(void *);
#endif
#ifndef OV_SELF_02198E78
extern void BossReyburn_FlightSetSplinePath(void *, const void *, int);
#endif
#ifndef OV_SELF_02198F08
extern void *BossReyburn_FlightSetTargetSpeed(void *, unsigned int);
#endif
#ifndef OV_SELF_02198F10
extern void *BossReyburn_FlightSetSpeedImmediate(void *, unsigned int);
#endif
#ifndef OV_SELF_02198F20
extern void *BossReyburn_FlightSetAccel(void *, unsigned int);
#endif
#ifndef OV_SELF_02198F28
extern int BossReyburn_FlightGetSplineLength(void *);
#endif
#ifndef OV_SELF_02198F3C
extern int BossReyburn_FlightGetSplineProgress(void *);
#endif
#ifndef OV_SELF_02198F7C
extern void BossReyburn_FlightSetPathOffset(void *, const void *);
#endif
#ifndef OV_SELF_02198F90
extern void BossReyburn_FlightClearSplinePath(void *);
#endif
#ifndef OV_SELF_02198FC0
extern void BossReyburn_FlightSetAutoYaw(void *, int);
#endif
#ifndef OV_SELF_02198FE0
extern void BossReyburn_FlightSetRollLimit(void *, unsigned int);
#endif
#ifndef OV_SELF_02198FE8
extern void BossReyburn_FlightSetPitchLimit(void *, unsigned int);
#endif
#ifndef OV_SELF_02198FF0
extern void BossReyburn_FlightSetAutoPitch(void *, int);
#endif
#ifndef OV_SELF_02199010
extern void BossReyburn_FlightSetAutoRoll(void *, int);
#endif
#ifndef OV_SELF_02199030
extern void BossReyburn_SetAirborneFlag(void *, int);
#endif
#ifndef OV_SELF_02199054
extern int BossReyburn_FlightHasSplinePath(void *);
#endif
#ifndef OV_SELF_02199068
extern void *BossReyburn_FlightGetVelocityPtr(void *);
#endif
#ifndef OV_SELF_02199070
extern void BossReyburn_FlightSetVelocity(void *, const void *);
#endif
#ifndef OV_SELF_02199084
extern void BossReyburn_FlightResetState(void *);
#endif
#ifndef OV_SELF_021990B0
extern void BossReyburn_FlightSetPitchBias(void *, unsigned int);
#endif
#ifndef OV_SELF_021990BC
extern unsigned int BossReyburn_FlightGetPitchBias(void *);
#endif
#ifndef OV_SELF_021990C8
extern void BossReyburn_FlightSetRollBias(void *, unsigned int);
#endif
#ifndef OV_SELF_021990D4
extern unsigned int BossReyburn_FlightGetRollBias(void *);
#endif
#ifndef OV_SELF_021990E0
extern void BossReyburn_CommandClear(void *);
#endif
#ifndef OV_SELF_021990F8
extern void *BossReyburn_AiHostCtor(void *);
#endif
#ifndef OV_SELF_02199594
extern void *BossReyburn_IntroFlyStateCtor(void *);
#endif
#ifndef OV_SELF_021995A8
extern void *BossReyburn_AiStateBaseCtor(void *);
#endif
#ifndef OV_SELF_021995B8
extern void *BossReyburn_StandIdleStateCtor(void *);
#endif
#ifndef OV_SELF_021995CC
extern void *BossReyburn_StaggerStateCtor(void *);
#endif
#ifndef OV_SELF_021995E0
extern void *BossReyburn_DeathStateCtor(void *);
#endif
#ifndef OV_SELF_021995F4
extern void *BossReyburn_TakeoffStateCtor(void *);
#endif
#ifndef OV_SELF_02199608
extern void *BossReyburn_SkyOrbitStateCtor(void *);
#endif
#ifndef OV_SELF_0219961C
extern void *BossReyburn_LandingStateCtor(void *);
#endif
#ifndef OV_SELF_02199630
extern void *BossReyburn_SwoopDiveStateCtor(void *);
#endif
#ifndef OV_SELF_02199644
extern void *BossReyburn_AerialFlybyStateCtor(void *);
#endif
#ifndef OV_SELF_02199658
extern void *BossReyburn_FireBreathStateCtor(void *);
#endif
#ifndef OV_SELF_0219966C
extern void *BossReyburn_SweepBreathStateCtor(void *);
#endif
#ifndef OV_SELF_02199680
extern void *BossReyburn_RushChargeStateCtor(void *);
#endif
#ifndef OV_SELF_02199694
extern void *BossReyburn_RoarStateCtor(void *);
#endif
#ifndef OV_SELF_021996A8
extern void *BossReyburn_StompBiteStateCtor(void *);
#endif
#ifndef OV_SELF_021996BC
extern void *BossReyburn_WalkStalkStateCtor(void *);
#endif
#ifndef OV_SELF_021996D0
extern void *BossReyburn_AerialBarrageStateCtor(void *);
#endif
#ifndef OV_SELF_021996E4
extern void *BossReyburn_TurnToTargetStateCtor(void *);
#endif
#ifndef OV_SELF_021996F8
extern void *BossReyburn_FlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219970C
extern void *BossReyburn_LeapSlamStateCtor(void *);
#endif
#ifndef OV_SELF_02199720
extern void *BossReyburn_TailWhipStateCtor(void *);
#endif
#ifndef OV_SELF_02199FC4
extern void *BossReyburn_CommandCopy(void *, const void *);
#endif
#ifndef OV_SELF_0219A054
extern void BossReyburn_AiUpdateTarget(void *);
#endif
#ifndef OV_SELF_0219A0D4
extern int BossReyburn_AiCanIssueCommand(void *);
#endif
#ifndef OV_SELF_0219A2BC
extern void BossReyburn_AiPickCooldownAction(void *, void *);
#endif
#ifndef OV_SELF_0219A3EC
extern void BossReyburn_AiPickProximityAction(void *, void *);
#endif
#ifndef OV_SELF_0219A798
extern void BossReyburn_RangeQueryInit(void *);
#endif
#ifndef OV_SELF_0219A7C4
extern void BossReyburn_RangeQuerySetMinDist(void *, int);
#endif
#ifndef OV_SELF_0219A7F0
extern void BossReyburn_RangeQuerySetMaxDist(void *, int);
#endif
#ifndef OV_SELF_0219AAD4
extern void BossReyburn_DeathBeginAirFall(void *);
#endif
#ifndef OV_SELF_0219AB24
extern void BossReyburn_DeathUpdateAirFall(void *);
#endif
#ifndef OV_SELF_0219AD1C
extern void BossReyburn_DeathBeginGround(void *);
#endif
#ifndef OV_SELF_0219AD44
extern void BossReyburn_DeathUpdateGround(void *);
#endif
#ifndef OV_SELF_0219AE94
extern void BossReyburn_TakeoffBeginLiftoff(void *);
#endif
#ifndef OV_SELF_0219B03C
extern void BossReyburn_TakeoffBeginClimbOut(void *);
#endif
#ifndef OV_SELF_0219B2B0
extern void BossReyburn_SwoopDiveBuildSpline(void *);
#endif
#ifndef OV_SELF_0219B4FC
extern void BossReyburn_SwoopDiveCalcImpactTime(void *);
#endif
#ifndef OV_SELF_0219BC40
extern void BossReyburn_FireballPoolAlloc(void *);
#endif
#ifndef OV_SELF_0219BC7C
extern void BossReyburn_FireballSlotReset(void *);
#endif
#ifndef OV_SELF_0219BCE0
extern void BossReyburn_FireballPoolUpdate(void *);
#endif
#ifndef OV_SELF_0219C1E8
extern void BossReyburn_FireballPoolFree(void *);
#endif
#ifndef OV_SELF_0219C23C
extern void BossReyburn_FireballSpawnAimed(void *, const void *, unsigned short, int, int);
#endif
#ifndef OV_SELF_0219C2E8
extern void BossReyburn_FireballSpawnDirected(void *, const void *, const void *, int);
#endif
#ifndef OV_SELF_0219C3A4
extern int BossReyburn_FireballPoolHasActive(void *);
#endif
#ifndef OV_SELF_0219C7A4
extern void BossReyburn_AerialFlybyBuildEntry(void *);
#endif
#ifndef OV_SELF_0219CA7C
extern void BossReyburn_AerialFlybyGetCenterPos(void *, void *);
#endif
#ifndef OV_SELF_0219CD04
extern void BossReyburn_LandingBuildSpline(void *);
#endif
#ifndef OV_SELF_0219CD68
extern void BossReyburn_LandingWaitSpline(void *);
#endif
#ifndef OV_SELF_0219CD84
extern void BossReyburn_LandingBeginTouchdown(void *);
#endif
#ifndef OV_SELF_0219CDBC
extern void BossReyburn_LandingUpdateTouchdown(void *);
#endif
#ifndef OV_SELF_0219D400
extern void BossReyburn_FlamePillarPoolAlloc(void *);
#endif
#ifndef OV_SELF_0219D43C
extern void BossReyburn_FlamePillarSlotReset(void *);
#endif
#ifndef OV_SELF_0219D47C
extern void BossReyburn_FlamePillarPoolFree(void *);
#endif
#ifndef OV_SELF_0219D4D8
extern void BossReyburn_FlamePillarPoolUpdate(void *);
#endif
#ifndef OV_SELF_0219D59C
extern void BossReyburn_FlamePillarSpawn(void *, const void *, int);
#endif
#ifndef OV_SELF_0219DF1C
extern void BossReyburn_MeteorCtrlAlloc(void *);
#endif
#ifndef OV_SELF_0219DF38
extern void BossReyburn_MeteorCtrlReset(void *);
#endif
#ifndef OV_SELF_0219DF74
extern void BossReyburn_MeteorCtrlFree(void *);
#endif
#ifndef OV_SELF_0219DF8C
extern void BossReyburn_MeteorCtrlUpdate(void *);
#endif
#ifndef OV_SELF_0219E154
extern int BossReyburn_Vec3MagSqFx(const void *);
#endif
#ifndef OV_SELF_0219E1BC
extern void BossReyburn_MeteorCtrlLaunch(void *, int);
#endif
#ifndef OV_SELF_0219E630
extern void BossReyburn_ShockwaveCtrlAlloc(void *);
#endif
#ifndef OV_SELF_0219E64C
extern void BossReyburn_ShockwaveCtrlReset(void *);
#endif
#ifndef OV_SELF_0219E68C
extern void BossReyburn_ShockwaveCtrlUpdate(void *);
#endif
#ifndef OV_SELF_0219E7B4
extern void BossReyburn_ShockwaveCtrlFree(void *);
#endif
#ifndef OV_SELF_0219E7E8
extern void BossReyburn_ShockwaveCtrlTrigger(void *, const void *, unsigned int);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ overlay translation units ---- */
struct BossReyburnFx {
    int v;
    inline BossReyburnFx() {}
    inline BossReyburnFx(int x) : v(x) {}
    inline int get() const { return v; }
    inline int operator<(const BossReyburnFx &o) const { return (v < o.v) ? 1 : 0; }
    inline int operator>(const BossReyburnFx &o) const { return (v > o.v) ? 1 : 0; }
    inline BossReyburnFx operator-() const { return BossReyburnFx(-v); }
    inline BossReyburnFx operator-(const BossReyburnFx &o) const { return BossReyburnFx(v - o.v); }
    inline BossReyburnFx &operator-=(const BossReyburnFx &o) { v -= o.v; return *this; }
    inline BossReyburnFx &operator+=(const BossReyburnFx &o) { v += o.v; return *this; }
};

struct BossReyburnVec3Ctor {
    int x;
    int y;
    int z;
    BossReyburnVec3Ctor() {}
    BossReyburnVec3Ctor(int vx, int vy, int vz) : x(vx), y(vy), z(vz) {}
};

struct BossReyburnVec3Union {
    union {
        struct { int x, y, z; };
        int w[3];
    };
};

struct BossReyburnVec3UnionV {
    union {
        struct { int x, y, z; };
        int v[3];
    };
};

#define OV020_ZERO_VEC3_UNION  (*(const BossReyburnVec3Union *)&g_BossReyburn_ZeroVec3)
#define OV020_ZERO_VEC3_UNIONV (*(const BossReyburnVec3UnionV *)&g_BossReyburn_ZeroVec3)

struct BossReyburnRangeQueryCpp {
    int target_id;
    int min_dist_sq;
    int max_dist_sq;
    BossReyburnVec3Union pos;
    unsigned short yaw;
    unsigned short half_angle;
    unsigned int flags;
};

struct BossReyburnFlybyVec {
    BossReyburnFx x;
    BossReyburnFx y;
    BossReyburnFx z;
};

struct BossReyburnFlybyOwner {
    unsigned char pad0[0x38];
    BossReyburnFlybyVec pos;
    unsigned short angle;
};

struct BossReyburnFlybyState {
    unsigned char pad0[4];
    BossReyburnFlybyOwner *owner;
    unsigned char pad1[0x14];
    BossReyburnFlybyVec offset;
    BossReyburnFx vel;
    BossReyburnFx max_vel;
};

#ifdef OV020_FX_RET_DIV
extern "C" BossReyburnFx Fx32_DivPtr(int *, int *);
#endif

#ifdef OV020_FX_OP_FUNCS
#define Fx32_MulInPlace_Fx FUN_020bc5e8
#define Fx32_AbsToDst_Fx   FUN_020bc658
#define g_BossReyburn_FlybyParams_Fx DAT_overlay_20__0219fc1c
extern "C" BossReyburnFx *Fx32_MulInPlace_Fx(BossReyburnFx *, const BossReyburnFx *);
extern "C" void Fx32_AbsToDst_Fx(BossReyburnFx *, const BossReyburnFx *);
extern "C" BossReyburnFx g_BossReyburn_FlybyVelScaleSym;
extern "C" BossReyburnFx g_BossReyburn_FlybyParams_Fx[];
#endif

class BossReyburnNetScope {};
typedef void (BossReyburnNetScope::*BossReyburnNetAction)(const signed char *);
extern "C" BossReyburnNetAction g_BossReyburn_NetDispatchTable[];

struct BossReyburnPushTarget {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29();
    virtual void ApplyPush(BossReyburnVec3 *);
    unsigned char pad[0x98];
    BossReyburnVec3 pos;
};

struct BossReyburnRushTarget {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual int  v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v1a(); virtual void v1b(); virtual void v1c();
    virtual void v1d(); virtual void v1e(); virtual void v1f(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29();
    virtual void ApplyChargeHit(BossReyburnVec3Union *);
    unsigned char pad[0x98];
    BossReyburnVec3Union pos;
};

static inline BossReyburnVec3Arr BossReyburn_SubVecArr(const BossReyburnVec3Arr &a, const BossReyburnVec3Arr &b) {
    BossReyburnVec3Arr out;
    G10_Vec3Sub(&out, &a, &b);
    return out;
}

static inline void BossReyburn_NormVecArrByVal(BossReyburnVec3Arr vec_copy) {
    G8Vec3_NormalizeInPlace(&vec_copy);
}

static inline int BossReyburn_FxGt(int a, int b) { return a > b ? 1 : 0; }
static inline int BossReyburn_FxLt(int a, int b) { return a < b ? 1 : 0; }
static inline int BossReyburn_FxLe(int a, int b) { return a <= b ? 1 : 0; }

#ifndef OV020_FX_OP_FUNCS
static inline int BossReyburn_FxAbsVal(int in_val) {
    int out_val;
    Fx32_AbsToDst(&out_val, &in_val);
    return out_val;
}
#endif
#endif

#endif /* PSZ_OV020_H */
