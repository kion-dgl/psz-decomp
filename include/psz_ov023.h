/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov023 (EnemyTower -- Eternal Tower & rare enemy actors, AI state
 * machines, and attacks: Rappy [52..54], Booma/Gigobooma [55..56], and
 * Blade/Shot/Force/Heaven's Mother mini-bosses [57..60]).
 */
#ifndef PSZ_OV023_H
#define PSZ_OV023_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, accessor, and dispatch helpers ---- */
typedef enum EnemyTowerBoolEnum {
    ENEMY_TOWER_FALSE = 0,
    ENEMY_TOWER_TRUE  = 1
} EnemyTowerBoolEnum;

typedef void (*EnemyTowerOrbInitFn)(void *);
typedef void (*EnemyTowerFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyTowerGetPosFn)(int, void *);
typedef int  (*EnemyTowerHostCheckFn)(void *);
typedef void (*EnemyTowerRappyTargetFn)(void *, int);
typedef void (*EnemyTowerMotherTargetFn)(void *, int, signed char);
typedef void (*EnemyTowerVcall0Fn)(void *);

#define OV023_ENUM_BOOL(cond)          ((cond) ? ENEMY_TOWER_TRUE : ENEMY_TOWER_FALSE)
#define OV023_IS_ENUM_TRUE(cond)       (OV023_ENUM_BOOL(cond) != 0)
#define OV023_IS_NZ(expr)              ((expr) != 0)
#define OV023_RAPPY_FLEE_DELAY         0x96000
#define OV023_FX_MUL(a, b)             ((int)(((long long)(a) * (b) + 0x800LL) >> 12))
#define OV023_FX_MUL_I(a, b)           ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV023_FX_MUL_U(a, b)           ((unsigned int)(((long long)(a) * (b) + 2048) >> 12))
#define OV023_FX_MUL_U16(a, b)         ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV023_FX_ROUND_SHIFT(v64)      ((int)(((v64) + 0x800) >> 12))
#define OV023_FX_ROUND_SHIFT_LL(v64)   ((int)(((v64) + 0x800LL) >> 12))
#define OV023_FX_GE(a, b)              (((a) >= (b)) ? 1 : 0)
#define OV023_FX_LE(a, b)              (((a) <= (b)) ? 1 : 0)
#define OV023_FX_GT(a, b)              (((a) > (b)) ? 1 : 0)
#define OV023_SINCOS_IDX(yaw)          (((int)(yaw) >> 4) * 2)
#define OV023_SINCOS_IDX_SHIFT(yaw)    (((int)(yaw) >> 4) << 1)
#define OV023_VEC3_AT(p, off)          (*(EnemyTowerVec3 *)((char *)(p) + (off)))
#define OV023_VEC3_PTR(p, off)         ((EnemyTowerVec3 *)((char *)(p) + (off)))
#define OV023_CVEC3_AT(p, off)         (*(const EnemyTowerVec3 *)((const char *)(p) + (off)))
#define OV023_VEC3U_AT(p, off)         (*(EnemyTowerUVec3 *)((char *)(p) + (off)))
#define OV023_MTX33_AT(p, off)         (*(EnemyTowerMtx33 *)((char *)(p) + (off)))
#define OV023_VOLATILE_S32(expr)       (*(OvVs32 *)&(expr))
#define OV023_VOLATILE_VEC3_PTR(p)     ((volatile EnemyTowerVec3 *)(p))
#define OV023_VOLATILE_VEC3U_PTR(p)    ((volatile EnemyTowerVec3UnionCpp *)(p))
#define OV023_VCALL0(obj, slot)        (((EnemyTowerVcall0Fn *)(*(unsigned int **)(obj)))[(slot)]((obj)))
#define OV023_VCALL4_RELEASE(obj)      (((EnemyTowerVcall0Fn)(*(unsigned int **)(obj))[4])(obj))
#define OV023_PTR_ADD(p, off)          ((char *)(p) + (off))
#define OV023_U8_PTR_AT(p, off)        (*(unsigned char **)((char *)(p) + (off)))
#define OV023_CHAR_PTR_AT(p, off)      (*(char **)((char *)(p) + (off)))

#define OV023_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyTowerFxInitFn)((unsigned int)(g_EnemyTower_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV023_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyTowerGetPosFn)((unsigned int)(g_EnemyTower_GetActorPosThumb) + 0u))((handle), (out)))
#define OV023_CALL_IS_LOCAL_HOST(cfg) \
    (((EnemyTowerHostCheckFn)((unsigned int)(g_EnemyTower_IsLocalHostThumb) + 0u))((void *)((unsigned int)(cfg) + 0u)))
#define OV023_CALL_RAPPY_SET_TARGET(ai, tgt) \
    (((EnemyTowerRappyTargetFn)((unsigned int)(g_EnemyTower_RappySetTargetThumb) + 0u))((ai), (tgt)))
#define OV023_CALL_MOTHER_SET_TARGET(ai, tgt, stance) \
    (((EnemyTowerMotherTargetFn)((unsigned int)(g_EnemyTower_MotherSetTargetThumb) + 0u))((ai), (tgt), (stance)))

/* ---- EnemyTower tuning constants ---- */
#define ENEMY_TOWER_FX_ONE             0x1000
#define ENEMY_TOWER_FX_HALF            0x800
#define ENEMY_TOWER_HANDLE_NONE        (~0u)
#define ENEMY_TOWER_FLAG_DEAD_DONE     0x10000u

/* ---- Core math & actor structures ---- */
typedef struct EnemyTowerVec3 {
    int x;
    int y;
    int z;
} EnemyTowerVec3;

typedef struct EnemyTowerUVec3 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
} EnemyTowerUVec3;

typedef struct EnemyTowerMtx33 {
    int v[9];
} EnemyTowerMtx33;

typedef struct EnemyTowerMtx43 {
    int v[12];
} EnemyTowerMtx43;

typedef struct EnemyTowerRot16 {
    unsigned short rx;
    unsigned short ry;
    unsigned short rz;
} EnemyTowerRot16;

typedef struct EnemyTowerConeQuery {
    int            id;
    int            minimum;
    int            maximum;
    EnemyTowerVec3 position;
    unsigned short angle;
    unsigned short limit;
    unsigned int   flags;
} EnemyTowerConeQuery;

typedef struct EnemyTowerProjRequest {
    int words[25];
} EnemyTowerProjRequest;

typedef struct EnemyTowerProjSlot {
    void *obj;
    int   id;
} EnemyTowerProjSlot;

typedef struct EnemyTowerMovePayload {
    int         words[5];
    signed char bytes[4];
} EnemyTowerMovePayload;

typedef struct EnemyTowerMovePayloadU8 {
    int           words[5];
    unsigned char bytes[4];
} EnemyTowerMovePayloadU8;

typedef struct EnemyTowerRappyTargetMsg {
    OvVu8         length;
    OvVu8         zero;
    OvVu8         type;
    OvVu8         reserved;
    int           sender;
    OvVu8         opcode;
    unsigned char padding[3];
    OvVs32        value;
} EnemyTowerRappyTargetMsg;

typedef struct EnemyTowerMotherTargetMsg {
    unsigned char header[4];
    int           sender;
    unsigned char padding[4];
    OvVs32        value;
    volatile signed char selector;
    OvVu8         zero[3];
} EnemyTowerMotherTargetMsg;

typedef struct EnemyTowerMotherMoveMsg {
    unsigned char header[4];
    int           sender;
    unsigned char padding[4];
    OvVs32        words[5];
    volatile signed char bytes[4];
} EnemyTowerMotherMoveMsg;

typedef struct EnemyTowerJointFrame {
    EnemyTowerVec3 position;
    int            matrix43[12];
} EnemyTowerJointFrame;

typedef struct EnemyTowerWarpFrame {
    EnemyTowerVec3 trial;
    EnemyTowerVec3 direction;
} EnemyTowerWarpFrame;

typedef struct EnemyTowerGlideActor {
    unsigned char  pad_00[0x38];
    EnemyTowerVec3 pos;
    unsigned short yaw;
} EnemyTowerGlideActor;

typedef struct EnemyTowerGlideHost {
    unsigned char pad_00[0x64];
    int           target_id;
} EnemyTowerGlideHost;

typedef struct EnemyTowerGlideState {
    int                  pad_00;
    EnemyTowerGlideActor *actor;
    EnemyTowerGlideHost  *host;
} EnemyTowerGlideState;

typedef struct EnemyTowerQueueItem {
    int *values;
    int  count;
} EnemyTowerQueueItem;

typedef struct EnemyTowerQueueTail {
    int    prev_slot;
    OvVs32 cur_slot;
} EnemyTowerQueueTail;

typedef struct EnemyTowerMotherAiQueueHost {
    unsigned char       pad_00[0x30];
    int                 state_slots[13];
    unsigned char       pad_64[0x80];
    EnemyTowerQueueItem *items;
    int                 item_count;
    EnemyTowerQueueTail tail;
} EnemyTowerMotherAiQueueHost;

typedef struct EnemyTowerAimSub {
    char *effect;
    int   idx;
} EnemyTowerAimSub;

typedef struct EnemyTowerAimActor {
    char             pad_00[0xe0];
    EnemyTowerAimSub sub;
} EnemyTowerAimActor;

typedef struct EnemyTowerFxBox {
    int v;
} EnemyTowerFxBox;

typedef struct EnemyTowerU32Box {
    unsigned int field_0;
} EnemyTowerU32Box;

typedef struct EnemyTowerGlideTable {
    int slots[32];
} EnemyTowerGlideTable;

/* ---- ARM9 function bridges ---- */
#define G9Math_Abs                           FUN_02000ec4
#define G10_HeapAllocArray                   FUN_0200c2dc
#define vec3_copy                            FUN_020345f0
#define G10_FloorCheckValid                  FUN_02034b8c
#define EnemyActor_Ctor                      FUN_020352dc
#define vec3_set                             FUN_02035408
#define StageActor_BaseDtorV5                FUN_02035518
#define FieldRand_Mod                        FUN_02035b60
#define G10_Vec3Sub                          FUN_02036348
#define G8Vec3_NormalizeInPlace              FUN_02036368
#define G8EnemyActor_SetPos                  FUN_02036384
#define G10_Vec3Add                          FUN_0203647c
#define G10_ProjDescInit                     FUN_0203666c
#define G10_Vec3AddInPlace                   FUN_02036848
#define EffectPool_FindBone                  FUN_02036888
#define Actor_SpawnFootstepEffect            FUN_020368b0
#define G9Enemy_ShowDamageNumber             FUN_020369c8
#define G8EnemyActor_GetSpeed                FUN_02036c34
#define G9Actor_GetModelSlot                 FUN_02036c88
#define StageActor_UnlockFxBit               FUN_02036ed0
#define StageActor_LockFxBit                 FUN_02036f08
#define StageActor_RandRange                 FUN_02037208
#define EnemyAI_FindNearestTarget            FUN_02037294
#define StageActor_SetStateFlagBit3          FUN_02037558
#define StageActor_ClearStateFlagBit3        FUN_02037568
#define StageActor_GetFloorStepHeight        FUN_020375d8
#define StageStateHost_CtorA                 FUN_02037760
#define StageStateHost_DtorB                 FUN_02037848
#define StageStateMachine_QueueNext          FUN_02037910
#define StageStateMachine_QueueDefault       FUN_02037924
#define G8Actor_IsReadyForWarp               FUN_0203bf48
#define StageEvent_StartTrack                FUN_02040c0c
#define StageEventCtrl_GetTrackId            FUN_02040cd4
#define StageEvent_TestTrackBit              FUN_02040ce8
#define StageEvent_ClearTrackBit             FUN_02040d0c
#define StageEvent_IsTrackEmpty              FUN_02040d2c
#define G10_ModelGetJointTransform           FUN_0204260c
#define Upper4_StaticFxParam_Init            FUN_02042960
#define ModelPartList_SetPartVisible         FUN_02043ea4
#define ModelPartList_SetPartOffset          FUN_02043f30
#define G9EnemyPart_SetHitFlag               FUN_02044570
#define ColliderList_SetSlotActive           FUN_020445a8
#define G9EnemyPart_SetGuardFlag             FUN_02044630
#define G10_ProjSpawnObject                  FUN_02046d94
#define ActorFx_ReleaseSlot                  FUN_020472bc
#define HandleObj_BindDestroyCb              FUN_0204b3ac
#define NITRO_V4_MtxIdentity33               FUN_0205aa80
#define FbMtx33_RotX                         FUN_0205ab90
#define G10_MtxRotY33                        FUN_0205abac
#define G9Mtx_RotZ33                         FUN_0205abc8
#define FbMtx33_Concat                       FUN_0205aed0
#define FbMtx33_MultVec                      FUN_0205b0f0
#define VecFx32_LengthV5                     FUN_0205c86c
#define StageVec3_NormalizeHw                FUN_0205c8cc
#define FX_AcosIdx                           FUN_0205cc08
#define EffectPool_AllocSlot                 FUN_02072650
#define ColliderPool_ReleaseSlot             FUN_02072724
#define ColliderPool_SetSlotPos              FUN_02072750
#define ColliderPool_GetSlotState            FUN_0207281c
#define FieldCache_InsertOrUpdate            FUN_020729a4
#define ActionEntryPool_CountByKey           FUN_02072a70
#define FieldPropMgr_SpawnActor              FUN_02074e9c
#define HandleTable_ResolveObject            FUN_02075040
#define FieldHandleTable_ReleaseEntry        FUN_02075068
#define HandleTable_IsEmpty                  FUN_02075090
#define ItemSlot_IsValid                     FUN_02078188
#define FieldActorId_IsValid                 FUN_02078198
#define ActorSub_GetKind                     FUN_0207f770
#define G8Vec3_ScaleFixed                    FUN_02083a70
#define G8NetMode_GetLocalSlot               FUN_02084cc0
#define GameConfig_IsLocalPlayerContext      FUN_02084d00
#define PartyMgr_GetMemberActor              FUN_0208555c
#define TargetQuery_TestRangeCone            FUN_020865fc
#define G10_ActorGetWorldPos                 FUN_020866b4
#define G8Party_GetSlotActor                 FUN_02086a1c
#define ActorQuery_IsValidTargetId           FUN_02086a44
#define EnemyAI_SelectBestTarget             FUN_02086a90
#define FieldActor_FindNearestOther          FUN_02086bd8
#define SaveUtil_RandInRange                 FUN_02086d60
#define PartyScore_Reset                     FUN_0208e67c
#define SubHud_GetGlobalContext              FUN_02090c20
#define SubHud_CalcSpatialAudio              FUN_02090f74
#define CurveSpline_ScaleVec3InPlace         FUN_02092654
#define Vec3Fx_CopyNormalize                 FUN_020b78d0
#define psz_new                              FUN_020ba894
#define psz_new_array                        FUN_020ba8a0
#define psz_delete                           FUN_020ba8ac
#define psz_delete_buf                       FUN_020ba8b4
#define Math_RotateVecY                      FUN_020bbfbc
#define Fx32_MulToDst                        FUN_020bc5cc
#define Fx32_MulInPlace                      FUN_020bc5e8
#define Fx32_DivPtr                          FUN_020bc610
#define Fx32_AbsToDst                        FUN_020bc658
#define NetSession_SendPacket                FUN_020bce3c
#define StageAudio_PlayCue                   FUN_020c193c

/* ---- ov023 function bridges ---- */
#define EnemyTower_RappyCreateAi             FUN_overlay_23__02197f9c
#define EnemyTower_RappyDispatchReward       FUN_overlay_23__02197fd4
#define EnemyTower_RappyMarkEscaped          FUN_overlay_23__02198068
#define EnemyTower_RappyGetSyncSize          FUN_overlay_23__0219807c
#define EnemyTower_RappyWriteSync            FUN_overlay_23__02198080
#define EnemyTower_RappyApplySync            FUN_overlay_23__021980ac
#define EnemyTower_RappyDtor                 FUN_overlay_23__021980e0
#define EnemyTower_RappyDeletingDtor         FUN_overlay_23__021980ec
#define EnemyTower_RappyDispatchPacket       FUN_overlay_23__02198100
#define EnemyTower_RappyHandleTargetPkt      FUN_overlay_23__02198144
#define EnemyTower_RappySendTargetPkt        FUN_overlay_23__02198150
#define EnemyTower_RappyAiCtor               FUN_overlay_23__02198190
#define EnemyTower_RappyAmbushStateCtor      FUN_overlay_23__02198204
#define EnemyTower_StateBaseCtor             FUN_overlay_23__02198218
#define EnemyTower_RappyFleeStateCtor        FUN_overlay_23__02198228
#define EnemyTower_RappyFlinchStateCtor      FUN_overlay_23__0219823c
#define EnemyTower_RappyRoamStateCtor        FUN_overlay_23__02198250
#define EnemyTower_RappyAiDtor               FUN_overlay_23__02198264
#define EnemyTower_RappyAiDeletingDtor       FUN_overlay_23__021982c4
#define EnemyTower_RappyAiUpdate             FUN_overlay_23__02198328
#define EnemyTower_RappyAiOnHit              FUN_overlay_23__0219834c
#define EnemyTower_RappyAiOnDeath            FUN_overlay_23__02198378
#define EnemyTower_RappyAiGetTargetPos       FUN_overlay_23__0219838c
#define EnemyTower_RappyAiSelectTarget       FUN_overlay_23__02198398
#define EnemyTower_RappyAiSetTarget          FUN_overlay_23__02198444
#define EnemyTower_RappyAiGetInitState       FUN_overlay_23__02198478
#define EnemyTower_RappyAmbushEnter          FUN_overlay_23__0219847c
#define EnemyTower_RappyAmbushUpdate         FUN_overlay_23__021984e8
#define EnemyTower_RappyAmbushExit           FUN_overlay_23__02198720
#define EnemyTower_RappyAmbushDelDtor        FUN_overlay_23__02198748
#define EnemyTower_RappyFleeEnter            FUN_overlay_23__02198754
#define EnemyTower_RappyFleeUpdate           FUN_overlay_23__0219877c
#define EnemyTower_RappyFleeDelDtor          FUN_overlay_23__021989cc
#define EnemyTower_RappyFlinchEnter          FUN_overlay_23__021989d8
#define EnemyTower_RappyFlinchUpdate         FUN_overlay_23__021989ec
#define EnemyTower_RappyFlinchDelDtor        FUN_overlay_23__02198a0c
#define EnemyTower_RappyRoamUpdate           FUN_overlay_23__02198a2c
#define EnemyTower_RappyRoamStartIdle        FUN_overlay_23__02198af4
#define EnemyTower_RappyRoamTickIdle         FUN_overlay_23__02198b20
#define EnemyTower_RappyRoamStartWalk        FUN_overlay_23__02198b50
#define EnemyTower_RappyRoamTickWalk         FUN_overlay_23__02198b80
#define EnemyTower_RappyRoamStartAlert       FUN_overlay_23__02198da8
#define EnemyTower_RappyRoamTickAlert        FUN_overlay_23__02198dd4
#define EnemyTower_RappyRoamDelDtor          FUN_overlay_23__02198df4
#define EnemyTower_BoomaCreate               FUN_overlay_23__02198e00
#define EnemyTower_BoomaCreateAi             FUN_overlay_23__02198e24
#define EnemyTower_BoomaTurnToward           FUN_overlay_23__02198e38
#define EnemyTower_BoomaDtor                 FUN_overlay_23__02198f48
#define EnemyTower_BoomaDeletingDtor         FUN_overlay_23__02198f54
#define EnemyTower_BoomaDispatchPacket       FUN_overlay_23__02198f68
#define EnemyTower_BoomaPacketNoOp           FUN_overlay_23__02198fac
#define EnemyTower_BoomaAiCtor               FUN_overlay_23__02198fb0
#define EnemyTower_BoomaSpawnStateCtor       FUN_overlay_23__0219904c
#define EnemyTower_BoomaIdleStateCtor        FUN_overlay_23__02199060
#define EnemyTower_BoomaWanderStateCtor      FUN_overlay_23__02199074
#define EnemyTower_BoomaChaseStateCtor       FUN_overlay_23__02199088
#define EnemyTower_BoomaSwipeStateCtor       FUN_overlay_23__0219909c
#define EnemyTower_BoomaFlinchStateCtor      FUN_overlay_23__021990b0
#define EnemyTower_BoomaDeathStateCtor       FUN_overlay_23__021990c4
#define EnemyTower_BoomaAiDtor               FUN_overlay_23__021990d8
#define EnemyTower_BoomaAiDeletingDtor       FUN_overlay_23__0219916c
#define EnemyTower_BoomaAiUpdate             FUN_overlay_23__02199208
#define EnemyTower_BoomaAiGetTargetPos       FUN_overlay_23__0219933c
#define EnemyTower_BoomaAiOnHit              FUN_overlay_23__02199354
#define EnemyTower_BoomaAiOnDeath            FUN_overlay_23__02199368
#define EnemyTower_BoomaAiGetInitState       FUN_overlay_23__0219937c
#define EnemyTower_BoomaSpawnEnter           FUN_overlay_23__02199380
#define EnemyTower_BoomaSpawnUpdate          FUN_overlay_23__021993a4
#define EnemyTower_BoomaSpawnDelDtor         FUN_overlay_23__021993d0
#define EnemyTower_BoomaSwipeEnter           FUN_overlay_23__021993dc
#define EnemyTower_BoomaSwipeUpdate          FUN_overlay_23__02199400
#define EnemyTower_BoomaSwipeExit            FUN_overlay_23__0219954c
#define EnemyTower_BoomaSwipeDelDtor         FUN_overlay_23__0219956c
#define EnemyTower_BoomaWanderEnter          FUN_overlay_23__02199578
#define EnemyTower_BoomaWanderDelDtor        FUN_overlay_23__021996b8
#define EnemyTower_BoomaFlinchEnter          FUN_overlay_23__021996c4
#define EnemyTower_BoomaFlinchUpdate         FUN_overlay_23__021996d8
#define EnemyTower_BoomaFlinchDelDtor        FUN_overlay_23__021996f8
#define EnemyTower_BoomaDeathEnter           FUN_overlay_23__02199704
#define EnemyTower_BoomaDeathUpdate          FUN_overlay_23__0219972c
#define EnemyTower_BoomaDeathDelDtor         FUN_overlay_23__02199788
#define EnemyTower_BoomaChaseEnter           FUN_overlay_23__02199794
#define EnemyTower_BoomaChaseUpdate          FUN_overlay_23__021997b4
#define EnemyTower_BoomaChaseDelDtor         FUN_overlay_23__0219999c
#define EnemyTower_BoomaIdleEnter            FUN_overlay_23__021999a8
#define EnemyTower_BoomaIdleUpdate           FUN_overlay_23__021999c4
#define EnemyTower_BoomaIdleDelDtor          FUN_overlay_23__021999f0
#define EnemyTower_MotherCreate              FUN_overlay_23__021999fc
#define EnemyTower_MotherCreateAi            FUN_overlay_23__02199a18
#define EnemyTower_MotherCtor                FUN_overlay_23__02199a2c
#define EnemyTower_MotherDtor                FUN_overlay_23__02199a70
#define EnemyTower_MotherDeletingDtor        FUN_overlay_23__02199a98
#define EnemyTower_MotherUpdate              FUN_overlay_23__02199ac4
#define EnemyTower_MotherSpawnAttack         FUN_overlay_23__02199b74
#define EnemyTower_MotherAimTargetPos        FUN_overlay_23__02199d30
#define EnemyTower_MotherGetJointHeight      FUN_overlay_23__02199d7c
#define EnemyTower_MotherDispatchPacket      FUN_overlay_23__02199da8
#define EnemyTower_MotherHandleSyncPkt       FUN_overlay_23__02199dec
#define EnemyTower_MotherSendTargetPkt       FUN_overlay_23__02199e00
#define EnemyTower_MotherInitPktHeader       FUN_overlay_23__02199e40
#define EnemyTower_MotherFillPktMeta         FUN_overlay_23__02199e50
#define EnemyTower_MotherSendMovePkt         FUN_overlay_23__02199e74
#define EnemyTower_MotherAiCtor              FUN_overlay_23__02199edc
#define EnemyTower_MotherSpawnStateCtor      FUN_overlay_23__02199ff8
#define EnemyTower_MotherFlinchStateCtor     FUN_overlay_23__0219a00c
#define EnemyTower_MotherDeathStateCtor      FUN_overlay_23__0219a020
#define EnemyTower_MotherIdleStateCtor       FUN_overlay_23__0219a034
#define EnemyTower_MotherSweepStateCtor      FUN_overlay_23__0219a048
#define EnemyTower_MotherHoverStateCtor      FUN_overlay_23__0219a05c
#define EnemyTower_MotherLungeStateCtor      FUN_overlay_23__0219a070
#define EnemyTower_MotherShotStateCtor       FUN_overlay_23__0219a084
#define EnemyTower_MotherGlideStateCtor      FUN_overlay_23__0219a098
#define EnemyTower_MotherSlashStateCtor      FUN_overlay_23__0219a0ac
#define EnemyTower_MotherWarpStateCtor       FUN_overlay_23__0219a0c0
#define EnemyTower_MotherSpinStateCtor       FUN_overlay_23__0219a0d4
#define EnemyTower_MotherBurstStateCtor      FUN_overlay_23__0219a0e8
#define EnemyTower_MotherAiDtor              FUN_overlay_23__0219a0fc
#define EnemyTower_MotherAiDeletingDtor      FUN_overlay_23__0219a208
#define EnemyTower_MotherAiUpdate            FUN_overlay_23__0219a318
#define EnemyTower_MotherAiOnDeath           FUN_overlay_23__0219a328
#define EnemyTower_MotherAiOnHit             FUN_overlay_23__0219a33c
#define EnemyTower_MotherAiGetTargetPos      FUN_overlay_23__0219a364
#define EnemyTower_MotherSpawnDelDtor        FUN_overlay_23__0219a3b4
#define EnemyTower_MotherDeathEnter          FUN_overlay_23__0219a3c0
#define EnemyTower_MotherDeathUpdate         FUN_overlay_23__0219a3e4
#define EnemyTower_MotherDeathDelDtor        FUN_overlay_23__0219a434
#define EnemyTower_MotherOrbPoolInit         FUN_overlay_23__0219a440
#define EnemyTower_MotherOrbSlotReset        FUN_overlay_23__0219a48c
#define EnemyTower_MotherOrbPoolUpdate       FUN_overlay_23__0219a4d8
#define EnemyTower_MotherOrbPoolCleanup      FUN_overlay_23__0219a5d0
#define EnemyTower_MotherOrbPoolAlloc        FUN_overlay_23__0219a628
#define EnemyTower_MotherOrbSpawn            FUN_overlay_23__0219a664
#define EnemyTower_MotherOrbCalcBoneMtx      FUN_overlay_23__0219a808
#define EnemyTower_MotherSweepEnter          FUN_overlay_23__0219a990
#define EnemyTower_MotherSweepDelDtor        FUN_overlay_23__0219acbc
#define EnemyTower_MotherWarpEnter           FUN_overlay_23__0219acc8
#define EnemyTower_MotherWarpUpdate          FUN_overlay_23__0219acf4
#define EnemyTower_MotherWarpExit            FUN_overlay_23__0219ae4c
#define EnemyTower_MotherWarpDelDtor         FUN_overlay_23__0219ae70
#define EnemyTower_MotherSpinEnter           FUN_overlay_23__0219ae7c
#define EnemyTower_MotherSpinUpdate          FUN_overlay_23__0219aea0
#define EnemyTower_MotherSpinAimTarget       FUN_overlay_23__0219af6c
#define EnemyTower_MotherSpinStepMove        FUN_overlay_23__0219aff0
#define EnemyTower_MotherSpinDelDtor         FUN_overlay_23__0219b0c0
#define EnemyTower_MotherLungeEnter          FUN_overlay_23__0219b0cc
#define EnemyTower_Fx32SubToDst              FUN_overlay_23__0219b3e0
#define EnemyTower_MotherLungeDelDtor        FUN_overlay_23__0219b3f4
#define EnemyTower_Fx32CopySlot              FUN_overlay_23__0219b400
#define EnemyTower_MotherShotEnter           FUN_overlay_23__0219b408
#define EnemyTower_MotherShotExit            FUN_overlay_23__0219b5ec
#define EnemyTower_MotherShotUpdate          FUN_overlay_23__0219b604
#define EnemyTower_MotherShotDelDtor         FUN_overlay_23__0219b758
#define EnemyTower_MotherHoverEnter          FUN_overlay_23__0219b764
#define EnemyTower_MotherHoverUpdate         FUN_overlay_23__0219b788
#define EnemyTower_MotherHoverDelDtor        FUN_overlay_23__0219b9a4
#define EnemyTower_MotherPatCtrlInit         FUN_overlay_23__0219ba38
#define EnemyTower_MotherPatCtrlUpdate       FUN_overlay_23__0219ba48
#define EnemyTower_MotherPatCtrlDtor         FUN_overlay_23__0219bc08
#define EnemyTower_MotherSelectTarget        FUN_overlay_23__0219bc60
#define EnemyTower_MotherResolveStance       FUN_overlay_23__0219bd14
#define EnemyTower_MotherIsLocalHost         FUN_overlay_23__0219bd78
#define EnemyTower_MotherHasPendingStance    FUN_overlay_23__0219bd88
#define EnemyTower_MotherInitActionPair      FUN_overlay_23__0219be08
#define EnemyTower_MotherPatEval             FUN_overlay_23__0219be14
#define EnemyTower_MotherInitConeQuery       FUN_overlay_23__0219c058
#define EnemyTower_MotherQuerySetMinDist     FUN_overlay_23__0219c084
#define EnemyTower_MotherQuerySetMaxDist     FUN_overlay_23__0219c0b0
#define EnemyTower_MotherResetMoveCmd        FUN_overlay_23__0219c168
#define EnemyTower_MotherPatStepMove         FUN_overlay_23__0219c180
#define EnemyTower_MotherPickNextMove        FUN_overlay_23__0219c358
#define EnemyTower_MotherFindWarpPoint       FUN_overlay_23__0219c3e4
#define EnemyTower_MotherQueueInit           FUN_overlay_23__0219c490
#define EnemyTower_MotherQueueDtor           FUN_overlay_23__0219c574
#define EnemyTower_MotherQueueDispatch       FUN_overlay_23__0219c5c4
#define EnemyTower_MotherGlideEnter          FUN_overlay_23__0219c62c
#define EnemyTower_MotherGlideUpdate         FUN_overlay_23__0219c6b4
#define EnemyTower_MotherGlideStartSwing     FUN_overlay_23__0219c6d4
#define EnemyTower_MotherGlideTickTimer      FUN_overlay_23__0219c70c
#define EnemyTower_MotherGlideTickSwing      FUN_overlay_23__0219c868
#define EnemyTower_MotherGlideStepMove       FUN_overlay_23__0219c8dc
#define EnemyTower_MotherApplyPosDelta       FUN_overlay_23__0219cb54
#define EnemyTower_MotherGlideSteerYaw       FUN_overlay_23__0219cb84
#define EnemyTower_MotherGlideDelDtor        FUN_overlay_23__0219cc40
#define EnemyTower_MotherSlashEnter          FUN_overlay_23__0219cc4c
#define EnemyTower_MotherSlashUpdate         FUN_overlay_23__0219cc70
#define EnemyTower_MotherSlashDelDtor        FUN_overlay_23__0219cd08
#define EnemyTower_MotherIdleEnter           FUN_overlay_23__0219cd14
#define EnemyTower_MotherIdleDelDtor         FUN_overlay_23__0219cd34
#define EnemyTower_MotherBurstEnter          FUN_overlay_23__0219cd40
#define EnemyTower_MotherBurstUpdate         FUN_overlay_23__0219cd64
#define EnemyTower_MotherBurstExit           FUN_overlay_23__0219ce10
#define EnemyTower_MotherBurstDelDtor        FUN_overlay_23__0219ce2c
#define EnemyTower_MotherFlinchEnter         FUN_overlay_23__0219ce38
#define EnemyTower_MotherFlinchUpdate        FUN_overlay_23__0219ce4c
#define EnemyTower_MotherFlinchDelDtor       FUN_overlay_23__0219ce6c
#define EnemyTower_InitRappyTargetTimer      FUN_overlay_23__0219cf74
#define EnemyTower_InitRappyAmbushParams     FUN_overlay_23__0219cf88
#define EnemyTower_InitRappyFleeParams       FUN_overlay_23__0219cfc4
#define EnemyTower_InitRappyRoamParams       FUN_overlay_23__0219cfe8
#define EnemyTower_InitRappyExtraParams      FUN_overlay_23__0219d014
#define EnemyTower_InitBoomaRangeParams      FUN_overlay_23__0219d050
#define EnemyTower_InitBoomaSwipeParams      FUN_overlay_23__0219d08c
#define EnemyTower_InitBoomaWanderParams     FUN_overlay_23__0219d0d8
#define EnemyTower_InitBoomaChaseParams      FUN_overlay_23__0219d128
#define EnemyTower_InitMotherOrbParams       FUN_overlay_23__0219d164
#define EnemyTower_InitMotherSweepParams     FUN_overlay_23__0219d194
#define EnemyTower_InitMotherSpinParam       FUN_overlay_23__0219d1c4
#define EnemyTower_InitMotherLungeParams     FUN_overlay_23__0219d1d8
#define EnemyTower_InitMotherShotParams      FUN_overlay_23__0219d220
#define EnemyTower_InitMotherHoverParams     FUN_overlay_23__0219d240
#define EnemyTower_InitMotherPatParams       FUN_overlay_23__0219d264
#define EnemyTower_InitMotherEvalParams      FUN_overlay_23__0219d2bc
#define EnemyTower_InitMotherMoveParams      FUN_overlay_23__0219d35c
#define EnemyTower_InitMotherGlideParams     FUN_overlay_23__0219d3ec

/* ---- ov023 & ARM9 global data bridges ---- */
#define g_EnemyTower_StaticFxInitThumb         DAT_02042961
#define g_EnemyTower_IsLocalHostThumb          DAT_02084d01
#define g_EnemyTower_GetActorPosThumb          DAT_020866b5
#define g_EnemyTower_InvalidPropHandle         DAT_020ed09c
#define g_EnemyTower_InvalidColliderSlot       DAT_020ed0a0
#define g_EnemyTower_SinCosTable               DAT_020ed83c
#define g_EnemyTower_SinCosTableCos            DAT_020ee83c
#define g_EnemyTower_StateBaseVtable           DAT_020f6fb0
#define g_EnemyTower_ZeroVec3                  DAT_020fc958
#define g_EnemyTower_ZeroFx                    DAT_020fc988
#define g_EnemyTower_LocalPlayerPtr            DAT_02108d04
#define g_EnemyTower_EnemyPoolMgr              DAT_0210e24c
#define g_EnemyTower_GameConfig                DAT_0211a51c
#define g_EnemyTower_RngState                  DAT_0211c844
#define g_EnemyTower_MotherHoverParamsArr      DAT_0219da18
#define g_EnemyTower_RappySetTargetThumb       DAT_overlay_23__02198445
#define g_EnemyTower_MotherProjCallbackThumb   DAT_overlay_23__02199d6d
#define g_EnemyTower_MotherOrbCtorThumb        DAT_overlay_23__0219a4d5
#define g_EnemyTower_MotherSetTargetThumb      DAT_overlay_23__0219b9b1
#define g_EnemyTower_MotherPartOffsetTable     DAT_overlay_23__0219ce88
#define g_EnemyTower_MotherAttackFxIds         DAT_overlay_23__0219ce98
#define g_EnemyTower_MotherAttackBoneIds       DAT_overlay_23__0219ceac
#define g_EnemyTower_MotherAttackKinds         DAT_overlay_23__0219cec0
#define g_EnemyTower_MotherOrbBoneIds          DAT_overlay_23__0219cedc
#define g_EnemyTower_MotherOrbRotOffsets       DAT_overlay_23__0219ceec
#define g_EnemyTower_MotherMoveWeightTable     DAT_overlay_23__0219cf08
#define g_EnemyTower_RappyPacketTable          DAT_overlay_23__0219d5dc
#define g_EnemyTower_RappyRetargetTime         DAT_overlay_23__0219d5e4
#define g_EnemyTower_RappyAiVtable             DAT_overlay_23__0219d5f0
#define g_EnemyTower_RappyAmbushParams         DAT_overlay_23__0219d60c
#define g_EnemyTower_RappyAmbushRadius         DAT_overlay_23__0219d610
#define g_EnemyTower_RappyAmbushDelayMax       DAT_overlay_23__0219d614
#define g_EnemyTower_RappyAmbushDelayMin       DAT_overlay_23__0219d618
#define g_EnemyTower_RappyAmbushVtable         DAT_overlay_23__0219d624
#define g_EnemyTower_RappyFleeParams           DAT_overlay_23__0219d638
#define g_EnemyTower_RappyFleeSpeed            DAT_overlay_23__0219d63c
#define g_EnemyTower_RappyFleeVtable           DAT_overlay_23__0219d648
#define g_EnemyTower_RappyFlinchVtable         DAT_overlay_23__0219d664
#define g_EnemyTower_RappyRoamStopDistSq       DAT_overlay_23__0219d678
#define g_EnemyTower_RappyRoamStopDist         DAT_overlay_23__0219d67c
#define g_EnemyTower_RappyRoamMoveSpeed        DAT_overlay_23__0219d680
#define g_EnemyTower_RappyRoamVtable           DAT_overlay_23__0219d68c
#define g_EnemyTower_RappyExtraParam0          DAT_overlay_23__0219d6a0
#define g_EnemyTower_RappyExtraParam1          DAT_overlay_23__0219d6a4
#define g_EnemyTower_RappyExtraParam2          DAT_overlay_23__0219d6a8
#define g_EnemyTower_RappyExtraParam3          DAT_overlay_23__0219d6ac
#define g_EnemyTower_BoomaActorVtable          DAT_overlay_23__0219d6b8
#define g_EnemyTower_BoomaPacketTable          DAT_overlay_23__0219d70c
#define g_EnemyTower_BoomaRangeParams          DAT_overlay_23__0219d714
#define g_EnemyTower_BoomaRangeParam1          DAT_overlay_23__0219d718
#define g_EnemyTower_BoomaRangeParam2          DAT_overlay_23__0219d71c
#define g_EnemyTower_BoomaRangeParam3          DAT_overlay_23__0219d720
#define g_EnemyTower_BoomaAiVtable             DAT_overlay_23__0219d72c
#define g_EnemyTower_BoomaSpawnVtable          DAT_overlay_23__0219d750
#define g_EnemyTower_BoomaSwipeParams          DAT_overlay_23__0219d764
#define g_EnemyTower_BoomaSwipeParam1          DAT_overlay_23__0219d768
#define g_EnemyTower_BoomaSwipeParam2          DAT_overlay_23__0219d76c
#define g_EnemyTower_BoomaSwipeParam3          DAT_overlay_23__0219d770
#define g_EnemyTower_BoomaSwipeParam4          DAT_overlay_23__0219d774
#define g_EnemyTower_BoomaSwipeVtable          DAT_overlay_23__0219d780
#define g_EnemyTower_BoomaWanderOuterR         DAT_overlay_23__0219d794
#define g_EnemyTower_BoomaWanderInnerRSq       DAT_overlay_23__0219d798
#define g_EnemyTower_BoomaWanderInnerR         DAT_overlay_23__0219d79c
#define g_EnemyTower_BoomaWanderOuterRSq       DAT_overlay_23__0219d7a0
#define g_EnemyTower_BoomaWanderOffset         DAT_overlay_23__0219d7a4
#define g_EnemyTower_BoomaWanderVtable         DAT_overlay_23__0219d7b8
#define g_EnemyTower_BoomaFlinchVtable         DAT_overlay_23__0219d7d4
#define g_EnemyTower_BoomaDeathVtable          DAT_overlay_23__0219d7f0
#define g_EnemyTower_BoomaChaseStopDist        DAT_overlay_23__0219d804
#define g_EnemyTower_BoomaChaseParam1          DAT_overlay_23__0219d808
#define g_EnemyTower_BoomaChaseParam2          DAT_overlay_23__0219d80c
#define g_EnemyTower_BoomaChaseParam3          DAT_overlay_23__0219d810
#define g_EnemyTower_BoomaChaseVtable          DAT_overlay_23__0219d81c
#define g_EnemyTower_BoomaIdleVtable           DAT_overlay_23__0219d838
#define g_EnemyTower_MotherProjHeight          DAT_overlay_23__0219d84c
#define g_EnemyTower_MotherActorVtable         DAT_overlay_23__0219d858
#define g_EnemyTower_MotherPacketTable         DAT_overlay_23__0219d8ac
#define g_EnemyTower_MotherAiVtable            DAT_overlay_23__0219d8c4
#define g_EnemyTower_MotherSpawnVtable         DAT_overlay_23__0219d8e8
#define g_EnemyTower_MotherDeathVtable         DAT_overlay_23__0219d904
#define g_EnemyTower_MotherOrbParams           DAT_overlay_23__0219d918
#define g_EnemyTower_MotherOrbSpeed            DAT_overlay_23__0219d91c
#define g_EnemyTower_MotherOrbLife             DAT_overlay_23__0219d920
#define g_EnemyTower_MotherOrbForwardVec       DAT_overlay_23__0219d924
#define g_EnemyTower_MotherOrbLocalOff0        DAT_overlay_23__0219d930
#define g_EnemyTower_MotherOrbLocalOff1        DAT_overlay_23__0219d93c
#define g_EnemyTower_MotherOrbLocalOff2        DAT_overlay_23__0219d948
#define g_EnemyTower_MotherOrbLocalOff3        DAT_overlay_23__0219d954
#define g_EnemyTower_MotherSweepParam0         DAT_overlay_23__0219d960
#define g_EnemyTower_MotherSweepParam1         DAT_overlay_23__0219d964
#define g_EnemyTower_MotherSweepParam2         DAT_overlay_23__0219d968
#define g_EnemyTower_MotherSweepVtable         DAT_overlay_23__0219d974
#define g_EnemyTower_MotherWarpVtable          DAT_overlay_23__0219d990
#define g_EnemyTower_MotherSpinSpeed           DAT_overlay_23__0219d9a4
#define g_EnemyTower_MotherSpinVtable          DAT_overlay_23__0219d9b0
#define g_EnemyTower_MotherLungeParam0         DAT_overlay_23__0219d9c4
#define g_EnemyTower_MotherLungeParam1         DAT_overlay_23__0219d9c8
#define g_EnemyTower_MotherLungeParam2         DAT_overlay_23__0219d9cc
#define g_EnemyTower_MotherLungeParam3         DAT_overlay_23__0219d9d0
#define g_EnemyTower_MotherLungeParam4         DAT_overlay_23__0219d9d4
#define g_EnemyTower_MotherLungeVtable         DAT_overlay_23__0219d9e0
#define g_EnemyTower_MotherShotParam0          DAT_overlay_23__0219d9f4
#define g_EnemyTower_MotherShotParam1          DAT_overlay_23__0219d9f8
#define g_EnemyTower_MotherShotVtable          DAT_overlay_23__0219da04
#define g_EnemyTower_MotherHoverParam0         DAT_overlay_23__0219da18
#define g_EnemyTower_MotherHoverParam1         DAT_overlay_23__0219da1c
#define g_EnemyTower_MotherHoverParam2         DAT_overlay_23__0219da20
#define g_EnemyTower_MotherHoverVtable         DAT_overlay_23__0219da2c
#define g_EnemyTower_MotherPatParam0           DAT_overlay_23__0219da40
#define g_EnemyTower_MotherPatParam1           DAT_overlay_23__0219da44
#define g_EnemyTower_MotherPatParam2           DAT_overlay_23__0219da48
#define g_EnemyTower_MotherPatParam3           DAT_overlay_23__0219da4c
#define g_EnemyTower_MotherPatParam4           DAT_overlay_23__0219da50
#define g_EnemyTower_MotherPatParam5           DAT_overlay_23__0219da54
#define g_EnemyTower_MotherPatPredTable        DAT_overlay_23__0219da58
#define g_EnemyTower_MotherPatStateTable       DAT_overlay_23__0219da70
#define g_EnemyTower_MotherPatExitTable        DAT_overlay_23__0219da80
#define g_EnemyTower_MotherEvalParams          DAT_overlay_23__0219dab8
#define g_EnemyTower_MotherEvalParam1          DAT_overlay_23__0219dabc
#define g_EnemyTower_MotherEvalParam2          DAT_overlay_23__0219dac0
#define g_EnemyTower_MotherEvalParam3          DAT_overlay_23__0219dac4
#define g_EnemyTower_MotherEvalParam4          DAT_overlay_23__0219dac8
#define g_EnemyTower_MotherEvalParam5          DAT_overlay_23__0219dacc
#define g_EnemyTower_MotherEvalRange0          DAT_overlay_23__0219dad0
#define g_EnemyTower_MotherEvalRange1          DAT_overlay_23__0219dad4
#define g_EnemyTower_MotherEvalRange2          DAT_overlay_23__0219dad8
#define g_EnemyTower_MotherEvalRange3          DAT_overlay_23__0219dadc
#define g_EnemyTower_MotherEvalParam10         DAT_overlay_23__0219dae0
#define g_EnemyTower_MotherMoveParam0          DAT_overlay_23__0219dae4
#define g_EnemyTower_MotherWarpRadiusA         DAT_overlay_23__0219dae8
#define g_EnemyTower_MotherWarpRadiusB         DAT_overlay_23__0219daec
#define g_EnemyTower_MotherMoveDur0            DAT_overlay_23__0219daf0
#define g_EnemyTower_MotherMoveDur1            DAT_overlay_23__0219daf4
#define g_EnemyTower_MotherMoveDur2            DAT_overlay_23__0219daf8
#define g_EnemyTower_MotherMoveDur3            DAT_overlay_23__0219dafc
#define g_EnemyTower_MotherMoveDur4            DAT_overlay_23__0219db00
#define g_EnemyTower_MotherMoveDur5            DAT_overlay_23__0219db04
#define g_EnemyTower_MotherMoveParam9          DAT_overlay_23__0219db08
#define g_EnemyTower_MotherGlideParams         DAT_overlay_23__0219db0c
#define g_EnemyTower_MotherGlideTimer0         DAT_overlay_23__0219db10
#define g_EnemyTower_MotherGlideTimer1         DAT_overlay_23__0219db14
#define g_EnemyTower_MotherGlideTimer2         DAT_overlay_23__0219db18
#define g_EnemyTower_MotherGlideTimer3         DAT_overlay_23__0219db1c
#define g_EnemyTower_MotherGlideTimer4         DAT_overlay_23__0219db20
#define g_EnemyTower_MotherGlideTimer5         DAT_overlay_23__0219db24
#define g_EnemyTower_MotherGlideParam7         DAT_overlay_23__0219db28
#define g_EnemyTower_MotherGlideParam8         DAT_overlay_23__0219db2c
#define g_EnemyTower_MotherGlideParam9         DAT_overlay_23__0219db30
#define g_EnemyTower_MotherGlideSpeed0         DAT_overlay_23__0219db34
#define g_EnemyTower_MotherGlideSpeed1         DAT_overlay_23__0219db38
#define g_EnemyTower_MotherGlideSpeed2         DAT_overlay_23__0219db3c
#define g_EnemyTower_MotherGlideSpeed3         DAT_overlay_23__0219db40
#define g_EnemyTower_MotherGlideParam14        DAT_overlay_23__0219db44
#define g_EnemyTower_MotherGlideParam15        DAT_overlay_23__0219db48
#define g_EnemyTower_MotherGlideParam16        DAT_overlay_23__0219db4c
#define g_EnemyTower_MotherGlideAccel0         DAT_overlay_23__0219db50
#define g_EnemyTower_MotherGlideAccel1         DAT_overlay_23__0219db54
#define g_EnemyTower_MotherGlideDistMin        DAT_overlay_23__0219db58
#define g_EnemyTower_MotherGlideDistMax        DAT_overlay_23__0219db5c
#define g_EnemyTower_MotherGlideVtable         DAT_overlay_23__0219db68
#define g_EnemyTower_MotherSlashVtable         DAT_overlay_23__0219db84
#define g_EnemyTower_MotherIdleVtable          DAT_overlay_23__0219dba0
#define g_EnemyTower_MotherBurstVtable         DAT_overlay_23__0219dbbc
#define g_EnemyTower_MotherFlinchVtable        DAT_overlay_23__0219dbd8
#define g_EnemyTower_MotherProjInitGuard       DAT_overlay_23__0219dc00
#define g_EnemyTower_MotherOrbInitGuard        DAT_overlay_23__0219dc04
#define g_EnemyTower_MotherHoverInitGuard      DAT_overlay_23__0219dc0c
#define g_EnemyTower_SinCosTableRaw            G_020ED83C
#define g_EnemyTower_MotherLungeParamsArr      G_overlay_23__0219d9c4
#define g_EnemyTower_MotherSpinParamRaw        UNK_overlay_23__0219d9a4

/* ---- ARM9 extern prototypes ---- */
extern int G9Math_Abs(int);
extern void * G10_HeapAllocArray(unsigned int, unsigned int, unsigned int, EnemyTowerOrbInitFn, EnemyTowerOrbInitFn);
extern void vec3_copy(void *, const void *);
extern int G10_FloorCheckValid(void *, int);
extern void * EnemyActor_Ctor(void *, unsigned int, unsigned int);
extern void vec3_set(void *, int, int, int);
extern void * StageActor_BaseDtorV5(void *);
extern int FieldRand_Mod(int);
extern void G10_Vec3Sub(void *, const void *, const void *);
extern void G8Vec3_NormalizeInPlace(void *);
extern void G8EnemyActor_SetPos(void *, const void *);
extern void G10_Vec3Add(void *, const void *, const void *);
extern void G10_ProjDescInit(void *);
extern void * G10_Vec3AddInPlace(void *, void *);
extern void * EffectPool_FindBone(void *, int);
extern void Actor_SpawnFootstepEffect(void *, int, int, int, int);
extern void G9Enemy_ShowDamageNumber(void *, int, int, int);
extern int G8EnemyActor_GetSpeed(void *);
extern void * G9Actor_GetModelSlot(void *, int);
extern void StageActor_UnlockFxBit(void *, int);
extern void StageActor_LockFxBit(void *, int);
extern unsigned int StageActor_RandRange(void *, unsigned int);
extern int EnemyAI_FindNearestTarget(void *, const void *);
extern void StageActor_SetStateFlagBit3(void *);
extern void StageActor_ClearStateFlagBit3(void *);
extern unsigned int StageActor_GetFloorStepHeight(void *);
extern void * StageStateHost_CtorA(void *);
extern void * StageStateHost_DtorB(void *);
#ifndef OV023_CUSTOM_QUEUE_NEXT
extern void StageStateMachine_QueueNext(void *, unsigned int);
#endif
extern void StageStateMachine_QueueDefault(void *);
extern int G8Actor_IsReadyForWarp(void *);
extern void StageEvent_StartTrack(void *, int, int, int, int);
extern int StageEventCtrl_GetTrackId(void *, int);
extern int StageEvent_TestTrackBit(void *, int, int);
extern void StageEvent_ClearTrackBit(void *, int, int);
extern int StageEvent_IsTrackEmpty(void *, int);
extern int G10_ModelGetJointTransform(void *, int, void *, void *);
extern void Upper4_StaticFxParam_Init(void *, int);
extern void ModelPartList_SetPartVisible(void *, int, int);
extern void ModelPartList_SetPartOffset(void *, int, const void *);
extern void G9EnemyPart_SetHitFlag(void *, int, int);
extern void ColliderList_SetSlotActive(void *, int, int);
extern void G9EnemyPart_SetGuardFlag(void *, int, int);
extern void * G10_ProjSpawnObject(void *, int, int);
extern void ActorFx_ReleaseSlot(void *);
extern void HandleObj_BindDestroyCb(void *, void *, void *, int);
extern void NITRO_V4_MtxIdentity33(void *);
extern void FbMtx33_RotX(void *, int, int);
extern void G10_MtxRotY33(void *, int, int);
extern void G9Mtx_RotZ33(void *, int, int);
extern void FbMtx33_Concat(void *, void *, void *);
#ifdef OV023_ARM_0205B0F0
#pragma thumb off
extern void FbMtx33_MultVec(void *, void *, void *);
#pragma thumb reset
#else
extern void FbMtx33_MultVec(void *, void *, void *);
#endif
#ifdef OV023_ARM_0205C86C
#pragma thumb off
extern int VecFx32_LengthV5(void *);
#pragma thumb reset
#else
extern int VecFx32_LengthV5(void *);
#endif
#ifdef OV023_ARM_0205C8CC
#pragma thumb off
extern void StageVec3_NormalizeHw(const void *, void *);
#pragma thumb reset
#else
extern void StageVec3_NormalizeHw(const void *, void *);
#endif
#ifdef OV023_ARM_0205CC08
#pragma thumb off
extern unsigned short FX_AcosIdx(int);
#pragma thumb reset
#else
extern unsigned short FX_AcosIdx(int);
#endif
extern int EffectPool_AllocSlot(void *, int, int, int);
extern void ColliderPool_ReleaseSlot(void *, int);
extern void ColliderPool_SetSlotPos(void *, int, const void *);
extern int ColliderPool_GetSlotState(void *, int);
#ifndef OV023_CUSTOM_FIELD_CACHE
extern void FieldCache_InsertOrUpdate(void *, int, int, const void *, int, int);
#endif
extern int ActionEntryPool_CountByKey(void *, int);
extern int FieldPropMgr_SpawnActor(void *, int, int, int);
extern void * HandleTable_ResolveObject(void *, int);
extern void FieldHandleTable_ReleaseEntry(void *, int);
extern int HandleTable_IsEmpty(void *);
extern int ItemSlot_IsValid(int);
extern int FieldActorId_IsValid(int);
extern int ActorSub_GetKind(void *);
extern void G8Vec3_ScaleFixed(void *, int);
extern int G8NetMode_GetLocalSlot(void *);
extern int GameConfig_IsLocalPlayerContext(void *);
extern void * PartyMgr_GetMemberActor(int);
extern int TargetQuery_TestRangeCone(void *);
extern int G10_ActorGetWorldPos(int, void *);
extern void * G8Party_GetSlotActor(int);
extern int ActorQuery_IsValidTargetId(int);
extern int EnemyAI_SelectBestTarget(void *);
extern int FieldActor_FindNearestOther(int, void *);
#ifndef OV023_CUSTOM_RAND_RANGE
extern void SaveUtil_RandInRange(void *, const void *, const void *);
#endif
extern void PartyScore_Reset(void *);
extern void * SubHud_GetGlobalContext(void);
extern void SubHud_CalcSpatialAudio(short *, void *, void *, int);
extern void CurveSpline_ScaleVec3InPlace(void *, const void *);
extern void * psz_new(unsigned int);
extern void * psz_new_array(unsigned int);
extern void psz_delete(void *);
extern void psz_delete_buf(void *);
extern void Math_RotateVecY(void *, int);
extern void Fx32_MulToDst(void *, const void *, const void *);
extern void Fx32_MulInPlace(void *, const void *);
extern void Fx32_DivPtr(void *, const void *, const void *);
extern void Fx32_AbsToDst(void *, const void *);
extern unsigned int NetSession_SendPacket(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);

/* ---- ov023 internal extern prototypes ---- */
#ifndef OV_SELF_02198068
extern void EnemyTower_RappyMarkEscaped(void *);
#endif
#ifndef OV_SELF_02198150
extern void EnemyTower_RappySendTargetPkt(const void *, int);
#endif
#ifndef OV_SELF_02198190
extern void *EnemyTower_RappyAiCtor(void *);
#endif
#ifndef OV_SELF_02198204
extern void *EnemyTower_RappyAmbushStateCtor(void *);
#endif
#ifndef OV_SELF_02198218
extern void *EnemyTower_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02198228
extern void *EnemyTower_RappyFleeStateCtor(void *);
#endif
#ifndef OV_SELF_0219823C
extern void *EnemyTower_RappyFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02198250
extern void *EnemyTower_RappyRoamStateCtor(void *);
#endif
#ifndef OV_SELF_0219838C
extern int EnemyTower_RappyAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_02198398
extern void EnemyTower_RappyAiSelectTarget(void *);
#endif
#ifndef OV_SELF_02198444
extern void EnemyTower_RappyAiSetTarget(void *, int);
#endif
#ifndef OV_SELF_02198AF4
extern void EnemyTower_RappyRoamStartIdle(void *);
#endif
#ifndef OV_SELF_02198B20
extern void EnemyTower_RappyRoamTickIdle(void *);
#endif
#ifndef OV_SELF_02198B50
extern void EnemyTower_RappyRoamStartWalk(void *);
#endif
#ifndef OV_SELF_02198B80
extern void EnemyTower_RappyRoamTickWalk(void *);
#endif
#ifndef OV_SELF_02198DA8
extern void EnemyTower_RappyRoamStartAlert(void *);
#endif
#ifndef OV_SELF_02198DD4
extern void EnemyTower_RappyRoamTickAlert(void *);
#endif
#ifndef OV_SELF_02198E38
extern unsigned int EnemyTower_BoomaTurnToward(void *, const void *, int);
#endif
#ifndef OV_SELF_02198FB0
extern void *EnemyTower_BoomaAiCtor(void *);
#endif
#ifndef OV_SELF_0219904C
extern void *EnemyTower_BoomaSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02199060
extern void *EnemyTower_BoomaIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02199074
extern void *EnemyTower_BoomaWanderStateCtor(void *);
#endif
#ifndef OV_SELF_02199088
extern void *EnemyTower_BoomaChaseStateCtor(void *);
#endif
#ifndef OV_SELF_0219909C
extern void *EnemyTower_BoomaSwipeStateCtor(void *);
#endif
#ifndef OV_SELF_021990B0
extern void *EnemyTower_BoomaFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_021990C4
extern void *EnemyTower_BoomaDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219933C
extern int EnemyTower_BoomaAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_02199A2C
extern void *EnemyTower_MotherCtor(void *, int, int);
#endif
#ifndef OV_SELF_02199B74
extern void EnemyTower_MotherSpawnAttack(void *, unsigned int);
#endif
#ifndef OV_SELF_02199D30
extern void EnemyTower_MotherAimTargetPos(void *);
#endif
#ifndef OV_SELF_02199E00
extern void EnemyTower_MotherSendTargetPkt(const void *, int, int);
#endif
#ifndef OV_SELF_02199E40
extern void EnemyTower_MotherInitPktHeader(void *);
#endif
#ifndef OV_SELF_02199E50
extern void *EnemyTower_MotherFillPktMeta(void *, unsigned int, unsigned char);
#endif
#ifndef OV_SELF_02199E74
extern void EnemyTower_MotherSendMovePkt(const void *, const void *);
#endif
#ifndef OV_SELF_02199EDC
extern void *EnemyTower_MotherAiCtor(void *);
#endif
#ifndef OV_SELF_02199FF8
extern void *EnemyTower_MotherSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219A00C
extern void *EnemyTower_MotherFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219A020
extern void *EnemyTower_MotherDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219A034
extern void *EnemyTower_MotherIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219A048
extern void *EnemyTower_MotherSweepStateCtor(void *);
#endif
#ifndef OV_SELF_0219A05C
extern void *EnemyTower_MotherHoverStateCtor(void *);
#endif
#ifndef OV_SELF_0219A070
extern void *EnemyTower_MotherLungeStateCtor(void *);
#endif
#ifndef OV_SELF_0219A084
extern void *EnemyTower_MotherShotStateCtor(void *);
#endif
#ifndef OV_SELF_0219A098
extern void *EnemyTower_MotherGlideStateCtor(void *);
#endif
#ifndef OV_SELF_0219A0AC
extern void *EnemyTower_MotherSlashStateCtor(void *);
#endif
#ifndef OV_SELF_0219A0C0
extern void *EnemyTower_MotherWarpStateCtor(void *);
#endif
#ifndef OV_SELF_0219A0D4
extern void *EnemyTower_MotherSpinStateCtor(void *);
#endif
#ifndef OV_SELF_0219A0E8
extern void *EnemyTower_MotherBurstStateCtor(void *);
#endif
#ifndef OV_SELF_0219A364
extern int EnemyTower_MotherAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_0219A440
extern void EnemyTower_MotherOrbPoolInit(void *);
#endif
#ifndef OV_SELF_0219A48C
extern void EnemyTower_MotherOrbSlotReset(void *);
#endif
#ifndef OV_SELF_0219A4D8
extern void EnemyTower_MotherOrbPoolUpdate(void *);
#endif
#ifndef OV_SELF_0219A5D0
extern void EnemyTower_MotherOrbPoolCleanup(void *);
#endif
#ifndef OV_SELF_0219A628
extern void *EnemyTower_MotherOrbPoolAlloc(void *);
#endif
#ifndef OV_SELF_0219A664
extern void EnemyTower_MotherOrbSpawn(void *, int);
#endif
#ifndef OV_SELF_0219A808
extern int EnemyTower_MotherOrbCalcBoneMtx(void *, void *, void *, int);
#endif
#ifndef OV_SELF_0219AF6C
extern void EnemyTower_MotherSpinAimTarget(void *);
#endif
#ifndef OV_SELF_0219AFF0
extern void EnemyTower_MotherSpinStepMove(void *);
#endif
#ifndef OV_SELF_0219B3E0
extern void *EnemyTower_Fx32SubToDst(void *, const void *, const void *);
#endif
#ifndef OV_SELF_0219B400
extern void EnemyTower_Fx32CopySlot(void *, const void *);
#endif
#ifndef OV_SELF_0219BA38
extern void *EnemyTower_MotherPatCtrlInit(void *);
#endif
#ifndef OV_SELF_0219BA48
extern void EnemyTower_MotherPatCtrlUpdate(void *);
#endif
#ifndef OV_SELF_0219BC08
extern void EnemyTower_MotherPatCtrlDtor(void *);
#endif
#ifndef OV_SELF_0219BC60
extern void EnemyTower_MotherSelectTarget(void *);
#endif
#ifndef OV_SELF_0219BD14
extern unsigned int EnemyTower_MotherResolveStance(void *);
#endif
#ifndef OV_SELF_0219BD78
extern int EnemyTower_MotherIsLocalHost(void *);
#endif
#ifndef OV_SELF_0219BD88
extern int EnemyTower_MotherHasPendingStance(void *);
#endif
#ifndef OV_SELF_0219BE08
extern void *EnemyTower_MotherInitActionPair(void *, unsigned int);
#endif
#ifndef OV_SELF_0219C058
extern void EnemyTower_MotherInitConeQuery(void *);
#endif
#ifndef OV_SELF_0219C084
extern void EnemyTower_MotherQuerySetMinDist(void *, int);
#endif
#ifndef OV_SELF_0219C0B0
extern void EnemyTower_MotherQuerySetMaxDist(void *, int);
#endif
#ifndef OV_SELF_0219C168
extern void EnemyTower_MotherResetMoveCmd(void *);
#endif
#ifndef OV_SELF_0219C358
extern void EnemyTower_MotherPickNextMove(void *);
#endif
#ifndef OV_SELF_0219C3E4
extern void EnemyTower_MotherFindWarpPoint(void *);
#endif
#ifndef OV_SELF_0219C490
extern void EnemyTower_MotherQueueInit(void *);
#endif
#ifndef OV_SELF_0219C574
extern void EnemyTower_MotherQueueDtor(void *);
#endif
#ifndef OV_SELF_0219C5C4
extern void EnemyTower_MotherQueueDispatch(void *);
#endif
#ifndef OV_SELF_0219C6D4
extern void EnemyTower_MotherGlideStartSwing(void *);
#endif
#ifndef OV_SELF_0219C70C
extern void EnemyTower_MotherGlideTickTimer(void *);
#endif
#ifndef OV_SELF_0219C868
extern void EnemyTower_MotherGlideTickSwing(void *);
#endif
#ifndef OV_SELF_0219C8DC
extern void EnemyTower_MotherGlideStepMove(void *);
#endif
#ifndef OV_SELF_0219CB54
extern void EnemyTower_MotherApplyPosDelta(void *, const void *);
#endif
#ifndef OV_SELF_0219CB84
extern void EnemyTower_MotherGlideSteerYaw(void *);
#endif

/* ---- ARM9 & ov023 global extern declarations ---- */
extern unsigned char g_EnemyTower_StaticFxInitThumb[];
extern unsigned char g_EnemyTower_IsLocalHostThumb[];
extern unsigned char g_EnemyTower_GetActorPosThumb[];
#ifndef OV023_CUSTOM_INVALID_HANDLES
extern unsigned int g_EnemyTower_InvalidPropHandle;
extern int g_EnemyTower_InvalidColliderSlot;
#endif
extern const short g_EnemyTower_SinCosTable[];
extern unsigned char g_EnemyTower_SinCosTableRaw[];
extern const short g_EnemyTower_SinCosTableCos[];
extern unsigned char g_EnemyTower_StateBaseVtable[];
#ifndef OV023_CUSTOM_ZERO_VEC3
extern const EnemyTowerVec3 g_EnemyTower_ZeroVec3;
#else
extern unsigned char g_EnemyTower_ZeroVec3[];
#endif
#ifndef OV023_CUSTOM_ZERO_FX
extern int g_EnemyTower_ZeroFx;
#elif defined(OV023_ZERO_FX_BOX)
extern EnemyTowerFxBox g_EnemyTower_ZeroFx;
#endif
extern unsigned char *g_EnemyTower_LocalPlayerPtr;
extern char *g_EnemyTower_EnemyPoolMgr;
#ifndef OV023_CUSTOM_GAME_CONFIG
extern unsigned char g_EnemyTower_GameConfig[];
#endif
extern unsigned long long g_EnemyTower_RngState[3];
extern int g_EnemyTower_MotherHoverParamsArr[];
extern int g_EnemyTower_MotherLungeParamsArr[];
extern int g_EnemyTower_MotherSpinParamRaw[];
extern unsigned char g_EnemyTower_RappySetTargetThumb[];
extern unsigned char g_EnemyTower_MotherProjCallbackThumb[];
extern unsigned char g_EnemyTower_MotherOrbCtorThumb[];
extern unsigned char g_EnemyTower_MotherSetTargetThumb[];
extern const int g_EnemyTower_MotherPartOffsetTable[];
extern const int g_EnemyTower_MotherAttackFxIds[];
extern const int g_EnemyTower_MotherAttackBoneIds[];
extern const int g_EnemyTower_MotherAttackKinds[];
extern const int g_EnemyTower_MotherOrbBoneIds[];
extern const EnemyTowerRot16 g_EnemyTower_MotherOrbRotOffsets[];
extern int g_EnemyTower_MotherMoveWeightTable[];
extern int g_EnemyTower_RappyRetargetTime;
extern unsigned char g_EnemyTower_RappyAiVtable[];
extern int g_EnemyTower_RappyAmbushParams[];
extern int g_EnemyTower_RappyAmbushRadius;
extern int g_EnemyTower_RappyAmbushDelayMax;
extern int g_EnemyTower_RappyAmbushDelayMin;
extern unsigned char g_EnemyTower_RappyAmbushVtable[];
extern int g_EnemyTower_RappyFleeParams[];
extern int g_EnemyTower_RappyFleeSpeed;
extern unsigned char g_EnemyTower_RappyFleeVtable[];
extern unsigned char g_EnemyTower_RappyFlinchVtable[];
extern int g_EnemyTower_RappyRoamStopDistSq;
extern int g_EnemyTower_RappyRoamStopDist;
extern int g_EnemyTower_RappyRoamMoveSpeed;
extern unsigned char g_EnemyTower_RappyRoamVtable[];
extern int g_EnemyTower_RappyExtraParam0;
extern int g_EnemyTower_RappyExtraParam1;
extern int g_EnemyTower_RappyExtraParam2;
extern int g_EnemyTower_RappyExtraParam3;
extern unsigned char g_EnemyTower_BoomaActorVtable[];
extern int g_EnemyTower_BoomaRangeParams[];
extern int g_EnemyTower_BoomaRangeParam1;
extern int g_EnemyTower_BoomaRangeParam2;
extern int g_EnemyTower_BoomaRangeParam3;
extern unsigned char g_EnemyTower_BoomaAiVtable[];
extern unsigned char g_EnemyTower_BoomaSpawnVtable[];
extern int g_EnemyTower_BoomaSwipeParams[];
extern int g_EnemyTower_BoomaSwipeParam1;
extern int g_EnemyTower_BoomaSwipeParam2;
extern int g_EnemyTower_BoomaSwipeParam3;
extern int g_EnemyTower_BoomaSwipeParam4;
extern unsigned char g_EnemyTower_BoomaSwipeVtable[];
extern int g_EnemyTower_BoomaWanderOuterR;
extern int g_EnemyTower_BoomaWanderInnerRSq;
extern int g_EnemyTower_BoomaWanderInnerR;
extern int g_EnemyTower_BoomaWanderOuterRSq;
extern EnemyTowerVec3 g_EnemyTower_BoomaWanderOffset;
extern unsigned char g_EnemyTower_BoomaWanderVtable[];
extern unsigned char g_EnemyTower_BoomaFlinchVtable[];
extern unsigned char g_EnemyTower_BoomaDeathVtable[];
extern int g_EnemyTower_BoomaChaseStopDist;
extern int g_EnemyTower_BoomaChaseParam1;
extern int g_EnemyTower_BoomaChaseParam2;
extern int g_EnemyTower_BoomaChaseParam3;
extern unsigned char g_EnemyTower_BoomaChaseVtable[];
extern unsigned char g_EnemyTower_BoomaIdleVtable[];
extern int g_EnemyTower_MotherProjHeight;
extern unsigned char g_EnemyTower_MotherActorVtable[];
extern unsigned char g_EnemyTower_MotherAiVtable[];
extern unsigned char g_EnemyTower_MotherSpawnVtable[];
extern unsigned char g_EnemyTower_MotherDeathVtable[];
extern int g_EnemyTower_MotherOrbParams[];
extern int g_EnemyTower_MotherOrbSpeed;
extern int g_EnemyTower_MotherOrbLife;
extern EnemyTowerVec3 g_EnemyTower_MotherOrbForwardVec;
extern const EnemyTowerVec3 g_EnemyTower_MotherOrbLocalOff0[];
extern EnemyTowerVec3 g_EnemyTower_MotherOrbLocalOff1;
extern EnemyTowerVec3 g_EnemyTower_MotherOrbLocalOff2;
extern EnemyTowerVec3 g_EnemyTower_MotherOrbLocalOff3;
extern int g_EnemyTower_MotherSweepParam0;
extern int g_EnemyTower_MotherSweepParam1;
extern int g_EnemyTower_MotherSweepParam2;
extern unsigned char g_EnemyTower_MotherSweepVtable[];
extern unsigned char g_EnemyTower_MotherWarpVtable[];
extern int g_EnemyTower_MotherSpinSpeed;
extern unsigned char g_EnemyTower_MotherSpinVtable[];
extern int g_EnemyTower_MotherLungeParam0;
extern int g_EnemyTower_MotherLungeParam1;
extern int g_EnemyTower_MotherLungeParam2;
extern int g_EnemyTower_MotherLungeParam3;
extern int g_EnemyTower_MotherLungeParam4;
extern unsigned char g_EnemyTower_MotherLungeVtable[];
extern int g_EnemyTower_MotherShotParam0;
extern int g_EnemyTower_MotherShotParam1;
extern unsigned char g_EnemyTower_MotherShotVtable[];
extern int g_EnemyTower_MotherHoverParam0;
extern int g_EnemyTower_MotherHoverParam1;
extern int g_EnemyTower_MotherHoverParam2;
extern unsigned char g_EnemyTower_MotherHoverVtable[];
extern int g_EnemyTower_MotherPatParam0;
extern int g_EnemyTower_MotherPatParam1;
extern int g_EnemyTower_MotherPatParam2;
extern int g_EnemyTower_MotherPatParam3;
extern int g_EnemyTower_MotherPatParam4;
extern int g_EnemyTower_MotherPatParam5;
extern int g_EnemyTower_MotherEvalParams[];
extern int g_EnemyTower_MotherEvalParam1;
extern int g_EnemyTower_MotherEvalParam2;
extern int g_EnemyTower_MotherEvalParam3;
extern int g_EnemyTower_MotherEvalParam4;
extern int g_EnemyTower_MotherEvalParam5;
extern int g_EnemyTower_MotherEvalRange0;
extern int g_EnemyTower_MotherEvalRange1;
extern int g_EnemyTower_MotherEvalRange2;
extern int g_EnemyTower_MotherEvalRange3;
extern int g_EnemyTower_MotherEvalParam10;
extern int g_EnemyTower_MotherMoveParam0;
extern int g_EnemyTower_MotherWarpRadiusA;
extern int g_EnemyTower_MotherWarpRadiusB;
#ifndef OV023_CUSTOM_MOVE_DURS
extern int g_EnemyTower_MotherMoveDur0;
#endif
#ifndef OV023_CUSTOM_MOVE_DURS
extern int g_EnemyTower_MotherMoveDur1;
#endif
#ifndef OV023_CUSTOM_MOVE_DURS
extern int g_EnemyTower_MotherMoveDur2;
#endif
#ifndef OV023_CUSTOM_MOVE_DURS
extern int g_EnemyTower_MotherMoveDur3;
#endif
#ifndef OV023_CUSTOM_MOVE_DURS
extern int g_EnemyTower_MotherMoveDur4;
#endif
#ifndef OV023_CUSTOM_MOVE_DURS
extern int g_EnemyTower_MotherMoveDur5;
#endif
extern int g_EnemyTower_MotherMoveParam9;
#ifndef OV023_CUSTOM_GLIDE_PARAMS
extern int g_EnemyTower_MotherGlideParams[];
#elif defined(OV023_GLIDE_PARAMS_BOX)
extern EnemyTowerGlideTable g_EnemyTower_MotherGlideParams;
#endif
extern int g_EnemyTower_MotherGlideTimer0;
extern int g_EnemyTower_MotherGlideTimer1;
extern int g_EnemyTower_MotherGlideTimer2;
extern int g_EnemyTower_MotherGlideTimer3;
extern int g_EnemyTower_MotherGlideTimer4;
extern int g_EnemyTower_MotherGlideTimer5;
extern int g_EnemyTower_MotherGlideParam7;
extern int g_EnemyTower_MotherGlideParam8;
extern int g_EnemyTower_MotherGlideParam9;
extern int g_EnemyTower_MotherGlideSpeed0;
extern int g_EnemyTower_MotherGlideSpeed1;
extern int g_EnemyTower_MotherGlideSpeed2;
extern int g_EnemyTower_MotherGlideSpeed3;
extern int g_EnemyTower_MotherGlideParam14;
extern int g_EnemyTower_MotherGlideParam15;
extern int g_EnemyTower_MotherGlideParam16;
extern int g_EnemyTower_MotherGlideAccel0;
extern int g_EnemyTower_MotherGlideAccel1;
extern int g_EnemyTower_MotherGlideDistMin;
extern int g_EnemyTower_MotherGlideDistMax;
extern unsigned char g_EnemyTower_MotherGlideVtable[];
extern unsigned char g_EnemyTower_MotherSlashVtable[];
extern unsigned char g_EnemyTower_MotherIdleVtable[];
extern unsigned char g_EnemyTower_MotherBurstVtable[];
extern unsigned char g_EnemyTower_MotherFlinchVtable[];
extern unsigned int g_EnemyTower_MotherProjInitGuard;
extern unsigned int g_EnemyTower_MotherOrbInitGuard[];
extern unsigned int g_EnemyTower_MotherHoverInitGuard;

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
class EnemyTowerPacketScope {};
typedef void (EnemyTowerPacketScope::*EnemyTowerPacketAction)(const signed char *);

struct EnemyTowerRewardPlayer {
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual unsigned int reward(unsigned int);
};

struct EnemyTowerVecFx32 {
    int x;
    int y;
    int z;
};

struct EnemyTowerVec3Cpp : public EnemyTowerVecFx32 {
    inline EnemyTowerVec3Cpp() {}
    inline EnemyTowerVec3Cpp(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline EnemyTowerVec3Cpp operator-(const EnemyTowerVec3Cpp &other) const {
        return EnemyTowerVec3Cpp(x - other.x, y - other.y, z - other.z);
    }
    inline EnemyTowerVec3Cpp operator+(const EnemyTowerVec3Cpp &other) const {
        EnemyTowerVec3Cpp out;
        out.x = x + other.x;
        out.y = y + other.y;
        out.z = z + other.z;
        return out;
    }
};

struct EnemyTowerVec3LenCpp {
    int x;
    int y;
    int z;
    inline int len_sq() const {
        long long zz = (long long)z * z;
        long long xx = (long long)x * x;
        long long yy = (long long)y * y;
        return (int)((zz + 0x800) >> 12) + ((int)((xx + 0x800) >> 12) + (int)((yy + 0x800) >> 12));
    }
};

struct EnemyTowerVec3UnionCpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyTowerVec3UnionCpp() {}
    inline EnemyTowerVec3UnionCpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
    inline int len_sq() const {
        long long zz = (long long)z * z;
        long long xx = (long long)x * x;
        long long yy = (long long)y * y;
        return (int)((zz + 0x800) >> 12) + ((int)((xx + 0x800) >> 12) + (int)((yy + 0x800) >> 12));
    }
};

struct EnemyTowerVec3PodUnion {
    union {
        struct { int x, y, z; };
        int v[3];
    };
};

struct EnemyTowerConeQueryCpp {
    int                    id;
    int                    minimum;
    int                    maximum;
    EnemyTowerVec3PodUnion position;
    unsigned short         yaw;
    unsigned short         angle;
    unsigned int           flags;
};

struct EnemyTowerAmbushActor {
    char              pad_00[0xc];
    int               id;
    char              pad_10[0x28];
    EnemyTowerVec3Cpp pos;
};

struct EnemyTowerAmbushPlayer {
    char              pad_00[0x9c];
    EnemyTowerVec3Cpp pos;
};

struct EnemyTowerAmbushState {
    int                    vtable_word;
    EnemyTowerAmbushActor *actor;
    void                  *owner;
    int                    phase;
    int                    timer;
};

struct EnemyTowerFixed {
    int v;
    inline int operator<(const EnemyTowerFixed &o) const { if (v < o.v) return 1; return 0; }
    inline int operator<=(const EnemyTowerFixed &o) const { if (v <= o.v) return 1; return 0; }
    inline int operator>(const EnemyTowerFixed &o) const { if (v > o.v) return 1; return 0; }
    inline int operator>=(const EnemyTowerFixed &o) const { if (v >= o.v) return 1; return 0; }
    inline int operator!=(const EnemyTowerFixed &o) const { if (v != o.v) return 1; return 0; }
    inline int operator==(const EnemyTowerFixed &o) const { if (v == o.v) return 1; return 0; }
};

struct EnemyTowerFleeActor {
    unsigned char     pad_00[0x38];
    EnemyTowerVec3Cpp pos;
    unsigned short    yaw;
    unsigned char     pad_46[0x4e];
    unsigned int      flags;
};

struct EnemyTowerFleeState {
    int                  vtable_word;
    EnemyTowerFleeActor *actor;
    int                  owner_slot;
    int                  phase;
    EnemyTowerFixed      timer;
    unsigned short       desired;
    unsigned short       pad_16;
    EnemyTowerVec3Cpp    dir;
};

struct EnemyTowerFxVal {
    int v;
    EnemyTowerFxVal() {}
    operator int() const { return v; }
};

struct EnemyTowerOrbRec {
    int pad_00[7];
    int prop_handle;
    int col_handle;
    unsigned int flags;
};

struct EnemyTowerOrbMgr {
    unsigned int pad_00[54];
    EnemyTowerOrbRec *recs;
    int count;
};

struct EnemyTowerShotActor {
    unsigned char        pad_00[0x38];
    EnemyTowerVec3LenCpp pos;
    unsigned short       yaw;
};

struct EnemyTowerShotState {
    int                  pad_00;
    EnemyTowerShotActor *actor;
    void                *owner;
};

struct EnemyTowerPatCtrlActor;
typedef int  (EnemyTowerPatCtrlActor::*EnemyTowerPatPredFn)();
typedef void (EnemyTowerPatCtrlActor::*EnemyTowerPatStateFn)();

struct EnemyTowerPatStateEntry {
    EnemyTowerPatStateFn enter;
    EnemyTowerPatStateFn update;
    EnemyTowerPatStateFn exit;
};

struct EnemyTowerPatCtrlActor {
    virtual void dummy();
    unsigned char pad_00[0x60];
    int target_id;
    int cur_stance;
    int next_target_id;
    int next_stance;
    int state_kind;
    int stance_timer;
    int sync_pending;
    unsigned char pad_80[0x6c];
    int active_slot;

    int has_next() const { return OV_BOOL_TEST(next_stance != -1); }
    int has_curr() const { return OV_BOOL_TEST(cur_stance != -1); }
};

class EnemyTowerPatExitObj;
typedef void (EnemyTowerPatExitObj::*EnemyTowerPatExitFn)();

struct EnemyTowerPatExitEntry {
    EnemyTowerPatExitFn exit;
    int pad[4];
};

class EnemyTowerPatExitObj {
public:
    unsigned int pad[25];
    int prev;
    OvVs32 state;
};

struct EnemyTowerQueueDispatchSub {
    int    active_seq;
    OvVs32 step_idx;
};

struct EnemyTowerQueueDispatchHost {
    int                        pad_00[2];
    int                        cur_state;
    int                        queued_state;
    int                        default_state;
    int                        pad_14[52];
    int                       *seq_table;
    int                        seq_count;
    EnemyTowerQueueDispatchSub sub;
};

struct EnemyTowerGlideMoveActor {
    unsigned char  pad_00[0x38];
    EnemyTowerVec3 pos;
};

struct EnemyTowerGlideMoveState {
    int                       vtable_word;
    EnemyTowerGlideMoveActor *actor;
    int                       host_slot;
    EnemyTowerVec3            center;
    unsigned char             pad_18[0x1c];
    EnemyTowerFixed           target_dist;
    EnemyTowerFixed           radial_vel;
    EnemyTowerFixed           radial_cap;
    EnemyTowerFixed           radial_goal;
    EnemyTowerFixed           radial_drag;
    EnemyTowerFixed           radial_accel;
    int                       strafe_dir;
    EnemyTowerFixed           side_vel;
    EnemyTowerFixed           side_cap;
    EnemyTowerFixed           side_goal;
    EnemyTowerFixed           side_drag;
    EnemyTowerFixed           side_accel;
};

extern "C" {
extern EnemyTowerPacketAction g_EnemyTower_RappyPacketTable[];
extern EnemyTowerPacketAction g_EnemyTower_BoomaPacketTable[];
extern EnemyTowerPacketAction g_EnemyTower_MotherPacketTable[];
extern EnemyTowerPatPredFn g_EnemyTower_MotherPatPredTable[];
extern EnemyTowerPatStateEntry g_EnemyTower_MotherPatStateTable[];
extern EnemyTowerPatExitEntry g_EnemyTower_MotherPatExitTable[];
#ifdef OV023_USE_VEC_NORMALIZE_CPP
extern EnemyTowerVec3UnionCpp Vec3Fx_CopyNormalize(const EnemyTowerVec3UnionCpp &);
#endif
#ifdef OV023_CUSTOM_ZERO_FX
extern EnemyTowerFixed g_EnemyTower_ZeroFx;
#endif
#ifdef OV023_CUSTOM_GLIDE_PARAMS
extern EnemyTowerFixed g_EnemyTower_MotherGlideParams[];
#endif
#ifdef OV023_CUSTOM_MOVE_DURS
extern EnemyTowerFxVal g_EnemyTower_MotherMoveDur0;
extern EnemyTowerFxVal g_EnemyTower_MotherMoveDur1;
extern EnemyTowerFxVal g_EnemyTower_MotherMoveDur2;
extern EnemyTowerFxVal g_EnemyTower_MotherMoveDur3;
extern EnemyTowerFxVal g_EnemyTower_MotherMoveDur4;
extern EnemyTowerFxVal g_EnemyTower_MotherMoveDur5;
extern EnemyTowerFxVal SaveUtil_RandInRange(const EnemyTowerFxVal *, const EnemyTowerFxVal *);
#endif
}
#endif

#endif /* PSZ_OV023_H */
