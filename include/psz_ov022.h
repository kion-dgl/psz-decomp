/* Readable-layer structs, constants, and symbol bridges for overlay ov022
 * (BossMech -- Chaos & Mobius and Humilias mech boss AI, 3x3 arena floor
 * grid hazards, projectile manager, stage phase host, and network sync).
 */
#ifndef PSZ_OV022_H
#define PSZ_OV022_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif
/* ---- Boss species & arena constants ---- */
#define BOSSMECH_KIND_CHAOS_MOBIUS  63
#define BOSSMECH_KIND_CHAOS         64
#define BOSSMECH_KIND_HUMILIAS      65
#define BOSSMECH_GRID_CELL_COUNT    9
#define BOSSMECH_PROJ_POOL_CAP      20
#define BOSSMECH_CORE_STATE_COUNT   13
#define BOSSMECH_MOBIUS_STATE_COUNT 14
#define BOSSMECH_CHAOS_STATE_COUNT  17

/* ---- Codegen-neutral accessors & function-pointer helpers ---- */
typedef int  (*BossMechHostCheckFn)(void *);
typedef void (*BossMechStatePacketFn)(void *, int, const void *);
typedef void (*BossMechVcall1Fn)(void *, int);
typedef void (*BossMechVcallPtrFn)(void *, void *);
typedef void (*BossMechVcall0Fn)(void *);

#define BOSSMECH_VEC3_AT(p, off)          (*(BossMechVec3 *)((char *)(p) + (off)))
#define BOSSMECH_VEC3_PTR(p, off)         ((BossMechVec3 *)((char *)(p) + (off)))
#define BOSSMECH_CVEC3_AT(p, off)         (*(const BossMechVec3 *)((const char *)(p) + (off)))
#define BOSSMECH_S32_IDX(p, base, step)   (*(int *)(((unsigned char *)(p) + (base)) + (step)))
#define BOSSMECH_COPY_HANDLE(dst, src)    (*(BossMechHandleSlot *)(dst) = *(const BossMechHandleSlot *)&(src))
#define BOSSMECH_CALL_THUMB_STATE(sym, obj, st, pkt) \
    (((BossMechStatePacketFn)((unsigned int)(sym) + 0u))((obj), (st), (pkt)))
#define BOSSMECH_CALL_THUMB_HOST(sym, arg) \
    (((BossMechHostCheckFn)((unsigned int)(sym) + 0u))((void *)((unsigned int)(arg) + 0u)))
#define BOSSMECH_VCALL0(obj, slot)        (((BossMechVcall0Fn *)(*(unsigned int **)(obj)))[(slot)]((obj)))
#define BOSSMECH_VCALL1_INT(obj, slot, a) (((BossMechVcall1Fn *)(*(unsigned int **)(obj)))[(slot)]((obj), (a)))
#define BOSSMECH_VCALL1_PTR(obj, slot, a) (((BossMechVcallPtrFn *)(*(unsigned int **)(obj)))[(slot)]((obj), (a)))
#define BOSSMECH_VOLATILE_VEC3_X(v)       (((BossMechVolatileVec3 *)(v))->x)
#define BOSSMECH_FX_HALF_ROUND            2048
#define BOSSMECH_TO_FX(v)                 ((int)(((v) > 0) ? (0.5f + (float)((v) << 12)) : ((float)((v) << 12) - 0.5f)))

typedef enum BossMechFlagEnum {
    BOSSMECH_E0    = 0,
    BOSSMECH_E1    = 1,
    BOSSMECH_E_INT = 0x10000
} BossMechFlagEnum;

/* ---- Core data structures ---- */
typedef struct BossMechVec3 {
    int x;
    int y;
    int z;
} BossMechVec3;

typedef volatile BossMechVec3 BossMechVolatileVec3;

typedef struct BossMechPair {
    unsigned int x;
    unsigned int y;
} BossMechPair;

typedef volatile BossMechPair BossMechVolatilePair;
typedef volatile signed char  BossMechVolatileS8;

typedef struct BossMechHandleSlot {
    unsigned int val;
} BossMechHandleSlot;

typedef struct BossMechMat43 {
    int m[12];
} BossMechMat43;

typedef struct BossMechMat33 {
    int m[9];
} BossMechMat33;

typedef struct BossMechGridSlot {
    int mode;
    int timer;
    int delay;
    int handle;
    unsigned int mask;
    signed char prev_occ;
    signed char cur_occ;
    unsigned char pad[2];
} BossMechGridSlot;

typedef struct BossMechGridCell {
    unsigned char pad0[0x14];
    signed char prev_occ;
    signed char cur_occ;
    unsigned char pad1[2];
} BossMechGridCell;

typedef struct BossMechCoreGridObj {
    unsigned char pad0[0x5c];
    BossMechGridCell cells[9];
    signed char trap_active;
    signed char trap_elem;
    unsigned char pad1[0x0a];
    int grid_timer;
} BossMechCoreGridObj;

typedef struct BossMechRippleObj {
    char pad0[0x10];
    int pos[3];
    char pad1[0x12c];
    int timer;
} BossMechRippleObj;

typedef struct BossMechFxEntry {
    int a;
    int b;
    int c;
} BossMechFxEntry;

typedef struct BossMechBoltDesc {
    int kind;
    int id;
    BossMechVec3 pos;
    BossMechVec3 vel;
    int scale;
} BossMechBoltDesc;

typedef struct BossMechAuraDesc {
    unsigned short ids[7];
    int a16;
    int a20;
    int rate;
    unsigned int flags;
    BossMechVec3 position;
    BossMechVec3 scale;
    short rotation[4];
    int v64;
    int v68;
    int v72;
    int v76;
    int v80;
    int kind;
    int owner;
    int v92;
    int v96;
} BossMechAuraDesc;

typedef struct BossMechPacket16 {
    int a;
    int b;
    int c;
    signed char d[4];
} BossMechPacket16;

typedef struct BossMechPacket16V {
    unsigned char header[4];
    int sender;
    unsigned char padding[4];
    BossMechVolatileS8 value[4];
} BossMechPacket16V;

typedef struct BossMechPacket20 {
    unsigned char header[4];
    int sender;
    unsigned char padding[4];
    signed char value[8];
} BossMechPacket20;

typedef struct BossMechCoords4 {
    signed char x;
    signed char y;
    unsigned char z;
    signed char w;
} BossMechCoords4;

typedef struct BossMechPrng64 {
    unsigned long long state;
    unsigned long long multiplier;
    unsigned long long increment;
} BossMechPrng64;

typedef struct BossMechDifficultyRow {
    unsigned char pad[8];
    signed char a[6];
    signed char b[6];
} BossMechDifficultyRow;

typedef struct BossMechRawStateTable {
    int words[256];
} BossMechRawStateTable;

typedef struct BossMechMobiusInitTable {
    unsigned int pad0;
    BossMechPair p04;
    BossMechPair p0c;
    BossMechPair p14;
    unsigned int pad1[10];
    BossMechPair p44;
    BossMechPair p4c;
    unsigned int pad2[3];
    BossMechPair p60;
    unsigned int pad3[5];
    BossMechPair p7c;
    unsigned int pad4[12];
    BossMechPair pb4;
    unsigned int pad5[5];
    BossMechPair pd0;
    unsigned int pad6[5];
    BossMechPair pec;
} BossMechMobiusInitTable;

typedef struct BossMechShadowFrame {
    BossMechVec3 scale;
    BossMechVec3 position;
} BossMechShadowFrame;

typedef struct BossMechMinimapFrame {
    BossMechVec3 copy2;
    BossMechVec3 copy1;
    BossMechVec3 zero2;
    BossMechVec3 zero1;
    int matrix33[9];
    int matrix43[12];
    BossMechVec3 position;
} BossMechMinimapFrame;

typedef struct BossMechOrbitFrame {
    unsigned short angle;
    unsigned short pad;
    int z;
    int x;
} BossMechOrbitFrame;

typedef struct BossMechDefeatFrame {
    int angle;
    BossMechVec3 position;
} BossMechDefeatFrame;

typedef struct BossMechChaosSlot {
    signed char flag;
    unsigned char pad[3];
} BossMechChaosSlot;

typedef struct BossMechChaosTracked {
    unsigned char pad0[4];
    void *obj;
    unsigned char pad1[0x56];
    BossMechChaosSlot slots[4];
    unsigned char pad2[0x52];
    int val_c0;
} BossMechChaosTracked;

typedef struct BossMechChaosCmd4 {
    unsigned char cmd[4];
} BossMechChaosCmd4;

typedef struct BossMechChaosRingSelf {
    unsigned char pad[0xd4];
    int cd[4];
} BossMechChaosRingSelf;

/* ---- Established ARM9 function bridges ---- */
#define SoftFloat_Mul                      FUN_0200923c
#define SoftFloat_ToInt                    FUN_02009c50
#define SoftFloat_FromInt                  FUN_02009c84
#define SoftFloat_Div                      FUN_02009f00
#define FbMem_ZeroBytes                    FUN_0200c938
#define vec3_copy                          FUN_020345f0
#define FieldActorMgr_FindSlot             FUN_020352a4
#define EnemyActor_Ctor                    FUN_020352dc
#define vec3_set                           FUN_02035408
#define StageActor_BaseDtorV5              FUN_02035518
#define StageActorTable_BindSlotAnim       FUN_02035880
#define StageActor_SetModelSlot            FUN_020358e8
#define StageActor_ResetModelAnim          FUN_02035900
#define FieldRand_Mod                      FUN_02035b60
#define G10_Vec3Sub                        FUN_02036348
#define G8Vec3_NormalizeInPlace            FUN_02036368
#define G10_Vec3Add                        FUN_0203647c
#define G10_Vec3AddInPlace                 FUN_02036848
#define G9Actor_GetModelSlot               FUN_02036c88
#define StageActor_LockFxBit               FUN_02036f08
#define StageAudio_PlayCueAtPos            FUN_02037214
#define StageAudio_PlaySfxAtPos            FUN_02037254
#define G10_Vec3Length                     FUN_02037390
#define StageActor_ClearStateFlagBit3      FUN_02037568
#define StageStateHost_CtorA               FUN_02037760
#define StageStateHost_DtorB               FUN_02037848
#define StageStateCtrl_BindOwner           FUN_0203786c
#define StageStateMachine_QueueNext        FUN_02037910
#define StageStateMachine_QueueDefault     FUN_02037924
#define ActorReg_GetPlayer                 FUN_02039200
#define BattlePartyActor_IsDead            FUN_0203ae60
#define PlayerActor_IsActive               FUN_0203bf3c
#define PlayerActor_HasActionSlot          FUN_0203bf68
#define StageEvent_StartTrack              FUN_02040c0c
#define StageEventCtrl_GetTrackId          FUN_02040cd4
#define StageEvent_IsTrackEmpty            FUN_02040d2c
#define StageEvent_IsTrackEnding           FUN_02040d44
#define StageEvent_IsFrameInStep           FUN_02040da8
#define G10_ModelGetJointTransform         FUN_0204260c
#define Upper4_StaticFxParam_Init          FUN_02042960
#define PlayerEvent_Send                   FUN_020437d8
#define ModelPartList_SetPartVisible       FUN_02043ea4
#define ModelPartList_SetPartTransform     FUN_02043ef0
#define ModelPartList_RebuildSlotsV5       FUN_02044060
#define G9EnemyPart_SetHitFlag             FUN_02044570
#define ColliderList_SetSlotActive         FUN_020445a8
#define G9EnemyPart_SetGuardFlag           FUN_02044630
#define G9Actor_GetFootColEntry            FUN_0204475c
#define ColliderList_SetSlotParams         FUN_0204477c
#define G10_ProjSpawnObject                FUN_02046d94
#define AuraFx_ReleaseNode                 FUN_0204adbc
#define G9Effect_SetMode                   FUN_0204b450
#define EffectNode_RefreshTransform        FUN_0204bf88
#define EnemyPoolMgr_LockPartyActors       FUN_020510f4
#define EnemyPoolMgr_UnlockPartyActors     FUN_02051128
#define FbMtx33_MultVec                    FUN_0205b0f0
#define NITRO_V4_MtxMultVec43              FUN_0205b960
#define AT1_FX_Div                         FUN_0205c520
#define UiV6_Fx32Sqrt                      FUN_0205c540
#define VecFx32_LengthV5                   FUN_0205c86c
#define AT1_FX_Atan2Idx                    FUN_0205c9e4
#define EffectPool_AllocSlot               FUN_02072650
#define ColliderPool_ReleaseSlot           FUN_02072724
#define ColliderPool_SetSlotPos            FUN_02072750
#define ColliderPool_SetSlotXZ             FUN_02072760
#define FieldPropMgr_SpawnActor            FUN_02074e9c
#define HandleTable_ResolveObject          FUN_02075040
#define FieldHandleTable_ReleaseEntry      FUN_02075068
#define VecFx32_Scale                      FUN_02083d30
#define GameConfig_GetMode                 FUN_02084bd4
#define GameConfig_IsLocalPlayerContext    FUN_02084d00
#define SubHud_GetGlobalContext            FUN_02090c20
#define SubHud_CalcSpatialAudio            FUN_02090f74
#define CurveSpline_ScaleVec3InPlace       FUN_02092654
#define G10_AiMgrGetInstance               FUN_02096488
#define FieldChatMgr_ForwardDefault        FUN_02096b08
#define G8Vec3_ScaleByFx                   FUN_020991c0
#define Vec3U32_SubAssign                  FUN_020b3b30
#define psz_new                            FUN_020ba894
#define psz_delete                         FUN_020ba8ac
#define Fx32_InvPtr                        FUN_020bc648
#define NetSession_SendPacket              FUN_020bce3c
#define StageAudio_PlayCue                 FUN_020c193c

/* ---- Established ov004 minimap bridges ---- */
#define FieldHud_MinimapGetInstance        FUN_overlay_4__02129ed4
#define FieldHud_MinimapUpdateEntityDot    FUN_overlay_4__0212a294
#define FieldHud_MinimapClearGroupBSlot    FUN_overlay_4__0212a9a0

/* ---- ARM9 global data bridges ---- */
#define g_GameConfig_IsLocalHostThumb      DAT_02084d01
#define g_StaticZeroPair64                 DAT_020ebb98
#define g_InvalidPropHandle                DAT_020ed09c
#define g_InvalidColliderSlot              DAT_020ed0a0
#define g_SinCosTable                      DAT_020ed83c
#define g_StageStateBaseVtable             DAT_020f6fb0
#define g_ZeroVec3Const                    DAT_020fc958
#define g_ZeroFx32Const                    DAT_020fc988
#define g_StageCameraMgr                   DAT_02108c84
#define g_FieldActorMgr                    DAT_02108cf4
#define g_LocalPlayerActor                 DAT_02108d04
#define g_EnemyPoolMgr                     DAT_0210e24c
#define g_DifficultyState                  DAT_0211a3c4
#define g_GameLinkConfig                   DAT_0211a51c
#define g_Prng64State                      DAT_0211c844
#define g_SinCosTableRaw                   D_020ed83c
#define g_SinCosTableData                  data_020ed83c

/* ---- ov022 function bridges (273 functions) ---- */
#define BossMech_CoreCreate                FUN_overlay_22__02197f80
#define BossMech_GridSlotInit              FUN_overlay_22__02197fd0
#define BossMech_CoreCmdInit               FUN_overlay_22__02197fe8
#define BossMech_CoreCtor                  FUN_overlay_22__02198000
#define BossMech_CoreDtor                  FUN_overlay_22__02198090
#define BossMech_CoreDeletingDtor          FUN_overlay_22__021980e0
#define BossMech_CoreUpdate                FUN_overlay_22__02198134
#define BossMech_CoreSetState              FUN_overlay_22__021981cc
#define BossMech_CoreApplyStatePacket      FUN_overlay_22__021982c8
#define BossMech_CoreStartGridWave         FUN_overlay_22__021982d8
#define BossMech_CoreActivateGridTrap      FUN_overlay_22__02198370
#define BossMech_CoreOnDamageTrigger       FUN_overlay_22__021983cc
#define BossMech_CoreUpdateGridSlots       FUN_overlay_22__02198450
#define BossMech_CoreArmGridSlot           FUN_overlay_22__02198694
#define BossMech_CoreClearGridSlot         FUN_overlay_22__021986c8
#define BossMech_CoreHitPlayersInCell      FUN_overlay_22__021986f8
#define BossMech_CoreWorldToGridCell       FUN_overlay_22__02198778
#define BossMech_CoreTrackGridOccupancy    FUN_overlay_22__021987c0
#define BossMech_CoreEvalGridTrigger       FUN_overlay_22__02198890
#define BossMech_CoreArmSteppedCells       FUN_overlay_22__02198908
#define BossMech_CoreDetonateGridCells     FUN_overlay_22__0219894c
#define BossMech_CoreSyncRootAndAnim       FUN_overlay_22__02198994
#define BossMech_CoreSetPartHitMask        FUN_overlay_22__021989ec
#define BossMech_CoreUpdateShadowAura      FUN_overlay_22__02198a3c
#define BossMech_CoreStepYawToPlayer       FUN_overlay_22__02198ad8
#define BossMech_CoreSpawnStepRipple       FUN_overlay_22__02198b10
#define BossMech_CoreFireOrbBarrage        FUN_overlay_22__02198b54
#define BossMech_CoreSelectFollowup        FUN_overlay_22__02198dc8
#define BossMech_CoreCheckPhaseEvent       FUN_overlay_22__02198f4c
#define BossMech_CoreStateHideEnter        FUN_overlay_22__0219901c
#define BossMech_CoreStateCombineEnter     FUN_overlay_22__02199048
#define BossMech_CoreStateCombineUpdate    FUN_overlay_22__021990d4
#define BossMech_CoreStateIdleEnter        FUN_overlay_22__02199108
#define BossMech_CoreStateIdleUpdate       FUN_overlay_22__02199144
#define BossMech_CoreDecideFromIdle        FUN_overlay_22__0219916c
#define BossMech_CoreStateTurnEnter        FUN_overlay_22__021991a4
#define BossMech_CoreStateTurnUpdate       FUN_overlay_22__021991d0
#define BossMech_CoreDecideFromTurn        FUN_overlay_22__02199238
#define BossMech_CoreStateDashUpdate       FUN_overlay_22__0219936c
#define BossMech_CoreDecideAfterDash       FUN_overlay_22__0219946c
#define BossMech_CoreStateLeapEnter        FUN_overlay_22__021994b4
#define BossMech_CoreStateLeapUpdate       FUN_overlay_22__021994e0
#define BossMech_CoreStateSweepLEnter      FUN_overlay_22__021995b8
#define BossMech_CoreStateSweepLUpdate     FUN_overlay_22__021995dc
#define BossMech_CoreCopyCmd8              FUN_overlay_22__021996e4
#define BossMech_CoreStateSweepREnter      FUN_overlay_22__02199718
#define BossMech_CoreStateSweepRUpdate     FUN_overlay_22__0219973c
#define BossMech_CoreDecideAfterSweep      FUN_overlay_22__02199844
#define BossMech_CoreStateRushExit         FUN_overlay_22__02199930
#define BossMech_CoreStateRushUpdate       FUN_overlay_22__02199948
#define BossMech_CoreDecideAfterRush       FUN_overlay_22__02199bc0
#define BossMech_CoreStateSpinEnter        FUN_overlay_22__02199c20
#define BossMech_CoreStateSplitEnter       FUN_overlay_22__02199ecc
#define BossMech_CoreStateSplitUpdate      FUN_overlay_22__02199f08
#define BossMech_PackCmd4                  FUN_overlay_22__02199f78
#define BossMech_GridCoordInit             FUN_overlay_22__02199f90
#define BossMech_SubBaseCtor               FUN_overlay_22__02199f98
#define BossMech_SubBaseDtor               FUN_overlay_22__0219a018
#define BossMech_SubBaseDeletingDtor       FUN_overlay_22__0219a02c
#define BossMech_SubBaseRelease            FUN_overlay_22__0219a048
#define BossMech_SubSetVisible             FUN_overlay_22__0219a05c
#define BossMech_SubSetHitFlags            FUN_overlay_22__0219a070
#define BossMech_SubSetCollidersActive     FUN_overlay_22__0219a09c
#define BossMech_SubSetGuardFlags          FUN_overlay_22__0219a0c8
#define BossMech_SubPlayAnim               FUN_overlay_22__0219a0f4
#define BossMech_SubGetAnimId              FUN_overlay_22__0219a110
#define BossMech_SubIsAnimEnding           FUN_overlay_22__0219a130
#define BossMech_SubIsAnimFrame            FUN_overlay_22__0219a140
#define BossMech_SubClampArenaPos          FUN_overlay_22__0219a168
#define BossMech_SubClampInnerPos          FUN_overlay_22__0219a278
#define BossMech_SubIsInsideInnerArena     FUN_overlay_22__0219a2d0
#define BossMech_SubTurnStepToPlayer       FUN_overlay_22__0219a30c
#define BossMech_SubTurnLerpToPlayer       FUN_overlay_22__0219a368
#define BossMech_AngleStepToward           FUN_overlay_22__0219a3c4
#define BossMech_AngleLerpFx               FUN_overlay_22__0219a3f0
#define BossMech_AngleDelta                FUN_overlay_22__0219a408
#define BossMech_AngleAbsDelta             FUN_overlay_22__0219a410
#define BossMech_Vec3LerpFx                FUN_overlay_22__0219a41c
#define BossMech_FxDivClamped              FUN_overlay_22__0219a594
#define BossMech_SubGetBossKind            FUN_overlay_22__0219a5b8
#define BossMech_SmoothStepRatio           FUN_overlay_22__0219a5c4
#define BossMech_CosineEaseFx              FUN_overlay_22__0219a5d0
#define BossMech_SubGetStateEase           FUN_overlay_22__0219a610
#define BossMech_ManhattanDist2D           FUN_overlay_22__0219a624
#define BossMech_FindActivePlayer          FUN_overlay_22__0219a638
#define BossMech_PickRandomPlayer          FUN_overlay_22__0219a680
#define BossMech_PickActionablePlayer      FUN_overlay_22__0219a6c0
#define BossMech_FindNearestPlayer         FUN_overlay_22__0219a72c
#define BossMech_FindLowestHpPlayer        FUN_overlay_22__0219a7e8
#define BossMech_IsLocalPlayerDown         FUN_overlay_22__0219a860
#define BossMech_SubPickDistantTile        FUN_overlay_22__0219a87c
#define BossMech_SubGetJointOffsetPos      FUN_overlay_22__0219a94c
#define BossMech_SubGetJointPosYaw         FUN_overlay_22__0219a9a8
#define BossMech_SubSetTransform           FUN_overlay_22__0219aa30
#define BossMech_SubSpawnAuraNode          FUN_overlay_22__0219aa84
#define BossMech_SubReleaseAuraNode        FUN_overlay_22__0219ab20
#define BossMech_SubUpdateShadowAura       FUN_overlay_22__0219ab34
#define BossMech_SubHostTimerReady         FUN_overlay_22__0219acc4
#define BossMech_SubAllocCollider          FUN_overlay_22__0219ace0
#define BossMech_SubSetColliderXZ          FUN_overlay_22__0219ad08
#define BossMech_SubReleaseCollider        FUN_overlay_22__0219ad2c
#define BossMech_SubHasCollider            FUN_overlay_22__0219ad48
#define BossMech_SubSendPlayerEvent        FUN_overlay_22__0219ad60
#define BossMech_SubPlayCueSelf            FUN_overlay_22__0219ad70
#define BossMech_SubPlayCueAt              FUN_overlay_22__0219ad88
#define BossMech_PlaySpatialCue            FUN_overlay_22__0219ada4
#define BossMech_SubPlayCueAtPlayer        FUN_overlay_22__0219addc
#define BossMech_SubPlaySfxSelf            FUN_overlay_22__0219ae34
#define BossMech_SubPlaySfxAt              FUN_overlay_22__0219ae4c
#define BossMech_SubSpawnEffect            FUN_overlay_22__0219ae68
#define BossMech_SubReleaseEffect          FUN_overlay_22__0219aea0
#define BossMech_SubSetEffectPos           FUN_overlay_22__0219aebc
#define BossMech_SubSetEffectScale         FUN_overlay_22__0219aed8
#define BossMech_SubSetEffectYaw           FUN_overlay_22__0219aef4
#define BossMech_SubFadeOutEffect          FUN_overlay_22__0219af10
#define BossMech_SubSetEffectBit           FUN_overlay_22__0219af24
#define BossMech_SubEmitBoltFromJoint      FUN_overlay_22__0219af60
#define BossMech_MobiusCreate              FUN_overlay_22__0219b08c
#define BossMech_MobiusCmdInit             FUN_overlay_22__0219b0d8
#define BossMech_MobiusCtor                FUN_overlay_22__0219b0e8
#define BossMech_MobiusDtor                FUN_overlay_22__0219b148
#define BossMech_MobiusDeletingDtor        FUN_overlay_22__0219b198
#define BossMech_MobiusUpdate              FUN_overlay_22__0219b1ec
#define BossMech_MobiusSetState            FUN_overlay_22__0219b274
#define BossMech_MobiusApplyStatePacket    FUN_overlay_22__0219b354
#define BossMech_MobiusUpdateMinimap       FUN_overlay_22__0219b364
#define BossMech_MobiusUpdateShadow        FUN_overlay_22__0219b428
#define BossMech_MobiusUpdateLinkFx        FUN_overlay_22__0219b440
#define BossMech_MobiusSetBoosterFx        FUN_overlay_22__0219b4c0
#define BossMech_MobiusStateBounceUpdate   FUN_overlay_22__0219c1d8
#define BossMech_MobiusStateDiveEnter      FUN_overlay_22__0219c3f0
#define BossMech_MobiusStateDiveExit       FUN_overlay_22__0219c404
#define BossMech_MobiusStateDiveUpdate     FUN_overlay_22__0219c418
#define BossMech_MobiusStateFallUpdate     FUN_overlay_22__0219c7e0
#define BossMech_MobiusPackPair            FUN_overlay_22__0219c880
#define BossMech_ChaosCreate               FUN_overlay_22__0219c8b0
#define BossMech_ChaosCmdInit              FUN_overlay_22__0219c900
#define BossMech_ChaosZero4                FUN_overlay_22__0219c910
#define BossMech_ChaosRingSlotInit         FUN_overlay_22__0219c91c
#define BossMech_ChaosCtor                 FUN_overlay_22__0219c940
#define BossMech_ChaosUpdate               FUN_overlay_22__0219cac4
#define BossMech_ChaosSetState             FUN_overlay_22__0219cb68
#define BossMech_ChaosApplyStatePacket     FUN_overlay_22__0219cc48
#define BossMech_ChaosIsCombining          FUN_overlay_22__0219cc58
#define BossMech_ChaosSampleTargets        FUN_overlay_22__0219cc78
#define BossMech_ChaosUpdateRingSlots      FUN_overlay_22__0219cd30
#define BossMech_ChaosSpawnRingSlot        FUN_overlay_22__0219ce4c
#define BossMech_ChaosClearRingSlot        FUN_overlay_22__0219ce90
#define BossMech_ChaosHitPlayersInRing     FUN_overlay_22__0219cec0
#define BossMech_ChaosSetBoosterFx         FUN_overlay_22__0219cff8
#define BossMech_ChaosPickTrackedPlayer    FUN_overlay_22__0219d1b0
#define BossMech_ChaosStateIntroEnter      FUN_overlay_22__0219d234
#define BossMech_ChaosStateHideEnter       FUN_overlay_22__0219d358
#define BossMech_ChaosStateIdleUpdate      FUN_overlay_22__0219d42c
#define BossMech_ChaosDecideFromIdle       FUN_overlay_22__0219d440
#define BossMech_ChaosStateCombinePrepEnter FUN_overlay_22__0219d5f4
#define BossMech_ChaosStateCombineHoldEnter FUN_overlay_22__0219d708
#define BossMech_ChaosStateOrbitEnter      FUN_overlay_22__0219d830
#define BossMech_ChaosStateOrbitUpdate     FUN_overlay_22__0219d84c
#define BossMech_ChaosStateHoverEnter      FUN_overlay_22__0219d90c
#define BossMech_ChaosStateSweepEnter      FUN_overlay_22__0219dd1c
#define BossMech_ChaosStateSweepExit       FUN_overlay_22__0219dd58
#define BossMech_ChaosStateSweepUpdate     FUN_overlay_22__0219dd74
#define BossMech_ChaosStateBeamUpdate      FUN_overlay_22__0219e6b0
#define BossMech_ChaosStateDefeatUpdate    FUN_overlay_22__0219e9c4
#define BossMech_ChaosPackPair             FUN_overlay_22__0219ed94
#define BossMech_PhaseCombinedEnter        FUN_overlay_22__0219edac
#define BossMech_PhaseCombinedExit         FUN_overlay_22__0219edd8
#define BossMech_PhaseCombinedDelDtor      FUN_overlay_22__0219ee04
#define BossMech_PhaseSplitEnter           FUN_overlay_22__0219ee10
#define BossMech_PhaseSplitExit            FUN_overlay_22__0219eeac
#define BossMech_PhaseSplitDelDtor         FUN_overlay_22__0219eed8
#define BossMech_ActorCreate               FUN_overlay_22__0219eee4
#define BossMech_ActorCtor                 FUN_overlay_22__0219ef00
#define BossMech_ActorDtor                 FUN_overlay_22__0219ef40
#define BossMech_ActorDeletingDtor         FUN_overlay_22__0219ef60
#define BossMech_ActorCreateCtrl           FUN_overlay_22__0219ef88
#define BossMech_ActorTickProjectiles      FUN_overlay_22__0219ef9c
#define BossMech_ActorGetFootHeight        FUN_overlay_22__0219efa4
#define BossMech_ActorMapPartToSpecies     FUN_overlay_22__0219eff4
#define BossMech_SetArenaCameraMode        FUN_overlay_22__0219f030
#define BossMech_ActorOnNetPacket          FUN_overlay_22__0219f054
#define BossMech_ActorDispatchPacket       FUN_overlay_22__0219f088
#define BossMech_NetPacketInitHdr          FUN_overlay_22__0219f12c
#define BossMech_NetCmd4Init               FUN_overlay_22__0219f13c
#define BossMech_NetPacketSetMeta          FUN_overlay_22__0219f14c
#define BossMech_NetCopyCmd4A              FUN_overlay_22__0219f164
#define BossMech_ActorRecvMobiusCmd        FUN_overlay_22__0219f180
#define BossMech_ActorSendChaosCmd         FUN_overlay_22__0219f190
#define BossMech_NetCmd4InitU8             FUN_overlay_22__0219f1f0
#define BossMech_NetCopyCmd4B              FUN_overlay_22__0219f200
#define BossMech_ActorRecvChaosCmd         FUN_overlay_22__0219f21c
#define BossMech_ActorSendCoreCmd          FUN_overlay_22__0219f22c
#define BossMech_ActorRecvCoreCmd          FUN_overlay_22__0219f2c4
#define BossMech_ActorSendGridWave         FUN_overlay_22__0219f2d4
#define BossMech_ActorRecvGridWave         FUN_overlay_22__0219f34c
#define BossMech_ActorSendGridTrap         FUN_overlay_22__0219f35c
#define BossMech_ActorRecvGridTrap         FUN_overlay_22__0219f3d4
#define BossMech_ActorSendSplitAnchor      FUN_overlay_22__0219f3e4
#define BossMech_NetZeroCoords4            FUN_overlay_22__0219f544
#define BossMech_ActorRecvSplitAnchor      FUN_overlay_22__0219f550
#define BossMech_ProjMgrCreate             FUN_overlay_22__0219f568
#define BossMech_ProjMgrDestroy            FUN_overlay_22__0219f58c
#define BossMech_ProjMgrUpdateAll          FUN_overlay_22__0219f5cc
#define BossMech_ProjMgrRegister           FUN_overlay_22__0219f628
#define BossMech_ProjMgrUnregister         FUN_overlay_22__0219f65c
#define BossMech_ProjMgrHasFreeSlot        FUN_overlay_22__0219f678
#define BossMech_ProjMgrResolve            FUN_overlay_22__0219f694
#define BossMech_ProjMgrCtor               FUN_overlay_22__0219f6b8
#define BossMech_ProjMgrDespawn            FUN_overlay_22__0219f6cc
#define BossMech_ProjBaseCtor              FUN_overlay_22__0219f700
#define BossMech_ProjBaseDtor              FUN_overlay_22__0219f73c
#define BossMech_ProjBaseDeletingDtor      FUN_overlay_22__0219f760
#define BossMech_ProjBaseRelease           FUN_overlay_22__0219f788
#define BossMech_OrbProjSpawn              FUN_overlay_22__0219f7ac
#define BossMech_OrbProjDescInit           FUN_overlay_22__0219f808
#define BossMech_OrbProjCtor               FUN_overlay_22__0219f83c
#define BossMech_OrbProjDescCopy           FUN_overlay_22__0219f888
#define BossMech_OrbProjDtor               FUN_overlay_22__0219f8c4
#define BossMech_OrbProjDeletingDtor       FUN_overlay_22__0219f8d0
#define BossMech_OrbProjActivate           FUN_overlay_22__0219f8e4
#define BossMech_OrbProjDespawn            FUN_overlay_22__0219fa40
#define BossMech_OrbProjUpdate             FUN_overlay_22__0219fa6c
#define BossMech_OrbProjInArenaBounds      FUN_overlay_22__0219fc0c
#define BossMech_BoltProjSpawn             FUN_overlay_22__0219fc38
#define BossMech_BoltProjDescInit          FUN_overlay_22__0219fc94
#define BossMech_BoltProjCtor              FUN_overlay_22__0219fcc4
#define BossMech_BoltProjDescCopy          FUN_overlay_22__0219fd14
#define BossMech_BoltProjDtor              FUN_overlay_22__0219fd4c
#define BossMech_BoltProjDeletingDtor      FUN_overlay_22__0219fd58
#define BossMech_BoltProjActivate          FUN_overlay_22__0219fd6c
#define BossMech_BoltProjDespawn           FUN_overlay_22__0219fec8
#define BossMech_BoltProjUpdate            FUN_overlay_22__0219fef4
#define BossMech_BoltProjIsAlive           FUN_overlay_22__021a006c
#define BossMech_CtrlCtor                  FUN_overlay_22__021a00bc
#define BossMech_CtrlCopyParams6           FUN_overlay_22__021a0160
#define BossMech_PhaseIntroCtor            FUN_overlay_22__021a0188
#define BossMech_PhaseBaseCtor             FUN_overlay_22__021a019c
#define BossMech_PhaseDefeatCtor           FUN_overlay_22__021a01ac
#define BossMech_PhaseCombinedCtor         FUN_overlay_22__021a01c0
#define BossMech_PhaseSplitCtor            FUN_overlay_22__021a01d4
#define BossMech_CtrlDtor                  FUN_overlay_22__021a01e8
#define BossMech_CtrlDeletingDtor          FUN_overlay_22__021a027c
#define BossMech_CtrlBindOwner             FUN_overlay_22__021a0318
#define BossMech_CtrlTriggerDefeat         FUN_overlay_22__021a0348
#define BossMech_CtrlOnDamaged             FUN_overlay_22__021a035c
#define BossMech_CtrlUpdate                FUN_overlay_22__021a0378
#define BossMech_IsLocalHost               FUN_overlay_22__021a0428
#define BossMech_CtrlRequestSplit          FUN_overlay_22__021a0438
#define BossMech_CtrlRefreshHpTuning       FUN_overlay_22__021a0450
#define BossMech_CtrlGetAnchor             FUN_overlay_22__021a0570
#define BossMech_CtrlGetArenaTileRadius    FUN_overlay_22__021a0584
#define BossMech_CtrlPickRandomTile        FUN_overlay_22__021a05a8
#define BossMech_CtrlClampTile             FUN_overlay_22__021a05d4
#define BossMech_CtrlApplyMobiusPacket     FUN_overlay_22__021a0610
#define BossMech_CtrlApplyChaosPacket      FUN_overlay_22__021a0628
#define BossMech_CtrlApplyCorePacket       FUN_overlay_22__021a0640
#define BossMech_CtrlApplyGridWave         FUN_overlay_22__021a0658
#define BossMech_CtrlApplyGridTrap         FUN_overlay_22__021a0678
#define BossMech_CtrlApplySplitAnchor      FUN_overlay_22__021a0698
#define BossMech_CtrlGetInitialPhase       FUN_overlay_22__021a06e8
#define BossMech_PhaseIntroEnter           FUN_overlay_22__021a06ec
#define BossMech_PhaseIntroDelDtor         FUN_overlay_22__021a0758
#define BossMech_PhaseDefeatEnter          FUN_overlay_22__021a0764
#define BossMech_PhaseDefeatUpdate         FUN_overlay_22__021a0790
#define BossMech_DefeatTwinEnter           FUN_overlay_22__021a07c0
#define BossMech_DefeatTwinUpdate          FUN_overlay_22__021a0848
#define BossMech_DefeatHumiliasEnter       FUN_overlay_22__021a0890
#define BossMech_DefeatHumiliasUpdate      FUN_overlay_22__021a090c
#define BossMech_PhaseDefeatDelDtor        FUN_overlay_22__021a0960
#define BossMech_InitCoreStaticTables      FUN_overlay_22__021a0ec0
#define BossMech_InitMobiusStateTable      FUN_overlay_22__021a0f84
#define BossMech_InitChaosStateTable       FUN_overlay_22__021a0fcc
#define BossMech_InitProjBounds            FUN_overlay_22__021a1008

/* ---- ov022 global data bridges ---- */
#define g_BossMech_CoreSetStateThumb       DAT_overlay_22__021981cd
#define g_BossMech_MobiusSetStateThumb     DAT_overlay_22__0219b275
#define g_BossMech_ChaosSetStateThumb      DAT_overlay_22__0219cb69
#define g_BossMech_GridWaveChoices         DAT_overlay_22__021a0a5c
#define g_BossMech_CorePartIndices         DAT_overlay_22__021a0a64
#define g_BossMech_GridPatternIndices      DAT_overlay_22__021a0a78
#define g_BossMech_GridPatternOrders       DAT_overlay_22__021a0a9c
#define g_BossMech_UnitForwardAxis         DAT_overlay_22__021a0b30
#define g_BossMech_MobiusPartIndices       DAT_overlay_22__021a0c34
#define g_BossMech_ChaosPartIndices        DAT_overlay_22__021a0e40
#define g_BossMech_BoltSpawnEffects        DAT_overlay_22__021a0e54
#define g_BossMech_BoltImpactEffects       DAT_overlay_22__021a0e5c
#define g_BossMech_OrbSpawnEffects         DAT_overlay_22__021a0e6c
#define g_BossMech_OrbImpactEffects        DAT_overlay_22__021a0e74
#define g_BossMech_DifficultyTable         DAT_overlay_22__021a0e84
#define g_BossMech_CoreStaticData          DAT_overlay_22__021a1040
#define g_BossMech_CorePartDesc            DAT_overlay_22__021a104c
#define g_BossMech_CoreVtable              DAT_overlay_22__021a1064
#define g_BossMech_GridCellCoords          DAT_overlay_22__021a106c
#define g_BossMech_GridCellCoord1          DAT_overlay_22__021a1074
#define g_BossMech_GridCellCoord2          DAT_overlay_22__021a107c
#define g_BossMech_GridCellCoord3          DAT_overlay_22__021a1084
#define g_BossMech_GridCellCoord4          DAT_overlay_22__021a108c
#define g_BossMech_GridCellCoord5          DAT_overlay_22__021a1094
#define g_BossMech_GridCellCoord6          DAT_overlay_22__021a109c
#define g_BossMech_GridCellCoord7          DAT_overlay_22__021a10a4
#define g_BossMech_GridCellCoord8          DAT_overlay_22__021a10ac
#define g_BossMech_CoreStateTable          DAT_overlay_22__021a10b4
#define g_BossMech_CoreStateExits          DAT_overlay_22__021a10bc
#define g_BossMech_CoreStateUpdates        DAT_overlay_22__021a10c4
#define g_BossMech_SubBaseVtable           DAT_overlay_22__021a11f4
#define g_BossMech_MobiusStaticData        DAT_overlay_22__021a11fc
#define g_BossMech_MobiusDiveSpeed         DAT_overlay_22__021a1204
#define g_BossMech_MobiusDiveTurn          DAT_overlay_22__021a1208
#define g_BossMech_MobiusBounceTurn        DAT_overlay_22__021a120c
#define g_BossMech_MobiusBoosterOffset     DAT_overlay_22__021a122c
#define g_BossMech_MobiusDiveStartPos      DAT_overlay_22__021a1238
#define g_BossMech_MobiusDiveEndPos        DAT_overlay_22__021a1244
#define g_BossMech_MobiusPartDesc          DAT_overlay_22__021a1250
#define g_BossMech_MobiusVtable            DAT_overlay_22__021a1268
#define g_BossMech_MobiusStateInit         DAT_overlay_22__021a1270
#define g_BossMech_MobiusStateTable        DAT_overlay_22__021a1274
#define g_BossMech_MobiusStateExits        DAT_overlay_22__021a127c
#define g_BossMech_MobiusStateUpdates      DAT_overlay_22__021a1284
#define g_BossMech_ChaosStaticData         DAT_overlay_22__021a13f8
#define g_BossMech_ChaosBoosterOffset      DAT_overlay_22__021a1400
#define g_BossMech_ChaosPartDesc           DAT_overlay_22__021a140c
#define g_BossMech_ChaosVtable             DAT_overlay_22__021a1424
#define g_BossMech_ChaosStateTable         DAT_overlay_22__021a142c
#define g_BossMech_ChaosStateUpdates       DAT_overlay_22__021a143c
#define g_BossMech_ChaosStateTail          DAT_overlay_22__021a14ac
#define g_BossMech_PhaseCombinedVtable     DAT_overlay_22__021a15cc
#define g_BossMech_PhaseSplitVtable        DAT_overlay_22__021a15e8
#define g_BossMech_ActorVtable             DAT_overlay_22__021a1604
#define g_BossMech_NetPacketTable          DAT_overlay_22__021a1658
#define g_BossMech_ProjBoundsSq            DAT_overlay_22__021a1688
#define g_BossMech_OrbBoundsSq             DAT_overlay_22__021a168c
#define g_BossMech_ProjBaseVtable          DAT_overlay_22__021a1698
#define g_BossMech_BoltProjVtable          DAT_overlay_22__021a16b4
#define g_BossMech_OrbProjVtable           DAT_overlay_22__021a16d0
#define g_BossMech_CtrlVtable              DAT_overlay_22__021a16ec
#define g_BossMech_PhaseIntroVtable        DAT_overlay_22__021a1710
#define g_BossMech_PhaseDefeatVtable       DAT_overlay_22__021a172c
#define g_BossMech_CoreInitFlags           DAT_overlay_22__021a1740
#define g_BossMech_MobiusInitFlags         DAT_overlay_22__021a1748
#define g_BossMech_ChaosInitFlags          DAT_overlay_22__021a1788
#define g_BossMech_ProjMgrSingleton        DAT_overlay_22__021a1798
#define g_BossMech_CoreGridScaleVec        D_overlay_22__021a1040

/* ---- ARM9 extern globals ---- */
extern unsigned char g_GameConfig_IsLocalHostThumb[];
extern BossMechPair g_StaticZeroPair64;
extern const unsigned int g_InvalidPropHandle;
extern const unsigned int g_InvalidColliderSlot;
extern short g_SinCosTable[];
extern short g_SinCosTableData[];
extern short g_SinCosTableRaw[];
extern unsigned char g_StageStateBaseVtable[];
#ifndef OV_SELF_02198B54
extern BossMechVec3 g_ZeroVec3Const;
#endif
extern int g_ZeroFx32Const;
#ifndef OV_SELF_0219DD74
extern void *g_StageCameraMgr;
#endif
extern void *g_FieldActorMgr;
extern void *g_LocalPlayerActor;
extern void *g_EnemyPoolMgr;
extern signed char g_DifficultyState[];
extern unsigned char g_GameLinkConfig[];
extern BossMechPrng64 g_Prng64State;

/* ---- ov022 extern globals ---- */
extern unsigned char g_BossMech_CoreSetStateThumb[];
extern unsigned char g_BossMech_MobiusSetStateThumb[];
extern unsigned char g_BossMech_ChaosSetStateThumb[];
extern signed char g_BossMech_GridWaveChoices[3][2];
extern char g_BossMech_CorePartIndices[];
extern const signed char g_BossMech_GridPatternIndices[][9];
extern const signed char g_BossMech_GridPatternOrders[][9];
extern unsigned char g_BossMech_UnitForwardAxis[];
extern unsigned char g_BossMech_MobiusPartIndices[];
extern unsigned char g_BossMech_ChaosPartIndices[];
extern const BossMechFxEntry g_BossMech_BoltSpawnEffects[];
extern const BossMechFxEntry g_BossMech_BoltImpactEffects[];
extern const BossMechFxEntry g_BossMech_OrbSpawnEffects[];
extern const BossMechFxEntry g_BossMech_OrbImpactEffects[];
extern BossMechDifficultyRow g_BossMech_DifficultyTable[];
extern int g_BossMech_CoreStaticData[];
extern BossMechVec3 g_BossMech_CoreGridScaleVec;
extern char g_BossMech_CorePartDesc[];
extern unsigned int g_BossMech_CoreVtable[];
extern int g_BossMech_GridCellCoords[][2];
extern unsigned char g_BossMech_GridCellCoord1[];
extern unsigned char g_BossMech_GridCellCoord2[];
extern unsigned char g_BossMech_GridCellCoord3[];
extern unsigned char g_BossMech_GridCellCoord4[];
extern unsigned char g_BossMech_GridCellCoord5[];
extern unsigned char g_BossMech_GridCellCoord6[];
extern unsigned char g_BossMech_GridCellCoord7[];
extern unsigned char g_BossMech_GridCellCoord8[];
extern unsigned int g_BossMech_SubBaseVtable[];
extern int g_BossMech_MobiusStaticData[];
extern int g_BossMech_MobiusDiveSpeed;
extern int g_BossMech_MobiusDiveTurn;
extern int g_BossMech_MobiusBounceTurn;
extern int g_BossMech_MobiusBoosterOffset[];
extern BossMechVec3 g_BossMech_MobiusDiveStartPos;
extern BossMechVec3 g_BossMech_MobiusDiveEndPos;
extern char g_BossMech_MobiusPartDesc[];
extern unsigned int g_BossMech_MobiusVtable[];
extern BossMechMobiusInitTable g_BossMech_MobiusStateInit;
extern int g_BossMech_ChaosStaticData[];
extern int g_BossMech_ChaosBoosterOffset[];
extern char g_BossMech_ChaosPartDesc[];
extern unsigned int g_BossMech_ChaosVtable[];
extern unsigned char g_BossMech_PhaseCombinedVtable[];
extern unsigned char g_BossMech_PhaseSplitVtable[];
extern unsigned int g_BossMech_ActorVtable[];
extern int g_BossMech_ProjBoundsSq[];
extern unsigned char g_BossMech_OrbBoundsSq[];
extern unsigned int g_BossMech_ProjBaseVtable[];
extern unsigned int g_BossMech_BoltProjVtable[];
extern unsigned int g_BossMech_OrbProjVtable[];
extern unsigned int g_BossMech_CtrlVtable[];
extern unsigned int g_BossMech_PhaseIntroVtable[];
extern unsigned int g_BossMech_PhaseDefeatVtable[];
extern unsigned int g_BossMech_CoreInitFlags[];
extern int g_BossMech_MobiusInitFlags[];
extern int g_BossMech_ChaosInitFlags[];
extern int **g_BossMech_ProjMgrSingleton;

#ifndef __cplusplus
extern BossMechRawStateTable g_BossMech_CoreStateTable;
#endif

/* ---- ARM9 extern prototypes ---- */
extern void FbMem_ZeroBytes(void *, unsigned int);
extern void *vec3_copy(void *, const void *);
extern void *FieldActorMgr_FindSlot(void *, int);
extern void *EnemyActor_Ctor(void *, unsigned int, int);
extern void vec3_set(void *, int, int, int);
extern void StageActor_BaseDtorV5(void *);
extern void StageActorTable_BindSlotAnim(void *, int, int, int, int);
extern void StageActor_SetModelSlot(void *, int, int, int);
extern void StageActor_ResetModelAnim(void *, unsigned int, unsigned int);
extern unsigned int FieldRand_Mod(unsigned int);
extern void G8Vec3_NormalizeInPlace(void *);
extern void G10_Vec3AddInPlace(void *, const void *);
extern void *G9Actor_GetModelSlot(void *, int);
extern void StageActor_LockFxBit(void *, unsigned int);
extern void StageAudio_PlayCueAtPos(void *, int, int, const void *, int);
extern void StageAudio_PlaySfxAtPos(void *, int, int, const void *, int);
extern void G10_Vec3Length(int *, const void *);
extern void StageActor_ClearStateFlagBit3(void *);
extern void StageStateHost_CtorA(void *);
extern void StageStateHost_DtorB(void *);
extern void StageStateCtrl_BindOwner(void *, void *);
extern void StageStateMachine_QueueNext(void *, unsigned int);
extern void StageStateMachine_QueueDefault(void *);
extern void *ActorReg_GetPlayer(void *);
extern int BattlePartyActor_IsDead(void *);
extern int PlayerActor_IsActive(void *);
extern int PlayerActor_HasActionSlot(void *);
extern void StageEvent_StartTrack(void *, unsigned int, unsigned int, unsigned int, unsigned int);
extern unsigned int StageEventCtrl_GetTrackId(void *, unsigned int);
extern int StageEvent_IsTrackEmpty(void *, int);
extern unsigned int StageEvent_IsTrackEnding(void *, unsigned int);
extern unsigned int StageEvent_IsFrameInStep(void *, unsigned int, unsigned int);
extern int G10_ModelGetJointTransform(void *, int, void *, void *);
extern void Upper4_StaticFxParam_Init(void *, unsigned int);
extern unsigned int PlayerEvent_Send(void *, unsigned int, unsigned int, unsigned int, unsigned int);
extern unsigned int ModelPartList_SetPartVisible(void *, unsigned int, unsigned int);
extern void ModelPartList_SetPartTransform(void *, int, const void *, unsigned short, unsigned short, unsigned short);
extern void ModelPartList_RebuildSlotsV5(void *);
extern void G9EnemyPart_SetHitFlag(void *, int, int);
extern void ColliderList_SetSlotActive(void *, int, int);
extern void G9EnemyPart_SetGuardFlag(void *, int, int);
extern int *G9Actor_GetFootColEntry(void *, int);
extern void ColliderList_SetSlotParams(void *, int, int, int);
extern void *G10_ProjSpawnObject(void *, int, int);
extern void AuraFx_ReleaseNode(void *);
extern void G9Effect_SetMode(void *, int);
extern void EffectNode_RefreshTransform(void *);
extern void EnemyPoolMgr_LockPartyActors(void *);
extern void EnemyPoolMgr_UnlockPartyActors(void *);
extern void FbMtx33_MultVec(const void *, const void *, void *);
extern void NITRO_V4_MtxMultVec43(const void *, const void *, void *);
extern int AT1_FX_Div(int, int);
extern int UiV6_Fx32Sqrt(int);
extern unsigned int EffectPool_AllocSlot(void *, unsigned int, unsigned int, unsigned int);
extern void ColliderPool_ReleaseSlot(void *, unsigned int);
extern void ColliderPool_SetSlotPos(void *, int, const void *);
extern void ColliderPool_SetSlotXZ(void *, unsigned int, unsigned int, unsigned int);
extern int FieldPropMgr_SpawnActor(void *, int, int, int);
extern void *HandleTable_ResolveObject(void *, int);
extern void FieldHandleTable_ReleaseEntry(void *, unsigned int);
extern int GameConfig_GetMode(void *);
extern int GameConfig_IsLocalPlayerContext(void *);
extern void *SubHud_GetGlobalContext(void);
extern void SubHud_CalcSpatialAudio(short *, void *, const void *, int);
extern void CurveSpline_ScaleVec3InPlace(void *, int *);
extern void *G10_AiMgrGetInstance(void);
extern void FieldChatMgr_ForwardDefault(void *, int);
extern void G8Vec3_ScaleByFx(void *, const int *);
extern void Vec3U32_SubAssign(void *, const void *);
extern void *psz_new(unsigned int);
extern void psz_delete(void *);
extern void Fx32_InvPtr(int *, int *);
extern unsigned int NetSession_SendPacket(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);

#ifdef OV022_ARM_MATH_CALLS
#pragma thumb off
#endif
extern unsigned int SoftFloat_Mul(unsigned int, unsigned int);
extern int SoftFloat_ToInt(unsigned int);
extern unsigned int SoftFloat_FromInt(int);
extern unsigned int SoftFloat_Div(unsigned int, unsigned int);
extern int VecFx32_LengthV5(const void *);
extern unsigned short AT1_FX_Atan2Idx(int, int);
#ifdef OV022_ARM_MATH_CALLS
#pragma thumb on
#endif

/* ---- ov004 extern prototypes ---- */
extern void *FieldHud_MinimapGetInstance(void);
extern void FieldHud_MinimapUpdateEntityDot(void *, int, int, int, int);
extern void FieldHud_MinimapClearGroupBSlot(void *, int);

/* ---- ov022 extern prototypes (guarded by OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_02197F80
extern void *BossMech_CoreCreate(void *, void *);
#endif
#ifndef OV_SELF_02197FD0
extern void *BossMech_GridSlotInit(void *);
#endif
#ifndef OV_SELF_02197FE8
extern void *BossMech_CoreCmdInit(void *);
#endif
#ifndef OV_SELF_02198000
extern void *BossMech_CoreCtor(void *, void *, void *, void *);
#endif
#ifndef OV_SELF_02198090
extern void *BossMech_CoreDtor(void *);
#endif
#ifndef OV_SELF_021980E0
extern void *BossMech_CoreDeletingDtor(void *);
#endif
#ifndef OV_SELF_02198134
extern void BossMech_CoreUpdate(void *);
#endif
#ifndef OV_SELF_021981CC
extern void BossMech_CoreSetState(void *, int, const void *);
#endif
#ifndef OV_SELF_021982C8
extern void BossMech_CoreApplyStatePacket(void *, void *);
#endif
#ifndef OV_SELF_021982D8
extern void BossMech_CoreStartGridWave(void *, const void *);
#endif
#ifndef OV_SELF_02198370
extern void BossMech_CoreActivateGridTrap(void *, void *);
#endif
#ifndef OV_SELF_021983CC
extern int BossMech_CoreOnDamageTrigger(void *, int, int);
#endif
#ifndef OV_SELF_02198450
extern void BossMech_CoreUpdateGridSlots(void *);
#endif
#ifndef OV_SELF_02198694
extern int BossMech_CoreArmGridSlot(void *, int, int, int);
#endif
#ifndef OV_SELF_021986C8
extern int BossMech_CoreClearGridSlot(void *, int);
#endif
#ifndef OV_SELF_021986F8
extern void BossMech_CoreHitPlayersInCell(void *, int, unsigned);
#endif
#ifndef OV_SELF_02198778
extern int BossMech_CoreWorldToGridCell(int, int);
#endif
#ifndef OV_SELF_021987C0
extern void BossMech_CoreTrackGridOccupancy(void *);
#endif
#ifndef OV_SELF_02198890
extern void BossMech_CoreEvalGridTrigger(void *, void *);
#endif
#ifndef OV_SELF_02198908
extern void BossMech_CoreArmSteppedCells(void *, void *);
#endif
#ifndef OV_SELF_0219894C
extern void BossMech_CoreDetonateGridCells(void *, void *);
#endif
#ifndef OV_SELF_02198994
extern void BossMech_CoreSyncRootAndAnim(void *, int);
#endif
#ifndef OV_SELF_021989EC
extern void BossMech_CoreSetPartHitMask(void *, int, int);
#endif
#ifndef OV_SELF_02198A3C
extern void BossMech_CoreUpdateShadowAura(void *, int);
#endif
#ifndef OV_SELF_02198AD8
extern unsigned short BossMech_CoreStepYawToPlayer(void *, int);
#endif
#ifndef OV_SELF_02198B10
extern void BossMech_CoreSpawnStepRipple(void *, int);
#endif
#ifndef OV_SELF_02198B54
extern void BossMech_CoreFireOrbBarrage(void *, int, int);
#endif
#ifndef OV_SELF_02198DC8
extern int BossMech_CoreSelectFollowup(void *);
#endif
#ifndef OV_SELF_02198F4C
extern int BossMech_CoreCheckPhaseEvent(void *);
#endif
#ifndef OV_SELF_0219901C
extern void BossMech_CoreStateHideEnter(void *);
#endif
#ifndef OV_SELF_02199048
extern void BossMech_CoreStateCombineEnter(void *);
#endif
#ifndef OV_SELF_021990D4
extern void BossMech_CoreStateCombineUpdate(void *);
#endif
#ifndef OV_SELF_02199108
extern void BossMech_CoreStateIdleEnter(void *);
#endif
#ifndef OV_SELF_02199144
extern void BossMech_CoreStateIdleUpdate(void *);
#endif
#ifndef OV_SELF_0219916C
extern void BossMech_CoreDecideFromIdle(void *);
#endif
#ifndef OV_SELF_021991A4
extern void BossMech_CoreStateTurnEnter(void *);
#endif
#ifndef OV_SELF_021991D0
extern void BossMech_CoreStateTurnUpdate(void *);
#endif
extern void BossMech_CoreDecideFromTurn(void *);
#ifndef OV_SELF_0219936C
extern void BossMech_CoreStateDashUpdate(void *);
#endif
#ifndef OV_SELF_0219946C
extern void BossMech_CoreDecideAfterDash(void *);
#endif
#ifndef OV_SELF_021994B4
extern void BossMech_CoreStateLeapEnter(void *);
#endif
#ifndef OV_SELF_021994E0
extern void BossMech_CoreStateLeapUpdate(void *);
#endif
#ifndef OV_SELF_021995B8
extern void BossMech_CoreStateSweepLEnter(void *);
#endif
#ifndef OV_SELF_021995DC
extern void BossMech_CoreStateSweepLUpdate(void *);
#endif
#ifndef OV_SELF_021996E4
extern void BossMech_CoreCopyCmd8(void *, void *);
#endif
#ifndef OV_SELF_02199718
extern void BossMech_CoreStateSweepREnter(void *);
#endif
#ifndef OV_SELF_0219973C
extern void BossMech_CoreStateSweepRUpdate(void *);
#endif
#ifndef OV_SELF_02199844
extern void BossMech_CoreDecideAfterSweep(void *);
#endif
#ifndef OV_SELF_02199930
extern void BossMech_CoreStateRushExit(void *);
#endif
#ifndef OV_SELF_02199948
extern void BossMech_CoreStateRushUpdate(void *);
#endif
#ifndef OV_SELF_02199BC0
extern void BossMech_CoreDecideAfterRush(void *);
#endif
#ifndef OV_SELF_02199C20
extern void BossMech_CoreStateSpinEnter(void *);
#endif
#ifndef OV_SELF_02199ECC
extern void BossMech_CoreStateSplitEnter(void *);
#endif
#ifndef OV_SELF_02199F08
extern void BossMech_CoreStateSplitUpdate(void *);
#endif
#ifndef OV_SELF_02199F78
extern void *BossMech_PackCmd4(void *, signed char, signed char, signed char, signed char);
#endif
#ifndef OV_SELF_02199F90
extern void BossMech_GridCoordInit(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02199F98
extern void *BossMech_SubBaseCtor(void *, void *, void *, void *);
#endif
#ifndef OV_SELF_0219A018
extern void *BossMech_SubBaseDtor(void *);
#endif
#ifndef OV_SELF_0219A02C
extern void *BossMech_SubBaseDeletingDtor(void *);
#endif
#ifndef OV_SELF_0219A048
extern void *BossMech_SubBaseRelease(void *);
#endif
#ifndef OV_SELF_0219A05C
extern unsigned int BossMech_SubSetVisible(void *, unsigned int);
#endif
#ifndef OV_SELF_0219A070
extern void BossMech_SubSetHitFlags(void *, int);
#endif
#ifndef OV_SELF_0219A09C
extern void BossMech_SubSetCollidersActive(void *, int);
#endif
#ifndef OV_SELF_0219A0C8
extern void BossMech_SubSetGuardFlags(void *, int);
#endif
#ifndef OV_SELF_0219A0F4
extern void BossMech_SubPlayAnim(void *, unsigned int);
#endif
#ifndef OV_SELF_0219A110
extern unsigned int BossMech_SubGetAnimId(void *);
#endif
#ifndef OV_SELF_0219A130
extern unsigned int BossMech_SubIsAnimEnding(void *);
#endif
#ifndef OV_SELF_0219A140
extern unsigned int BossMech_SubIsAnimFrame(void *, unsigned int);
#endif
#ifndef OV_SELF_0219A168
extern int BossMech_SubClampArenaPos(void *, void *);
#endif
#ifndef OV_SELF_0219A278
extern int BossMech_SubClampInnerPos(void *, void *);
#endif
#ifndef OV_SELF_0219A2D0
extern int BossMech_SubIsInsideInnerArena(void *, int, int);
#endif
#ifndef OV_SELF_0219A30C
extern void BossMech_SubTurnStepToPlayer(void *, int, unsigned int);
#endif
#ifndef OV_SELF_0219A368
extern void BossMech_SubTurnLerpToPlayer(void *, int, unsigned int);
#endif
#ifndef OV_SELF_0219A3C4
extern unsigned short BossMech_AngleStepToward(unsigned short, unsigned short, int);
#endif
#ifndef OV_SELF_0219A3F0
extern unsigned short BossMech_AngleLerpFx(unsigned short, unsigned short, int);
#endif
#ifndef OV_SELF_0219A408
extern int BossMech_AngleDelta(unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219A410
extern int BossMech_AngleAbsDelta(unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219A41C
extern int BossMech_Vec3LerpFx(void *, void *, void *, int);
#endif
#ifndef OV_SELF_0219A594
extern int BossMech_FxDivClamped(int, int);
#endif
#ifndef OV_SELF_0219A5B8
extern int BossMech_SubGetBossKind(void *);
#endif
#ifndef OV_SELF_0219A5C4
extern int BossMech_SmoothStepRatio(int, int);
#endif
#ifndef OV_SELF_0219A5D0
extern int BossMech_CosineEaseFx(int);
#endif
#ifndef OV_SELF_0219A610
extern int BossMech_SubGetStateEase(void *);
#endif
#ifndef OV_SELF_0219A624
extern int BossMech_ManhattanDist2D(int, int, int, int);
#endif
#ifndef OV_SELF_0219A638
extern void *BossMech_FindActivePlayer(int, int);
#endif
#ifndef OV_SELF_0219A680
extern int BossMech_PickRandomPlayer(void);
#endif
#ifndef OV_SELF_0219A6C0
extern int BossMech_PickActionablePlayer(void);
#endif
#ifndef OV_SELF_0219A72C
extern int BossMech_FindNearestPlayer(void *, int);
#endif
#ifndef OV_SELF_0219A7E8
extern int BossMech_FindLowestHpPlayer(void);
#endif
#ifndef OV_SELF_0219A860
extern int BossMech_IsLocalPlayerDown(void);
#endif
#ifndef OV_SELF_0219A87C
extern int BossMech_SubPickDistantTile(void *, void *, void *, int);
#endif
#ifndef OV_SELF_0219A94C
extern int BossMech_SubGetJointOffsetPos(void *, int, void *, void *);
#endif
#ifndef OV_SELF_0219A9A8
extern int BossMech_SubGetJointPosYaw(void *, int, void *, void *);
#endif
#ifndef OV_SELF_0219AA30
extern void BossMech_SubSetTransform(void *, const void *, unsigned short, unsigned short, unsigned short);
#endif
#ifndef OV_SELF_0219AA84
extern void BossMech_SubSpawnAuraNode(void *);
#endif
#ifndef OV_SELF_0219AB20
extern void BossMech_SubReleaseAuraNode(void *);
#endif
#ifndef OV_SELF_0219AB34
extern void BossMech_SubUpdateShadowAura(void *, int, int, int);
#endif
#ifndef OV_SELF_0219ACC4
extern int BossMech_SubHostTimerReady(void *);
#endif
#ifndef OV_SELF_0219ACE0
extern int BossMech_SubAllocCollider(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219AD08
extern int BossMech_SubSetColliderXZ(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219AD2C
extern void BossMech_SubReleaseCollider(void *);
#endif
#ifndef OV_SELF_0219AD48
extern int BossMech_SubHasCollider(void *);
#endif
#ifndef OV_SELF_0219AD60
extern unsigned int BossMech_SubSendPlayerEvent(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219AD70
extern void BossMech_SubPlayCueSelf(void *, int);
#endif
#ifndef OV_SELF_0219AD88
extern void BossMech_SubPlayCueAt(void *, int, const void *);
#endif
#ifndef OV_SELF_0219ADA4
extern void BossMech_PlaySpatialCue(void *, int, int, const void *);
#endif
#ifndef OV_SELF_0219ADDC
extern void BossMech_SubPlayCueAtPlayer(void *, int);
#endif
#ifndef OV_SELF_0219AE34
extern void BossMech_SubPlaySfxSelf(void *, int);
#endif
#ifndef OV_SELF_0219AE4C
extern void BossMech_SubPlaySfxAt(void *, int, const void *);
#endif
#ifndef OV_SELF_0219AE68
extern int BossMech_SubSpawnEffect(void *, int, int, const void *);
#endif
#ifndef OV_SELF_0219AEA0
extern void BossMech_SubReleaseEffect(void *, void *);
#endif
#ifndef OV_SELF_0219AEBC
extern void BossMech_SubSetEffectPos(void *, unsigned int, const void *);
#endif
#ifndef OV_SELF_0219AED8
extern void BossMech_SubSetEffectScale(void *, unsigned int, const void *);
#endif
#ifndef OV_SELF_0219AEF4
extern void BossMech_SubSetEffectYaw(void *, unsigned int, unsigned short);
#endif
#ifndef OV_SELF_0219AF10
extern void BossMech_SubFadeOutEffect(void *, unsigned int);
#endif
#ifndef OV_SELF_0219AF24
extern void BossMech_SubSetEffectBit(void *, int, int, int);
#endif
#ifndef OV_SELF_0219AF60
extern void BossMech_SubEmitBoltFromJoint(void *, int, int);
#endif
#ifndef OV_SELF_0219B08C
extern void *BossMech_MobiusCreate(void *, void *);
#endif
#ifndef OV_SELF_0219B0D8
extern void *BossMech_MobiusCmdInit(void *);
#endif
#ifndef OV_SELF_0219B0E8
extern void *BossMech_MobiusCtor(void *, void *, void *, void *);
#endif
#ifndef OV_SELF_0219B148
extern void *BossMech_MobiusDtor(void *);
#endif
#ifndef OV_SELF_0219B198
extern void *BossMech_MobiusDeletingDtor(void *);
#endif
#ifndef OV_SELF_0219B1EC
extern void BossMech_MobiusUpdate(void *);
#endif
#ifndef OV_SELF_0219B274
extern void BossMech_MobiusSetState(void *, int, const void *);
#endif
#ifndef OV_SELF_0219B354
extern void BossMech_MobiusApplyStatePacket(void *, void *);
#endif
#ifndef OV_SELF_0219B364
extern void BossMech_MobiusUpdateMinimap(void *);
#endif
#ifndef OV_SELF_0219B428
extern void BossMech_MobiusUpdateShadow(void *);
#endif
#ifndef OV_SELF_0219B440
extern void BossMech_MobiusUpdateLinkFx(void *);
#endif
#ifndef OV_SELF_0219B4C0
extern void BossMech_MobiusSetBoosterFx(void *, int);
#endif
#ifndef OV_SELF_0219C1D8
extern void BossMech_MobiusStateBounceUpdate(void *);
#endif
#ifndef OV_SELF_0219C3F0
extern void BossMech_MobiusStateDiveEnter(void *);
#endif
#ifndef OV_SELF_0219C404
extern void BossMech_MobiusStateDiveExit(void *);
#endif
#ifndef OV_SELF_0219C418
extern void BossMech_MobiusStateDiveUpdate(void *);
#endif
#ifndef OV_SELF_0219C7E0
extern void BossMech_MobiusStateFallUpdate(void *);
#endif
#ifndef OV_SELF_0219C880
extern void BossMech_MobiusPackPair(void *, int, int);
#endif
#ifndef OV_SELF_0219C8B0
extern void *BossMech_ChaosCreate(void *, void *);
#endif
#ifndef OV_SELF_0219C900
extern void *BossMech_ChaosCmdInit(void *);
#endif
#ifndef OV_SELF_0219C910
extern void BossMech_ChaosZero4(void *);
#endif
#ifndef OV_SELF_0219C91C
extern void BossMech_ChaosRingSlotInit(void *);
#endif
#ifndef OV_SELF_0219C940
extern void *BossMech_ChaosCtor(void *, void *, void *, void *);
#endif
#ifndef OV_SELF_0219CAC4
extern void BossMech_ChaosUpdate(void *);
#endif
#ifndef OV_SELF_0219CB68
extern void BossMech_ChaosSetState(void *, int, const void *);
#endif
#ifndef OV_SELF_0219CC48
extern void BossMech_ChaosApplyStatePacket(void *, void *);
#endif
#ifndef OV_SELF_0219CC58
extern int BossMech_ChaosIsCombining(void *);
#endif
#ifndef OV_SELF_0219CC78
extern void BossMech_ChaosSampleTargets(void *);
#endif
#ifndef OV_SELF_0219CD30
extern void BossMech_ChaosUpdateRingSlots(void *);
#endif
#ifndef OV_SELF_0219CE4C
extern int BossMech_ChaosSpawnRingSlot(void *, int, const void *, int);
#endif
#ifndef OV_SELF_0219CE90
extern void BossMech_ChaosClearRingSlot(void *, int);
#endif
#ifndef OV_SELF_0219CEC0
extern void BossMech_ChaosHitPlayersInRing(void *, int, int, int);
#endif
#ifndef OV_SELF_0219CFF8
extern void BossMech_ChaosSetBoosterFx(void *, int);
#endif
#ifndef OV_SELF_0219D1B0
extern int BossMech_ChaosPickTrackedPlayer(void *);
#endif
#ifndef OV_SELF_0219D234
extern void BossMech_ChaosStateIntroEnter(void *);
#endif
#ifndef OV_SELF_0219D358
extern void BossMech_ChaosStateHideEnter(void *);
#endif
#ifndef OV_SELF_0219D42C
extern void BossMech_ChaosStateIdleUpdate(void *);
#endif
#ifndef OV_SELF_0219D440
extern void BossMech_ChaosDecideFromIdle(void *);
#endif
#ifndef OV_SELF_0219D5F4
extern void BossMech_ChaosStateCombinePrepEnter(void *);
#endif
#ifndef OV_SELF_0219D708
extern void BossMech_ChaosStateCombineHoldEnter(void *);
#endif
#ifndef OV_SELF_0219D830
extern void BossMech_ChaosStateOrbitEnter(void *);
#endif
#ifndef OV_SELF_0219D84C
extern void BossMech_ChaosStateOrbitUpdate(void *);
#endif
#ifndef OV_SELF_0219D90C
extern void BossMech_ChaosStateHoverEnter(void *);
#endif
#ifndef OV_SELF_0219DD1C
extern void BossMech_ChaosStateSweepEnter(void *);
#endif
#ifndef OV_SELF_0219DD58
extern void BossMech_ChaosStateSweepExit(void *);
#endif
#ifndef OV_SELF_0219DD74
extern void BossMech_ChaosStateSweepUpdate(void *);
#endif
#ifndef OV_SELF_0219E6B0
extern void BossMech_ChaosStateBeamUpdate(void *);
#endif
#ifndef OV_SELF_0219E9C4
extern void BossMech_ChaosStateDefeatUpdate(void *);
#endif
#ifndef OV_SELF_0219ED94
extern void BossMech_ChaosPackPair(void *, int, int);
#endif
#ifndef OV_SELF_0219EDAC
extern void BossMech_PhaseCombinedEnter(void *);
#endif
#ifndef OV_SELF_0219EDD8
extern void BossMech_PhaseCombinedExit(void *);
#endif
#ifndef OV_SELF_0219EE04
extern void *BossMech_PhaseCombinedDelDtor(void *);
#endif
#ifndef OV_SELF_0219EE10
extern void BossMech_PhaseSplitEnter(void *);
#endif
#ifndef OV_SELF_0219EEAC
extern void BossMech_PhaseSplitExit(void *);
#endif
#ifndef OV_SELF_0219EED8
extern void *BossMech_PhaseSplitDelDtor(void *);
#endif
#ifndef OV_SELF_0219EEE4
extern void *BossMech_ActorCreate(unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219EF00
extern void *BossMech_ActorCtor(void *, unsigned int, int);
#endif
#ifndef OV_SELF_0219EF40
extern void *BossMech_ActorDtor(void *);
#endif
#ifndef OV_SELF_0219EF60
extern void *BossMech_ActorDeletingDtor(void *);
#endif
#ifndef OV_SELF_0219EF88
extern void *BossMech_ActorCreateCtrl(void);
#endif
#ifndef OV_SELF_0219EF9C
extern void BossMech_ActorTickProjectiles(void *);
#endif
#ifndef OV_SELF_0219EFA4
extern void BossMech_ActorGetFootHeight(void *, int, void *);
#endif
#ifndef OV_SELF_0219EFF4
extern int BossMech_ActorMapPartToSpecies(void *, unsigned int);
#endif
#ifndef OV_SELF_0219F030
extern int BossMech_SetArenaCameraMode(int);
#endif
#ifndef OV_SELF_0219F054
extern void BossMech_ActorOnNetPacket(void *, void *);
#endif
#ifndef OV_SELF_0219F088
extern void BossMech_ActorDispatchPacket(void *, const void *);
#endif
#ifndef OV_SELF_0219F12C
extern void BossMech_NetPacketInitHdr(void *);
#endif
#ifndef OV_SELF_0219F13C
extern void *BossMech_NetCmd4Init(void *);
#endif
#ifndef OV_SELF_0219F14C
extern void *BossMech_NetPacketSetMeta(void *, unsigned char, int);
#endif
#ifndef OV_SELF_0219F164
extern void BossMech_NetCopyCmd4A(void *, const void *);
#endif
#ifndef OV_SELF_0219F180
extern void BossMech_ActorRecvMobiusCmd(void *, void *);
#endif
#ifndef OV_SELF_0219F190
extern void BossMech_ActorSendChaosCmd(const void *, const void *);
#endif
#ifndef OV_SELF_0219F1F0
extern void *BossMech_NetCmd4InitU8(void *);
#endif
#ifndef OV_SELF_0219F200
extern void BossMech_NetCopyCmd4B(void *, const void *);
#endif
#ifndef OV_SELF_0219F21C
extern void BossMech_ActorRecvChaosCmd(void *, void *);
#endif
#ifndef OV_SELF_0219F22C
extern void BossMech_ActorSendCoreCmd(const void *, const void *);
#endif
#ifndef OV_SELF_0219F2C4
extern void BossMech_ActorRecvCoreCmd(void *, void *);
#endif
#ifndef OV_SELF_0219F2D4
extern void BossMech_ActorSendGridWave(void *, void *);
#endif
#ifndef OV_SELF_0219F34C
extern void BossMech_ActorRecvGridWave(void *, void *);
#endif
#ifndef OV_SELF_0219F35C
extern void BossMech_ActorSendGridTrap(void *, void *);
#endif
#ifndef OV_SELF_0219F3D4
extern void BossMech_ActorRecvGridTrap(void *, void *);
#endif
#ifndef OV_SELF_0219F3E4
extern void BossMech_ActorSendSplitAnchor(void *, int);
#endif
#ifndef OV_SELF_0219F544
extern void BossMech_NetZeroCoords4(void *);
#endif
#ifndef OV_SELF_0219F550
extern void BossMech_ActorRecvSplitAnchor(void *, void *);
#endif
#ifndef OV_SELF_0219F568
extern void *BossMech_ProjMgrCreate(void *);
#endif
#ifndef OV_SELF_0219F58C
extern void BossMech_ProjMgrDestroy(void *);
#endif
#ifndef OV_SELF_0219F5CC
extern void BossMech_ProjMgrUpdateAll(void *);
#endif
#ifndef OV_SELF_0219F628
extern unsigned int BossMech_ProjMgrRegister(void *, void *);
#endif
#ifndef OV_SELF_0219F65C
extern void BossMech_ProjMgrUnregister(void *, unsigned int);
#endif
#ifndef OV_SELF_0219F678
extern int BossMech_ProjMgrHasFreeSlot(void *);
#endif
#ifndef OV_SELF_0219F694
extern void *BossMech_ProjMgrResolve(void *, unsigned int);
#endif
#ifndef OV_SELF_0219F6B8
extern void *BossMech_ProjMgrCtor(void *);
#endif
#ifndef OV_SELF_0219F6CC
extern void BossMech_ProjMgrDespawn(void *, unsigned);
#endif
#ifndef OV_SELF_0219F700
extern void *BossMech_ProjBaseCtor(void *);
#endif
#ifndef OV_SELF_0219F73C
extern void *BossMech_ProjBaseDtor(void *);
#endif
#ifndef OV_SELF_0219F760
extern void *BossMech_ProjBaseDeletingDtor(void *);
#endif
#ifndef OV_SELF_0219F788
extern void *BossMech_ProjBaseRelease(void *);
#endif
#ifndef OV_SELF_0219F7AC
extern int BossMech_OrbProjSpawn(void *, const void *);
#endif
#ifndef OV_SELF_0219F808
extern void *BossMech_OrbProjDescInit(void *);
#endif
#ifndef OV_SELF_0219F83C
extern void *BossMech_OrbProjCtor(void *, const void *);
#endif
#ifndef OV_SELF_0219F888
extern void *BossMech_OrbProjDescCopy(void *, const void *);
#endif
#ifndef OV_SELF_0219F8C4
extern void *BossMech_OrbProjDtor(void *);
#endif
#ifndef OV_SELF_0219F8D0
extern void *BossMech_OrbProjDeletingDtor(void *);
#endif
#ifndef OV_SELF_0219F8E4
extern void BossMech_OrbProjActivate(void *, void *);
#endif
#ifndef OV_SELF_0219FA40
extern void BossMech_OrbProjDespawn(void *, void *);
#endif
#ifndef OV_SELF_0219FA6C
extern void BossMech_OrbProjUpdate(void *, void *);
#endif
#ifndef OV_SELF_0219FC0C
extern int BossMech_OrbProjInArenaBounds(void *);
#endif
#ifndef OV_SELF_0219FC38
extern int BossMech_BoltProjSpawn(void *, const void *);
#endif
#ifndef OV_SELF_0219FC94
extern void *BossMech_BoltProjDescInit(void *);
#endif
#ifndef OV_SELF_0219FCC4
extern void *BossMech_BoltProjCtor(void *, const void *);
#endif
#ifndef OV_SELF_0219FD14
extern void *BossMech_BoltProjDescCopy(void *, const void *);
#endif
#ifndef OV_SELF_0219FD4C
extern void *BossMech_BoltProjDtor(void *);
#endif
#ifndef OV_SELF_0219FD58
extern void *BossMech_BoltProjDeletingDtor(void *);
#endif
#ifndef OV_SELF_0219FD6C
extern void BossMech_BoltProjActivate(void *, void *);
#endif
#ifndef OV_SELF_0219FEC8
extern void BossMech_BoltProjDespawn(void *, void *);
#endif
#ifndef OV_SELF_0219FEF4
extern void BossMech_BoltProjUpdate(void *, void *);
#endif
#ifndef OV_SELF_021A006C
extern int BossMech_BoltProjIsAlive(void *);
#endif
#ifndef OV_SELF_021A00BC
extern void *BossMech_CtrlCtor(void *);
#endif
#ifndef OV_SELF_021A0160
extern void *BossMech_CtrlCopyParams6(void *, const void *);
#endif
#ifndef OV_SELF_021A0188
extern void *BossMech_PhaseIntroCtor(void *);
#endif
#ifndef OV_SELF_021A019C
extern void *BossMech_PhaseBaseCtor(void *);
#endif
#ifndef OV_SELF_021A01AC
extern void *BossMech_PhaseDefeatCtor(void *);
#endif
#ifndef OV_SELF_021A01C0
extern void *BossMech_PhaseCombinedCtor(void *);
#endif
#ifndef OV_SELF_021A01D4
extern void *BossMech_PhaseSplitCtor(void *);
#endif
#ifndef OV_SELF_021A01E8
extern void *BossMech_CtrlDtor(void *);
#endif
#ifndef OV_SELF_021A027C
extern void *BossMech_CtrlDeletingDtor(void *);
#endif
#ifndef OV_SELF_021A0318
extern void BossMech_CtrlBindOwner(void *, void *);
#endif
#ifndef OV_SELF_021A0348
extern void BossMech_CtrlTriggerDefeat(void *);
#endif
#ifndef OV_SELF_021A035C
extern void BossMech_CtrlOnDamaged(void *, void *);
#endif
#ifndef OV_SELF_021A0378
extern void BossMech_CtrlUpdate(void *);
#endif
#ifndef OV_SELF_021A0428
extern int BossMech_IsLocalHost(void);
#endif
#ifndef OV_SELF_021A0438
extern int BossMech_CtrlRequestSplit(void *);
#endif
#ifndef OV_SELF_021A0450
extern void BossMech_CtrlRefreshHpTuning(void *);
#endif
#ifndef OV_SELF_021A0570
extern unsigned int BossMech_CtrlGetAnchor(void *, void *, void *, void *);
#endif
#ifndef OV_SELF_021A0584
extern int BossMech_CtrlGetArenaTileRadius(void *);
#endif
#ifndef OV_SELF_021A05A8
extern int BossMech_CtrlPickRandomTile(void *, void *, void *);
#endif
#ifndef OV_SELF_021A05D4
extern void BossMech_CtrlClampTile(void *, void *, void *);
#endif
#ifndef OV_SELF_021A0610
extern void BossMech_CtrlApplyMobiusPacket(void *, void *);
#endif
#ifndef OV_SELF_021A0628
extern void BossMech_CtrlApplyChaosPacket(void *, void *);
#endif
#ifndef OV_SELF_021A0640
extern void BossMech_CtrlApplyCorePacket(void *, void *);
#endif
#ifndef OV_SELF_021A0658
extern void BossMech_CtrlApplyGridWave(void *, void *);
#endif
#ifndef OV_SELF_021A0678
extern void BossMech_CtrlApplyGridTrap(void *, void *);
#endif
#ifndef OV_SELF_021A0698
extern void BossMech_CtrlApplySplitAnchor(void *, void *, void *, void *);
#endif
#ifndef OV_SELF_021A06E8
extern int BossMech_CtrlGetInitialPhase(void *);
#endif
#ifndef OV_SELF_021A06EC
extern void BossMech_PhaseIntroEnter(void *);
#endif
#ifndef OV_SELF_021A0758
extern void *BossMech_PhaseIntroDelDtor(void *);
#endif
#ifndef OV_SELF_021A0764
extern void BossMech_PhaseDefeatEnter(void *);
#endif
#ifndef OV_SELF_021A0790
extern void BossMech_PhaseDefeatUpdate(void *);
#endif
#ifndef OV_SELF_021A07C0
extern void BossMech_DefeatTwinEnter(void *, void *, void *);
#endif
#ifndef OV_SELF_021A0848
extern void BossMech_DefeatTwinUpdate(void *, void *, void *);
#endif
#ifndef OV_SELF_021A0890
extern void BossMech_DefeatHumiliasEnter(void *, void *, void *);
#endif
#ifndef OV_SELF_021A090C
extern void BossMech_DefeatHumiliasUpdate(void *, void *, void *);
#endif
#ifndef OV_SELF_021A0960
extern void *BossMech_PhaseDefeatDelDtor(void *);
#endif
#ifndef OV_SELF_021A0EC0
extern void BossMech_InitCoreStaticTables(void);
#endif
#ifndef OV_SELF_021A0F84
extern void BossMech_InitMobiusStateTable(void);
#endif
#ifndef OV_SELF_021A0FCC
extern void BossMech_InitChaosStateTable(void);
#endif
#ifndef OV_SELF_021A1008
extern void BossMech_InitProjBounds(void);
#endif

#ifdef __cplusplus
}

/* ---- C++ helpers & member-pointer state tables ---- */
struct BossMechCppVec3 {
    union {
        struct { int x, y, z; };
        int w[3];
    };
};

struct BossMechOrbRequest {
    int kind;
    int id;
    BossMechCppVec3 position;
    BossMechCppVec3 direction;
    int count;
    int scale;
};

struct BossMechPlayerStats {
    unsigned short s[4];
};

class BossMechPlayer {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int v16();
    bool IsType3() { return v16() == 3; }
    unsigned char pad[0xb0];
    int x;
    int y;
    int z;
};

struct BossMechCameraObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void shake(int, int);
};

struct BossMechCamera {
    char pad[0x5c];
    BossMechCameraObj *obj;
};

struct BossMechCoreDtorObj;
typedef void (BossMechCoreDtorObj::*BossMechCoreDtorFn)();
struct BossMechCoreExitEntry {
    BossMechCoreDtorFn exit;
    int pad[4];
};
struct BossMechCoreDtorObj {
    void *vtbl;
    unsigned int pad[16];
    int state;
};

struct BossMechCoreUpdateObj;
typedef void (BossMechCoreUpdateObj::*BossMechCoreUpdateFn)(void);
struct BossMechCoreUpdateEntry {
    BossMechCoreUpdateFn fn;
    int pad[4];
};

struct BossMechVecArr {
    int v[3];
};

struct BossMechCoreStateObj;
typedef void (BossMechCoreStateObj::*BossMechCoreStateFn)(void);
struct BossMechCoreStateEntry {
    BossMechCoreStateFn enter;
    BossMechCoreStateFn exit;
    BossMechCoreStateFn unk;
};
struct BossMechCoreStateObj {
    unsigned char pad0[0x10];
    BossMechVecArr pos;
    unsigned char pad1[0x0c];
    unsigned short rot[3];
    unsigned short pad2;
    BossMechVecArr prevPos;
    unsigned short prevRot[3];
    unsigned short pad3;
    int state;
    int timer;
    unsigned char pad4[0x100];
    signed char params[8];
};

struct BossMechMobiusUpdateObj {
    int pad[16];
    unsigned int state;
    int timer;
    virtual void dummy();
};
typedef void (BossMechMobiusUpdateObj::*BossMechMobiusUpdateFn)();
struct BossMechMobiusUpdateEntry {
    BossMechMobiusUpdateFn fn;
    int pad[5];
};

struct BossMechMobiusStateObj;
typedef void (BossMechMobiusStateObj::*BossMechMobiusStateFn)();
struct BossMechMobiusStateEntry {
    BossMechMobiusStateFn enter;
    BossMechMobiusStateFn exit;
    int pad[3];
};
struct BossMechMobiusStateObj {
    unsigned int pad0[4];
    BossMechCppVec3 pos;
    unsigned int pad1[3];
    unsigned short rot[3];
    unsigned short pad2;
    BossMechCppVec3 saved_pos;
    unsigned short saved_rot[3];
    unsigned short pad3;
    int state;
    int timer;
    unsigned int pad4[3];
    unsigned short pad5;
    signed char params[4];
};

struct BossMechMobiusExitEntry {
    BossMechCoreDtorFn exit;
    int pad[5];
};

struct BossMechChaosUpdateObj {
    unsigned char pad0[0x44];
    int state;
    int timer;
    unsigned char pad1[0x50];
    int a;
    int b;
    int c;
    unsigned char pad2[0x1c];
    int sub_timer;
};
typedef void (BossMechChaosUpdateObj::*BossMechChaosUpdateFn)();
struct BossMechChaosUpdateEntry {
    BossMechChaosUpdateFn fn;
    int pad[4];
};

struct BossMechChaosStateObj;
typedef void (BossMechChaosStateObj::*BossMechChaosStateFn)();
struct BossMechChaosStateEntry {
    BossMechChaosStateFn enter;
    BossMechChaosStateFn exit;
    int pad[2];
};
struct BossMechChaosStateObj {
    unsigned int pad0[4];
    BossMechCppVec3 pos;
    unsigned int pad1[3];
    unsigned short rot[3];
    unsigned short pad2;
    BossMechCppVec3 saved_pos;
    unsigned short saved_rot[3];
    unsigned short pad3;
    int state;
    int timer;
    unsigned int pad4[3];
    unsigned short pad5;
    signed char params[4];
};

struct BossMechChaosSweepObj {
    unsigned int pad0[4];
    BossMechCppVec3 pos;
    unsigned int pad1[3];
    unsigned short rx;
    unsigned short ry;
    unsigned short rz;
    unsigned short pad2;
    BossMechCppVec3 saved_pos;
    unsigned short srx;
    unsigned short sry;
    unsigned short srz;
    unsigned short pad3;
    int state;
    int timer;
    unsigned int pad4[4];
    signed char target_x;
    signed char target_z;
    unsigned short pad5;
    unsigned int pad6[16];
    int vis;
    unsigned int pad7[2];
    int fx_id;
    BossMechCppVec3 fx_pos;
};

struct BossMechNetDispatchObj {};
typedef void (BossMechNetDispatchObj::*BossMechNetHandlerFn)(const signed char *);

class BossMechProjVtbl {
public:
    virtual void invoke0(void);
    virtual void invoke1(void *);
    virtual void invoke2(void *);
    virtual void invoke3(void);
    virtual void invoke4(void);
};

extern "C" {
#ifdef OV_SELF_02198B54
extern BossMechCppVec3 g_ZeroVec3Const;
#endif
#ifdef OV_SELF_0219DD74
extern BossMechCamera *g_StageCameraMgr;
#endif
extern BossMechCppVec3 G10_Vec3Sub(const BossMechCppVec3 &, const BossMechCppVec3 &);
extern BossMechCppVec3 G10_Vec3Add(const BossMechCppVec3 &, const BossMechCppVec3 &);
extern BossMechCppVec3 VecFx32_Scale(const int &, const BossMechCppVec3 &);
extern BossMechCoreExitEntry g_BossMech_CoreStateExits[];
extern const BossMechCoreUpdateEntry g_BossMech_CoreStateUpdates[];
extern BossMechMobiusExitEntry g_BossMech_MobiusStateExits[];
extern BossMechMobiusUpdateEntry g_BossMech_MobiusStateUpdates[];
extern BossMechMobiusStateEntry g_BossMech_MobiusStateTable[];
extern const BossMechChaosUpdateEntry g_BossMech_ChaosStateUpdates[];
extern BossMechNetHandlerFn g_BossMech_NetPacketTable[];
#ifdef OV_SELF_021A0FCC
extern BossMechPair g_BossMech_ChaosStateTable[];
extern BossMechPair g_BossMech_ChaosStateTail[];
#else
extern BossMechChaosStateEntry g_BossMech_ChaosStateTable[];
#endif
}

extern BossMechCoreStateEntry g_BossMech_CoreStateTable[];

static inline int BossMech_FxMul(int lhs, int rhs)
{
    return OV_S32((((long long)lhs * rhs) + BOSSMECH_FX_HALF_ROUND) >> 12);
}

#endif /* __cplusplus */

#endif /* PSZ_OV022_H */
