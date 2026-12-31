/* Readable-layer structs, constants, helpers, and symbol bridges for overlay ov021
 * (BossOctoDiablo — Octo Diablo boss AI, four-tentacle sub-controllers, ink trails,
 * multi-phase state machine, network packet sync, and static parameter initializers).
 */
#ifndef PSZ_OV021_H
#define PSZ_OV021_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Common fixed-point & angle constants ---- */
#define BOSS_OCTO_FX_ONE            0x1000
#define BOSS_OCTO_FX_HALF           0x800
#define BOSS_OCTO_ANGLE_HALF        0x8000
#define BOSS_OCTO_ANGLE_OCTANT_BIAS 0x9000
#define BOSS_OCTO_ANGLE_MASK        0xffffu
#define BOSS_OCTO_INVALID_HANDLE    (~0u)
#define BOSS_OCTO_INK_FAN_BASE      0x5555
#define BOSS_OCTO_INK_FAN_STEP      0x0e38
#define BOSS_OCTO_INK_FAN_JITTER    0x1c71
#define OV021_WEIGHT_AT(tbl, r, c)  (((const unsigned int (*)[3])(tbl))[(r)][(c)])

/* ---- Shared value structs ---- */
#ifdef __cplusplus
struct BossOctoVec3 {
    union {
        struct { int x, y, z; };
        int w[3];
        int v[3];
    };
};
#else
typedef struct BossOctoVec3 {
    int x;
    int y;
    int z;
} BossOctoVec3;
#endif

typedef struct BossOctoUVec3 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
} BossOctoUVec3;

typedef struct BossOctoVec3Arr {
    int v[3];
} BossOctoVec3Arr;

typedef struct BossOctoMtx43 {
    int m[12];
} BossOctoMtx43;

typedef struct BossOctoMtx33 {
    int m[9];
} BossOctoMtx33;

typedef struct BossOctoTargetQuery {
    int target_id;
    int min_range;
    int max_range;
    BossOctoVec3 origin;
    unsigned short yaw;
    unsigned short half_angle;
    unsigned int flags;
} BossOctoTargetQuery;

typedef struct BossOctoNetPayload {
    signed char bytes[4];
    OvVs32 words[1];
} BossOctoNetPayload;

typedef struct BossOctoNetCmdMessage {
    unsigned char header[4];
    int sender;
    unsigned char padding[4];
    BossOctoNetPayload value;
} BossOctoNetCmdMessage;

typedef struct BossOctoNetValMessage {
    OvVu8 length;
    OvVu8 zero;
    OvVu8 type;
    OvVu8 reserved;
    int sender;
    OvVu8 opcode;
    unsigned char padding[3];
    OvVs32 value;
} BossOctoNetValMessage;

typedef struct BossOctoAiCmd {
    signed char state;
    signed char action;
    signed char arg;
    signed char zero;
    int target;
} BossOctoAiCmd;

typedef struct BossOctoTentacleAngles {
    unsigned char pad[0x4c];
    unsigned short cur_yaw;
    unsigned short target_yaw;
    unsigned short base_yaw;
    unsigned short yaw_step;
} BossOctoTentacleAngles;

typedef struct BossOctoTentacleRec {
    int pad0[5];
    int owner;
    int pad1[26];
    int ready;
    int pad2[14];
} BossOctoTentacleRec;

typedef struct BossOctoTentacleMgr {
    int pad[59];
    BossOctoTentacleRec *records;
} BossOctoTentacleMgr;

typedef void (*BossOctoVoidObjFn)(void *);
typedef void *(*BossOctoPtrObjFn)(void *);
typedef void (*BossOctoTailPayloadFn)(void *, const void *);
typedef void (*BossOctoTailValueFn)(void *, int);
typedef int  (*BossOctoTailQueryFn)(int, void *);

typedef struct BossOctoVirtualObj {
    BossOctoVoidObjFn *vtable;
} BossOctoVirtualObj;

static inline int BossOcto_FxMulLL(int a, int b)
{
    return (int)(((long long)a * (long long)b + 0x800LL) >> 12);
}

static inline void BossOcto_DestroyVirtualSlot4(BossOctoVirtualObj *obj)
{
    if (obj)
        obj->vtable[4](obj);
}

/* ---- Codegen-neutral helpers (keep .c bodies E1/E2/W7-free) ---- */
#define OV021_ADDR_U32(sym)            ((unsigned int)(sym))
#define OV021_ADDR_PTR(sym)            ((void *)((unsigned int)(sym)))
#define OV021_VEC_AT(p, off)           (*(BossOctoVec3 *)((char *)(p) + (off)))
#define OV021_UVEC_AT(p, off)          (*(BossOctoUVec3 *)((char *)(p) + (off)))
#define OV021_VECARR_AT(p, off)        (*(BossOctoVec3Arr *)((char *)(p) + (off)))
#define OV021_VOBJ_AT(p, off)          (*(BossOctoVirtualObj **)((char *)(p) + (off)))
#define OV021_FX_MUL(a, b)             ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV021_SIN_IDX(ang)             (g_BossOctoDiablo_SinCosTable[((ang) >> 4) * 2])
#define OV021_COS_IDX(ang)             (g_BossOctoDiablo_SinCosTable[((ang) >> 4) * 2 + 1])
#define OV021_TAIL_PAYLOAD(sym, o, p)  (((BossOctoTailPayloadFn)((unsigned int)(sym) + 0u))((o), (p)))
#define OV021_TAIL_VALUE(sym, o, v)    (((BossOctoTailValueFn)((unsigned int)(sym) + 0u))((o), (v)))
#define OV021_TAIL_QUERY(sym, h, out)  (((BossOctoTailQueryFn)((unsigned int)(sym) + 0u))((h), (out)))
#define OV021_DESTROY_VT_SLOT(obj, s)  ((*(BossOctoPtrObjFn **)(obj))[(s)](obj))
#define OV021_CALL_VT_SLOT(obj, s)     ((*(BossOctoVoidObjFn **)(obj))[(s)](obj))
#define OV021_ENUM_BOOL(cond)          ((cond) ? 1 : 0)
#define OV021_VOL_S32(v)               (*(OvVs32 *)(&(v)))
#define OV021_VOL_U32(v)               (*(OvVu32 *)(&(v)))
#define OV021_ZERO_VEC_U               (*(const BossOctoUVec3 *)(&g_BossOctoDiablo_ZeroVec))
#define OV021_ZERO_VEC_ARR             (*(const BossOctoVec3Arr *)(&g_BossOctoDiablo_ZeroVec))
#define OV021_ZERO_VEC_RAW_U           (*(const BossOctoUVec3 *)(g_BossOctoDiablo_ZeroVecRaw))
#define OV021_ZERO_VEC_RAW_V           (*(const BossOctoVec3 *)(g_BossOctoDiablo_ZeroVecRaw))
#define OV021_FX_ZERO_U32              ((unsigned int)g_BossOctoDiablo_FxZero)
#define OV021_U32_STRIDE(p, i, s, o)   (*(unsigned int *)((char *)(p) + (i) * (s) + (o)))
#define OV021_S32_STRIDE(p, i, s, o)   (*(int *)((char *)(p) + (i) * (s) + (o)))
#define OV021_U32_BASE_IDX(p, b, i, s) (*(unsigned int *)((char *)(p) + (b) + (i) * (s)))
#define OV021_VOL_VEC_Y(v)             (((volatile BossOctoVec3 *)&(v))->y)
#define OV021_VOL_VEC_Z(v)             (((volatile BossOctoVec3 *)&(v))->z)
#define OV021_DTOR_CB(fn)              ((void (*)(void *))(fn))
#define OV021_INT_ELEM(arr, idx)       (((int *)(arr))[(idx)])
#define OV021_U16_TABLE_AT(p, idx)     (((unsigned short *)(p))[(idx)])
#define OV021_VOL_U16_AT(p, off)       (*(OvVu16 *)((char *)(p) + (off)))
#define OV021_VOL_S32_VAL(x)           ((int)(OvVs32)(x))
#define OV021_VCALL2_VOID(o, s, a, b)  (((void (*)(void *, int, int))(*(void ***)(o))[(s)])((o), (a), (b)))
#define OV021_VEC_FROM_ARR(arr)        (*(const BossOctoVec3 *)(arr))
#define OV021_FX_AT(p, off)            (*(BossOctoFxC *)((char *)(p) + (off)))
#define OV021_FX_ZERO_C                (*(const BossOctoFxC *)(&g_BossOctoDiablo_FxZero))
#define OV021_SET_FWD_VEC(v, a) do { \
    (v).x = g_BossOctoDiablo_SinCosTable[2 * ((a) >> 4)]; \
    (v).y = 0; \
    (v).z = g_BossOctoDiablo_SinCosTable[2 * ((a) >> 4) + 1]; \
} while (0)

#ifndef __cplusplus
typedef struct BossOctoFxC {
    int v;
} BossOctoFxC;
#ifdef OV_FX_C_021991C8
extern void BossOctoDiablo_UpdateJointCollider(void *, int, int, int, int, BossOctoFxC, BossOctoFxC);
#endif
#endif

typedef enum BossOctoBoolEnum {
    BOSS_OCTO_FALSE = 0,
    BOSS_OCTO_TRUE  = 1
} BossOctoBoolEnum;

#define OV021_COND_ENUM(cond)          ((cond) ? BOSS_OCTO_TRUE : BOSS_OCTO_FALSE)

/* ---- Established ARM9 symbol bridges (from arm9_bridges.json) ---- */
#define Mem_FillZeroBytes                      FUN_02001540
#define crt_delete_array                       FUN_0200c530
#define FbMem_ZeroBytes                        FUN_0200c938
#define vec3_copy                              FUN_020345f0
#define FieldActorMgr_FindSlot                 FUN_020352a4
#define vec3_set                               FUN_02035408
#define StageActor_BaseDtorV5                  FUN_02035518
#define StageActorTable_BindSlotAnim           FUN_02035880
#define StageActor_SetModelSlot                FUN_020358e8
#define StageActor_ResetModelAnim              FUN_02035900
#define G10_Vec3Sub                            FUN_02036348
#define G8Vec3_NormalizeInPlace                FUN_02036368
#define G8EnemyActor_SetPos                    FUN_02036384
#define G10_Vec3Add                            FUN_0203647c
#define G10_Vec3AddInPlace                     FUN_02036848
#define G9Actor_GetModelSlot                   FUN_02036c88
#define StageActor_LockFxBit                   FUN_02036f08
#define StageActor_RandRange                   FUN_02037208
#define StageActor_ClearStateFlagBit3          FUN_02037568
#define StageQuest_GetDifficulty               FUN_02037578
#define StageStateHost_CtorA                   FUN_02037760
#define StageStateHost_DtorB                   FUN_02037848
#define StageStateMachine_QueueNext            FUN_02037910
#define StageStateMachine_QueueDefault         FUN_02037924
#define PlayerActor_TeleportVec                FUN_02037ff0
#define ActorReg_GetPlayer                     FUN_02039200
#define BattlePartyActor_IsDead                FUN_0203ae60
#define Actor_IsIncapacitated                  FUN_0203b41c
#define PlayerActor_IsActive                   FUN_0203bf3c
#define PlayerActor_TeleportAndSync            FUN_0203e4a0
#define StageEvent_StartTrack                  FUN_02040c0c
#define StageEventCtrl_GetTrackId              FUN_02040cd4
#define StageEvent_IsTrackEmpty                FUN_02040d2c
#define G10_ModelGetJointTransform             FUN_0204260c
#define Upper4_StaticFxParam_Init              FUN_02042960
#define PlayerEvent_Send                       FUN_020437d8
#define ModelPartList_SetPartVisible           FUN_02043ea4
#define ModelPartList_SetPartTransform         FUN_02043ef0
#define ModelPartList_SetPartOffset            FUN_02043f30
#define G9EnemyPart_SetHitFlag                 FUN_02044570
#define G9Actor_GetFootColEntry                FUN_0204475c
#define ColliderList_SetSlotParams             FUN_0204477c
#define ColliderList_SetSlotOverride           FUN_020447a4
#define AuraFx_Destroy                         FUN_0204b4d4
#define EffectNode_RefreshTransform            FUN_0204bf88
#define EnemyPoolMgr_LockPartyActors           FUN_020510f4
#define FbMtx33_MultVec                        FUN_0205b0f0
#define NITRO_V4_MtxMultVec43                  FUN_0205b960
#define Arm_VecDotV5                           FUN_0205c7ac
#define VecFx32_LengthV5                       FUN_0205c86c
#define StageVec3_NormalizeHw                  FUN_0205c8cc
#define AT1_FX_Atan2Idx                        FUN_0205c9e4
#define EffectPool_AllocSlot                   FUN_02072650
#define ColliderPool_ReleaseSlot               FUN_02072724
#define ColliderPool_SetSlotPos                FUN_02072750
#define ColliderPool_SetSlotYaw                FUN_0207278c
#define ColliderPool_SetSlotModeZero           FUN_020727b4
#define ColliderPool_GetSlotState              FUN_0207281c
#define FieldPropMgr_SpawnActor                FUN_02074e9c
#define HandleTable_ResolveObject              FUN_02075040
#define HandleTable_IsHandleExpired            FUN_02075054
#define FieldHandleTable_ReleaseEntry          FUN_02075068
#define HandleTable_IsEmpty                    FUN_02075090
#define PartyActor_NotifyLeave                 FUN_02080ae0
#define G8NetMode_CanRecruitNpc                FUN_02084be8
#define GameConfig_IsLocalPlayerContext        FUN_02084d00
#define G10_LocalPlayerGetId                   FUN_0208546c
#define PartyMgr_GetSlotByPlayerId             FUN_02085880
#define TargetQuery_TestRangeCone              FUN_020865fc
#define G10_ActorGetWorldPos                   FUN_020866b4
#define ActorQuery_GetWorldPos                 FUN_02086760
#define PartyMgr_FindNearestMember             FUN_020868f0
#define PartyMgr_FindFarthestMember            FUN_02086948
#define SubHud_GetGlobalContext                FUN_02090c20
#define SubHud_CalcSpatialAudio                FUN_02090f74
#define CurveVec3_ScaleFx32                    FUN_02091cc0
#define CurveSpline_ScaleVec3InPlace           FUN_02092654
#define G8Actor_BeginWarp                      FUN_020946a0
#define PlayerNetSync_SendGuardEnter           FUN_02094860
#define PlayerNetSync_SendGuardExit            FUN_02094878
#define PreviewModelMgr_SetYaw                 FUN_02095ee8
#define G8Vec3_ScaleByFx                       FUN_020991c0
#define Vec3U32_SubAssign                      FUN_020b3b30
#define psz_new                                FUN_020ba894
#define psz_delete                             FUN_020ba8ac
#define Math_RotateVecY                        FUN_020bbfbc
#define Fx32_MulToDst                          FUN_020bc5cc
#define Fx32_AbsToDst                          FUN_020bc658
#define NetSession_SendPacket                  FUN_020bce3c
#define ColliderMgr_GetInstance                FUN_020be450
#define Col2D_SetSlotGroup                     FUN_020be4f8
#define ColTable_GetShapeGeom                  FUN_020be5c0
#define ColTable_SetShapeGeom                  FUN_020be5d4
#define ColTable_GetSlotTag                    FUN_020be5ec
#define Col2DMgr_RegisterObject                FUN_020beccc
#define ColliderMgr_ReleaseHandle              FUN_020bed1c
#define ColCircle_Init                         FUN_020bf680
#define Col2DObb_InitFromAngle                 FUN_020bf6e0
#define ColShape_ComputeAabb                   FUN_020bf73c
#define Col2D_OnNullNotify                     FUN_020c0484
#define Col2DQueryWork_Reset                   FUN_020c0488
#define StageAudio_PlayCue                     FUN_020c193c
#define AudioMgr_PlayStreamSlot                FUN_020c1d7c

/* ---- ARM9 global symbol bridges ---- */
#define g_BossOctoDiablo_QueryActorPosThumbSym     DAT_02086761
#define g_BossOctoDiablo_InvalidHandleId           DAT_020ed09c
#define g_BossOctoDiablo_DefaultHandleToken        DAT_020ed0a0
#define g_BossOctoDiablo_SinCosTable               DAT_020ed83c
#define g_BossOctoDiablo_FxSinCosAlt               DAT_020edd7c
#define g_BossOctoDiablo_StageContext              DAT_020f6fb0
#define g_BossOctoDiablo_ZeroVec                   DAT_020fc958
#define g_BossOctoDiablo_FxZero                    DAT_020fc988
#define g_BossOctoDiablo_CameraMgr                 DAT_02108c84
#define g_BossOctoDiablo_FieldActorMgr             DAT_02108cf4
#define g_BossOctoDiablo_FieldPropMgr              DAT_02108d04
#define g_BossOctoDiablo_EffectPool                DAT_0210e24c
#define g_BossOctoDiablo_GameConfig                DAT_0211a51c
#define g_BossOctoDiablo_PartyMgr                  DAT_0211a5d4
#define g_BossOctoDiablo_DiveGrabParamScalar       DAT_021a1924
#define g_BossOctoDiablo_ZeroVecRaw                G_020FC958

/* ---- ov021 UNK symbol bridges ---- */
#define g_BossOctoDiablo_InkSpeedTableSym          UNK_overlay_21__021a11c0
#define g_BossOctoDiablo_InkBarrageScaleSym        UNK_overlay_21__021a16ec

/* ---- ov021 function semantic bridges ---- */
#define BossOctoDiablo_InkTrailCtor                    FUN_overlay_21__02197f80
#define BossOctoDiablo_Dtor                            FUN_overlay_21__02198184
#define BossOctoDiablo_InkTrailReset                   FUN_overlay_21__02198284
#define BossOctoDiablo_DeletingDtor                    FUN_overlay_21__021982c4
#define BossOctoDiablo_CreateAi                        FUN_overlay_21__021983e0
#define BossOctoDiablo_SpawnInkTrails                  FUN_overlay_21__021983f4
#define BossOctoDiablo_OrientSpawnedActors             FUN_overlay_21__02198938
#define BossOctoDiablo_UpdateAllTentacles              FUN_overlay_21__02198a7c
#define BossOctoDiablo_UpdateInkTrails                 FUN_overlay_21__02198a9c
#define BossOctoDiablo_ReleasePropHandles              FUN_overlay_21__0219909c
#define BossOctoDiablo_SetCoreHitFlags                 FUN_overlay_21__021990dc
#define BossOctoDiablo_BroadcastTentacleCmd            FUN_overlay_21__02199100
#define BossOctoDiablo_AreTentaclesReadyExcept         FUN_overlay_21__0219911c
#define BossOctoDiablo_AreTentaclesReady               FUN_overlay_21__02199158
#define BossOctoDiablo_CountActiveTentacles            FUN_overlay_21__02199194
#define BossOctoDiablo_UpdateJointCollider             FUN_overlay_21__021991c8
#define BossOctoDiablo_SpawnScaledProp                 FUN_overlay_21__021992a8
#define BossOctoDiablo_TurnTowardTarget                FUN_overlay_21__02199360
#define BossOctoDiablo_ReturnYawToZero                 FUN_overlay_21__021993ec
#define BossOctoDiablo_QueryJointHeight                FUN_overlay_21__0219942c
#define BossOctoDiablo_OnStageEvent                    FUN_overlay_21__021994f4
#define BossOctoDiablo_FindNearestFootPoint            FUN_overlay_21__02199508
#define BossOctoDiablo_DispatchNetPacket               FUN_overlay_21__0219960c
#define BossOctoDiablo_SendCommandPacketA              FUN_overlay_21__02199688
#define BossOctoDiablo_InitPacketHeader                FUN_overlay_21__021996ec
#define BossOctoDiablo_PackSyncHeader                  FUN_overlay_21__021996fc
#define BossOctoDiablo_SendCommandPacketB              FUN_overlay_21__02199714
#define BossOctoDiablo_SendStateValuePacket            FUN_overlay_21__02199778
#define BossOctoDiablo_AiCtor                          FUN_overlay_21__021997a8
#define BossOctoDiablo_State00IntroCtor                FUN_overlay_21__02199a50
#define BossOctoDiablo_StateBaseCtor                   FUN_overlay_21__02199a64
#define BossOctoDiablo_State01PhaseEmergeCtor          FUN_overlay_21__02199a74
#define BossOctoDiablo_State02IdleCtor                 FUN_overlay_21__02199a88
#define BossOctoDiablo_State03WaitCtor                 FUN_overlay_21__02199a9c
#define BossOctoDiablo_State04TurnCtor                 FUN_overlay_21__02199ab0
#define BossOctoDiablo_State05SlamCtor                 FUN_overlay_21__02199ac4
#define BossOctoDiablo_State06InkBarrageCtor           FUN_overlay_21__02199ad8
#define BossOctoDiablo_State07DiveGrabCtor             FUN_overlay_21__02199aec
#define BossOctoDiablo_State08GrabRecoverCtor          FUN_overlay_21__02199b00
#define BossOctoDiablo_State09GrabHoldCtor             FUN_overlay_21__02199b14
#define BossOctoDiablo_State10GrabThrowACtor           FUN_overlay_21__02199b28
#define BossOctoDiablo_State11GrabThrowBCtor           FUN_overlay_21__02199b3c
#define BossOctoDiablo_State12ChargeSweepCtor          FUN_overlay_21__02199b50
#define BossOctoDiablo_State13TentacleCmdCtor          FUN_overlay_21__02199b64
#define BossOctoDiablo_State14SlideAttackCtor          FUN_overlay_21__02199b78
#define BossOctoDiablo_State15PhaseTransformCtor       FUN_overlay_21__02199b8c
#define BossOctoDiablo_State16VortexSpinCtor           FUN_overlay_21__02199ba0
#define BossOctoDiablo_State17InkBurstCtor             FUN_overlay_21__02199bb4
#define BossOctoDiablo_State18RoarTauntCtor            FUN_overlay_21__02199bc8
#define BossOctoDiablo_State19DefeatCtor               FUN_overlay_21__02199bdc
#define BossOctoDiablo_AiDtor                          FUN_overlay_21__02199bf0
#define BossOctoDiablo_AiDeletingDtor                  FUN_overlay_21__02199d70
#define BossOctoDiablo_AiDispatchPayload               FUN_overlay_21__02199ef4
#define BossOctoDiablo_AiDispatchValue                 FUN_overlay_21__02199f00
#define BossOctoDiablo_CopyAiCommand                   FUN_overlay_21__02199f24
#define BossOctoDiablo_AiUpdate                        FUN_overlay_21__02199f84
#define BossOctoDiablo_AiOnDamage                      FUN_overlay_21__0219a340
#define BossOctoDiablo_AiDisablePartHits               FUN_overlay_21__0219a438
#define BossOctoDiablo_AiSelectAction                  FUN_overlay_21__0219a458
#define BossOctoDiablo_AiAllPlayersReady               FUN_overlay_21__0219a798
#define BossOctoDiablo_AiQueryTargetPos                FUN_overlay_21__0219a7c4
#define BossOctoDiablo_AiClearAggroTable               FUN_overlay_21__0219a7d0
#define BossOctoDiablo_AiHasPlayerInRange              FUN_overlay_21__0219a7e4
#define BossOctoDiablo_AiFindPlayerInCone              FUN_overlay_21__0219a8c0
#define BossOctoDiablo_AiHasLivingPlayerInCone         FUN_overlay_21__0219a9d8
#define BossOctoDiablo_AiPickTopAggroPlayer            FUN_overlay_21__0219aab4
#define BossOctoDiablo_AiGetSlot12                     FUN_overlay_21__0219ab00
#define BossOctoDiablo_TentacleCtor                    FUN_overlay_21__0219ab04
#define BossOctoDiablo_TentacleDtor                    FUN_overlay_21__0219abe0
#define BossOctoDiablo_TentacleDeletingDtor            FUN_overlay_21__0219ad30
#define BossOctoDiablo_TentacleApplyPattern            FUN_overlay_21__0219afc4
#define BossOctoDiablo_TentacleUpdate                  FUN_overlay_21__0219b008
#define BossOctoDiablo_TentacleUpdateCurve             FUN_overlay_21__0219b154
#define BossOctoDiablo_TentacleQueryTargetPos          FUN_overlay_21__0219b25c
#define BossOctoDiablo_TentacleCalcTargetYaw           FUN_overlay_21__0219b268
#define BossOctoDiablo_TentacleSelectTarget            FUN_overlay_21__0219b324
#define BossOctoDiablo_TentacleTrackTarget             FUN_overlay_21__0219b424
#define BossOctoDiablo_TentacleStepYawToAngle          FUN_overlay_21__0219b56c
#define BossOctoDiablo_TentacleStepYawToCenter         FUN_overlay_21__0219b5e4
#define BossOctoDiablo_TentacleGetWorldYaw             FUN_overlay_21__0219b65c
#define BossOctoDiablo_TentacleSetTuningMode           FUN_overlay_21__0219b68c
#define BossOctoDiablo_TentStateBaseCtor               FUN_overlay_21__0219b6c4
#define BossOctoDiablo_TentStateBaseDelDtor            FUN_overlay_21__0219b6d8
#define BossOctoDiablo_TentStateBaseNoop               FUN_overlay_21__0219b6e4
#define BossOctoDiablo_TentState00IdleCtor             FUN_overlay_21__0219b6e8
#define BossOctoDiablo_TentState00IdleDtor             FUN_overlay_21__0219b6fc
#define BossOctoDiablo_TentState00IdleDelDtor          FUN_overlay_21__0219b708
#define BossOctoDiablo_TentState01EmergeCtor           FUN_overlay_21__0219b728
#define BossOctoDiablo_TentState01EmergeDtor           FUN_overlay_21__0219b73c
#define BossOctoDiablo_TentState01EmergeDelDtor        FUN_overlay_21__0219b748
#define BossOctoDiablo_TentState01EmergeEnter          FUN_overlay_21__0219b75c
#define BossOctoDiablo_TentState01EmergeUpdate         FUN_overlay_21__0219b7c0
#define BossOctoDiablo_TentState01EmergeExit           FUN_overlay_21__0219b7d8
#define BossOctoDiablo_TentState02TrackCtor            FUN_overlay_21__0219b7f4
#define BossOctoDiablo_TentState02TrackDtor            FUN_overlay_21__0219b814
#define BossOctoDiablo_TentState02TrackDelDtor         FUN_overlay_21__0219b820
#define BossOctoDiablo_TentState02TrackEnter           FUN_overlay_21__0219b834
#define BossOctoDiablo_TentState02TrackUpdate          FUN_overlay_21__0219b878
#define BossOctoDiablo_TentState03SlamCtor             FUN_overlay_21__0219ba24
#define BossOctoDiablo_TentState03SlamDtor             FUN_overlay_21__0219ba80
#define BossOctoDiablo_TentState03SlamDelDtor          FUN_overlay_21__0219bac4
#define BossOctoDiablo_TentState03SlamUpdate           FUN_overlay_21__0219bb84
#define BossOctoDiablo_TentState03SlamExit             FUN_overlay_21__0219bf44
#define BossOctoDiablo_TentState04SweepCtor            FUN_overlay_21__0219bf94
#define BossOctoDiablo_TentState04SweepDtor            FUN_overlay_21__0219bfd8
#define BossOctoDiablo_TentState04SweepDelDtor         FUN_overlay_21__0219bfe4
#define BossOctoDiablo_TentState04SweepEnter           FUN_overlay_21__0219bff8
#define BossOctoDiablo_TentState04SweepExit            FUN_overlay_21__0219c2c8
#define BossOctoDiablo_TentState05ThrustDelDtor        FUN_overlay_21__0219c350
#define BossOctoDiablo_TentState05ThrustEnter          FUN_overlay_21__0219c364
#define BossOctoDiablo_TentState05ThrustExit           FUN_overlay_21__0219c57c
#define BossOctoDiablo_TentState06WhipDelDtor          FUN_overlay_21__0219c5e8
#define BossOctoDiablo_TentState06WhipUpdate           FUN_overlay_21__0219c610
#define BossOctoDiablo_TentState06WhipExit             FUN_overlay_21__0219c8e4
#define BossOctoDiablo_TentState07InkShotCtor          FUN_overlay_21__0219c900
#define BossOctoDiablo_TentState07InkShotUpdate        FUN_overlay_21__0219c9c4
#define BossOctoDiablo_TentState08WaveDelDtor          FUN_overlay_21__0219cf6c
#define BossOctoDiablo_TentState08WaveEnter            FUN_overlay_21__0219cf80
#define BossOctoDiablo_TentState08WaveUpdate           FUN_overlay_21__0219cfd4
#define BossOctoDiablo_TentState08WaveExit             FUN_overlay_21__0219d27c
#define BossOctoDiablo_TentState09SubmergeDelDtor      FUN_overlay_21__0219d2c4
#define BossOctoDiablo_TentState09SubmergeEnter        FUN_overlay_21__0219d2d8
#define BossOctoDiablo_TentState09SubmergeUpdate       FUN_overlay_21__0219d308
#define BossOctoDiablo_TentState10FlinchCtor           FUN_overlay_21__0219d3a0
#define BossOctoDiablo_TentState10FlinchDtor           FUN_overlay_21__0219d3c0
#define BossOctoDiablo_TentState10FlinchDelDtor        FUN_overlay_21__0219d3cc
#define BossOctoDiablo_TentState10FlinchEnter          FUN_overlay_21__0219d3e0
#define BossOctoDiablo_TentState10FlinchUpdate         FUN_overlay_21__0219d440
#define BossOctoDiablo_TentState11DefeatDelDtor        FUN_overlay_21__0219d494
#define BossOctoDiablo_TentState11DefeatEnter          FUN_overlay_21__0219d4a8
#define BossOctoDiablo_TentState11DefeatUpdate         FUN_overlay_21__0219d500
#define BossOctoDiablo_TentState11DefeatExit           FUN_overlay_21__0219d554
#define BossOctoDiablo_State00IntroEnter               FUN_overlay_21__0219d578
#define BossOctoDiablo_State00IntroDelDtor             FUN_overlay_21__0219d830
#define BossOctoDiablo_State01PhaseEmergeEnter         FUN_overlay_21__0219d83c
#define BossOctoDiablo_State01PhaseEmergeDelDtor       FUN_overlay_21__0219da10
#define BossOctoDiablo_State02IdleEnter                FUN_overlay_21__0219da1c
#define BossOctoDiablo_State02IdleUpdate               FUN_overlay_21__0219da44
#define BossOctoDiablo_State02IdleExit                 FUN_overlay_21__0219da7c
#define BossOctoDiablo_State02IdleDtor                 FUN_overlay_21__0219da80
#define BossOctoDiablo_State02IdleDelDtor              FUN_overlay_21__0219da84
#define BossOctoDiablo_State05SlamEnter                FUN_overlay_21__0219da90
#define BossOctoDiablo_State05SlamUpdate               FUN_overlay_21__0219dae0
#define BossOctoDiablo_State05SlamExit                 FUN_overlay_21__0219dc38
#define BossOctoDiablo_State05SlamDtor                 FUN_overlay_21__0219dc4c
#define BossOctoDiablo_State05SlamDelDtor              FUN_overlay_21__0219dc50
#define BossOctoDiablo_State06InkBarrageUpdate         FUN_overlay_21__0219dc6c
#define BossOctoDiablo_State06InkBarrageExit           FUN_overlay_21__0219e25c
#define BossOctoDiablo_State06InkBarrageDelDtor        FUN_overlay_21__0219e2c8
#define BossOctoDiablo_State12ChargeSweepEnter         FUN_overlay_21__0219e2d4
#define BossOctoDiablo_State12ChargeSweepUpdate        FUN_overlay_21__0219e308
#define BossOctoDiablo_State12ChargeSweepExit          FUN_overlay_21__0219e398
#define BossOctoDiablo_State12ChargeSweepDelDtor       FUN_overlay_21__0219e3c8
#define BossOctoDiablo_State13TentacleCmdEnter         FUN_overlay_21__0219e3d4
#define BossOctoDiablo_State13TentacleCmdUpdate        FUN_overlay_21__0219e3fc
#define BossOctoDiablo_State13TentacleCmdDelDtor       FUN_overlay_21__0219e458
#define BossOctoDiablo_State14SlideAttackEnter         FUN_overlay_21__0219e464
#define BossOctoDiablo_State14SlideAttackDelDtor       FUN_overlay_21__0219e784
#define BossOctoDiablo_State16VortexSpinEnter          FUN_overlay_21__0219e790
#define BossOctoDiablo_State16VortexSpinUpdate         FUN_overlay_21__0219e7cc
#define BossOctoDiablo_State16VortexSpinDelDtor        FUN_overlay_21__0219ea64
#define BossOctoDiablo_State17InkBurstEnter            FUN_overlay_21__0219ea70
#define BossOctoDiablo_State17InkBurstUpdate           FUN_overlay_21__0219eac8
#define BossOctoDiablo_State17InkBurstDelDtor          FUN_overlay_21__0219eca4
#define BossOctoDiablo_State18RoarTauntEnter           FUN_overlay_21__0219ecb0
#define BossOctoDiablo_State18RoarTauntUpdate          FUN_overlay_21__0219ecfc
#define BossOctoDiablo_State18RoarTauntDelDtor         FUN_overlay_21__0219ed30
#define BossOctoDiablo_State15PhaseTransformEnter      FUN_overlay_21__0219ed3c
#define BossOctoDiablo_State15PhaseTransformExit       FUN_overlay_21__0219ee28
#define BossOctoDiablo_State15PhaseTransformDelDtor    FUN_overlay_21__0219eec0
#define BossOctoDiablo_State03WaitEnter                FUN_overlay_21__0219eecc
#define BossOctoDiablo_State03WaitUpdate               FUN_overlay_21__0219eee0
#define BossOctoDiablo_State03WaitDelDtor              FUN_overlay_21__0219efb4
#define BossOctoDiablo_State04TurnEnter                FUN_overlay_21__0219efc0
#define BossOctoDiablo_State04TurnUpdate               FUN_overlay_21__0219efe0
#define BossOctoDiablo_State04TurnDelDtor              FUN_overlay_21__0219f024
#define BossOctoDiablo_State07DiveGrabUpdate           FUN_overlay_21__0219f048
#define BossOctoDiablo_State07DiveGrabExit             FUN_overlay_21__0219f3ec
#define BossOctoDiablo_State07DiveGrabDelDtor          FUN_overlay_21__0219f440
#define BossOctoDiablo_State08GrabRecoverEnter         FUN_overlay_21__0219f44c
#define BossOctoDiablo_State08GrabRecoverUpdate        FUN_overlay_21__0219f46c
#define BossOctoDiablo_State08GrabRecoverExit          FUN_overlay_21__0219f4e4
#define BossOctoDiablo_State08GrabRecoverDelDtor       FUN_overlay_21__0219f520
#define BossOctoDiablo_State09GrabHoldEnter            FUN_overlay_21__0219f52c
#define BossOctoDiablo_State09GrabHoldUpdate           FUN_overlay_21__0219f5a0
#define BossOctoDiablo_State09GrabHoldExit             FUN_overlay_21__0219f894
#define BossOctoDiablo_State09GrabHoldDelDtor          FUN_overlay_21__0219f8c4
#define BossOctoDiablo_State10GrabThrowAEnter          FUN_overlay_21__0219f8d0
#define BossOctoDiablo_State10GrabThrowADelDtor        FUN_overlay_21__0219fac8
#define BossOctoDiablo_State11GrabThrowBEnter          FUN_overlay_21__0219fad4
#define BossOctoDiablo_State11GrabThrowBUpdate         FUN_overlay_21__0219fb3c
#define BossOctoDiablo_State11GrabThrowBDelDtor        FUN_overlay_21__0219fdac
#define BossOctoDiablo_State19DefeatEnter              FUN_overlay_21__0219fdb8
#define BossOctoDiablo_State19DefeatDelDtor            FUN_overlay_21__0219ffdc
#define BossOctoDiablo_InitActorParams                 FUN_overlay_21__021a00a8
#define BossOctoDiablo_InitNetParams                   FUN_overlay_21__021a024c
#define BossOctoDiablo_InitAiParams                    FUN_overlay_21__021a02a4
#define BossOctoDiablo_InitTentacleParams              FUN_overlay_21__021a0318
#define BossOctoDiablo_InitTentStateBaseParams         FUN_overlay_21__021a0380
#define BossOctoDiablo_InitTentState00Params           FUN_overlay_21__021a03d8
#define BossOctoDiablo_InitTentState01Params           FUN_overlay_21__021a0430
#define BossOctoDiablo_InitTentState02Params           FUN_overlay_21__021a0488
#define BossOctoDiablo_InitTentState03Params           FUN_overlay_21__021a04fc
#define BossOctoDiablo_InitTentState04Params           FUN_overlay_21__021a0564
#define BossOctoDiablo_InitTentState05Params           FUN_overlay_21__021a05cc
#define BossOctoDiablo_InitTentState06Params           FUN_overlay_21__021a0640
#define BossOctoDiablo_InitTentState07Params           FUN_overlay_21__021a06a8
#define BossOctoDiablo_InitTentState08Params           FUN_overlay_21__021a0710
#define BossOctoDiablo_InitTentState09Params           FUN_overlay_21__021a0778
#define BossOctoDiablo_InitTentState10Params           FUN_overlay_21__021a080c
#define BossOctoDiablo_InitTentState11Params           FUN_overlay_21__021a0864
#define BossOctoDiablo_InitState00IntroParams          FUN_overlay_21__021a08bc
#define BossOctoDiablo_InitState01PhaseEmergeParams    FUN_overlay_21__021a0914
#define BossOctoDiablo_InitState02IdleParams           FUN_overlay_21__021a096c
#define BossOctoDiablo_InitState05SlamParams           FUN_overlay_21__021a09c4
#define BossOctoDiablo_InitState06InkBarrageParams     FUN_overlay_21__021a0a1c
#define BossOctoDiablo_InitState12ChargeSweepParams    FUN_overlay_21__021a0ae0
#define BossOctoDiablo_InitState13TentacleCmdParams    FUN_overlay_21__021a0b38
#define BossOctoDiablo_InitState14SlideAttackParams    FUN_overlay_21__021a0b90
#define BossOctoDiablo_InitState16VortexSpinParams     FUN_overlay_21__021a0bf8
#define BossOctoDiablo_InitState17InkBurstParams       FUN_overlay_21__021a0c70
#define BossOctoDiablo_InitState18RoarTauntParams      FUN_overlay_21__021a0cc8
#define BossOctoDiablo_InitState15PhaseTransformParams FUN_overlay_21__021a0d20
#define BossOctoDiablo_InitState03WaitParams           FUN_overlay_21__021a0d94
#define BossOctoDiablo_InitState04TurnParams           FUN_overlay_21__021a0dec
#define BossOctoDiablo_InitState07DiveGrabParams       FUN_overlay_21__021a0e44
#define BossOctoDiablo_InitState08GrabRecoverParams    FUN_overlay_21__021a0ed8
#define BossOctoDiablo_InitState09GrabHoldParams       FUN_overlay_21__021a0f30
#define BossOctoDiablo_InitState10GrabThrowAParams     FUN_overlay_21__021a0fc0
#define BossOctoDiablo_InitState11GrabThrowBParams     FUN_overlay_21__021a1028
#define BossOctoDiablo_InitState19DefeatParams         FUN_overlay_21__021a1090

/* ---- ov021 global data symbol bridges ---- */
#define g_BossOctoDiablo_SendCmdPacketBSym             DAT_overlay_21__02199715
#define g_BossOctoDiablo_SendStateValSym               DAT_overlay_21__02199779
#define g_BossOctoDiablo_StaticParam_0219fff4          DAT_overlay_21__0219fff4
#define g_BossOctoDiablo_StaticParam_021a000c          DAT_overlay_21__021a000c
#define g_BossOctoDiablo_StaticParam_021a0024          DAT_overlay_21__021a0024
#define g_BossOctoDiablo_StaticParam_021a0044          DAT_overlay_21__021a0044
#define g_BossOctoDiablo_StaticParam_021a0054          DAT_overlay_21__021a0054
#define g_BossOctoDiablo_StaticParam_021a0058          DAT_overlay_21__021a0058
#define g_BossOctoDiablo_StaticParam_021a0064          DAT_overlay_21__021a0064
#define g_BossOctoDiablo_StaticParam_021a0070          DAT_overlay_21__021a0070
#define g_BossOctoDiablo_FxTable_021a007c              DAT_overlay_21__021a007c
#define g_BossOctoDiablo_FxTable_021a0084              DAT_overlay_21__021a0084
#define g_BossOctoDiablo_FxTable_021a008c              DAT_overlay_21__021a008c
#define g_BossOctoDiablo_FxTable_021a0094              DAT_overlay_21__021a0094
#define g_BossOctoDiablo_StaticParam_021a00a0          DAT_overlay_21__021a00a0
#define g_BossOctoDiablo_FxTable_021a11c0              DAT_overlay_21__021a11c0
#define g_BossOctoDiablo_StaticParam_021a11c4          DAT_overlay_21__021a11c4
#define g_BossOctoDiablo_StaticParam_021a11c8          DAT_overlay_21__021a11c8
#define g_BossOctoDiablo_StaticParam_021a11cc          DAT_overlay_21__021a11cc
#define g_BossOctoDiablo_StaticParam_021a11d0          DAT_overlay_21__021a11d0
#define g_BossOctoDiablo_FxParam_021a11d4              DAT_overlay_21__021a11d4
#define g_BossOctoDiablo_FxParam_021a11d8              DAT_overlay_21__021a11d8
#define g_BossOctoDiablo_FxParam_021a11dc              DAT_overlay_21__021a11dc
#define g_BossOctoDiablo_StaticParam_021a11e0          DAT_overlay_21__021a11e0
#define g_BossOctoDiablo_StaticParam_021a11e4          DAT_overlay_21__021a11e4
#define g_BossOctoDiablo_StaticParam_021a11e8          DAT_overlay_21__021a11e8
#define g_BossOctoDiablo_StaticParam_021a11ec          DAT_overlay_21__021a11ec
#define g_BossOctoDiablo_StaticParam_021a11f0          DAT_overlay_21__021a11f0
#define g_BossOctoDiablo_StaticParam_021a11f4          DAT_overlay_21__021a11f4
#define g_BossOctoDiablo_FxParam_021a11f8              DAT_overlay_21__021a11f8
#define g_BossOctoDiablo_FxParam_021a11fc              DAT_overlay_21__021a11fc
#define g_BossOctoDiablo_FxParam_021a1200              DAT_overlay_21__021a1200
#define g_BossOctoDiablo_FxParam_021a1204              DAT_overlay_21__021a1204
#define g_BossOctoDiablo_StaticParam_021a1208          DAT_overlay_21__021a1208
#define g_BossOctoDiablo_StaticParam_021a120c          DAT_overlay_21__021a120c
#define g_BossOctoDiablo_StaticParam_021a1210          DAT_overlay_21__021a1210
#define g_BossOctoDiablo_StaticParam_021a1214          DAT_overlay_21__021a1214
#define g_BossOctoDiablo_StaticParam_021a1218          DAT_overlay_21__021a1218
#define g_BossOctoDiablo_FxParam_021a121c              DAT_overlay_21__021a121c
#define g_BossOctoDiablo_StaticParam_021a1220          DAT_overlay_21__021a1220
#define g_BossOctoDiablo_VecParam_021a1224             DAT_overlay_21__021a1224
#define g_BossOctoDiablo_VecParam_021a1230             DAT_overlay_21__021a1230
#define g_BossOctoDiablo_VecParam_021a123c             DAT_overlay_21__021a123c
#define g_BossOctoDiablo_StaticParam_021a1248          DAT_overlay_21__021a1248
#define g_BossOctoDiablo_StaticParam_021a124c          DAT_overlay_21__021a124c
#define g_BossOctoDiablo_StaticParam_021a1250          DAT_overlay_21__021a1250
#define g_BossOctoDiablo_StaticParam_021a1254          DAT_overlay_21__021a1254
#define g_BossOctoDiablo_StaticParam_021a1258          DAT_overlay_21__021a1258
#define g_BossOctoDiablo_StaticParam_021a125c          DAT_overlay_21__021a125c
#define g_BossOctoDiablo_NetPacketDispatchTable        DAT_overlay_21__021a1260
#define g_BossOctoDiablo_ActorVtable                   DAT_overlay_21__021a1280
#define g_BossOctoDiablo_FxTable_021a12d4              DAT_overlay_21__021a12d4
#define g_BossOctoDiablo_StaticParam_021a12d8          DAT_overlay_21__021a12d8
#define g_BossOctoDiablo_StaticParam_021a12dc          DAT_overlay_21__021a12dc
#define g_BossOctoDiablo_StaticParam_021a12e0          DAT_overlay_21__021a12e0
#define g_BossOctoDiablo_StaticParam_021a12e4          DAT_overlay_21__021a12e4
#define g_BossOctoDiablo_StaticParam_021a12e8          DAT_overlay_21__021a12e8
#define g_BossOctoDiablo_StaticParam_021a12ec          DAT_overlay_21__021a12ec
#define g_BossOctoDiablo_StaticParam_021a12f0          DAT_overlay_21__021a12f0
#define g_BossOctoDiablo_AiHostVtable                  DAT_overlay_21__021a12fc
#define g_BossOctoDiablo_FxParam_021a1318              DAT_overlay_21__021a1318
#define g_BossOctoDiablo_StaticParam_021a131c          DAT_overlay_21__021a131c
#define g_BossOctoDiablo_StaticParam_021a1320          DAT_overlay_21__021a1320
#define g_BossOctoDiablo_StaticParam_021a1324          DAT_overlay_21__021a1324
#define g_BossOctoDiablo_FxParam_021a1328              DAT_overlay_21__021a1328
#define g_BossOctoDiablo_StaticParam_021a132c          DAT_overlay_21__021a132c
#define g_BossOctoDiablo_StaticParam_021a1330          DAT_overlay_21__021a1330
#define g_BossOctoDiablo_TentacleVtable                DAT_overlay_21__021a133c
#define g_BossOctoDiablo_StaticParam_021a1344          DAT_overlay_21__021a1344
#define g_BossOctoDiablo_StaticParam_021a1348          DAT_overlay_21__021a1348
#define g_BossOctoDiablo_StaticParam_021a134c          DAT_overlay_21__021a134c
#define g_BossOctoDiablo_StaticParam_021a1350          DAT_overlay_21__021a1350
#define g_BossOctoDiablo_StaticParam_021a1354          DAT_overlay_21__021a1354
#define g_BossOctoDiablo_StaticParam_021a1358          DAT_overlay_21__021a1358
#define g_BossOctoDiablo_TentStateBaseVtable           DAT_overlay_21__021a1364
#define g_BossOctoDiablo_StaticParam_021a1378          DAT_overlay_21__021a1378
#define g_BossOctoDiablo_StaticParam_021a137c          DAT_overlay_21__021a137c
#define g_BossOctoDiablo_StaticParam_021a1380          DAT_overlay_21__021a1380
#define g_BossOctoDiablo_StaticParam_021a1384          DAT_overlay_21__021a1384
#define g_BossOctoDiablo_StaticParam_021a1388          DAT_overlay_21__021a1388
#define g_BossOctoDiablo_StaticParam_021a138c          DAT_overlay_21__021a138c
#define g_BossOctoDiablo_TentState00IdleVtable         DAT_overlay_21__021a1398
#define g_BossOctoDiablo_StaticParam_021a13ac          DAT_overlay_21__021a13ac
#define g_BossOctoDiablo_FxParam_021a13b0              DAT_overlay_21__021a13b0
#define g_BossOctoDiablo_StaticParam_021a13b4          DAT_overlay_21__021a13b4
#define g_BossOctoDiablo_StaticParam_021a13b8          DAT_overlay_21__021a13b8
#define g_BossOctoDiablo_StaticParam_021a13bc          DAT_overlay_21__021a13bc
#define g_BossOctoDiablo_StaticParam_021a13c0          DAT_overlay_21__021a13c0
#define g_BossOctoDiablo_TentState01EmergeVtable       DAT_overlay_21__021a13cc
#define g_BossOctoDiablo_StaticParam_021a13e0          DAT_overlay_21__021a13e0
#define g_BossOctoDiablo_StaticParam_021a13e4          DAT_overlay_21__021a13e4
#define g_BossOctoDiablo_StaticParam_021a13e8          DAT_overlay_21__021a13e8
#define g_BossOctoDiablo_StaticParam_021a13ec          DAT_overlay_21__021a13ec
#define g_BossOctoDiablo_StaticParam_021a13f0          DAT_overlay_21__021a13f0
#define g_BossOctoDiablo_StaticParam_021a13f4          DAT_overlay_21__021a13f4
#define g_BossOctoDiablo_StaticParam_021a13f8          DAT_overlay_21__021a13f8
#define g_BossOctoDiablo_StaticParam_021a13fc          DAT_overlay_21__021a13fc
#define g_BossOctoDiablo_TentState02TrackVtable        DAT_overlay_21__021a1408
#define g_BossOctoDiablo_FxParam_021a141c              DAT_overlay_21__021a141c
#define g_BossOctoDiablo_StaticParam_021a1420          DAT_overlay_21__021a1420
#define g_BossOctoDiablo_StaticParam_021a1424          DAT_overlay_21__021a1424
#define g_BossOctoDiablo_StaticParam_021a1428          DAT_overlay_21__021a1428
#define g_BossOctoDiablo_StaticParam_021a142c          DAT_overlay_21__021a142c
#define g_BossOctoDiablo_StaticParam_021a1430          DAT_overlay_21__021a1430
#define g_BossOctoDiablo_StaticParam_021a1434          DAT_overlay_21__021a1434
#define g_BossOctoDiablo_TentState03SlamVtable         DAT_overlay_21__021a1440
#define g_BossOctoDiablo_StaticParam_021a1454          DAT_overlay_21__021a1454
#define g_BossOctoDiablo_StaticParam_021a1458          DAT_overlay_21__021a1458
#define g_BossOctoDiablo_StaticParam_021a145c          DAT_overlay_21__021a145c
#define g_BossOctoDiablo_StaticParam_021a1460          DAT_overlay_21__021a1460
#define g_BossOctoDiablo_StaticParam_021a1464          DAT_overlay_21__021a1464
#define g_BossOctoDiablo_StaticParam_021a1468          DAT_overlay_21__021a1468
#define g_BossOctoDiablo_StaticParam_021a146c          DAT_overlay_21__021a146c
#define g_BossOctoDiablo_TentState04SweepVtable        DAT_overlay_21__021a1478
#define g_BossOctoDiablo_StaticParam_021a148c          DAT_overlay_21__021a148c
#define g_BossOctoDiablo_StaticParam_021a1490          DAT_overlay_21__021a1490
#define g_BossOctoDiablo_StaticParam_021a1494          DAT_overlay_21__021a1494
#define g_BossOctoDiablo_StaticParam_021a1498          DAT_overlay_21__021a1498
#define g_BossOctoDiablo_StaticParam_021a149c          DAT_overlay_21__021a149c
#define g_BossOctoDiablo_StaticParam_021a14a0          DAT_overlay_21__021a14a0
#define g_BossOctoDiablo_StaticParam_021a14a4          DAT_overlay_21__021a14a4
#define g_BossOctoDiablo_StaticParam_021a14a8          DAT_overlay_21__021a14a8
#define g_BossOctoDiablo_FxParam_021a14c8              DAT_overlay_21__021a14c8
#define g_BossOctoDiablo_StaticParam_021a14cc          DAT_overlay_21__021a14cc
#define g_BossOctoDiablo_StaticParam_021a14d0          DAT_overlay_21__021a14d0
#define g_BossOctoDiablo_StaticParam_021a14d4          DAT_overlay_21__021a14d4
#define g_BossOctoDiablo_StaticParam_021a14d8          DAT_overlay_21__021a14d8
#define g_BossOctoDiablo_StaticParam_021a14dc          DAT_overlay_21__021a14dc
#define g_BossOctoDiablo_StaticParam_021a14e0          DAT_overlay_21__021a14e0
#define g_BossOctoDiablo_StaticParam_021a1500          DAT_overlay_21__021a1500
#define g_BossOctoDiablo_StaticParam_021a1504          DAT_overlay_21__021a1504
#define g_BossOctoDiablo_StaticParam_021a1508          DAT_overlay_21__021a1508
#define g_BossOctoDiablo_StaticParam_021a150c          DAT_overlay_21__021a150c
#define g_BossOctoDiablo_FxTable_021a1510              DAT_overlay_21__021a1510
#define g_BossOctoDiablo_StaticParam_021a1514          DAT_overlay_21__021a1514
#define g_BossOctoDiablo_StaticParam_021a1518          DAT_overlay_21__021a1518
#define g_BossOctoDiablo_TentState07InkShotVtable      DAT_overlay_21__021a1524
#define g_BossOctoDiablo_FxTable_021a1538              DAT_overlay_21__021a1538
#define g_BossOctoDiablo_StaticParam_021a153c          DAT_overlay_21__021a153c
#define g_BossOctoDiablo_StaticParam_021a1540          DAT_overlay_21__021a1540
#define g_BossOctoDiablo_StaticParam_021a1544          DAT_overlay_21__021a1544
#define g_BossOctoDiablo_StaticParam_021a1548          DAT_overlay_21__021a1548
#define g_BossOctoDiablo_StaticParam_021a154c          DAT_overlay_21__021a154c
#define g_BossOctoDiablo_StaticParam_021a1550          DAT_overlay_21__021a1550
#define g_BossOctoDiablo_StaticParam_021a1570          DAT_overlay_21__021a1570
#define g_BossOctoDiablo_StaticParam_021a1574          DAT_overlay_21__021a1574
#define g_BossOctoDiablo_StaticParam_021a1578          DAT_overlay_21__021a1578
#define g_BossOctoDiablo_StaticParam_021a157c          DAT_overlay_21__021a157c
#define g_BossOctoDiablo_StaticParam_021a1580          DAT_overlay_21__021a1580
#define g_BossOctoDiablo_StaticParam_021a1584          DAT_overlay_21__021a1584
#define g_BossOctoDiablo_StaticParam_021a1588          DAT_overlay_21__021a1588
#define g_BossOctoDiablo_StaticParam_021a158c          DAT_overlay_21__021a158c
#define g_BossOctoDiablo_StaticParam_021a1590          DAT_overlay_21__021a1590
#define g_BossOctoDiablo_StaticParam_021a1594          DAT_overlay_21__021a1594
#define g_BossOctoDiablo_StaticParam_021a15b4          DAT_overlay_21__021a15b4
#define g_BossOctoDiablo_StaticParam_021a15b8          DAT_overlay_21__021a15b8
#define g_BossOctoDiablo_StaticParam_021a15bc          DAT_overlay_21__021a15bc
#define g_BossOctoDiablo_StaticParam_021a15c0          DAT_overlay_21__021a15c0
#define g_BossOctoDiablo_StaticParam_021a15c4          DAT_overlay_21__021a15c4
#define g_BossOctoDiablo_StaticParam_021a15c8          DAT_overlay_21__021a15c8
#define g_BossOctoDiablo_TentState10FlinchVtable       DAT_overlay_21__021a15d4
#define g_BossOctoDiablo_StaticParam_021a15e8          DAT_overlay_21__021a15e8
#define g_BossOctoDiablo_StaticParam_021a15ec          DAT_overlay_21__021a15ec
#define g_BossOctoDiablo_StaticParam_021a15f0          DAT_overlay_21__021a15f0
#define g_BossOctoDiablo_StaticParam_021a15f4          DAT_overlay_21__021a15f4
#define g_BossOctoDiablo_StaticParam_021a15f8          DAT_overlay_21__021a15f8
#define g_BossOctoDiablo_StaticParam_021a15fc          DAT_overlay_21__021a15fc
#define g_BossOctoDiablo_StaticParam_021a161c          DAT_overlay_21__021a161c
#define g_BossOctoDiablo_StaticParam_021a1620          DAT_overlay_21__021a1620
#define g_BossOctoDiablo_StaticParam_021a1624          DAT_overlay_21__021a1624
#define g_BossOctoDiablo_StaticParam_021a1628          DAT_overlay_21__021a1628
#define g_BossOctoDiablo_StaticParam_021a162c          DAT_overlay_21__021a162c
#define g_BossOctoDiablo_StaticParam_021a1630          DAT_overlay_21__021a1630
#define g_BossOctoDiablo_State00IntroVtable            DAT_overlay_21__021a163c
#define g_BossOctoDiablo_FxTable_021a1650              DAT_overlay_21__021a1650
#define g_BossOctoDiablo_StaticParam_021a1654          DAT_overlay_21__021a1654
#define g_BossOctoDiablo_StaticParam_021a1658          DAT_overlay_21__021a1658
#define g_BossOctoDiablo_StaticParam_021a165c          DAT_overlay_21__021a165c
#define g_BossOctoDiablo_StaticParam_021a1660          DAT_overlay_21__021a1660
#define g_BossOctoDiablo_StaticParam_021a1664          DAT_overlay_21__021a1664
#define g_BossOctoDiablo_State01PhaseEmergeVtable      DAT_overlay_21__021a1670
#define g_BossOctoDiablo_StaticParam_021a1684          DAT_overlay_21__021a1684
#define g_BossOctoDiablo_StaticParam_021a1688          DAT_overlay_21__021a1688
#define g_BossOctoDiablo_StaticParam_021a168c          DAT_overlay_21__021a168c
#define g_BossOctoDiablo_StaticParam_021a1690          DAT_overlay_21__021a1690
#define g_BossOctoDiablo_StaticParam_021a1694          DAT_overlay_21__021a1694
#define g_BossOctoDiablo_StaticParam_021a1698          DAT_overlay_21__021a1698
#define g_BossOctoDiablo_State02IdleVtable             DAT_overlay_21__021a16a4
#define g_BossOctoDiablo_StaticParam_021a16b8          DAT_overlay_21__021a16b8
#define g_BossOctoDiablo_StaticParam_021a16bc          DAT_overlay_21__021a16bc
#define g_BossOctoDiablo_StaticParam_021a16c0          DAT_overlay_21__021a16c0
#define g_BossOctoDiablo_StaticParam_021a16c4          DAT_overlay_21__021a16c4
#define g_BossOctoDiablo_StaticParam_021a16c8          DAT_overlay_21__021a16c8
#define g_BossOctoDiablo_StaticParam_021a16cc          DAT_overlay_21__021a16cc
#define g_BossOctoDiablo_State05SlamVtable             DAT_overlay_21__021a16d8
#define g_BossOctoDiablo_FxTable_021a16ec              DAT_overlay_21__021a16ec
#define g_BossOctoDiablo_FxParam_021a16f0              DAT_overlay_21__021a16f0
#define g_BossOctoDiablo_FxParam_021a16f4              DAT_overlay_21__021a16f4
#define g_BossOctoDiablo_StaticParam_021a16f8          DAT_overlay_21__021a16f8
#define g_BossOctoDiablo_FxParam_021a16fc              DAT_overlay_21__021a16fc
#define g_BossOctoDiablo_FxParam_021a1700              DAT_overlay_21__021a1700
#define g_BossOctoDiablo_FxParam_021a1704              DAT_overlay_21__021a1704
#define g_BossOctoDiablo_StaticParam_021a1708          DAT_overlay_21__021a1708
#define g_BossOctoDiablo_StaticParam_021a170c          DAT_overlay_21__021a170c
#define g_BossOctoDiablo_StaticParam_021a1710          DAT_overlay_21__021a1710
#define g_BossOctoDiablo_StaticParam_021a1714          DAT_overlay_21__021a1714
#define g_BossOctoDiablo_StaticParam_021a1718          DAT_overlay_21__021a1718
#define g_BossOctoDiablo_StaticParam_021a171c          DAT_overlay_21__021a171c
#define g_BossOctoDiablo_State06InkBarrageVtable       DAT_overlay_21__021a1728
#define g_BossOctoDiablo_StaticParam_021a173c          DAT_overlay_21__021a173c
#define g_BossOctoDiablo_StaticParam_021a1740          DAT_overlay_21__021a1740
#define g_BossOctoDiablo_StaticParam_021a1744          DAT_overlay_21__021a1744
#define g_BossOctoDiablo_StaticParam_021a1748          DAT_overlay_21__021a1748
#define g_BossOctoDiablo_StaticParam_021a174c          DAT_overlay_21__021a174c
#define g_BossOctoDiablo_StaticParam_021a1750          DAT_overlay_21__021a1750
#define g_BossOctoDiablo_State12ChargeSweepVtable      DAT_overlay_21__021a175c
#define g_BossOctoDiablo_StaticParam_021a1770          DAT_overlay_21__021a1770
#define g_BossOctoDiablo_StaticParam_021a1774          DAT_overlay_21__021a1774
#define g_BossOctoDiablo_StaticParam_021a1778          DAT_overlay_21__021a1778
#define g_BossOctoDiablo_StaticParam_021a177c          DAT_overlay_21__021a177c
#define g_BossOctoDiablo_StaticParam_021a1780          DAT_overlay_21__021a1780
#define g_BossOctoDiablo_StaticParam_021a1784          DAT_overlay_21__021a1784
#define g_BossOctoDiablo_State13TentacleCmdVtable      DAT_overlay_21__021a1790
#define g_BossOctoDiablo_StaticParam_021a17a4          DAT_overlay_21__021a17a4
#define g_BossOctoDiablo_StaticParam_021a17a8          DAT_overlay_21__021a17a8
#define g_BossOctoDiablo_StaticParam_021a17ac          DAT_overlay_21__021a17ac
#define g_BossOctoDiablo_StaticParam_021a17b0          DAT_overlay_21__021a17b0
#define g_BossOctoDiablo_StaticParam_021a17b4          DAT_overlay_21__021a17b4
#define g_BossOctoDiablo_StaticParam_021a17b8          DAT_overlay_21__021a17b8
#define g_BossOctoDiablo_StaticParam_021a17bc          DAT_overlay_21__021a17bc
#define g_BossOctoDiablo_State14SlideAttackVtable      DAT_overlay_21__021a17c8
#define g_BossOctoDiablo_FxTable_021a17dc              DAT_overlay_21__021a17dc
#define g_BossOctoDiablo_StaticParam_021a17e0          DAT_overlay_21__021a17e0
#define g_BossOctoDiablo_StaticParam_021a17e4          DAT_overlay_21__021a17e4
#define g_BossOctoDiablo_StaticParam_021a17e8          DAT_overlay_21__021a17e8
#define g_BossOctoDiablo_StaticParam_021a17ec          DAT_overlay_21__021a17ec
#define g_BossOctoDiablo_StaticParam_021a17f0          DAT_overlay_21__021a17f0
#define g_BossOctoDiablo_StaticParam_021a17f4          DAT_overlay_21__021a17f4
#define g_BossOctoDiablo_StaticParam_021a17f8          DAT_overlay_21__021a17f8
#define g_BossOctoDiablo_State16VortexSpinVtable       DAT_overlay_21__021a1804
#define g_BossOctoDiablo_StaticParam_021a1818          DAT_overlay_21__021a1818
#define g_BossOctoDiablo_StaticParam_021a181c          DAT_overlay_21__021a181c
#define g_BossOctoDiablo_StaticParam_021a1820          DAT_overlay_21__021a1820
#define g_BossOctoDiablo_StaticParam_021a1824          DAT_overlay_21__021a1824
#define g_BossOctoDiablo_StaticParam_021a1828          DAT_overlay_21__021a1828
#define g_BossOctoDiablo_StaticParam_021a182c          DAT_overlay_21__021a182c
#define g_BossOctoDiablo_State17InkBurstVtable         DAT_overlay_21__021a1838
#define g_BossOctoDiablo_StaticParam_021a184c          DAT_overlay_21__021a184c
#define g_BossOctoDiablo_StaticParam_021a1850          DAT_overlay_21__021a1850
#define g_BossOctoDiablo_StaticParam_021a1854          DAT_overlay_21__021a1854
#define g_BossOctoDiablo_StaticParam_021a1858          DAT_overlay_21__021a1858
#define g_BossOctoDiablo_StaticParam_021a185c          DAT_overlay_21__021a185c
#define g_BossOctoDiablo_StaticParam_021a1860          DAT_overlay_21__021a1860
#define g_BossOctoDiablo_State18RoarTauntVtable        DAT_overlay_21__021a186c
#define g_BossOctoDiablo_FxTable_021a1880              DAT_overlay_21__021a1880
#define g_BossOctoDiablo_StaticParam_021a1884          DAT_overlay_21__021a1884
#define g_BossOctoDiablo_StaticParam_021a1888          DAT_overlay_21__021a1888
#define g_BossOctoDiablo_StaticParam_021a188c          DAT_overlay_21__021a188c
#define g_BossOctoDiablo_StaticParam_021a1890          DAT_overlay_21__021a1890
#define g_BossOctoDiablo_StaticParam_021a1894          DAT_overlay_21__021a1894
#define g_BossOctoDiablo_StaticParam_021a1898          DAT_overlay_21__021a1898
#define g_BossOctoDiablo_StaticParam_021a189c          DAT_overlay_21__021a189c
#define g_BossOctoDiablo_State15PhaseTransformVtable   DAT_overlay_21__021a18a8
#define g_BossOctoDiablo_StaticParam_021a18bc          DAT_overlay_21__021a18bc
#define g_BossOctoDiablo_StaticParam_021a18c0          DAT_overlay_21__021a18c0
#define g_BossOctoDiablo_StaticParam_021a18c4          DAT_overlay_21__021a18c4
#define g_BossOctoDiablo_StaticParam_021a18c8          DAT_overlay_21__021a18c8
#define g_BossOctoDiablo_StaticParam_021a18cc          DAT_overlay_21__021a18cc
#define g_BossOctoDiablo_StaticParam_021a18d0          DAT_overlay_21__021a18d0
#define g_BossOctoDiablo_State03WaitVtable             DAT_overlay_21__021a18dc
#define g_BossOctoDiablo_StaticParam_021a18f0          DAT_overlay_21__021a18f0
#define g_BossOctoDiablo_StaticParam_021a18f4          DAT_overlay_21__021a18f4
#define g_BossOctoDiablo_StaticParam_021a18f8          DAT_overlay_21__021a18f8
#define g_BossOctoDiablo_StaticParam_021a18fc          DAT_overlay_21__021a18fc
#define g_BossOctoDiablo_StaticParam_021a1900          DAT_overlay_21__021a1900
#define g_BossOctoDiablo_StaticParam_021a1904          DAT_overlay_21__021a1904
#define g_BossOctoDiablo_State04TurnVtable             DAT_overlay_21__021a1910
#define g_BossOctoDiablo_FxTable_021a1924              DAT_overlay_21__021a1924
#define g_BossOctoDiablo_FxParam_021a1928              DAT_overlay_21__021a1928
#define g_BossOctoDiablo_StaticParam_021a192c          DAT_overlay_21__021a192c
#define g_BossOctoDiablo_StaticParam_021a1930          DAT_overlay_21__021a1930
#define g_BossOctoDiablo_StaticParam_021a1934          DAT_overlay_21__021a1934
#define g_BossOctoDiablo_StaticParam_021a1938          DAT_overlay_21__021a1938
#define g_BossOctoDiablo_StaticParam_021a193c          DAT_overlay_21__021a193c
#define g_BossOctoDiablo_StaticParam_021a1940          DAT_overlay_21__021a1940
#define g_BossOctoDiablo_StaticParam_021a1944          DAT_overlay_21__021a1944
#define g_BossOctoDiablo_StaticParam_021a1948          DAT_overlay_21__021a1948
#define g_BossOctoDiablo_State07DiveGrabVtable         DAT_overlay_21__021a1954
#define g_BossOctoDiablo_StaticParam_021a1968          DAT_overlay_21__021a1968
#define g_BossOctoDiablo_StaticParam_021a196c          DAT_overlay_21__021a196c
#define g_BossOctoDiablo_StaticParam_021a1970          DAT_overlay_21__021a1970
#define g_BossOctoDiablo_StaticParam_021a1974          DAT_overlay_21__021a1974
#define g_BossOctoDiablo_StaticParam_021a1978          DAT_overlay_21__021a1978
#define g_BossOctoDiablo_StaticParam_021a197c          DAT_overlay_21__021a197c
#define g_BossOctoDiablo_State08GrabRecoverVtable      DAT_overlay_21__021a1988
#define g_BossOctoDiablo_FxTable_021a199c              DAT_overlay_21__021a199c
#define g_BossOctoDiablo_StaticParam_021a19a0          DAT_overlay_21__021a19a0
#define g_BossOctoDiablo_FxParam_021a19a4              DAT_overlay_21__021a19a4
#define g_BossOctoDiablo_StaticParam_021a19a8          DAT_overlay_21__021a19a8
#define g_BossOctoDiablo_StaticParam_021a19ac          DAT_overlay_21__021a19ac
#define g_BossOctoDiablo_StaticParam_021a19b0          DAT_overlay_21__021a19b0
#define g_BossOctoDiablo_StaticParam_021a19b4          DAT_overlay_21__021a19b4
#define g_BossOctoDiablo_StaticParam_021a19b8          DAT_overlay_21__021a19b8
#define g_BossOctoDiablo_StaticParam_021a19bc          DAT_overlay_21__021a19bc
#define g_BossOctoDiablo_StaticParam_021a19c0          DAT_overlay_21__021a19c0
#define g_BossOctoDiablo_State09GrabHoldVtable         DAT_overlay_21__021a19cc
#define g_BossOctoDiablo_StaticParam_021a19e0          DAT_overlay_21__021a19e0
#define g_BossOctoDiablo_StaticParam_021a19e4          DAT_overlay_21__021a19e4
#define g_BossOctoDiablo_StaticParam_021a19e8          DAT_overlay_21__021a19e8
#define g_BossOctoDiablo_StaticParam_021a19ec          DAT_overlay_21__021a19ec
#define g_BossOctoDiablo_StaticParam_021a19f0          DAT_overlay_21__021a19f0
#define g_BossOctoDiablo_StaticParam_021a19f4          DAT_overlay_21__021a19f4
#define g_BossOctoDiablo_StaticParam_021a19f8          DAT_overlay_21__021a19f8
#define g_BossOctoDiablo_State10GrabThrowAVtable       DAT_overlay_21__021a1a04
#define g_BossOctoDiablo_FxParam_021a1a18              DAT_overlay_21__021a1a18
#define g_BossOctoDiablo_StaticParam_021a1a1c          DAT_overlay_21__021a1a1c
#define g_BossOctoDiablo_StaticParam_021a1a20          DAT_overlay_21__021a1a20
#define g_BossOctoDiablo_StaticParam_021a1a24          DAT_overlay_21__021a1a24
#define g_BossOctoDiablo_StaticParam_021a1a28          DAT_overlay_21__021a1a28
#define g_BossOctoDiablo_StaticParam_021a1a2c          DAT_overlay_21__021a1a2c
#define g_BossOctoDiablo_StaticParam_021a1a30          DAT_overlay_21__021a1a30
#define g_BossOctoDiablo_State11GrabThrowBVtable       DAT_overlay_21__021a1a3c
#define g_BossOctoDiablo_StaticParam_021a1a50          DAT_overlay_21__021a1a50
#define g_BossOctoDiablo_StaticParam_021a1a54          DAT_overlay_21__021a1a54
#define g_BossOctoDiablo_StaticParam_021a1a58          DAT_overlay_21__021a1a58
#define g_BossOctoDiablo_StaticParam_021a1a5c          DAT_overlay_21__021a1a5c
#define g_BossOctoDiablo_StaticParam_021a1a60          DAT_overlay_21__021a1a60
#define g_BossOctoDiablo_StaticParam_021a1a64          DAT_overlay_21__021a1a64
#define g_BossOctoDiablo_StaticParam_021a1a68          DAT_overlay_21__021a1a68
#define g_BossOctoDiablo_StaticParam_021a1a6c          DAT_overlay_21__021a1a6c
#define g_BossOctoDiablo_State19DefeatVtable           DAT_overlay_21__021a1a80

/* ---- ARM9 global declarations ---- */
extern unsigned char g_BossOctoDiablo_QueryActorPosThumbSym[];
#ifdef OV_BYTES_020ED09C
extern unsigned char g_BossOctoDiablo_InvalidHandleId[];
#else
extern int g_BossOctoDiablo_InvalidHandleId;
#endif
#ifdef OV_BYTES_020ED0A0
extern unsigned char g_BossOctoDiablo_DefaultHandleToken[];
#else
extern int g_BossOctoDiablo_DefaultHandleToken;
#endif
extern const short g_BossOctoDiablo_SinCosTable[];
#ifdef OV_USHORT_020EDD7C
extern unsigned short g_BossOctoDiablo_FxSinCosAlt[];
#else
extern short g_BossOctoDiablo_FxSinCosAlt[];
#endif
extern unsigned char g_BossOctoDiablo_StageContext[];
extern BossOctoVec3 g_BossOctoDiablo_ZeroVec;
#if !defined(OV_CUSTOM_FX_ZERO) && !defined(OV_CUSTOM_FX_ZERO_VOL)
extern int g_BossOctoDiablo_FxZero;
#endif
extern char *g_BossOctoDiablo_CameraMgr;
extern void *g_BossOctoDiablo_FieldActorMgr;
extern char *g_BossOctoDiablo_FieldPropMgr;
extern void *g_BossOctoDiablo_EffectPool;
extern char g_BossOctoDiablo_GameConfig[];
extern void *g_BossOctoDiablo_PartyMgr;
extern int g_BossOctoDiablo_DiveGrabParamScalar;
extern char g_BossOctoDiablo_ZeroVecRaw[];

/* ---- ov021 UNK global declarations ---- */
extern int g_BossOctoDiablo_InkSpeedTableSym[];
extern int g_BossOctoDiablo_InkBarrageScaleSym;

/* ---- ov021 global data declarations ---- */
extern unsigned char g_BossOctoDiablo_SendCmdPacketBSym[];
extern unsigned char g_BossOctoDiablo_SendStateValSym[];
extern unsigned char g_BossOctoDiablo_StaticParam_0219fff4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a000c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a0024[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a0044[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a0054[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a0058[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a0064[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a0070[];
extern int g_BossOctoDiablo_FxTable_021a007c[];
extern int g_BossOctoDiablo_FxTable_021a0084[];
extern int g_BossOctoDiablo_FxTable_021a008c[];
extern int g_BossOctoDiablo_FxTable_021a0094[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a00a0[];
extern int g_BossOctoDiablo_FxTable_021a11c0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11c4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11c8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11cc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11d0[];
extern int g_BossOctoDiablo_FxParam_021a11d4;
extern int g_BossOctoDiablo_FxParam_021a11d8;
extern int g_BossOctoDiablo_FxParam_021a11dc;
extern unsigned char g_BossOctoDiablo_StaticParam_021a11e0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11e4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11e8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11ec[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11f0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a11f4[];
extern int g_BossOctoDiablo_FxParam_021a11f8;
extern int g_BossOctoDiablo_FxParam_021a11fc;
extern int g_BossOctoDiablo_FxParam_021a1200;
extern int g_BossOctoDiablo_FxParam_021a1204;
extern unsigned char g_BossOctoDiablo_StaticParam_021a1208[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a120c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1210[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1214[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1218[];
extern int g_BossOctoDiablo_FxParam_021a121c;
extern unsigned char g_BossOctoDiablo_StaticParam_021a1220[];
extern BossOctoVec3 g_BossOctoDiablo_VecParam_021a1224;
extern BossOctoVec3 g_BossOctoDiablo_VecParam_021a1230;
extern BossOctoVec3 g_BossOctoDiablo_VecParam_021a123c;
extern unsigned char g_BossOctoDiablo_StaticParam_021a1248[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a124c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1250[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1254[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1258[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a125c[];
extern unsigned char g_BossOctoDiablo_ActorVtable[];
extern int g_BossOctoDiablo_FxTable_021a12d4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12d8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12dc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12e0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12e4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12e8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12ec[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a12f0[];
extern unsigned char g_BossOctoDiablo_AiHostVtable[];
extern unsigned int g_BossOctoDiablo_FxParam_021a1318;
extern unsigned char g_BossOctoDiablo_StaticParam_021a131c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1320[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1324[];
extern int g_BossOctoDiablo_FxParam_021a1328;
extern unsigned char g_BossOctoDiablo_StaticParam_021a132c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1330[];
extern unsigned char g_BossOctoDiablo_TentacleVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1344[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1348[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a134c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1350[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1354[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1358[];
extern unsigned char g_BossOctoDiablo_TentStateBaseVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1378[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a137c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1380[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1384[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1388[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a138c[];
extern unsigned char g_BossOctoDiablo_TentState00IdleVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13ac[];
extern int g_BossOctoDiablo_FxParam_021a13b0;
extern unsigned char g_BossOctoDiablo_StaticParam_021a13b4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13b8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13bc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13c0[];
extern unsigned char g_BossOctoDiablo_TentState01EmergeVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13e0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13e4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13e8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13ec[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13f0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13f4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13f8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a13fc[];
extern unsigned char g_BossOctoDiablo_TentState02TrackVtable[];
extern int g_BossOctoDiablo_FxParam_021a141c;
extern unsigned char g_BossOctoDiablo_StaticParam_021a1420[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1424[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1428[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a142c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1430[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1434[];
extern unsigned char g_BossOctoDiablo_TentState03SlamVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1454[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1458[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a145c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1460[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1464[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1468[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a146c[];
extern unsigned char g_BossOctoDiablo_TentState04SweepVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a148c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1490[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1494[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1498[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a149c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14a0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14a4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14a8[];
extern int g_BossOctoDiablo_FxParam_021a14c8;
extern unsigned char g_BossOctoDiablo_StaticParam_021a14cc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14d0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14d4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14d8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14dc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a14e0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1500[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1504[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1508[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a150c[];
extern int g_BossOctoDiablo_FxTable_021a1510[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1514[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1518[];
extern unsigned char g_BossOctoDiablo_TentState07InkShotVtable[];
extern int g_BossOctoDiablo_FxTable_021a1538[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a153c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1540[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1544[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1548[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a154c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1550[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1570[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1574[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1578[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a157c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1580[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1584[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1588[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a158c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1590[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1594[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15b4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15b8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15bc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15c0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15c4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15c8[];
extern unsigned char g_BossOctoDiablo_TentState10FlinchVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15e8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15ec[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15f0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15f4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15f8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a15fc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a161c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1620[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1624[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1628[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a162c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1630[];
extern unsigned char g_BossOctoDiablo_State00IntroVtable[];
extern int g_BossOctoDiablo_FxTable_021a1650[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1654[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1658[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a165c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1660[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1664[];
extern unsigned char g_BossOctoDiablo_State01PhaseEmergeVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1684[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1688[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a168c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1690[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1694[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1698[];
extern unsigned char g_BossOctoDiablo_State02IdleVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a16b8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a16bc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a16c0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a16c4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a16c8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a16cc[];
extern unsigned char g_BossOctoDiablo_State05SlamVtable[];
extern int g_BossOctoDiablo_FxTable_021a16ec[];
extern int g_BossOctoDiablo_FxParam_021a16f0;
extern int g_BossOctoDiablo_FxParam_021a16f4;
extern unsigned char g_BossOctoDiablo_StaticParam_021a16f8[];
extern int g_BossOctoDiablo_FxParam_021a16fc;
extern int g_BossOctoDiablo_FxParam_021a1700;
extern int g_BossOctoDiablo_FxParam_021a1704;
extern unsigned char g_BossOctoDiablo_StaticParam_021a1708[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a170c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1710[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1714[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1718[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a171c[];
extern unsigned char g_BossOctoDiablo_State06InkBarrageVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a173c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1740[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1744[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1748[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a174c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1750[];
extern unsigned char g_BossOctoDiablo_State12ChargeSweepVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1770[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1774[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1778[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a177c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1780[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1784[];
extern unsigned char g_BossOctoDiablo_State13TentacleCmdVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17a4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17a8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17ac[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17b0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17b4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17b8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17bc[];
extern unsigned char g_BossOctoDiablo_State14SlideAttackVtable[];
#ifndef OV_CUSTOM_021A17DC
extern int g_BossOctoDiablo_FxTable_021a17dc[];
#endif
extern unsigned char g_BossOctoDiablo_StaticParam_021a17e0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17e4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17e8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17ec[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17f0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17f4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a17f8[];
extern unsigned char g_BossOctoDiablo_State16VortexSpinVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1818[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a181c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1820[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1824[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1828[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a182c[];
extern unsigned char g_BossOctoDiablo_State17InkBurstVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a184c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1850[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1854[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1858[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a185c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1860[];
extern unsigned char g_BossOctoDiablo_State18RoarTauntVtable[];
extern int g_BossOctoDiablo_FxTable_021a1880[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1884[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1888[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a188c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1890[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1894[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1898[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a189c[];
extern unsigned char g_BossOctoDiablo_State15PhaseTransformVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18bc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18c0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18c4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18c8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18cc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18d0[];
extern unsigned char g_BossOctoDiablo_State03WaitVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18f0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18f4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18f8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a18fc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1900[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1904[];
extern unsigned char g_BossOctoDiablo_State04TurnVtable[];
extern int g_BossOctoDiablo_FxTable_021a1924[];
extern int g_BossOctoDiablo_FxParam_021a1928;
extern unsigned char g_BossOctoDiablo_StaticParam_021a192c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1930[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1934[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1938[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a193c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1940[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1944[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1948[];
extern unsigned char g_BossOctoDiablo_State07DiveGrabVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1968[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a196c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1970[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1974[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1978[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a197c[];
extern unsigned char g_BossOctoDiablo_State08GrabRecoverVtable[];
extern unsigned char g_BossOctoDiablo_FxTable_021a199c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19a0[];
extern int g_BossOctoDiablo_FxParam_021a19a4;
extern unsigned char g_BossOctoDiablo_StaticParam_021a19a8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19ac[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19b0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19b4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19b8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19bc[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19c0[];
extern unsigned char g_BossOctoDiablo_State09GrabHoldVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19e0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19e4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19e8[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19ec[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19f0[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19f4[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a19f8[];
extern unsigned char g_BossOctoDiablo_State10GrabThrowAVtable[];
extern int g_BossOctoDiablo_FxParam_021a1a18;
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a1c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a20[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a24[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a28[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a2c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a30[];
extern unsigned char g_BossOctoDiablo_State11GrabThrowBVtable[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a50[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a54[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a58[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a5c[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a60[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a64[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a68[];
extern unsigned char g_BossOctoDiablo_StaticParam_021a1a6c[];
extern unsigned char g_BossOctoDiablo_State19DefeatVtable[];

/* ---- ARM9 function prototypes ---- */
#pragma thumb off
extern void FbMem_ZeroBytes(void *, unsigned int);
extern void FbMtx33_MultVec(const void *, const void *, void *);
extern void NITRO_V4_MtxMultVec43(const void *, const void *, void *);
extern int Arm_VecDotV5(const void *, const void *);
extern int VecFx32_LengthV5(const void *);
#pragma thumb on
#ifdef OV_ARM_02001540
#pragma thumb off
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
#pragma thumb on
#else
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
#endif
#ifdef OV_ARM_0205C8CC
#pragma thumb off
extern void StageVec3_NormalizeHw(const void *, void *);
#pragma thumb on
#else
extern void StageVec3_NormalizeHw(const void *, void *);
#endif
#ifdef OV_ARM_0205C9E4
#pragma thumb off
extern unsigned short AT1_FX_Atan2Idx(int, int);
#pragma thumb on
#else
extern unsigned short AT1_FX_Atan2Idx(int, int);
#endif
extern void crt_delete_array(void *, int, int, void (*)(void *));
extern void vec3_copy(void *, const void *);
extern void *FieldActorMgr_FindSlot(void *, int);
extern void vec3_set(void *, int, int, int);
extern void StageActor_BaseDtorV5(void *);
extern void StageActorTable_BindSlotAnim(void *, int, int, int, int);
#ifdef OV_INT_020358E8
extern void StageActor_SetModelSlot(void *, int, int, int);
#else
extern void StageActor_SetModelSlot(void *, int, int, void *);
#endif
extern void StageActor_ResetModelAnim(void *, int, int);
extern void G10_Vec3Sub(void *, const void *, const void *);
extern void G8Vec3_NormalizeInPlace(void *);
extern void G8EnemyActor_SetPos(void *, const void *);
extern void G10_Vec3Add(void *, const void *, const void *);
#ifndef OV_CUSTOM_02036848
extern void G10_Vec3AddInPlace(void *, const void *);
#endif
extern void *G9Actor_GetModelSlot(void *, int);
extern void StageActor_LockFxBit(void *, int);
extern unsigned short StageActor_RandRange(void *, unsigned short);
extern void StageActor_ClearStateFlagBit3(void *);
extern int StageQuest_GetDifficulty(void *);
extern void StageStateHost_CtorA(void *);
extern void StageStateHost_DtorB(void *);
extern void StageStateMachine_QueueNext(void *, void *);
extern void StageStateMachine_QueueDefault(void *);
extern void PlayerActor_TeleportVec(void *, const void *);
extern void *ActorReg_GetPlayer(void *);
extern int BattlePartyActor_IsDead(void *);
extern int Actor_IsIncapacitated(void *);
extern int PlayerActor_IsActive(void *);
extern void PlayerActor_TeleportAndSync(void *, const void *);
extern void StageEvent_StartTrack(void *, int, int, int, int);
extern int StageEventCtrl_GetTrackId(void *, int);
extern int StageEvent_IsTrackEmpty(void *, int);
extern int G10_ModelGetJointTransform(void *, int, void *, void *);
extern void Upper4_StaticFxParam_Init(void *, int);
extern void PlayerEvent_Send(int, int, int, int, int);
extern void ModelPartList_SetPartVisible(void *, int, int);
extern void ModelPartList_SetPartTransform(void *, int, void *, int, int, int);
extern void ModelPartList_SetPartOffset(void *, int, const void *);
extern void G9EnemyPart_SetHitFlag(void *, int, int);
extern int *G9Actor_GetFootColEntry(void *, int);
extern void ColliderList_SetSlotParams(void *, int, int, int);
extern void ColliderList_SetSlotOverride(void *, int, int, int, int);
extern void AuraFx_Destroy(void *);
extern void EffectNode_RefreshTransform(void *);
extern void EnemyPoolMgr_LockPartyActors(void *);
extern int EffectPool_AllocSlot(void *, int, int, int);
extern void ColliderPool_ReleaseSlot(void *, int);
extern void ColliderPool_SetSlotPos(void *, int, const void *);
#ifdef OV_UINT_0207278C
extern void ColliderPool_SetSlotYaw(void *, int, unsigned int);
#else
extern void ColliderPool_SetSlotYaw(void *, int, unsigned short);
#endif
extern void ColliderPool_SetSlotModeZero(void *, int, int);
extern int ColliderPool_GetSlotState(void *, int);
extern int FieldPropMgr_SpawnActor(void *, int, int, int);
extern void *HandleTable_ResolveObject(void *, int);
extern int HandleTable_IsHandleExpired(void *, int);
extern void FieldHandleTable_ReleaseEntry(void *, int);
extern int HandleTable_IsEmpty(void *);
extern void PartyActor_NotifyLeave(int, int);
extern int G8NetMode_CanRecruitNpc(void *);
extern int GameConfig_IsLocalPlayerContext(void *);
extern int G10_LocalPlayerGetId(void);
extern int PartyMgr_GetSlotByPlayerId(int);
extern int TargetQuery_TestRangeCone(void *);
extern int G10_ActorGetWorldPos(int, void *);
extern int ActorQuery_GetWorldPos(int, void *);
extern int PartyMgr_FindNearestMember(void *);
extern int PartyMgr_FindFarthestMember(const void *);
extern void *SubHud_GetGlobalContext(void);
extern void SubHud_CalcSpatialAudio(short *, void *, const void *, int);
#ifndef OV_CUSTOM_02091CC0
extern void CurveVec3_ScaleFx32(void *, const void *, const int *);
#endif
extern void CurveSpline_ScaleVec3InPlace(void *, const int *);
extern void G8Actor_BeginWarp(void *);
extern void PlayerNetSync_SendGuardEnter(void *);
extern void PlayerNetSync_SendGuardExit(void *);
extern void PreviewModelMgr_SetYaw(void *, unsigned short);
extern void *G8Vec3_ScaleByFx(void *, const int *);
extern void Vec3U32_SubAssign(void *, const void *);
extern void *psz_new(unsigned int);
extern void psz_delete(void *);
extern void Math_RotateVecY(void *, unsigned short);
extern void Fx32_MulToDst(void *, const void *, const void *);
extern void Fx32_AbsToDst(int *, const int *);
extern unsigned int NetSession_SendPacket(void *);
extern void *ColliderMgr_GetInstance(void);
extern void Col2D_SetSlotGroup(void *, int, int);
extern void *ColTable_GetShapeGeom(void *, int, int);
extern void ColTable_SetShapeGeom(void *, int, int, void *);
extern void *ColTable_GetSlotTag(void *, int);
extern int Col2DMgr_RegisterObject(void *, void *, int, void *, void *);
extern void ColliderMgr_ReleaseHandle(void *, int);
extern void ColCircle_Init(void *, const int *, int);
extern void Col2DObb_InitFromAngle(void *, void *, int, int, unsigned short);
extern void ColShape_ComputeAabb(void *, void *);
extern void Col2D_OnNullNotify(void *, int);
extern void Col2DQueryWork_Reset(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);
extern void AudioMgr_PlayStreamSlot(int, int, int, int, int);

/* ---- ov021 internal function prototypes (OV_SELF guarded) ---- */
#ifndef OV_SELF_02198284
extern void BossOctoDiablo_InkTrailReset(void *);
#endif
#ifndef OV_SELF_021983F4
extern void BossOctoDiablo_SpawnInkTrails(void *, int);
#endif
#ifndef OV_SELF_02198A7C
extern void BossOctoDiablo_UpdateAllTentacles(void *);
#endif
#ifndef OV_SELF_02198A9C
extern void BossOctoDiablo_UpdateInkTrails(void *);
#endif
#ifndef OV_SELF_0219909C
extern void BossOctoDiablo_ReleasePropHandles(void *);
#endif
#ifndef OV_SELF_021990DC
extern void BossOctoDiablo_SetCoreHitFlags(void *, int);
#endif
#ifndef OV_SELF_02199100
extern void BossOctoDiablo_BroadcastTentacleCmd(void *, int);
#endif
#ifndef OV_SELF_0219911C
extern int BossOctoDiablo_AreTentaclesReadyExcept(void *, int);
#endif
#ifndef OV_SELF_02199158
extern int BossOctoDiablo_AreTentaclesReady(void *);
#endif
#ifndef OV_SELF_02199194
extern int BossOctoDiablo_CountActiveTentacles(void *);
#endif
#ifndef OV_SELF_021991C8
#ifndef OV_CUSTOM_021991C8
extern void BossOctoDiablo_UpdateJointCollider(void *, int, int, int, int, int, int);
#endif
#endif
#ifndef OV_SELF_021992A8
extern void BossOctoDiablo_SpawnScaledProp(void *, int, int);
#endif
#ifndef OV_SELF_02199360
extern int BossOctoDiablo_TurnTowardTarget(void *, const void *, unsigned int, int);
#endif
#ifndef OV_SELF_021993EC
extern int BossOctoDiablo_ReturnYawToZero(void *, unsigned int);
#endif
#ifndef OV_SELF_02199688
extern void BossOctoDiablo_SendCommandPacketA(const void *, const void *);
#endif
#ifndef OV_SELF_021996EC
extern void BossOctoDiablo_InitPacketHeader(void *);
#endif
#ifndef OV_SELF_021996FC
extern void *BossOctoDiablo_PackSyncHeader(void *, int, int);
#endif
#ifndef OV_SELF_02199714
extern void BossOctoDiablo_SendCommandPacketB(const void *, const void *);
#endif
#ifndef OV_SELF_02199778
extern void BossOctoDiablo_SendStateValuePacket(const void *, int);
#endif
#ifndef OV_SELF_021997A8
extern void *BossOctoDiablo_AiCtor(void *);
#endif
#ifndef OV_SELF_02199A50
extern void *BossOctoDiablo_State00IntroCtor(void *);
#endif
#ifndef OV_SELF_02199A64
extern void *BossOctoDiablo_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02199A74
extern void *BossOctoDiablo_State01PhaseEmergeCtor(void *);
#endif
#ifndef OV_SELF_02199A88
extern void *BossOctoDiablo_State02IdleCtor(void *);
#endif
#ifndef OV_SELF_02199A9C
extern void *BossOctoDiablo_State03WaitCtor(void *);
#endif
#ifndef OV_SELF_02199AB0
extern void *BossOctoDiablo_State04TurnCtor(void *);
#endif
#ifndef OV_SELF_02199AC4
extern void *BossOctoDiablo_State05SlamCtor(void *);
#endif
#ifndef OV_SELF_02199AD8
extern void *BossOctoDiablo_State06InkBarrageCtor(void *);
#endif
#ifndef OV_SELF_02199AEC
extern void *BossOctoDiablo_State07DiveGrabCtor(void *);
#endif
#ifndef OV_SELF_02199B00
extern void *BossOctoDiablo_State08GrabRecoverCtor(void *);
#endif
#ifndef OV_SELF_02199B14
extern void *BossOctoDiablo_State09GrabHoldCtor(void *);
#endif
#ifndef OV_SELF_02199B28
extern void *BossOctoDiablo_State10GrabThrowACtor(void *);
#endif
#ifndef OV_SELF_02199B3C
extern void *BossOctoDiablo_State11GrabThrowBCtor(void *);
#endif
#ifndef OV_SELF_02199B50
extern void *BossOctoDiablo_State12ChargeSweepCtor(void *);
#endif
#ifndef OV_SELF_02199B64
extern void *BossOctoDiablo_State13TentacleCmdCtor(void *);
#endif
#ifndef OV_SELF_02199B78
extern void *BossOctoDiablo_State14SlideAttackCtor(void *);
#endif
#ifndef OV_SELF_02199B8C
extern void *BossOctoDiablo_State15PhaseTransformCtor(void *);
#endif
#ifndef OV_SELF_02199BA0
extern void *BossOctoDiablo_State16VortexSpinCtor(void *);
#endif
#ifndef OV_SELF_02199BB4
extern void *BossOctoDiablo_State17InkBurstCtor(void *);
#endif
#ifndef OV_SELF_02199BC8
extern void *BossOctoDiablo_State18RoarTauntCtor(void *);
#endif
#ifndef OV_SELF_02199BDC
extern void *BossOctoDiablo_State19DefeatCtor(void *);
#endif
#ifndef OV_SELF_02199EF4
extern void BossOctoDiablo_AiDispatchPayload(void *, const void *);
#endif
#ifndef OV_SELF_02199F00
extern void BossOctoDiablo_AiDispatchValue(void *, unsigned int);
#endif
#ifndef OV_SELF_02199F24
extern void *BossOctoDiablo_CopyAiCommand(void *, const void *);
#endif
#ifndef OV_SELF_0219A458
extern void BossOctoDiablo_AiSelectAction(void *);
#endif
#ifndef OV_SELF_0219A798
extern int BossOctoDiablo_AiAllPlayersReady(void *);
#endif
#ifndef OV_SELF_0219A7C4
extern int BossOctoDiablo_AiQueryTargetPos(void *, void *);
#endif
#ifndef OV_SELF_0219A7D0
extern void BossOctoDiablo_AiClearAggroTable(void *);
#endif
#ifndef OV_SELF_0219A7E4
extern int BossOctoDiablo_AiHasPlayerInRange(void *);
#endif
#ifndef OV_SELF_0219A8C0
extern int BossOctoDiablo_AiFindPlayerInCone(void *);
#endif
#ifndef OV_SELF_0219A9D8
extern int BossOctoDiablo_AiHasLivingPlayerInCone(void *);
#endif
#ifndef OV_SELF_0219AAB4
extern int BossOctoDiablo_AiPickTopAggroPlayer(void *);
#endif
#ifndef OV_SELF_0219ABE0
extern void *BossOctoDiablo_TentacleDtor(void *);
#endif
#ifndef OV_SELF_0219AFC4
extern void BossOctoDiablo_TentacleApplyPattern(void *, int);
#endif
#ifndef OV_SELF_0219B008
extern void BossOctoDiablo_TentacleUpdate(void *);
#endif
#ifndef OV_SELF_0219B154
extern void BossOctoDiablo_TentacleUpdateCurve(void *);
#endif
#ifndef OV_SELF_0219B25C
extern int BossOctoDiablo_TentacleQueryTargetPos(void *, void *);
#endif
#ifndef OV_SELF_0219B268
extern int BossOctoDiablo_TentacleCalcTargetYaw(void *, unsigned short *);
#endif
#ifndef OV_SELF_0219B324
extern void BossOctoDiablo_TentacleSelectTarget(void *);
#endif
#ifndef OV_SELF_0219B424
extern int BossOctoDiablo_TentacleTrackTarget(void *);
#endif
#ifndef OV_SELF_0219B56C
extern int BossOctoDiablo_TentacleStepYawToAngle(void *, unsigned short);
#endif
#ifndef OV_SELF_0219B5E4
extern int BossOctoDiablo_TentacleStepYawToCenter(void *);
#endif
#ifndef OV_SELF_0219B65C
#ifdef OV_INT_0219B65C
extern int BossOctoDiablo_TentacleGetWorldYaw(void *);
#elif defined(OV_UINT_0219B65C)
extern unsigned int BossOctoDiablo_TentacleGetWorldYaw(void *);
#else
extern unsigned short BossOctoDiablo_TentacleGetWorldYaw(void *);
#endif
#endif
#ifndef OV_SELF_0219B68C
extern void BossOctoDiablo_TentacleSetTuningMode(void *, int);
#endif
#ifndef OV_SELF_0219B6C4
extern void *BossOctoDiablo_TentStateBaseCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219B6E4
extern void BossOctoDiablo_TentStateBaseNoop(void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ virtual dispatch interfaces & fixed-point helpers (for //cpp twins) ---- */
struct BossOctoPlayer46 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46();
};

struct BossOctoComp24 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(int); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(int); virtual void v22(int); virtual void v23(void *);
    virtual void v24(int);
};

struct BossOctoYawObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(unsigned short);
};

struct BossOctoFx {
    int v;
    inline BossOctoFx() {}
    inline BossOctoFx(int x) : v(x) {}
    inline int operator>(const BossOctoFx &o) const { return OV_BOOL_TEST(v > o.v); }
    inline int operator<(const BossOctoFx &o) const { return OV_BOOL_TEST(v < o.v); }
    inline int operator>=(const BossOctoFx &o) const { return OV_BOOL_TEST(v >= o.v); }
    inline int operator<=(const BossOctoFx &o) const { return OV_BOOL_TEST(v <= o.v); }
    inline int operator==(const BossOctoFx &o) const { return OV_BOOL_TEST(v == o.v); }
    inline int operator!=(const BossOctoFx &o) const { return OV_BOOL_TEST(v != o.v); }
    inline BossOctoFx operator-(const BossOctoFx &o) const { return BossOctoFx(v - o.v); }
    inline BossOctoFx operator+(const BossOctoFx &o) const { return BossOctoFx(v + o.v); }
    inline BossOctoFx operator-() const { return BossOctoFx(-v); }
    inline BossOctoFx operator*(const BossOctoFx &o) const {
        return BossOctoFx(OV021_FX_MUL(v, o.v));
    }
};

struct BossOctoVolFx {
    int v[1];
    inline BossOctoVolFx() {}
    inline BossOctoVolFx(int x) { v[0] = x; }
    inline int operator>(const volatile BossOctoVolFx &o) const { return OV_BOOL_TEST(v[0] > o.v[0]); }
    inline int operator<(const volatile BossOctoVolFx &o) const { return OV_BOOL_TEST(v[0] < o.v[0]); }
    inline BossOctoVolFx operator-(const volatile BossOctoVolFx &o) const { BossOctoVolFx r(v[0] - o.v[0]); return r; }
    inline BossOctoVolFx operator+(const volatile BossOctoVolFx &o) const { BossOctoVolFx r(v[0] + o.v[0]); return r; }
    inline BossOctoVolFx operator-=(const volatile BossOctoVolFx &o) { *this = *this - o; return *this; }
    inline BossOctoVolFx operator+=(const volatile BossOctoVolFx &o) { *this = *this + o; return *this; }
};

#ifdef OV_CUSTOM_021A17DC
extern "C" volatile BossOctoVolFx g_BossOctoDiablo_FxTable_021a17dc[];
#endif

#ifdef OV_CUSTOM_FX_ZERO
extern "C" BossOctoFx g_BossOctoDiablo_FxZero;
#endif
#ifdef OV_CUSTOM_FX_ZERO_VOL
extern "C" BossOctoVolFx g_BossOctoDiablo_FxZero;
#endif

struct BossOctoPullActor {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41();
    virtual void v42(BossOctoVec3 *);
};

struct BossOctoShakeCam {
    virtual void c0(); virtual void c1(); virtual void c2(); virtual void c3();
    virtual void c4(); virtual void c5(); virtual void c6(); virtual void c7();
    virtual void c8(); virtual void c9(); virtual void c10(); virtual void c11();
    virtual void c12(); virtual void c13(); virtual void c14(); virtual void c15();
    virtual void c16(); virtual void c17();
    virtual void c18(int, int);
};

class BossOctoNetScope {};
typedef void (BossOctoNetScope::*BossOctoNetAction)(const signed char *);
extern "C" BossOctoNetAction g_BossOctoDiablo_NetPacketDispatchTable[];

#ifdef OV_SRET_VAL_02091CC0
extern "C" BossOctoVec3 CurveVec3_ScaleFx32(const BossOctoVec3 *, const int *);
#endif
#ifdef OV_SRET_REF_02091CC0
extern "C" BossOctoVec3 CurveVec3_ScaleFx32(const BossOctoVec3 &, const int &);
#endif
#ifdef OV_REF_02036848
extern "C" void G10_Vec3AddInPlace(BossOctoVec3 *, const BossOctoVec3 &);
#endif
#ifdef OV_FX_021991C8
extern "C" void BossOctoDiablo_UpdateJointCollider(void *, int, int, int, int, BossOctoFx, BossOctoFx);
#endif

#endif /* __cplusplus */

#endif /* PSZ_OV021_H */
