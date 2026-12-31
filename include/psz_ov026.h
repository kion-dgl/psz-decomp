/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov026 (EnemyRioh — Rioh Snowfield enemy actors, AI state
 * machines, and attacks: Usanny [rabbit, kinds 15..16], Reyhound [wolf,
 * kind 18], Hildegigas [gorilla, kinds 19..21], and Stagg [deer, kind 17]).
 */
#ifndef PSZ_OV026_H
#define PSZ_OV026_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum EnemyRiohBoolEnum {
    ENEMY_RIOH_FALSE = 0,
    ENEMY_RIOH_TRUE  = 1
} EnemyRiohBoolEnum;

#define OV026_ENUM_BOOL(cond)         ((cond) ? ENEMY_RIOH_TRUE : ENEMY_RIOH_FALSE)
#define OV026_IS_TRUE(cond)           (OV026_ENUM_BOOL(cond) != 0)
#define OV026_IS_FALSE(cond)          (OV026_ENUM_BOOL(cond) == 0)
#define OV026_IS_ONE(cond)            (OV026_ENUM_BOOL(cond) == 1)
#define OV026_CPP_TRUE(cond)          (OV_BOOL_TEST(cond) != 0)
#define OV026_CPP_FALSE(cond)         (OV_BOOL_TEST(cond) == 0)
#define OV026_CPP_ONE(cond)           (OV_BOOL_TEST(cond) == 1)
#define OV026_CPP_NOT_ONE(cond)       (OV_BOOL_TEST(cond) != 1)
#define OV026_CPP_IS_ZERO(expr)       (OV_BOOL_TEST((expr) != 0) == 0)
#define OV026_FX_MUL(a, b)            ((int)(((long long)(a) * (b) + 2048) >> 12))
#define OV026_FX_MUL_U(a, b)          ((unsigned int)(((long long)(a) * (b) + 2048) >> 12))
#define OV026_FX_MUL_U16(a, b)        ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV026_FX_ROUND_SHIFT(v64)     ((int)(((v64) + 2048) >> 12))
#define OV026_FX_ROUND_SHIFT_U(v64)   ((unsigned int)(((v64) + 2048) >> 12))
#define OV026_SINCOS_IDX(yaw)         (((int)(yaw) >> 4) * 2)
#define OV026_VCALL4_RELEASE(obj)     (((EnemyRiohReleaseFn)(*(unsigned int **)(obj))[4])(obj))

static inline int ov026_fx_mul(long long a, long long b)
{
    return (int)((a * b + 0x800) >> 12);
}

typedef void (*EnemyRiohReleaseFn)(void *);
typedef void (*EnemyRiohFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyRiohGetPosFn)(int, void *);

#define OV026_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyRiohFxInitFn)((unsigned int)(g_EnemyRioh_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV026_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyRiohGetPosFn)((unsigned int)(g_EnemyRioh_GetActorPosThumb) + 0u))((handle), (out)))

/* ---- EnemyRioh tuning constants ---- */
#define ENEMY_RIOH_FX_ONE                   0x1000
#define ENEMY_RIOH_FX_HALF                  0x800
#define ENEMY_RIOH_ANGLE_QUARTER            0x4000u
#define ENEMY_RIOH_ANGLE_HALF               0x8000u
#define ENEMY_RIOH_ANGLE_FULL               0x10000u
#define ENEMY_RIOH_HANDLE_NONE              (-1)
#define ENEMY_RIOH_HANDLE_NONE_U            (~0u)
#define ENEMY_RIOH_FLAG_DEAD_DONE           0x10000u

#define ENEMY_RIOH_STAGG_KIND               17
#define ENEMY_RIOH_REYHOUND_KIND            18
#define ENEMY_RIOH_HILDEGIGAS_BASE_KIND     19

#define ENEMY_RIOH_USANNY_ACTOR_SIZE        0xd4u
#define ENEMY_RIOH_USANNY_AI_SIZE           0x54u
#define ENEMY_RIOH_REYHOUND_ACTOR_SIZE      216u
#define ENEMY_RIOH_REYHOUND_AI_SIZE         0x54u
#define ENEMY_RIOH_HILDEGIGAS_ACTOR_SIZE    220u
#define ENEMY_RIOH_HILDEGIGAS_AI_SIZE       0x58u
#define ENEMY_RIOH_STAGG_ACTOR_SIZE         216u
#define ENEMY_RIOH_STAGG_AI_SIZE            0x5cu

/* ---- Core math & actor structures ---- */
typedef struct EnemyRiohVec3 {
    int x;
    int y;
    int z;
} EnemyRiohVec3;

typedef struct EnemyRiohMoveFrame {
    EnemyRiohVec3 step_vel;
    EnemyRiohVec3 steer_vel;
    EnemyRiohVec3 direction;
} EnemyRiohMoveFrame;

typedef struct EnemyRiohPunchFrame {
    EnemyRiohVec3 scaled;
    EnemyRiohVec3 direction;
} EnemyRiohPunchFrame;

typedef struct EnemyRiohPlayerActor {
    unsigned char pad_00[0x9c];
    EnemyRiohVec3 pos;
} EnemyRiohPlayerActor;

typedef struct EnemyRiohProjDesc {
    unsigned short ids[7];
    int            param_10;
    int            param_14;
    int            rate;
    unsigned int   flags;
    EnemyRiohVec3  position;
    EnemyRiohVec3  scale;
    short          rotation[4];
    int            slot_40;
    int            slot_44;
    int            slot_48;
    int            slot_4c;
    int            slot_50;
    int            kind;
    int            owner_id;
    int            param_5c;
    int            param_60;
} EnemyRiohProjDesc;

typedef struct EnemyRiohProjEffect {
    unsigned char pad_00[0x44];
    int           lifetime_base;
    unsigned int  lifetime_end;
} EnemyRiohProjEffect;

typedef struct EnemyRiohBoneEntry {
    unsigned char pad_00[13];
    signed char   mode;
} EnemyRiohBoneEntry;

typedef struct EnemyRiohBaseActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    unsigned char  pad_10[0x08];
    short          current_hp;
    short          pad_1a;
    unsigned char  pad_1c[0x18];
    int            hp_threshold_unit;
    EnemyRiohVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x4c];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
} EnemyRiohBaseActor;

typedef struct EnemyRiohWolfActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    unsigned char  pad_10[0x08];
    short          current_hp;
    short          pad_1a;
    unsigned char  pad_1c[0x18];
    int            hp_threshold_unit;
    EnemyRiohVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x4c];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    unsigned int   anim_event_flags;
} EnemyRiohWolfActor;

typedef struct EnemyRiohGorillaActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    unsigned char  pad_10[0x08];
    short          current_hp;
    short          pad_1a;
    unsigned char  pad_1c[0x18];
    int            hp_threshold_unit;
    EnemyRiohVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x4c];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    int            variant;
    unsigned int   anim_event_flags;
} EnemyRiohGorillaActor;

/* ---- AI Controller & State structures ---- */
typedef struct EnemyRiohStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} EnemyRiohStateBase;

typedef struct EnemyRiohTimedState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   timer;
} EnemyRiohTimedState;

typedef struct EnemyRiohCountState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    unsigned int  count;
    unsigned int  limit;
} EnemyRiohCountState;

typedef struct EnemyRiohTargetState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    EnemyRiohVec3  target_pos;
} EnemyRiohTargetState;

typedef struct EnemyRiohMoveState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    EnemyRiohVec3  step_vel;
    EnemyRiohVec3  steer_vel;
} EnemyRiohMoveState;

typedef struct EnemyRiohChargeState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    EnemyRiohVec3  step_vel;
    EnemyRiohVec3  steer_vel;
    int            phase;
} EnemyRiohChargeState;

typedef struct EnemyRiohUsannyAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_idle;
    void         *state_flinch;
    void         *state_death;
    void         *state_attack;
    void         *state_chase;
    void         *state_wander;
    int           next_action;
    int           target_handle;
} EnemyRiohUsannyAi;

typedef struct EnemyRiohReyhoundAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_strafe;
    void         *state_wait;
    void         *state_circle;
    void         *state_lunge;
    void         *state_flinch;
    void         *state_death;
    int           target_handle;
    int           reserved_50;
} EnemyRiohReyhoundAi;

typedef struct EnemyRiohHildegigasAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_punch;
    void         *state_flinch;
    void         *state_death;
    void         *state_leap;
    void         *state_rush;
    void         *state_idle;
    void         *state_chase;
    int           target_handle;
    unsigned int  hp_trigger_mask;
} EnemyRiohHildegigasAi;

typedef struct EnemyRiohStaggAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_evade;
    void         *state_idle;
    void         *state_circle;
    void         *state_attack;
    void         *state_flinch;
    void         *state_death;
    int           target_handle;
    unsigned int  attacked_flag;
    int           attack_kind;
    unsigned int  evade_count;
} EnemyRiohStaggAi;

typedef struct EnemyRiohHildegigasRangeCfg {
    int punch_range;
    int leap_range;
} EnemyRiohHildegigasRangeCfg;

/* ---- Established ARM9 symbol bridges ---- */
#define FieldActorMgr_FindSlot          FUN_020352a4
#define EnemyActor_Ctor                 FUN_020352dc
#define vec3_set                        FUN_02035408
#define StageActor_BaseDtorV5           FUN_02035518
#define FieldRand_Mod                   FUN_02035b60
#define G8Vec3_NormalizeInPlace         FUN_02036368
#define G8EnemyActor_SetPos             FUN_02036384
#define EffectPool_FindBone             FUN_02036888
#define G8EnemyActor_GetSpeed           FUN_02036c34
#define StageActor_LockFxBit            FUN_02036f08
#define G8EnemyActor_GetForward         FUN_02036f7c
#define StageActor_SteerTowardDirV5     FUN_02036fbc
#define StageActor_GetDeltaToTarget     FUN_020370b8
#define PartyActor_GetForwardVector     FUN_020370ec
#define StageActor_RandRange            FUN_02037208
#define EnemyAI_FindNearestTarget       FUN_02037294
#define G10_Vec3Length                  FUN_02037390
#define StageQuest_GetDifficulty        FUN_02037578
#define StageStateHost_CtorA            FUN_02037760
#define StageStateHost_DtorB            FUN_02037848
#define StageStateMachine_QueueNext     FUN_02037910
#define StageStateMachine_QueueDefault  FUN_02037924
#define ActorReg_GetPlayer              FUN_02039200
#define StageEvent_StartTrack           FUN_02040c0c
#define StageEvent_IsTrackEmpty         FUN_02040d2c
#define StageEvent_IsTrackEnding        FUN_02040d44
#define StageEvent_IsTrackComplete      FUN_02041474
#define Upper4_StaticFxParam_Init       FUN_02042960
#define ModelPartList_SetPartVisible    FUN_02043ea4
#define G9EnemyPart_SetHitFlag          FUN_02044570
#define ColliderList_SetSlotActive      FUN_020445a8
#define G10_ProjSpawnObject             FUN_02046d94
#define Arm_VecDotV5                    FUN_0205c7ac
#define StageVec3_NormalizeHw           FUN_0205c8cc
#define FX_AcosIdx                      FUN_0205cc08
#define HandleTable_IsEmpty             FUN_02075090
#define EnemyAI_SelectBestTarget        FUN_02086a90
#define CurveVec3_ScaleFx32             FUN_02091cc0
#define Vec3Fx_CopyNormalize            FUN_020b78d0
#define psz_new                         FUN_020ba894
#define psz_delete                      FUN_020ba8ac
#define Math_RotateVecY                 FUN_020bbfbc
#define Fx32_MulToDst                   FUN_020bc5cc
#define Fx32_DivPtr                     FUN_020bc610

/* ---- ARM9 global symbol bridges ---- */
#define g_EnemyRioh_StaticFxInitThumb   DAT_02042961
#define g_EnemyRioh_GetActorPosThumb    DAT_020866b5
#define g_EnemyRioh_SinCosTable         DAT_020ed83c
#define g_EnemyRioh_StateBaseVtable     DAT_020f6fb0
#define g_EnemyRioh_ZeroVec3            DAT_020fc958
#define g_EnemyRioh_ZeroFx              DAT_020fc988
#define g_EnemyRioh_EntityRegistry      DAT_02108cf4

/* ---- ov026 function bridges: Usanny (Rabbit, kinds 15..16) ---- */
#define EnemyRioh_UsannyAiCtor              FUN_overlay_26__02197f80
#define EnemyRioh_UsannySpawnStateCtor      FUN_overlay_26__0219801c
#define EnemyRioh_StateBaseCtor             FUN_overlay_26__02198030
#define EnemyRioh_UsannyIdleStateCtor       FUN_overlay_26__02198040
#define EnemyRioh_UsannyFlinchStateCtor     FUN_overlay_26__02198054
#define EnemyRioh_UsannyDeathStateCtor      FUN_overlay_26__02198068
#define EnemyRioh_UsannyAttackStateCtor     FUN_overlay_26__0219807c
#define EnemyRioh_UsannyChaseStateCtor      FUN_overlay_26__02198090
#define EnemyRioh_UsannyWanderStateCtor     FUN_overlay_26__021980a4
#define EnemyRioh_UsannyAiDtor              FUN_overlay_26__021980b8
#define EnemyRioh_UsannyAiDeletingDtor      FUN_overlay_26__0219814c
#define EnemyRioh_UsannyAiUpdate            FUN_overlay_26__021981e8
#define EnemyRioh_UsannyAiOnHit             FUN_overlay_26__02198250
#define EnemyRioh_UsannyAiOnDeath           FUN_overlay_26__02198264
#define EnemyRioh_UsannyAiGetTargetPos      FUN_overlay_26__021982f4
#define EnemyRioh_UsannyAiGetInitialState   FUN_overlay_26__02198300
#define EnemyRioh_UsannySpawnEnter          FUN_overlay_26__02198304
#define EnemyRioh_UsannySpawnUpdate         FUN_overlay_26__02198328
#define EnemyRioh_UsannySpawnDelDtor        FUN_overlay_26__02198354
#define EnemyRioh_UsannyChaseEnter          FUN_overlay_26__02198360
#define EnemyRioh_UsannyChaseUpdate         FUN_overlay_26__021983a0
#define EnemyRioh_UsannyChaseTurnOffset     FUN_overlay_26__021984e0
#define EnemyRioh_UsannyChaseDelDtor        FUN_overlay_26__02198500
#define EnemyRioh_UsannyFlinchEnter         FUN_overlay_26__0219850c
#define EnemyRioh_UsannyFlinchUpdate        FUN_overlay_26__02198520
#define EnemyRioh_UsannyFlinchDelDtor       FUN_overlay_26__02198540
#define EnemyRioh_UsannyDeathEnter          FUN_overlay_26__0219854c
#define EnemyRioh_UsannyDeathUpdate         FUN_overlay_26__02198574
#define EnemyRioh_UsannyDeathDelDtor        FUN_overlay_26__021985d0
#define EnemyRioh_UsannyAttackEnter         FUN_overlay_26__021985dc
#define EnemyRioh_UsannyAttackDelDtor       FUN_overlay_26__02198650
#define EnemyRioh_UsannyCtor                FUN_overlay_26__0219865c
#define EnemyRioh_UsannyDtor                FUN_overlay_26__02198670
#define EnemyRioh_UsannyDeletingDtor        FUN_overlay_26__0219867c
#define EnemyRioh_UsannyCreate              FUN_overlay_26__02198690
#define EnemyRioh_UsannyCreateAi            FUN_overlay_26__021986ac
#define EnemyRioh_UsannyHookA               FUN_overlay_26__021986c0
#define EnemyRioh_UsannyHookB               FUN_overlay_26__021986c4
#define EnemyRioh_UsannyStepForward         FUN_overlay_26__021986c8
#define EnemyRioh_UsannyHookC               FUN_overlay_26__021987cc
#define EnemyRioh_UsannyHookD               FUN_overlay_26__021987d0
#define EnemyRioh_UsannyCalcHeadingDiff     FUN_overlay_26__021987d4
#define EnemyRioh_UsannyTurnToward          FUN_overlay_26__02198824
#define EnemyRioh_UsannyWanderEnter         FUN_overlay_26__021988f8
#define EnemyRioh_UsannyWanderUpdate        FUN_overlay_26__02198934
#define EnemyRioh_UsannyWanderDelDtor       FUN_overlay_26__02198994
#define EnemyRioh_UsannyIdleEnter           FUN_overlay_26__021989a0
#define EnemyRioh_UsannyIdleUpdate          FUN_overlay_26__021989c4
#define EnemyRioh_UsannyIdleDelDtor         FUN_overlay_26__02198b0c

/* ---- ov026 function bridges: Reyhound (Wolf, kind 18) ---- */
#define EnemyRioh_ReyhoundCircleEnter       FUN_overlay_26__02198b18
#define EnemyRioh_ReyhoundCircleDelDtor     FUN_overlay_26__02198cc8
#define EnemyRioh_ReyhoundCreate            FUN_overlay_26__02198cd4
#define EnemyRioh_ReyhoundCtor              FUN_overlay_26__02198cec
#define EnemyRioh_ReyhoundCreateAi          FUN_overlay_26__02198d0c
#define EnemyRioh_ReyhoundSetEventBit       FUN_overlay_26__02198d20
#define EnemyRioh_ReyhoundClearEventBit     FUN_overlay_26__02198d34
#define EnemyRioh_ReyhoundStepMove          FUN_overlay_26__02198d48
#define EnemyRioh_ReyhoundSteerMove         FUN_overlay_26__02198d88
#define EnemyRioh_ReyhoundHasEventBit0      FUN_overlay_26__02198dac
#define EnemyRioh_ReyhoundHasEventBit1      FUN_overlay_26__02198dbc
#define EnemyRioh_ReyhoundGetRadius         FUN_overlay_26__02198dd0
#define EnemyRioh_ReyhoundDtor              FUN_overlay_26__02198ddc
#define EnemyRioh_ReyhoundDeletingDtor      FUN_overlay_26__02198de8
#define EnemyRioh_ReyhoundAiCtor            FUN_overlay_26__02198dfc
#define EnemyRioh_ReyhoundSpawnStateCtor    FUN_overlay_26__02198e98
#define EnemyRioh_ReyhoundStrafeStateCtor   FUN_overlay_26__02198eac
#define EnemyRioh_ReyhoundCircleStateCtor   FUN_overlay_26__02198ec0
#define EnemyRioh_ReyhoundWaitStateCtor     FUN_overlay_26__02198ed4
#define EnemyRioh_ReyhoundLungeStateCtor    FUN_overlay_26__02198ee8
#define EnemyRioh_ReyhoundFlinchStateCtor   FUN_overlay_26__02198efc
#define EnemyRioh_ReyhoundDeathStateCtor    FUN_overlay_26__02198f10
#define EnemyRioh_ReyhoundAiDtor            FUN_overlay_26__02198f24
#define EnemyRioh_ReyhoundAiDeletingDtor    FUN_overlay_26__02198fb8
#define EnemyRioh_ReyhoundAiOnHit           FUN_overlay_26__02199054
#define EnemyRioh_ReyhoundAiOnDeath         FUN_overlay_26__02199068
#define EnemyRioh_ReyhoundAiUpdate          FUN_overlay_26__0219907c
#define EnemyRioh_ReyhoundAiAcquireTarget   FUN_overlay_26__0219915c
#define EnemyRioh_ReyhoundAiShouldLunge     FUN_overlay_26__02199180
#define EnemyRioh_ReyhoundAiShouldCircle    FUN_overlay_26__021991b4
#define EnemyRioh_ReyhoundAiIsBusy          FUN_overlay_26__021991d4
#define EnemyRioh_ReyhoundAiGetInitialState FUN_overlay_26__021991f0
#define EnemyRioh_ReyhoundSpawnEnter        FUN_overlay_26__021991f4
#define EnemyRioh_ReyhoundSpawnDelDtor      FUN_overlay_26__02199374
#define EnemyRioh_ReyhoundStrafeEnter       FUN_overlay_26__02199380
#define EnemyRioh_ReyhoundStrafeDelDtor     FUN_overlay_26__02199454
#define EnemyRioh_ReyhoundLungeEnter        FUN_overlay_26__02199460
#define EnemyRioh_ReyhoundLungeUpdate       FUN_overlay_26__021994e4
#define EnemyRioh_ReyhoundLungeDelDtor      FUN_overlay_26__02199530
#define EnemyRioh_ReyhoundFlinchEnter       FUN_overlay_26__0219953c
#define EnemyRioh_ReyhoundFlinchUpdate      FUN_overlay_26__02199550
#define EnemyRioh_ReyhoundFlinchDelDtor     FUN_overlay_26__02199570
#define EnemyRioh_ReyhoundDeathEnter        FUN_overlay_26__0219957c
#define EnemyRioh_ReyhoundDeathUpdate       FUN_overlay_26__021995a4
#define EnemyRioh_ReyhoundDeathDelDtor      FUN_overlay_26__02199600
#define EnemyRioh_ReyhoundWaitEnter         FUN_overlay_26__0219a138
#define EnemyRioh_ReyhoundWaitUpdate        FUN_overlay_26__0219a15c
#define EnemyRioh_ReyhoundWaitDelDtor       FUN_overlay_26__0219a188

/* ---- ov026 function bridges: Hildegigas (Gorilla, kinds 19..21) ---- */
#define EnemyRioh_HildegigasChaseEnter          FUN_overlay_26__0219960c
#define EnemyRioh_HildegigasChaseUpdate         FUN_overlay_26__02199620
#define EnemyRioh_HildegigasChaseDelDtor        FUN_overlay_26__021996a4
#define EnemyRioh_HildegigasCreate              FUN_overlay_26__021996b0
#define EnemyRioh_HildegigasCreateAi            FUN_overlay_26__021996cc
#define EnemyRioh_HildegigasCtor                FUN_overlay_26__021996e0
#define EnemyRioh_HildegigasSetEventBit         FUN_overlay_26__02199708
#define EnemyRioh_HildegigasClearEventBit       FUN_overlay_26__0219971c
#define EnemyRioh_HildegigasStepMove            FUN_overlay_26__02199730
#define EnemyRioh_HildegigasSteerMove           FUN_overlay_26__02199770
#define EnemyRioh_HildegigasHasEventBit4        FUN_overlay_26__02199794
#define EnemyRioh_HildegigasHasEventBit5        FUN_overlay_26__021997a8
#define EnemyRioh_HildegigasHasEventBit1        FUN_overlay_26__021997bc
#define EnemyRioh_HildegigasHasEventBit2        FUN_overlay_26__021997d0
#define EnemyRioh_HildegigasHasEventBit3        FUN_overlay_26__021997e4
#define EnemyRioh_HildegigasGetRadius           FUN_overlay_26__021997f8
#define EnemyRioh_HildegigasDtor                FUN_overlay_26__02199804
#define EnemyRioh_HildegigasDeletingDtor        FUN_overlay_26__02199810
#define EnemyRioh_HildegigasAiCtor              FUN_overlay_26__02199824
#define EnemyRioh_HildegigasSpawnStateCtor      FUN_overlay_26__021998d0
#define EnemyRioh_HildegigasPunchStateCtor      FUN_overlay_26__021998e4
#define EnemyRioh_HildegigasFlinchStateCtor     FUN_overlay_26__021998f8
#define EnemyRioh_HildegigasDeathStateCtor      FUN_overlay_26__0219990c
#define EnemyRioh_HildegigasLeapStateCtor       FUN_overlay_26__02199920
#define EnemyRioh_HildegigasRushStateCtor       FUN_overlay_26__02199934
#define EnemyRioh_HildegigasIdleStateCtor       FUN_overlay_26__02199948
#define EnemyRioh_HildegigasChaseStateCtor      FUN_overlay_26__0219995c
#define EnemyRioh_HildegigasAiDtor              FUN_overlay_26__02199970
#define EnemyRioh_HildegigasAiDeletingDtor      FUN_overlay_26__02199a18
#define EnemyRioh_HildegigasAiOnHit             FUN_overlay_26__02199ac4
#define EnemyRioh_HildegigasAiOnDeath           FUN_overlay_26__02199b20
#define EnemyRioh_HildegigasAiUpdate            FUN_overlay_26__02199b34
#define EnemyRioh_HildegigasAiAcquireTarget     FUN_overlay_26__02199be8
#define EnemyRioh_HildegigasAiShouldPunch       FUN_overlay_26__02199c0c
#define EnemyRioh_HildegigasAiShouldCounterRush FUN_overlay_26__02199c34
#define EnemyRioh_HildegigasAiShouldLeap        FUN_overlay_26__02199c94
#define EnemyRioh_HildegigasAiGetInitialState   FUN_overlay_26__02199cec
#define EnemyRioh_HildegigasSpawnEnter          FUN_overlay_26__02199cf0
#define EnemyRioh_HildegigasSpawnUpdate         FUN_overlay_26__02199d14
#define EnemyRioh_HildegigasSpawnDelDtor        FUN_overlay_26__02199d40
#define EnemyRioh_HildegigasPunchEnter          FUN_overlay_26__02199d4c
#define EnemyRioh_HildegigasPunchUpdate         FUN_overlay_26__02199e0c
#define EnemyRioh_HildegigasPunchDelDtor        FUN_overlay_26__02199e4c
#define EnemyRioh_HildegigasFlinchEnter         FUN_overlay_26__02199e58
#define EnemyRioh_HildegigasFlinchUpdate        FUN_overlay_26__02199e6c
#define EnemyRioh_HildegigasFlinchDelDtor       FUN_overlay_26__02199e8c
#define EnemyRioh_HildegigasDeathEnter          FUN_overlay_26__02199e98
#define EnemyRioh_HildegigasDeathUpdate         FUN_overlay_26__02199ebc
#define EnemyRioh_HildegigasDeathDelDtor        FUN_overlay_26__02199f18
#define EnemyRioh_HildegigasRushEnter           FUN_overlay_26__02199f24
#define EnemyRioh_HildegigasRushDelDtor         FUN_overlay_26__0219a0cc
#define EnemyRioh_HildegigasIdleEnter           FUN_overlay_26__0219a0d8
#define EnemyRioh_HildegigasIdleUpdate          FUN_overlay_26__0219a100
#define EnemyRioh_HildegigasIdleDelDtor         FUN_overlay_26__0219a12c
#define EnemyRioh_HildegigasLeapEnter           FUN_overlay_26__0219a194
#define EnemyRioh_HildegigasLeapDelDtor         FUN_overlay_26__0219a26c

/* ---- ov026 function bridges: Stagg (Deer, kind 17) ---- */
#define EnemyRioh_StaggCircleEnter          FUN_overlay_26__0219a278
#define EnemyRioh_StaggCircleDelDtor        FUN_overlay_26__0219a428
#define EnemyRioh_StaggCreate               FUN_overlay_26__0219a434
#define EnemyRioh_StaggCtor                 FUN_overlay_26__0219a44c
#define EnemyRioh_StaggCreateAi             FUN_overlay_26__0219a46c
#define EnemyRioh_StaggSetEventBit          FUN_overlay_26__0219a480
#define EnemyRioh_StaggClearEventBit        FUN_overlay_26__0219a494
#define EnemyRioh_StaggHandleAnimEvent      FUN_overlay_26__0219a4a8
#define EnemyRioh_StaggStepMove             FUN_overlay_26__0219a4b4
#define EnemyRioh_StaggSteerMove            FUN_overlay_26__0219a4f4
#define EnemyRioh_StaggHasEventBit0         FUN_overlay_26__0219a518
#define EnemyRioh_StaggHasEventBit1         FUN_overlay_26__0219a528
#define EnemyRioh_StaggCanFireInline        FUN_overlay_26__0219a53c
#define EnemyRioh_StaggFireIceShot          FUN_overlay_26__0219a540
#define EnemyRioh_StaggGetRadius            FUN_overlay_26__0219a62c
#define EnemyRioh_StaggDtor                 FUN_overlay_26__0219a638
#define EnemyRioh_StaggDeletingDtor         FUN_overlay_26__0219a644
#define EnemyRioh_StaggAiCtor               FUN_overlay_26__0219a658
#define EnemyRioh_StaggSpawnStateCtor       FUN_overlay_26__0219a6f8
#define EnemyRioh_StaggEvadeStateCtor       FUN_overlay_26__0219a70c
#define EnemyRioh_StaggCircleStateCtor      FUN_overlay_26__0219a720
#define EnemyRioh_StaggIdleStateCtor        FUN_overlay_26__0219a734
#define EnemyRioh_StaggAttackStateCtor      FUN_overlay_26__0219a748
#define EnemyRioh_StaggFlinchStateCtor      FUN_overlay_26__0219a75c
#define EnemyRioh_StaggDeathStateCtor       FUN_overlay_26__0219a770
#define EnemyRioh_StaggAiDtor               FUN_overlay_26__0219a784
#define EnemyRioh_StaggAiDeletingDtor       FUN_overlay_26__0219a818
#define EnemyRioh_StaggAiOnHit              FUN_overlay_26__0219a8b4
#define EnemyRioh_StaggAiOnDeath            FUN_overlay_26__0219a8d4
#define EnemyRioh_StaggAiUpdate             FUN_overlay_26__0219a8e8
#define EnemyRioh_StaggAiAcquireTarget      FUN_overlay_26__0219a9e4
#define EnemyRioh_StaggAiShouldMelee        FUN_overlay_26__0219aa08
#define EnemyRioh_StaggAiShouldRanged       FUN_overlay_26__0219aa3c
#define EnemyRioh_StaggAiShouldEvade        FUN_overlay_26__0219aaa0
#define EnemyRioh_StaggAiIsBusy             FUN_overlay_26__0219aadc
#define EnemyRioh_StaggAiGetInitialState    FUN_overlay_26__0219aaf8
#define EnemyRioh_StaggSpawnEnter           FUN_overlay_26__0219aafc
#define EnemyRioh_StaggSpawnDelDtor         FUN_overlay_26__0219ac7c
#define EnemyRioh_StaggEvadeEnter           FUN_overlay_26__0219ac88
#define EnemyRioh_StaggEvadeDelDtor         FUN_overlay_26__0219adb0
#define EnemyRioh_StaggAttackEnter          FUN_overlay_26__0219adbc
#define EnemyRioh_StaggAttackUpdate         FUN_overlay_26__0219ae48
#define EnemyRioh_StaggAttackDelDtor        FUN_overlay_26__0219aea4
#define EnemyRioh_StaggFlinchEnter          FUN_overlay_26__0219aeb0
#define EnemyRioh_StaggFlinchUpdate         FUN_overlay_26__0219aec4
#define EnemyRioh_StaggFlinchDelDtor        FUN_overlay_26__0219aee4
#define EnemyRioh_StaggDeathEnter           FUN_overlay_26__0219aef0
#define EnemyRioh_StaggDeathUpdate          FUN_overlay_26__0219af14
#define EnemyRioh_StaggDeathDelDtor         FUN_overlay_26__0219af70
#define EnemyRioh_StaggIdleEnter            FUN_overlay_26__0219af7c
#define EnemyRioh_StaggIdleUpdate           FUN_overlay_26__0219afa0
#define EnemyRioh_StaggIdleDelDtor          FUN_overlay_26__0219afcc

/* ---- ov026 function bridges: static fixed-point initializers ---- */
#define EnemyRioh_StaticInit_UsannyChaseRange       FUN_overlay_26__0219afe8
#define EnemyRioh_StaticInit_UsannyStepParams       FUN_overlay_26__0219affc
#define EnemyRioh_StaticInit_UsannyIdleRange        FUN_overlay_26__0219b02c
#define EnemyRioh_StaticInit_ReyhoundCircleParams   FUN_overlay_26__0219b040
#define EnemyRioh_StaticInit_ReyhoundAttackRange    FUN_overlay_26__0219b06c
#define EnemyRioh_StaticInit_ReyhoundSpawnParams    FUN_overlay_26__0219b080
#define EnemyRioh_StaticInit_ReyhoundStrafeParams   FUN_overlay_26__0219b0a4
#define EnemyRioh_StaticInit_ReyhoundLungeParams    FUN_overlay_26__0219b0c8
#define EnemyRioh_StaticInit_HildegigasChaseParams  FUN_overlay_26__0219b0ec
#define EnemyRioh_StaticInit_HildegigasRangeParams  FUN_overlay_26__0219b10c
#define EnemyRioh_StaticInit_HildegigasPunchSpeed   FUN_overlay_26__0219b12c
#define EnemyRioh_StaticInit_HildegigasRushParams   FUN_overlay_26__0219b140
#define EnemyRioh_StaticInit_HildegigasLeapParams   FUN_overlay_26__0219b174
#define EnemyRioh_StaticInit_StaggCircleParams      FUN_overlay_26__0219b198
#define EnemyRioh_StaticInit_StaggRangeParams       FUN_overlay_26__0219b1c4
#define EnemyRioh_StaticInit_StaggSpawnParams       FUN_overlay_26__0219b200
#define EnemyRioh_StaticInit_StaggEvadeParams       FUN_overlay_26__0219b224
#define EnemyRioh_StaticInit_StaggAttackParams      FUN_overlay_26__0219b248

/* ---- ov026 global symbol bridges ---- */
#define g_EnemyRioh_UsannyAiVtable              DAT_overlay_26__0219b2c8
#define g_EnemyRioh_UsannySpawnVtable           DAT_overlay_26__0219b2ec
#define g_EnemyRioh_UsannyChaseRange            DAT_overlay_26__0219b300
#define g_EnemyRioh_UsannyChaseVtable           DAT_overlay_26__0219b30c
#define g_EnemyRioh_UsannyFlinchVtable          DAT_overlay_26__0219b328
#define g_EnemyRioh_UsannyDeathVtable           DAT_overlay_26__0219b344
#define g_EnemyRioh_UsannyAttackVtable          DAT_overlay_26__0219b360
#define g_EnemyRioh_UsannyStepParamsRaw         DAT_0219b374
#define g_EnemyRioh_UsannyStepDist              DAT_overlay_26__0219b374
#define g_EnemyRioh_UsannyStepEndFrame          DAT_overlay_26__0219b378
#define g_EnemyRioh_UsannyStepStartFrame        DAT_overlay_26__0219b37c
#define g_EnemyRioh_UsannyActorVtable           DAT_overlay_26__0219b388
#define g_EnemyRioh_UsannyWanderVtable          DAT_overlay_26__0219b3e4
#define g_EnemyRioh_UsannyIdleRange             DAT_overlay_26__0219b3f8
#define g_EnemyRioh_UsannyIdleVtable            DAT_overlay_26__0219b404
#define g_EnemyRioh_ReyhoundCircleDistSq        DAT_overlay_26__0219b418
#define g_EnemyRioh_ReyhoundCircleParamB        DAT_overlay_26__0219b41c
#define g_EnemyRioh_ReyhoundCircleParamC        DAT_overlay_26__0219b420
#define g_EnemyRioh_ReyhoundCircleVtable        DAT_overlay_26__0219b42c
#define g_EnemyRioh_ReyhoundActorVtable         DAT_overlay_26__0219b448
#define g_EnemyRioh_ReyhoundAttackRangeSq       DAT_overlay_26__0219b49c
#define g_EnemyRioh_ReyhoundAiVtable            DAT_overlay_26__0219b4a8
#define g_EnemyRioh_ReyhoundSpawnOffset         DAT_overlay_26__0219b4c4
#define g_EnemyRioh_ReyhoundSpawnSpeed          DAT_overlay_26__0219b4c8
#define g_EnemyRioh_ReyhoundSpawnVtable         DAT_overlay_26__0219b4d4
#define g_EnemyRioh_ReyhoundStrafeSteerSpeed    DAT_overlay_26__0219b4e8
#define g_EnemyRioh_ReyhoundStrafeMoveSpeed     DAT_overlay_26__0219b4ec
#define g_EnemyRioh_ReyhoundStrafeVtable        DAT_overlay_26__0219b4f8
#define g_EnemyRioh_ReyhoundLungeSteerSpeed     DAT_overlay_26__0219b50c
#define g_EnemyRioh_ReyhoundLungeMoveSpeed      DAT_overlay_26__0219b510
#define g_EnemyRioh_ReyhoundLungeVtable         DAT_overlay_26__0219b51c
#define g_EnemyRioh_ReyhoundFlinchVtable        DAT_overlay_26__0219b538
#define g_EnemyRioh_ReyhoundDeathVtable         DAT_overlay_26__0219b554
#define g_EnemyRioh_HildegigasChaseSteerSpeed   DAT_overlay_26__0219b568
#define g_EnemyRioh_HildegigasChaseMoveSpeed    DAT_overlay_26__0219b56c
#define g_EnemyRioh_HildegigasChaseVtable       DAT_overlay_26__0219b578
#define g_EnemyRioh_HildegigasActorVtable       DAT_overlay_26__0219b594
#define g_EnemyRioh_HildegigasPunchRange        DAT_overlay_26__0219b5e8
#define g_EnemyRioh_HildegigasLeapRange         DAT_overlay_26__0219b5ec
#define g_EnemyRioh_HildegigasAiVtable          DAT_overlay_26__0219b5f8
#define g_EnemyRioh_HildegigasSpawnVtable       DAT_overlay_26__0219b61c
#define g_EnemyRioh_HildegigasPunchSpeed        DAT_overlay_26__0219b630
#define g_EnemyRioh_HildegigasPunchVtable       DAT_overlay_26__0219b63c
#define g_EnemyRioh_HildegigasFlinchVtable      DAT_overlay_26__0219b658
#define g_EnemyRioh_HildegigasDeathVtable       DAT_overlay_26__0219b674
#define g_EnemyRioh_HildegigasRushParamA        DAT_overlay_26__0219b688
#define g_EnemyRioh_HildegigasRushSteerSpeed    DAT_overlay_26__0219b68c
#define g_EnemyRioh_HildegigasRushMoveSpeed     DAT_overlay_26__0219b690
#define g_EnemyRioh_HildegigasRushVtable        DAT_overlay_26__0219b69c
#define g_EnemyRioh_HildegigasIdleVtable        DAT_overlay_26__0219b6b8
#define g_EnemyRioh_ReyhoundWaitVtable          DAT_overlay_26__0219b6d4
#define g_EnemyRioh_HildegigasLeapSteerSpeed    DAT_overlay_26__0219b6e8
#define g_EnemyRioh_HildegigasLeapMoveSpeed     DAT_overlay_26__0219b6ec
#define g_EnemyRioh_HildegigasLeapVtable        DAT_overlay_26__0219b6f8
#define g_EnemyRioh_StaggCircleDistSq           DAT_overlay_26__0219b70c
#define g_EnemyRioh_StaggCircleParamB           DAT_overlay_26__0219b710
#define g_EnemyRioh_StaggCircleParamC           DAT_overlay_26__0219b714
#define g_EnemyRioh_StaggCircleVtable           DAT_overlay_26__0219b720
#define g_EnemyRioh_StaggActorVtable            DAT_overlay_26__0219b73c
#define g_EnemyRioh_StaggRangeTable             DAT_overlay_26__0219b790
#define g_EnemyRioh_StaggEvadeRangeSq           DAT_overlay_26__0219b794
#define g_EnemyRioh_StaggRangedMaxSq            DAT_overlay_26__0219b798
#define g_EnemyRioh_StaggRangedMinSq            DAT_overlay_26__0219b79c
#define g_EnemyRioh_StaggAiVtable               DAT_overlay_26__0219b7a8
#define g_EnemyRioh_StaggSpawnOffset            DAT_overlay_26__0219b7c4
#define g_EnemyRioh_StaggSpawnSpeed             DAT_overlay_26__0219b7c8
#define g_EnemyRioh_StaggSpawnVtable            DAT_overlay_26__0219b7d4
#define g_EnemyRioh_StaggEvadeSteerSpeed        DAT_overlay_26__0219b7e8
#define g_EnemyRioh_StaggEvadeMoveSpeed         DAT_overlay_26__0219b7ec
#define g_EnemyRioh_StaggEvadeVtable            DAT_overlay_26__0219b7f8
#define g_EnemyRioh_StaggAttackSteerSpeed       DAT_overlay_26__0219b80c
#define g_EnemyRioh_StaggAttackMoveSpeed        DAT_overlay_26__0219b810
#define g_EnemyRioh_StaggAttackVtable           DAT_overlay_26__0219b81c
#define g_EnemyRioh_StaggFlinchVtable           DAT_overlay_26__0219b838
#define g_EnemyRioh_StaggDeathVtable            DAT_overlay_26__0219b854
#define g_EnemyRioh_StaggIdleVtable             DAT_overlay_26__0219b870

/* ---- External global declarations ---- */
extern unsigned char g_EnemyRioh_StaticFxInitThumb[];
extern unsigned char g_EnemyRioh_GetActorPosThumb[];
extern short         g_EnemyRioh_SinCosTable[];
extern unsigned char g_EnemyRioh_StateBaseVtable[];
extern EnemyRiohVec3 g_EnemyRioh_ZeroVec3;
extern const int     g_EnemyRioh_ZeroFx;
extern void         *g_EnemyRioh_EntityRegistry;

extern unsigned char g_EnemyRioh_UsannyAiVtable[];
extern unsigned char g_EnemyRioh_UsannySpawnVtable[];
extern const int     g_EnemyRioh_UsannyChaseRange;
extern unsigned char g_EnemyRioh_UsannyChaseVtable[];
extern unsigned char g_EnemyRioh_UsannyFlinchVtable[];
extern unsigned char g_EnemyRioh_UsannyDeathVtable[];
extern unsigned char g_EnemyRioh_UsannyAttackVtable[];
extern int           g_EnemyRioh_UsannyStepParamsRaw[];
extern int           g_EnemyRioh_UsannyStepDist[];
extern unsigned char g_EnemyRioh_UsannyStepEndFrame[];
extern unsigned char g_EnemyRioh_UsannyStepStartFrame[];
extern unsigned char g_EnemyRioh_UsannyActorVtable[];
extern unsigned char g_EnemyRioh_UsannyWanderVtable[];
extern const int     g_EnemyRioh_UsannyIdleRange;
extern unsigned char g_EnemyRioh_UsannyIdleVtable[];
extern int           g_EnemyRioh_ReyhoundCircleDistSq;
extern unsigned char g_EnemyRioh_ReyhoundCircleParamB[];
extern unsigned char g_EnemyRioh_ReyhoundCircleParamC[];
extern unsigned char g_EnemyRioh_ReyhoundCircleVtable[];
extern unsigned char g_EnemyRioh_ReyhoundActorVtable[];
#ifdef OV026_REYHOUND_RANGE_SCALAR
extern int           g_EnemyRioh_ReyhoundAttackRangeSq;
#else
extern int           g_EnemyRioh_ReyhoundAttackRangeSq[];
#endif
extern unsigned char g_EnemyRioh_ReyhoundAiVtable[];
extern int           g_EnemyRioh_ReyhoundSpawnOffset[];
extern unsigned char g_EnemyRioh_ReyhoundSpawnSpeed[];
extern unsigned char g_EnemyRioh_ReyhoundSpawnVtable[];
extern unsigned char g_EnemyRioh_ReyhoundStrafeSteerSpeed[];
extern unsigned char g_EnemyRioh_ReyhoundStrafeMoveSpeed[];
extern unsigned char g_EnemyRioh_ReyhoundStrafeVtable[];
extern unsigned char g_EnemyRioh_ReyhoundLungeSteerSpeed[];
extern unsigned char g_EnemyRioh_ReyhoundLungeMoveSpeed[];
extern unsigned char g_EnemyRioh_ReyhoundLungeVtable[];
extern unsigned char g_EnemyRioh_ReyhoundFlinchVtable[];
extern unsigned char g_EnemyRioh_ReyhoundDeathVtable[];
extern int           g_EnemyRioh_HildegigasChaseSteerSpeed;
extern int           g_EnemyRioh_HildegigasChaseMoveSpeed;
extern unsigned char g_EnemyRioh_HildegigasChaseVtable[];
extern unsigned char g_EnemyRioh_HildegigasActorVtable[];
#ifdef OV026_HILDEGIGAS_RANGE_CFG
extern EnemyRiohHildegigasRangeCfg g_EnemyRioh_HildegigasPunchRange;
#else
extern int           g_EnemyRioh_HildegigasPunchRange;
#endif
extern unsigned char g_EnemyRioh_HildegigasLeapRange[];
extern unsigned char g_EnemyRioh_HildegigasAiVtable[];
extern unsigned char g_EnemyRioh_HildegigasSpawnVtable[];
extern int           g_EnemyRioh_HildegigasPunchSpeed;
extern unsigned char g_EnemyRioh_HildegigasPunchVtable[];
extern unsigned char g_EnemyRioh_HildegigasFlinchVtable[];
extern unsigned char g_EnemyRioh_HildegigasDeathVtable[];
extern unsigned char g_EnemyRioh_HildegigasRushParamA[];
extern unsigned char g_EnemyRioh_HildegigasRushSteerSpeed[];
extern unsigned char g_EnemyRioh_HildegigasRushMoveSpeed[];
extern unsigned char g_EnemyRioh_HildegigasRushVtable[];
extern unsigned char g_EnemyRioh_HildegigasIdleVtable[];
extern unsigned char g_EnemyRioh_ReyhoundWaitVtable[];
extern unsigned char g_EnemyRioh_HildegigasLeapSteerSpeed[];
extern unsigned char g_EnemyRioh_HildegigasLeapMoveSpeed[];
extern unsigned char g_EnemyRioh_HildegigasLeapVtable[];
extern int           g_EnemyRioh_StaggCircleDistSq;
extern unsigned char g_EnemyRioh_StaggCircleParamB[];
extern unsigned char g_EnemyRioh_StaggCircleParamC[];
extern unsigned char g_EnemyRioh_StaggCircleVtable[];
extern unsigned char g_EnemyRioh_StaggActorVtable[];
#ifdef OV026_STAGG_RANGE_SCALAR
extern int           g_EnemyRioh_StaggRangeTable;
#else
extern int           g_EnemyRioh_StaggRangeTable[];
#endif
extern unsigned char g_EnemyRioh_StaggEvadeRangeSq[];
extern unsigned char g_EnemyRioh_StaggRangedMaxSq[];
extern unsigned char g_EnemyRioh_StaggRangedMinSq[];
extern unsigned char g_EnemyRioh_StaggAiVtable[];
extern int           g_EnemyRioh_StaggSpawnOffset[];
extern unsigned char g_EnemyRioh_StaggSpawnSpeed[];
extern unsigned char g_EnemyRioh_StaggSpawnVtable[];
extern int           g_EnemyRioh_StaggEvadeSteerSpeed;
extern int           g_EnemyRioh_StaggEvadeMoveSpeed;
extern unsigned char g_EnemyRioh_StaggEvadeVtable[];
extern const int     g_EnemyRioh_StaggAttackSteerSpeed;
extern const int     g_EnemyRioh_StaggAttackMoveSpeed;
extern unsigned char g_EnemyRioh_StaggAttackVtable[];
extern unsigned char g_EnemyRioh_StaggFlinchVtable[];
extern unsigned char g_EnemyRioh_StaggDeathVtable[];
extern unsigned char g_EnemyRioh_StaggIdleVtable[];

/* ---- ARM9 function prototypes ---- */
extern void          *FieldActorMgr_FindSlot(void *, int);
extern void           EnemyActor_Ctor(void *, unsigned int, unsigned int);
extern void           vec3_set(void *, int, int, int);
extern void           StageActor_BaseDtorV5(void *);
extern unsigned int   FieldRand_Mod(unsigned int);
extern void           G8Vec3_NormalizeInPlace(void *);
extern void           G8EnemyActor_SetPos(void *, const void *);
extern void          *EffectPool_FindBone(void *, int);
extern int            G8EnemyActor_GetSpeed(void *);
extern void           StageActor_LockFxBit(void *, int);
extern void           G8EnemyActor_GetForward(void *, EnemyRiohVec3 *);
extern void           StageActor_SteerTowardDirV5(void *, const EnemyRiohVec3 *);
extern int            StageActor_GetDeltaToTarget(void *, int, void *);
extern int            PartyActor_GetForwardVector(void *, int, EnemyRiohVec3 *);
extern unsigned int   StageActor_RandRange(void *, unsigned int);
extern int            EnemyAI_FindNearestTarget(void *, const void *);
extern void           G10_Vec3Length(int *, const void *);
extern int            StageQuest_GetDifficulty(void *);
extern void          *StageStateHost_CtorA(void *);
extern void          *StageStateHost_DtorB(void *);
extern void           StageStateMachine_QueueNext(void *, void *);
extern void           StageStateMachine_QueueDefault(void *);
extern void          *ActorReg_GetPlayer(void *);
extern void           StageEvent_StartTrack(void *, int, int, int, int);
extern int            StageEvent_IsTrackEmpty(void *, int);
extern int            StageEvent_IsTrackEnding(void *, int);
extern int            StageEvent_IsTrackComplete(void *, int);
extern void           Upper4_StaticFxParam_Init(void *, unsigned int);
extern void           ModelPartList_SetPartVisible(void *, int, int);
extern void           G9EnemyPart_SetHitFlag(void *, int, int);
extern void           ColliderList_SetSlotActive(void *, int, int);
extern void          *G10_ProjSpawnObject(EnemyRiohProjDesc *, int, int);
#ifdef OV026_ARM_VEC_DOT
#pragma thumb off
extern int            Arm_VecDotV5(const EnemyRiohVec3 *, const EnemyRiohVec3 *);
#pragma thumb on
#else
extern int            Arm_VecDotV5(const EnemyRiohVec3 *, const EnemyRiohVec3 *);
#endif
#ifdef OV026_ARM_NORMALIZE
#pragma thumb off
extern void           StageVec3_NormalizeHw(const EnemyRiohVec3 *, EnemyRiohVec3 *);
#pragma thumb on
#else
extern void           StageVec3_NormalizeHw(const EnemyRiohVec3 *, EnemyRiohVec3 *);
#endif
#pragma thumb off
extern unsigned short FX_AcosIdx(int);
#pragma thumb on
extern int            HandleTable_IsEmpty(void *);
extern int            EnemyAI_SelectBestTarget(void *);
extern void           CurveVec3_ScaleFx32(void *, const void *, const void *);
#ifndef __cplusplus
extern void           Vec3Fx_CopyNormalize(EnemyRiohVec3 *, const EnemyRiohVec3 *);
#endif
extern void          *psz_new(unsigned int);
extern void           psz_delete(void *);
extern void           Math_RotateVecY(EnemyRiohVec3 *, unsigned int);
extern void           Fx32_MulToDst(int *, const int *, const int *);
extern void           Fx32_DivPtr(int *, const int *, const int *);

/* ---- ov026 function prototypes (OV_SELF guarded for mwccarm C99) ---- */
#ifndef OV_SELF_02197F80
extern void *EnemyRioh_UsannyAiCtor(void *);
#endif
#ifndef OV_SELF_0219801C
extern void *EnemyRioh_UsannySpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198030
extern void *EnemyRioh_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02198040
extern void *EnemyRioh_UsannyIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02198054
extern void *EnemyRioh_UsannyFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02198068
extern void *EnemyRioh_UsannyDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219807C
extern void *EnemyRioh_UsannyAttackStateCtor(void *);
#endif
#ifndef OV_SELF_02198090
extern void *EnemyRioh_UsannyChaseStateCtor(void *);
#endif
#ifndef OV_SELF_021980A4
extern void *EnemyRioh_UsannyWanderStateCtor(void *);
#endif
#ifndef OV_SELF_021982F4
extern int EnemyRioh_UsannyAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_021984E0
extern unsigned int EnemyRioh_UsannyChaseTurnOffset(void *);
#endif
#ifndef OV_SELF_0219865C
extern void *EnemyRioh_UsannyCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021987D4
extern unsigned short EnemyRioh_UsannyCalcHeadingDiff(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_02198824
extern unsigned short EnemyRioh_UsannyTurnToward(void *, const EnemyRiohVec3 *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198CEC
extern void *EnemyRioh_ReyhoundCtor(void *, void *);
#endif
#ifndef OV_SELF_02198D48
extern void EnemyRioh_ReyhoundStepMove(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_02198D88
extern void EnemyRioh_ReyhoundSteerMove(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_02198DBC
extern int EnemyRioh_ReyhoundHasEventBit1(void *);
#endif
#ifndef OV_SELF_02198DFC
extern void *EnemyRioh_ReyhoundAiCtor(void *);
#endif
#ifndef OV_SELF_02198E98
extern void *EnemyRioh_ReyhoundSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198EAC
extern void *EnemyRioh_ReyhoundStrafeStateCtor(void *);
#endif
#ifndef OV_SELF_02198EC0
extern void *EnemyRioh_ReyhoundCircleStateCtor(void *);
#endif
#ifndef OV_SELF_02198ED4
extern void *EnemyRioh_ReyhoundWaitStateCtor(void *);
#endif
#ifndef OV_SELF_02198EE8
extern void *EnemyRioh_ReyhoundLungeStateCtor(void *);
#endif
#ifndef OV_SELF_02198EFC
extern void *EnemyRioh_ReyhoundFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02198F10
extern void *EnemyRioh_ReyhoundDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219915C
extern void EnemyRioh_ReyhoundAiAcquireTarget(void *);
#endif
#ifndef OV_SELF_02199180
extern int EnemyRioh_ReyhoundAiShouldLunge(void *, const int *);
#endif
#ifndef OV_SELF_021991B4
extern int EnemyRioh_ReyhoundAiShouldCircle(void *, const int *);
#endif
#ifndef OV_SELF_021991D4
extern int EnemyRioh_ReyhoundAiIsBusy(void *);
#endif
#ifndef OV_SELF_021996E0
extern void *EnemyRioh_HildegigasCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02199730
extern void EnemyRioh_HildegigasStepMove(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_02199770
extern void EnemyRioh_HildegigasSteerMove(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_021997BC
extern int EnemyRioh_HildegigasHasEventBit1(void *);
#endif
#ifndef OV_SELF_02199824
extern void *EnemyRioh_HildegigasAiCtor(void *);
#endif
#ifndef OV_SELF_021998D0
extern void *EnemyRioh_HildegigasSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_021998E4
extern void *EnemyRioh_HildegigasPunchStateCtor(void *);
#endif
#ifndef OV_SELF_021998F8
extern void *EnemyRioh_HildegigasFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219990C
extern void *EnemyRioh_HildegigasDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02199920
extern void *EnemyRioh_HildegigasLeapStateCtor(void *);
#endif
#ifndef OV_SELF_02199934
extern void *EnemyRioh_HildegigasRushStateCtor(void *);
#endif
#ifndef OV_SELF_02199948
extern void *EnemyRioh_HildegigasIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219995C
extern void *EnemyRioh_HildegigasChaseStateCtor(void *);
#endif
#ifndef OV_SELF_02199BE8
extern void EnemyRioh_HildegigasAiAcquireTarget(void *);
#endif
#ifndef OV_SELF_02199C0C
extern int EnemyRioh_HildegigasAiShouldPunch(void *, const void *);
#endif
#ifndef OV_SELF_02199C34
extern int EnemyRioh_HildegigasAiShouldCounterRush(void *);
#endif
#ifndef OV_SELF_02199C94
extern int EnemyRioh_HildegigasAiShouldLeap(void *, const void *);
#endif
#ifndef OV_SELF_0219A44C
extern void *EnemyRioh_StaggCtor(void *, void *);
#endif
#ifndef OV_SELF_0219A4B4
extern void EnemyRioh_StaggStepMove(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_0219A4F4
extern void EnemyRioh_StaggSteerMove(void *, const EnemyRiohVec3 *);
#endif
#ifndef OV_SELF_0219A528
extern int EnemyRioh_StaggHasEventBit1(void *);
#endif
#ifndef OV_SELF_0219A53C
extern int EnemyRioh_StaggCanFireInline(void *);
#endif
#ifndef OV_SELF_0219A540
extern void EnemyRioh_StaggFireIceShot(void *);
#endif
#ifndef OV_SELF_0219A658
extern void *EnemyRioh_StaggAiCtor(void *);
#endif
#ifndef OV_SELF_0219A6F8
extern void *EnemyRioh_StaggSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219A70C
extern void *EnemyRioh_StaggEvadeStateCtor(void *);
#endif
#ifndef OV_SELF_0219A720
extern void *EnemyRioh_StaggCircleStateCtor(void *);
#endif
#ifndef OV_SELF_0219A734
extern void *EnemyRioh_StaggIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219A748
extern void *EnemyRioh_StaggAttackStateCtor(void *);
#endif
#ifndef OV_SELF_0219A75C
extern void *EnemyRioh_StaggFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219A770
extern void *EnemyRioh_StaggDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219A9E4
extern void EnemyRioh_StaggAiAcquireTarget(void *);
#endif
#ifndef OV_SELF_0219AA08
extern int EnemyRioh_StaggAiShouldMelee(void *, int *);
#endif
#ifndef OV_SELF_0219AA3C
extern int EnemyRioh_StaggAiShouldRanged(void *, int *);
#endif
#ifndef OV_SELF_0219AAA0
extern int EnemyRioh_StaggAiShouldEvade(void *, int *);
#endif
#ifndef OV_SELF_0219AADC
extern int EnemyRioh_StaggAiIsBusy(void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
struct EnemyRiohVec3Cpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyRiohVec3Cpp() {}
    inline EnemyRiohVec3Cpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

struct EnemyRiohActorCpp {
    unsigned char   pad_00[0x38];
    EnemyRiohVec3Cpp pos;
    unsigned short  yaw;
};

struct EnemyRiohPlayerCpp {
    unsigned char   pad_00[0x9c];
    EnemyRiohVec3Cpp pos;
};

extern "C" {
extern EnemyRiohVec3Cpp Vec3Fx_CopyNormalize(const EnemyRiohVec3Cpp &);
}
#endif

#endif /* PSZ_OV026_H */
