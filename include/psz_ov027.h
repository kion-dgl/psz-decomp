/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov027 (EnemyMakara — Makara Ruins enemy actors, AI state
 * machines, and attacks: Armadillo [Rohjade/Rohcrysta], Mole [Korse/Rumole],
 * Bat [Akomu], and Tiger [Makara feline]).
 */
#ifndef PSZ_OV027_H
#define PSZ_OV027_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum EnemyMakaraBoolEnum {
    ENEMY_MAKARA_FALSE        = 0,
    ENEMY_MAKARA_TRUE         = 1,
    ENEMY_MAKARA_INT_SENTINEL = 0x10000
} EnemyMakaraBoolEnum;

#define OV027_ENUM_BOOL(cond)           ((cond) ? ENEMY_MAKARA_TRUE : ENEMY_MAKARA_FALSE)
#define OV027_IS_TRUE(cond)             (OV027_ENUM_BOOL(cond) != 0)
#define OV027_IS_NZ(val)                ((val) != 0)
#define OV027_IS_ZERO_TEST(cond)        (OV_BOOL_TEST(cond) == 0)
#define OV027_FX_MUL(a, b)              ((int)(((long long)(a) * (long long)(b) + 0x800LL) >> 12))
#define OV027_FX_MUL_I(a, b)            ((int)(((long long)(a) * (b) + 2048) >> 12))
#define OV027_FX_MUL_U16(a, b)          ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV027_FX_ROUND_SHIFT(v64)       ((int)(((v64) + 2048) >> 12))
#define OV027_FX_ROUND_SHIFT_H(v64)     ((int)(((v64) + 0x800) >> 12))
#define OV027_FX_ROUND_SHIFT_U(v64)     ((unsigned int)(((v64) + 2048) >> 12))
#define OV027_SINCOS_IDX(yaw)           (((int)(yaw) >> 4) * 2)
#define OV027_VCALL4_RELEASE(obj)       (((EnemyMakaraReleaseFn)(*(unsigned int **)(obj))[4])(obj))
#define OV027_RNG_STEP(state)           ((state)[1] * (state)[0] + (state)[2])
#define OV027_RNG_SCALE(next, span)     ((unsigned int)((((next) >> 32) * (unsigned long long)(span)) >> 32))

static inline int ov027_fx_mul(int a, int b)
{
    return (int)(((long long)a * (long long)b + 0x800LL) >> 12);
}

typedef void (*EnemyMakaraReleaseFn)(void *);
typedef void (*EnemyMakaraFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyMakaraGetPosFn)(int, void *);
typedef void (*EnemyMakaraVoidFn)(void *);
typedef void (*EnemyMakaraQueueFn)(void *, void *);

#define OV027_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyMakaraFxInitFn)((unsigned int)(g_EnemyMakara_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV027_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyMakaraGetPosFn)((unsigned int)(g_EnemyMakara_GetActorPosThumb) + 0u))((handle), (out)))
#define OV027_CALL_QUEUE_NEXT(ai, st) \
    (((EnemyMakaraQueueFn)((unsigned int)(g_EnemyMakara_QueueNextThumb) + 0u))((ai), (st)))
#define OV027_CALL_ARMADILLO_DISABLE_HIT(actor) \
    (((EnemyMakaraVoidFn)((unsigned int)(g_EnemyMakara_ArmadilloDisableHitThumb) + 0u))(actor))
#define OV027_CALL_MOLE_PACKET0(actor) \
    (((EnemyMakaraVoidFn)((unsigned int)(g_EnemyMakara_MolePacket0Thumb) + 0u))(actor))
#define OV027_CALL_MOLE_MARK_ALERT(ai) \
    (((EnemyMakaraVoidFn)((unsigned int)(g_EnemyMakara_MoleMarkAlertThumb) + 0u))(ai))

/* ---- EnemyMakara tuning constants ---- */
#define ENEMY_MAKARA_FX_ONE                 0x1000
#define ENEMY_MAKARA_FX_HALF                0x800
#define ENEMY_MAKARA_ANGLE_EIGHTH           0x2000u
#define ENEMY_MAKARA_ANGLE_EIGHTH_S         0x2000
#define ENEMY_MAKARA_ANGLE_QUARTER          0x4000u
#define ENEMY_MAKARA_ANGLE_HALF             0x8000u
#define ENEMY_MAKARA_ANGLE_FULL             0x10000u
#define ENEMY_MAKARA_TURN_STEP_SLOW         0x38e
#define ENEMY_MAKARA_TURN_STEP_MED          0xaaa
#define ENEMY_MAKARA_HANDLE_NONE            (-1)
#define ENEMY_MAKARA_HANDLE_NONE_U          (~0u)
#define ENEMY_MAKARA_FLAG_DEAD_DONE         0x10000u
#define ENEMY_MAKARA_FLOOR_CHECK_RADIUS     256

#define ENEMY_MAKARA_ARMADILLO_ACTOR_SIZE   0xe0u
#define ENEMY_MAKARA_ARMADILLO_AI_SIZE      128u
#define ENEMY_MAKARA_MOLE_AI_SIZE           0x64u
#define ENEMY_MAKARA_BAT_ACTOR_SIZE         0xd4u
#define ENEMY_MAKARA_BAT_AI_SIZE            0x4cu
#define ENEMY_MAKARA_TIGER_ACTOR_SIZE       216u
#define ENEMY_MAKARA_TIGER_AI_SIZE          0x54u
#define ENEMY_MAKARA_TIGER_SPECIES_ID       25

/* ---- Core math, packet, & effect structures ---- */
typedef struct EnemyMakaraVec3 {
    int x;
    int y;
    int z;
} EnemyMakaraVec3;

typedef struct EnemyMakaraScreenPos {
    short x;
    short y;
} EnemyMakaraScreenPos;

typedef struct EnemyMakaraTargetPacket {
    OvVu8         length;
    OvVu8         zero;
    OvVu8         type;
    OvVu8         reserved;
    int           sender;
    OvVu8         opcode;
    unsigned char padding[3];
    OvVs32        value;
} EnemyMakaraTargetPacket;

typedef struct EnemyMakaraEffectObj {
    unsigned char   pad_00[0x50];
    EnemyMakaraVec3 scale;
    EnemyMakaraVec3 pos;
    unsigned short  pad_68;
    unsigned short  yaw;
    unsigned char   pad_6c[0x78];
    unsigned int    flags;
} EnemyMakaraEffectObj;

typedef struct EnemyMakaraPlayerActor {
    unsigned char   pad_00[0x9c];
    EnemyMakaraVec3 pos;
} EnemyMakaraPlayerActor;

/* ---- Actor structures ---- */
typedef struct EnemyMakaraActorBase {
    void           *vtable;
    unsigned char   pad_04[0x08];
    int             actor_id;
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyMakaraVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x1c];
    unsigned char   sub_state[0x30];
    unsigned int    actor_flags;
} EnemyMakaraActorBase;

typedef struct EnemyMakaraArmadilloActor {
    void           *vtable;
    unsigned char   pad_04[0x08];
    int             actor_id;
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyMakaraVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x1c];
    unsigned char   sub_state[0x30];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
    int             roll_state;
    unsigned short  roll_speed;
    unsigned short  roll_angle;
    int             stop_roll_req;
} EnemyMakaraArmadilloActor;

typedef struct EnemyMakaraMoleActor {
    void           *vtable;
    unsigned char   pad_04[0x08];
    int             actor_id;
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyMakaraVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x4c];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
    int             proj_active;
    int             proj_collider;
    int             proj_fx_handle;
} EnemyMakaraMoleActor;

typedef struct EnemyMakaraBatActor {
    void           *vtable;
    unsigned char   pad_04[0x08];
    int             actor_id;
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyMakaraVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x4c];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
} EnemyMakaraBatActor;

typedef struct EnemyMakaraTigerActor {
    void           *vtable;
    unsigned char   pad_04[0x08];
    int             actor_id;
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyMakaraVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x4c];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
    unsigned int    tiger_flags;
} EnemyMakaraTigerActor;

/* ---- State structures ---- */
typedef struct EnemyMakaraStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} EnemyMakaraStateBase;

typedef struct EnemyMakaraTimedState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
    int   timer;
} EnemyMakaraTimedState;

typedef struct EnemyMakaraArmadilloWanderState {
    void                      *vtable;
    EnemyMakaraArmadilloActor *actor;
    void                      *ai_ctrl;
    unsigned short             target_yaw;
    unsigned short             pad_0e;
    int                        timer;
    int                        fast_turn;
} EnemyMakaraArmadilloWanderState;

typedef struct EnemyMakaraArmadilloBounceState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    int             phase;
    int             elapsed;
    int             spin_fx_handle;
    int             slam_collider;
    int             slam_col_timer;
    int             hop_timer;
    int             hop_speed;
    unsigned short  move_yaw;
    unsigned short  pad_2a;
    int             max_bounces;
    int             bounce_count;
    int             finishing;
} EnemyMakaraArmadilloBounceState;

typedef struct EnemyMakaraArmadilloRollState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
    int   duration;
    int   elapsed;
    int   spin_fx_handle;
    int   roll_collider;
    int   roll_speed;
    int   stopping;
} EnemyMakaraArmadilloRollState;

typedef struct EnemyMakaraMoleChaseState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    int             timer;
    EnemyMakaraVec3 target_pos;
    int             has_target;
} EnemyMakaraMoleChaseState;

typedef struct EnemyMakaraMoleBurrowState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    int             timer;
    EnemyMakaraVec3 offset;
    int             phase;
} EnemyMakaraMoleBurrowState;

typedef struct EnemyMakaraMoleGuardState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
    int   timer;
    int   aligned;
} EnemyMakaraMoleGuardState;

typedef struct EnemyMakaraBatSwoopState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    EnemyMakaraVec3 velocity;
} EnemyMakaraBatSwoopState;

typedef struct EnemyMakaraBatDeathState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    int             phase;
    EnemyMakaraVec3 knockback_vel;
} EnemyMakaraBatDeathState;

typedef struct EnemyMakaraBatHoverState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    int             flap_count;
    int             mid_flap_limit;
    int             end_flap_limit;
    EnemyMakaraVec3 strafe_vel;
    EnemyMakaraVec3 steer_vel;
} EnemyMakaraBatHoverState;

typedef struct EnemyMakaraTigerSpawnState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    EnemyMakaraVec3 entry_vel;
} EnemyMakaraTigerSpawnState;

typedef struct EnemyMakaraTigerMoveState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    EnemyMakaraVec3 move_vel;
    EnemyMakaraVec3 steer_vel;
} EnemyMakaraTigerMoveState;

typedef struct EnemyMakaraTigerIdleState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    unsigned int  loop_count;
    unsigned int  loop_limit;
} EnemyMakaraTigerIdleState;

/* ---- Stack helper frames for byte-matching local layout ---- */
typedef struct EnemyMakaraBurrowFrame {
    int             scaled;
    int             duration;
    EnemyMakaraVec3 position;
} EnemyMakaraBurrowFrame;

typedef struct EnemyMakaraSwoopFrame {
    EnemyMakaraVec3 scaled;
    EnemyMakaraVec3 direction;
} EnemyMakaraSwoopFrame;

typedef struct EnemyMakaraTigerMoveFrame {
    EnemyMakaraVec3 move_vel;
    EnemyMakaraVec3 steer_vel;
    EnemyMakaraVec3 direction;
} EnemyMakaraTigerMoveFrame;

/* ---- AI Controller structures ---- */
typedef struct EnemyMakaraArmadilloAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    int          target_timer;
    int          target_handle;
    int          prev_sub_kind;
    int          pad_3c;
    int          target_sync_pending;
    void        *state_spawn;
    void        *state_death;
    void        *state_idle;
    void        *state_wander;
    void        *state_curl_up;
    void        *state_uncurl;
    void        *state_roll_charge;
    void        *state_bounce_roll;
    void        *state_flinch;
    int          ai_mode;
    int          wander_toggle;
    int          patrol_timer;
    int          attack_delay;
    int          attack_cooldown;
    int          attack_step;
} EnemyMakaraArmadilloAi;

typedef struct EnemyMakaraMoleAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    void        *state_emerge;
    void        *state_burrow;
    void        *state_idle;
    void        *state_chase;
    void        *state_claw;
    void        *state_rock;
    void        *state_guard;
    void        *state_flinch;
    void        *state_death;
    int          next_action;
    int          target_handle;
    unsigned int ai_flags;
    int          alert_flag;
} EnemyMakaraMoleAi;

typedef struct EnemyMakaraBatAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    void        *state_spawn;
    void        *state_swoop;
    void        *state_death;
    void        *state_flinch;
    void        *state_hover;
    int          target_handle;
    int          just_swooped;
} EnemyMakaraBatAi;

typedef struct EnemyMakaraTigerAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    void        *state_spawn;
    void        *state_prowl;
    void        *state_idle;
    void        *state_strafe;
    void        *state_lunge;
    void        *state_flinch;
    void        *state_death;
    int          target_handle;
    int          pad_50;
} EnemyMakaraTigerAi;

/* ---- Established ARM9 symbol bridges ---- */
#define G10_FloorCheckValid                 FUN_02034b8c
#define FieldActorMgr_FindSlot              FUN_020352a4
#define EnemyActor_Ctor                     FUN_020352dc
#define vec3_set                            FUN_02035408
#define StageActor_BaseDtorV5               FUN_02035518
#define FieldRand_Mod                       FUN_02035b60
#define G10_Vec3Sub                         FUN_02036348
#define G8Vec3_NormalizeInPlace             FUN_02036368
#define G8EnemyActor_SetPos                 FUN_02036384
#define G10_Vec3Add                         FUN_0203647c
#define G10_Vec3AddInPlace                  FUN_02036848
#define G8EnemyActor_GetSpeed               FUN_02036c34
#define StageActor_UnlockFxBit              FUN_02036ed0
#define StageActor_LockFxBit                FUN_02036f08
#define G8EnemyActor_GetForward             FUN_02036f7c
#define StageActor_SteerTowardDirV5         FUN_02036fbc
#define StageActor_GetDeltaToTarget         FUN_020370b8
#define PartyActor_GetForwardVector         FUN_020370ec
#define StageActor_RandRange                FUN_02037208
#define EnemyAI_FindNearestTarget           FUN_02037294
#define StageActor_SetStateFlagBit3         FUN_02037558
#define StageActor_ClearStateFlagBit3       FUN_02037568
#define Actor_IsInactive                    FUN_020375f0
#define StageStateHost_CtorA                FUN_02037760
#define StageStateHost_DtorB                FUN_02037848
#define StageStateMachine_QueueNext         FUN_02037910
#define StageStateMachine_QueueDefault      FUN_02037924
#define ActorReg_GetPlayer                  FUN_02039200
#define StageEvent_StartTrack               FUN_02040c0c
#define StageEvent_IsTrackEmpty             FUN_02040d2c
#define StageEvent_IsTrackEnding            FUN_02040d44
#define StageEvent_IsTrackComplete          FUN_02041474
#define Upper4_StaticFxParam_Init           FUN_02042960
#define ModelPartList_SetPartVisible        FUN_02043ea4
#define ModelPartList_SetPartOffset         FUN_02043f30
#define ModelPartList_SetPartRotX           FUN_02043f74
#define G9EnemyPart_SetHitFlag              FUN_02044570
#define ColliderList_SetSlotActive          FUN_020445a8
#define G9EnemyPart_SetGuardFlag            FUN_02044630
#define EffectNode_RefreshTransform         FUN_0204bf88
#define Arm_VecDotV5                        FUN_0205c7ac
#define VecFx32_LengthV5                    FUN_0205c86c
#define StageVec3_NormalizeHw               FUN_0205c8cc
#define FX_AcosIdx                          FUN_0205cc08
#define EffectPool_AllocSlot                FUN_02072650
#define ColliderPool_ReleaseSlot            FUN_02072724
#define ColliderPool_SetSlotPos             FUN_02072750
#define ColliderPool_SetSlotYaw             FUN_0207278c
#define ActionEntryPool_RemoveByKey         FUN_02072930
#define FieldCache_InsertOrUpdate           FUN_020729a4
#define ActionEntryPool_CountByKey          FUN_02072a70
#define FieldPropMgr_SpawnActor             FUN_02074e9c
#define HandleTable_ResolveObject           FUN_02075040
#define FieldHandleTable_ReleaseEntry       FUN_02075068
#define HandleTable_IsEmpty                 FUN_02075090
#define ActorSub_GetKind                    FUN_0207f770
#define GameConfig_IsLocalPlayerContext     FUN_02084d00
#define G10_ActorGetWorldPos                FUN_020866b4
#define ActorQuery_IsValidTargetId          FUN_02086a44
#define EnemyAI_SelectBestTarget            FUN_02086a90
#define FieldActor_FindNearestOther         FUN_02086bd8
#define SaveUtil_RandInRange                FUN_02086d60
#define SubHud_GetGlobalContext             FUN_02090c20
#define SubHud_CalcSpatialAudio             FUN_02090f74
#define CurveVec3_ScaleFx32                 FUN_02091cc0
#define CurveSpline_ScaleVec3InPlace        FUN_02092654
#define Vec3Fx_CopyNormalize                FUN_020b78d0
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define Math_RotateVecY                     FUN_020bbfbc
#define Fx32_MulToDst                       FUN_020bc5cc
#define Fx32_MulInPlace                     FUN_020bc5e8
#define NetSession_SendPacket               FUN_020bce3c
#define StageAudio_PlayCue                  FUN_020c193c
#define AudioMgr_PlayStreamSlot             FUN_020c1d7c

/* ---- ARM9 & shared global symbol bridges ---- */
#define g_EnemyMakara_QueueNextThumb            DAT_02037911
#define g_EnemyMakara_StaticFxInitThumb         DAT_02042961
#define g_EnemyMakara_GetActorPosThumb          DAT_020866b5
#define g_EnemyMakara_InvalidPropHandle         DAT_020ed09c
#define g_EnemyMakara_InvalidColliderHandle     DAT_020ed0a0
#define g_EnemyMakara_SinCosTable               DAT_020ed83c
#define g_EnemyMakara_StateBaseVtable           DAT_020f6fb0
#define g_EnemyMakara_ZeroVec                   DAT_020fc958
#define g_EnemyMakara_ZeroFx                    DAT_020fc988
#define g_EnemyMakara_ZeroFxSym                 G_020FC988
#define g_EnemyMakara_FieldActorMgr             DAT_02108cf4
#define g_EnemyMakara_EnemyPoolMgr              DAT_0210e24c
#define g_EnemyMakara_GameConfig                DAT_0211a51c
#define g_EnemyMakara_RngState                  DAT_0211c844
#define g_EnemyMakara_BatHoverParamsRaw         DAT_0219c700

/* ---- ov027 global symbol bridges (vtables, tables, tuning params) ---- */
#define g_EnemyMakara_ArmadilloDisableHitThumb  DAT_overlay_27__021997fd
#define g_EnemyMakara_MolePacket0Thumb          DAT_overlay_27__02199cf1
#define g_EnemyMakara_MoleMarkAlertThumb        DAT_overlay_27__0219a015
#define g_EnemyMakara_BatHoverAngleTable        DAT_overlay_27__0219bf20

#define g_EnemyMakara_ArmadilloPacketTable      DAT_overlay_27__0219c280
#define g_EnemyMakara_ArmadilloPatrolBase       DAT_overlay_27__0219c288
#define g_EnemyMakara_ArmadilloAttackDelayMax   DAT_overlay_27__0219c28c
#define g_EnemyMakara_ArmadilloFlinchDecay      DAT_overlay_27__0219c290
#define g_EnemyMakara_ArmadilloCooldownMax      DAT_overlay_27__0219c294
#define g_EnemyMakara_ArmadilloCooldownMin      DAT_overlay_27__0219c298
#define g_EnemyMakara_ArmadilloAiVtable         DAT_overlay_27__0219c2a4
#define g_EnemyMakara_ArmadilloSpawnVtable      DAT_overlay_27__0219c2c8
#define g_EnemyMakara_ArmadilloDeathVtable      DAT_overlay_27__0219c2e4
#define g_EnemyMakara_ArmadilloUncurlDur        DAT_overlay_27__0219c2f8
#define g_EnemyMakara_ArmadilloUncurlVtable     DAT_overlay_27__0219c304
#define g_EnemyMakara_ArmadilloBounceParams     DAT_overlay_27__0219c318
#define g_EnemyMakara_ArmadilloBounceHeightMin  DAT_overlay_27__0219c31c
#define g_EnemyMakara_ArmadilloBounceHopDur     DAT_overlay_27__0219c320
#define g_EnemyMakara_ArmadilloBounceHopAmp     DAT_overlay_27__0219c328
#define g_EnemyMakara_ArmadilloBounceSlamDur    DAT_overlay_27__0219c32c
#define g_EnemyMakara_ArmadilloBounceHopSpeed   DAT_overlay_27__0219c330
#define g_EnemyMakara_ArmadilloBounceFxDelay    DAT_overlay_27__0219c334
#define g_EnemyMakara_ArmadilloBounceFxScale    DAT_overlay_27__0219c338
#define g_EnemyMakara_ArmadilloBounceVtable     DAT_overlay_27__0219c34c
#define g_EnemyMakara_ArmadilloRollParams       DAT_overlay_27__0219c360
#define g_EnemyMakara_ArmadilloRollProbeDist    DAT_overlay_27__0219c364
#define g_EnemyMakara_ArmadilloRollMinDur       DAT_overlay_27__0219c36c
#define g_EnemyMakara_ArmadilloRollDecel        DAT_overlay_27__0219c370
#define g_EnemyMakara_ArmadilloRollSpeed        DAT_overlay_27__0219c374
#define g_EnemyMakara_ArmadilloRollWindup       DAT_overlay_27__0219c378
#define g_EnemyMakara_ArmadilloRollVtable       DAT_overlay_27__0219c384
#define g_EnemyMakara_ArmadilloWanderParams     DAT_overlay_27__0219c398
#define g_EnemyMakara_ArmadilloWanderDur        DAT_overlay_27__0219c39c
#define g_EnemyMakara_ArmadilloWanderSpeed      DAT_overlay_27__0219c3a0
#define g_EnemyMakara_ArmadilloWanderVtable     DAT_overlay_27__0219c3ac
#define g_EnemyMakara_ArmadilloCurlUpVtable     DAT_overlay_27__0219c3c8
#define g_EnemyMakara_ArmadilloIdleVtable       DAT_overlay_27__0219c3e4
#define g_EnemyMakara_ArmadilloFlinchVtable     DAT_overlay_27__0219c400
#define g_EnemyMakara_ArmadilloActorVtable      DAT_overlay_27__0219c41c

#define g_EnemyMakara_MoleProjColDist           DAT_overlay_27__0219c470
#define g_EnemyMakara_MoleProjFxDist            DAT_overlay_27__0219c474
#define g_EnemyMakara_MoleActorVtable           DAT_overlay_27__0219c480
#define g_EnemyMakara_MolePacketTable           DAT_overlay_27__0219c4d4
#define g_EnemyMakara_MoleCounterRanges         DAT_overlay_27__0219c4dc
#define g_EnemyMakara_MoleCounterRangeFar       DAT_overlay_27__0219c4e0
#define g_EnemyMakara_MoleAiVtable              DAT_overlay_27__0219c4ec
#define g_EnemyMakara_MoleEmergeVtable          DAT_overlay_27__0219c510
#define g_EnemyMakara_MoleChaseRanges           DAT_overlay_27__0219c524
#define g_EnemyMakara_MoleChaseRangeMid         DAT_overlay_27__0219c528
#define g_EnemyMakara_MoleChaseStopDistSq       DAT_overlay_27__0219c52c
#define g_EnemyMakara_MoleChaseStopDist         DAT_overlay_27__0219c530
#define g_EnemyMakara_MoleChaseSpeed            DAT_overlay_27__0219c534
#define g_EnemyMakara_MoleChaseVtable           DAT_overlay_27__0219c540
#define g_EnemyMakara_MoleClawVtable            DAT_overlay_27__0219c55c
#define g_EnemyMakara_MoleFlinchVtable          DAT_overlay_27__0219c578
#define g_EnemyMakara_MoleDeathVtable           DAT_overlay_27__0219c594
#define g_EnemyMakara_MoleRockVtable            DAT_overlay_27__0219c5b0
#define g_EnemyMakara_MoleIdleVtable            DAT_overlay_27__0219c5cc
#define g_EnemyMakara_MoleBurrowDepthRate       DAT_overlay_27__0219c5e0
#define g_EnemyMakara_MoleBurrowDepthMax        DAT_overlay_27__0219c5e4
#define g_EnemyMakara_MoleBurrowVtable          DAT_overlay_27__0219c5f0

#define g_EnemyMakara_BatActorVtable            DAT_overlay_27__0219c60c
#define g_EnemyMakara_BatSwoopDistSq            DAT_overlay_27__0219c660
#define g_EnemyMakara_BatAiVtable               DAT_overlay_27__0219c66c
#define g_EnemyMakara_BatSpawnVtable            DAT_overlay_27__0219c690
#define g_EnemyMakara_BatSwoopSpeed             DAT_overlay_27__0219c6a4
#define g_EnemyMakara_BatSwoopVtable            DAT_overlay_27__0219c6b0
#define g_EnemyMakara_BatFlinchVtable           DAT_overlay_27__0219c6cc
#define g_EnemyMakara_BatDeathSpeed             DAT_overlay_27__0219c6e0
#define g_EnemyMakara_BatDeathVtable            DAT_overlay_27__0219c6ec
#define g_EnemyMakara_BatHoverSpeed             DAT_overlay_27__0219c700
#define g_EnemyMakara_BatHoverDistSq            DAT_overlay_27__0219c704
#define g_EnemyMakara_BatHoverSteerSpeed        DAT_overlay_27__0219c708
#define g_EnemyMakara_BatHoverVtable            DAT_overlay_27__0219c714

#define g_EnemyMakara_MoleGuardVtable           DAT_overlay_27__0219c730
#define g_EnemyMakara_TigerStrafeDistSq         DAT_overlay_27__0219c744
#define g_EnemyMakara_TigerStrafeSpeed          DAT_overlay_27__0219c748
#define g_EnemyMakara_TigerStrafeSteerSpeed     DAT_overlay_27__0219c74c
#define g_EnemyMakara_TigerStrafeVtable         DAT_overlay_27__0219c758
#define g_EnemyMakara_TigerActorVtable          DAT_overlay_27__0219c774
#define g_EnemyMakara_TigerAggroDistSq          DAT_overlay_27__0219c7c8
#define g_EnemyMakara_TigerAiVtable             DAT_overlay_27__0219c7d4
#define g_EnemyMakara_TigerSpawnParams          DAT_overlay_27__0219c7f0
#define g_EnemyMakara_TigerSpawnEntrySpeed      DAT_overlay_27__0219c7f4
#define g_EnemyMakara_TigerSpawnVtable          DAT_overlay_27__0219c800
#define g_EnemyMakara_TigerProwlSteerSpeed      DAT_overlay_27__0219c814
#define g_EnemyMakara_TigerProwlMoveSpeed       DAT_overlay_27__0219c818
#define g_EnemyMakara_TigerProwlVtable          DAT_overlay_27__0219c824
#define g_EnemyMakara_TigerLungeSteerSpeed      DAT_overlay_27__0219c838
#define g_EnemyMakara_TigerLungeMoveSpeed       DAT_overlay_27__0219c83c
#define g_EnemyMakara_TigerLungeVtable          DAT_overlay_27__0219c848
#define g_EnemyMakara_TigerFlinchVtable         DAT_overlay_27__0219c864
#define g_EnemyMakara_TigerDeathVtable          DAT_overlay_27__0219c880
#define g_EnemyMakara_TigerIdleVtable           DAT_overlay_27__0219c89c

#define g_EnemyMakara_ArmadilloBounceInitMask   DAT_overlay_27__0219c8c0
#define g_EnemyMakara_ArmadilloRollInitMask     DAT_overlay_27__0219c8c8
#define g_EnemyMakara_ArmadilloWanderInitMask   DAT_overlay_27__0219c8d0

/* ---- ov027 semantic function bridges ---- */
/* Shared StateBase */
#define EnemyMakara_StateBaseCtor                   FUN_overlay_27__02198114

/* Armadillo (Rohjade / Rohcrysta) */
#define EnemyMakara_ArmadilloDispatchPacket         FUN_overlay_27__02197f80
#define EnemyMakara_ArmadilloSendTargetPacket       FUN_overlay_27__02197fd0
#define EnemyMakara_ArmadilloAiCtor                 FUN_overlay_27__02198000
#define EnemyMakara_ArmadilloSpawnStateCtor         FUN_overlay_27__02198100
#define EnemyMakara_ArmadilloDeathStateCtor         FUN_overlay_27__02198124
#define EnemyMakara_ArmadilloIdleStateCtor          FUN_overlay_27__02198138
#define EnemyMakara_ArmadilloWanderStateCtor        FUN_overlay_27__0219814c
#define EnemyMakara_ArmadilloCurlUpStateCtor        FUN_overlay_27__02198160
#define EnemyMakara_ArmadilloUncurlStateCtor        FUN_overlay_27__02198174
#define EnemyMakara_ArmadilloRollChargeStateCtor    FUN_overlay_27__02198188
#define EnemyMakara_ArmadilloBounceRollStateCtor    FUN_overlay_27__0219819c
#define EnemyMakara_ArmadilloFlinchStateCtor        FUN_overlay_27__021981b0
#define EnemyMakara_ArmadilloAiDtor                 FUN_overlay_27__021981c4
#define EnemyMakara_ArmadilloAiDelDtor              FUN_overlay_27__0219827c
#define EnemyMakara_ArmadilloAiUpdate               FUN_overlay_27__0219833c
#define EnemyMakara_ArmadilloAiOnHit                FUN_overlay_27__02198598
#define EnemyMakara_ArmadilloAiOnDeath              FUN_overlay_27__021985f4
#define EnemyMakara_ArmadilloAiRefreshTarget        FUN_overlay_27__02198600
#define EnemyMakara_ArmadilloAiSetSyncedTarget      FUN_overlay_27__021986ac
#define EnemyMakara_ArmadilloAiGetSpawnState        FUN_overlay_27__021986d8
#define EnemyMakara_ArmadilloSpawnUpdate            FUN_overlay_27__021986f0
#define EnemyMakara_ArmadilloSpawnDelDtor           FUN_overlay_27__02198710
#define EnemyMakara_ArmadilloDeathEnter             FUN_overlay_27__0219871c
#define EnemyMakara_ArmadilloDeathUpdate            FUN_overlay_27__02198744
#define EnemyMakara_ArmadilloDeathDelDtor           FUN_overlay_27__0219878c
#define EnemyMakara_ArmadilloUncurlEnter            FUN_overlay_27__02198798
#define EnemyMakara_ArmadilloUncurlDelDtor          FUN_overlay_27__02198868
#define EnemyMakara_ArmadilloBounceRollEnter        FUN_overlay_27__02198874
#define EnemyMakara_ArmadilloBounceRollUpdate       FUN_overlay_27__021988cc
#define EnemyMakara_ArmadilloBounceRollDelDtor      FUN_overlay_27__02198e08
#define EnemyMakara_ArmadilloRollChargeEnter        FUN_overlay_27__02198e14
#define EnemyMakara_ArmadilloRollChargeUpdate       FUN_overlay_27__02198e88
#define EnemyMakara_ArmadilloRollChargeDelDtor      FUN_overlay_27__02199360
#define EnemyMakara_ArmadilloWanderEnter            FUN_overlay_27__0219936c
#define EnemyMakara_ArmadilloWanderUpdate           FUN_overlay_27__021993b8
#define EnemyMakara_ArmadilloWanderDelDtor          FUN_overlay_27__02199548
#define EnemyMakara_ArmadilloCurlUpEnter            FUN_overlay_27__02199554
#define EnemyMakara_ArmadilloCurlUpUpdate           FUN_overlay_27__02199568
#define EnemyMakara_ArmadilloCurlUpDelDtor          FUN_overlay_27__021995b4
#define EnemyMakara_ArmadilloIdleEnter              FUN_overlay_27__021995c0
#define EnemyMakara_ArmadilloIdleDelDtor            FUN_overlay_27__021995e0
#define EnemyMakara_ArmadilloFlinchEnter            FUN_overlay_27__021995ec
#define EnemyMakara_ArmadilloFlinchUpdate           FUN_overlay_27__02199600
#define EnemyMakara_ArmadilloFlinchDelDtor          FUN_overlay_27__02199620
#define EnemyMakara_ArmadilloFactory                FUN_overlay_27__0219962c
#define EnemyMakara_ArmadilloAiFactory              FUN_overlay_27__02199648
#define EnemyMakara_ArmadilloCtor                   FUN_overlay_27__0219965c
#define EnemyMakara_ArmadilloUpdateRollSpin         FUN_overlay_27__02199690
#define EnemyMakara_ArmadilloStartRoll              FUN_overlay_27__02199790
#define EnemyMakara_ArmadilloRequestStopRoll        FUN_overlay_27__021997a0
#define EnemyMakara_ArmadilloIsRolling              FUN_overlay_27__021997a8
#define EnemyMakara_ArmadilloSyncHitParts           FUN_overlay_27__021997bc
#define EnemyMakara_ArmadilloDisableHitParts        FUN_overlay_27__021997fc
#define EnemyMakara_ArmadilloDisableGuard           FUN_overlay_27__02199814
#define EnemyMakara_ArmadilloEnableGuard            FUN_overlay_27__0219982c
#define EnemyMakara_ArmadilloGetSyncSize            FUN_overlay_27__02199844
#define EnemyMakara_ArmadilloWriteSyncState         FUN_overlay_27__02199848
#define EnemyMakara_ArmadilloApplySyncState         FUN_overlay_27__02199850
#define EnemyMakara_ArmadilloDtor                   FUN_overlay_27__0219985c
#define EnemyMakara_ArmadilloDelDtor                FUN_overlay_27__02199868

/* Mole (Korse / Rumole) */
#define EnemyMakara_MoleDtor                        FUN_overlay_27__021998a8
#define EnemyMakara_MoleDelDtor                     FUN_overlay_27__021998e4
#define EnemyMakara_MoleAiFactory                   FUN_overlay_27__02199940
#define EnemyMakara_MoleSpawnRockAttack             FUN_overlay_27__02199954
#define EnemyMakara_MoleCleanupRockAttack           FUN_overlay_27__02199a48
#define EnemyMakara_MoleCalcHeadingDiff             FUN_overlay_27__02199a94
#define EnemyMakara_MoleTurnTowardTarget            FUN_overlay_27__02199ae4
#define EnemyMakara_MoleTurnTowardFixed             FUN_overlay_27__02199bec
#define EnemyMakara_MoleGetSyncSize                 FUN_overlay_27__02199c84
#define EnemyMakara_MoleWriteSyncState              FUN_overlay_27__02199c88
#define EnemyMakara_MoleApplySyncState              FUN_overlay_27__02199c90
#define EnemyMakara_MoleDispatchPacket              FUN_overlay_27__02199ca0
#define EnemyMakara_MoleHandlePacketAlert           FUN_overlay_27__02199ce4
#define EnemyMakara_MoleAiCtor                      FUN_overlay_27__02199d1c
#define EnemyMakara_MoleEmergeStateCtor             FUN_overlay_27__02199ddc
#define EnemyMakara_MoleBurrowStateCtor             FUN_overlay_27__02199df0
#define EnemyMakara_MoleIdleStateCtor               FUN_overlay_27__02199e04
#define EnemyMakara_MoleChaseStateCtor              FUN_overlay_27__02199e18
#define EnemyMakara_MoleClawStateCtor               FUN_overlay_27__02199e2c
#define EnemyMakara_MoleRockStateCtor               FUN_overlay_27__02199e40
#define EnemyMakara_MoleGuardStateCtor              FUN_overlay_27__02199e54
#define EnemyMakara_MoleFlinchStateCtor             FUN_overlay_27__02199e68
#define EnemyMakara_MoleDeathStateCtor              FUN_overlay_27__02199e7c
#define EnemyMakara_MoleAiDtor                      FUN_overlay_27__02199e90
#define EnemyMakara_MoleAiDelDtor                   FUN_overlay_27__02199f48
#define EnemyMakara_MoleAiNotifyPacket              FUN_overlay_27__0219a008
#define EnemyMakara_MoleAiMarkAlert                 FUN_overlay_27__0219a014
#define EnemyMakara_MoleAiUpdate                    FUN_overlay_27__0219a01c
#define EnemyMakara_MoleAiOnHit                     FUN_overlay_27__0219a0b8
#define EnemyMakara_MoleAiOnDeath                   FUN_overlay_27__0219a1dc
#define EnemyMakara_MoleAiGetTargetPos              FUN_overlay_27__0219a1f0
#define EnemyMakara_MoleAiGetInitialState           FUN_overlay_27__0219a1fc
#define EnemyMakara_MoleEmergeEnter                 FUN_overlay_27__0219a200
#define EnemyMakara_MoleEmergeUpdate                FUN_overlay_27__0219a228
#define EnemyMakara_MoleEmergeExit                  FUN_overlay_27__0219a240
#define EnemyMakara_MoleEmergeDelDtor               FUN_overlay_27__0219a264
#define EnemyMakara_MoleChaseEnter                  FUN_overlay_27__0219a270
#define EnemyMakara_MoleChaseUpdate                 FUN_overlay_27__0219a2a4
#define EnemyMakara_MoleChaseDelDtor                FUN_overlay_27__0219a4e0
#define EnemyMakara_MoleClawEnter                   FUN_overlay_27__0219a4ec
#define EnemyMakara_MoleClawUpdate                  FUN_overlay_27__0219a500
#define EnemyMakara_MoleClawDelDtor                 FUN_overlay_27__0219a698
#define EnemyMakara_MoleFlinchEnter                 FUN_overlay_27__0219a6a4
#define EnemyMakara_MoleFlinchUpdate                FUN_overlay_27__0219a6b8
#define EnemyMakara_MoleFlinchDelDtor               FUN_overlay_27__0219a6f4
#define EnemyMakara_MoleDeathEnter                  FUN_overlay_27__0219a700
#define EnemyMakara_MoleDeathUpdate                 FUN_overlay_27__0219a728
#define EnemyMakara_MoleDeathDelDtor                FUN_overlay_27__0219a798
#define EnemyMakara_MoleRockEnter                   FUN_overlay_27__0219a7a4
#define EnemyMakara_MoleRockUpdate                  FUN_overlay_27__0219a7e0
#define EnemyMakara_MoleRockDelDtor                 FUN_overlay_27__0219a868
#define EnemyMakara_MoleIdleEnter                   FUN_overlay_27__0219a874
#define EnemyMakara_MoleIdleDelDtor                 FUN_overlay_27__0219a8f8
#define EnemyMakara_MoleBurrowEnter                 FUN_overlay_27__0219a904
#define EnemyMakara_MoleBurrowDelDtor               FUN_overlay_27__0219aa74
#define EnemyMakara_MoleGuardEnter                  FUN_overlay_27__0219b310
#define EnemyMakara_MoleGuardUpdate                 FUN_overlay_27__0219b334
#define EnemyMakara_MoleGuardDelDtor                FUN_overlay_27__0219b3c4

/* Bat (Akomu) */
#define EnemyMakara_BatFactory                      FUN_overlay_27__0219aa80
#define EnemyMakara_BatCtor                         FUN_overlay_27__0219aa9c
#define EnemyMakara_BatAiFactory                    FUN_overlay_27__0219aab0
#define EnemyMakara_BatMoveByDir                    FUN_overlay_27__0219aac4
#define EnemyMakara_BatSteerByDir                   FUN_overlay_27__0219ab04
#define EnemyMakara_BatGetKnockbackScale            FUN_overlay_27__0219ab28
#define EnemyMakara_BatDtor                         FUN_overlay_27__0219ab34
#define EnemyMakara_BatDelDtor                      FUN_overlay_27__0219ab40
#define EnemyMakara_BatAiCtor                       FUN_overlay_27__0219ab54
#define EnemyMakara_BatSpawnStateCtor               FUN_overlay_27__0219abcc
#define EnemyMakara_BatSwoopStateCtor               FUN_overlay_27__0219abe0
#define EnemyMakara_BatFlinchStateCtor              FUN_overlay_27__0219abf4
#define EnemyMakara_BatDeathStateCtor               FUN_overlay_27__0219ac08
#define EnemyMakara_BatHoverStateCtor               FUN_overlay_27__0219ac1c
#define EnemyMakara_BatAiDtor                       FUN_overlay_27__0219ac30
#define EnemyMakara_BatAiDelDtor                    FUN_overlay_27__0219aca0
#define EnemyMakara_BatAiOnHit                      FUN_overlay_27__0219ad18
#define EnemyMakara_BatAiOnDeath                    FUN_overlay_27__0219ad24
#define EnemyMakara_BatAiUpdate                     FUN_overlay_27__0219ad3c
#define EnemyMakara_BatAiFindTarget                 FUN_overlay_27__0219ad94
#define EnemyMakara_BatAiCanSwoop                   FUN_overlay_27__0219adb8
#define EnemyMakara_BatAiGetSpawnState              FUN_overlay_27__0219ae50
#define EnemyMakara_BatSpawnEnter                   FUN_overlay_27__0219ae54
#define EnemyMakara_BatSpawnUpdate                  FUN_overlay_27__0219ae78
#define EnemyMakara_BatSpawnDelDtor                 FUN_overlay_27__0219aea4
#define EnemyMakara_BatSwoopEnter                   FUN_overlay_27__0219aeb0
#define EnemyMakara_BatSwoopDelDtor                 FUN_overlay_27__0219afa4
#define EnemyMakara_BatFlinchEnter                  FUN_overlay_27__0219afb0
#define EnemyMakara_BatFlinchUpdate                 FUN_overlay_27__0219afc4
#define EnemyMakara_BatFlinchDelDtor                FUN_overlay_27__0219afe4
#define EnemyMakara_BatDeathEnter                   FUN_overlay_27__0219aff0
#define EnemyMakara_BatDeathDelDtor                 FUN_overlay_27__0219b12c
#define EnemyMakara_BatHoverEnter                   FUN_overlay_27__0219b138
#define EnemyMakara_BatHoverDelDtor                 FUN_overlay_27__0219b304

/* Tiger (Makara feline) */
#define EnemyMakara_TigerStrafeEnter                FUN_overlay_27__0219b3d0
#define EnemyMakara_TigerStrafeDelDtor              FUN_overlay_27__0219b580
#define EnemyMakara_TigerFactory                    FUN_overlay_27__0219b58c
#define EnemyMakara_TigerCtor                       FUN_overlay_27__0219b5a4
#define EnemyMakara_TigerAiFactory                  FUN_overlay_27__0219b5c4
#define EnemyMakara_TigerSetFlagBit                 FUN_overlay_27__0219b5d8
#define EnemyMakara_TigerClearFlagBit               FUN_overlay_27__0219b5ec
#define EnemyMakara_TigerMoveByDir                  FUN_overlay_27__0219b600
#define EnemyMakara_TigerSteerByDir                 FUN_overlay_27__0219b640
#define EnemyMakara_TigerHasFlagBit0                FUN_overlay_27__0219b664
#define EnemyMakara_TigerHasFlagBit1                FUN_overlay_27__0219b674
#define EnemyMakara_TigerGetKnockbackScale          FUN_overlay_27__0219b688
#define EnemyMakara_TigerDtor                       FUN_overlay_27__0219b694
#define EnemyMakara_TigerDelDtor                    FUN_overlay_27__0219b6a0
#define EnemyMakara_TigerAiCtor                     FUN_overlay_27__0219b6b4
#define EnemyMakara_TigerSpawnStateCtor             FUN_overlay_27__0219b750
#define EnemyMakara_TigerProwlStateCtor             FUN_overlay_27__0219b764
#define EnemyMakara_TigerStrafeStateCtor            FUN_overlay_27__0219b778
#define EnemyMakara_TigerIdleStateCtor              FUN_overlay_27__0219b78c
#define EnemyMakara_TigerLungeStateCtor             FUN_overlay_27__0219b7a0
#define EnemyMakara_TigerFlinchStateCtor            FUN_overlay_27__0219b7b4
#define EnemyMakara_TigerDeathStateCtor             FUN_overlay_27__0219b7c8
#define EnemyMakara_TigerAiDtor                     FUN_overlay_27__0219b7dc
#define EnemyMakara_TigerAiDelDtor                  FUN_overlay_27__0219b870
#define EnemyMakara_TigerAiOnHit                    FUN_overlay_27__0219b90c
#define EnemyMakara_TigerAiOnDeath                  FUN_overlay_27__0219b920
#define EnemyMakara_TigerAiUpdate                   FUN_overlay_27__0219b934
#define EnemyMakara_TigerAiFindTarget               FUN_overlay_27__0219ba14
#define EnemyMakara_TigerAiShouldLunge              FUN_overlay_27__0219ba38
#define EnemyMakara_TigerAiInStrafeRange            FUN_overlay_27__0219ba6c
#define EnemyMakara_TigerAiIsBusy                   FUN_overlay_27__0219ba8c
#define EnemyMakara_TigerAiGetSpawnState            FUN_overlay_27__0219baa8
#define EnemyMakara_TigerSpawnEnter                 FUN_overlay_27__0219baac
#define EnemyMakara_TigerSpawnDelDtor               FUN_overlay_27__0219bc2c
#define EnemyMakara_TigerProwlEnter                 FUN_overlay_27__0219bc38
#define EnemyMakara_TigerProwlDelDtor               FUN_overlay_27__0219bd0c
#define EnemyMakara_TigerLungeEnter                 FUN_overlay_27__0219bd18
#define EnemyMakara_TigerLungeUpdate                FUN_overlay_27__0219bd9c
#define EnemyMakara_TigerLungeDelDtor               FUN_overlay_27__0219bde8
#define EnemyMakara_TigerFlinchEnter                FUN_overlay_27__0219bdf4
#define EnemyMakara_TigerFlinchUpdate               FUN_overlay_27__0219be08
#define EnemyMakara_TigerFlinchDelDtor              FUN_overlay_27__0219be28
#define EnemyMakara_TigerDeathEnter                 FUN_overlay_27__0219be34
#define EnemyMakara_TigerDeathUpdate                FUN_overlay_27__0219be5c
#define EnemyMakara_TigerDeathDelDtor               FUN_overlay_27__0219beb8
#define EnemyMakara_TigerIdleEnter                  FUN_overlay_27__0219bec4
#define EnemyMakara_TigerIdleUpdate                 FUN_overlay_27__0219bee8
#define EnemyMakara_TigerIdleDelDtor                FUN_overlay_27__0219bf14

/* Static parameter initializers */
#define EnemyMakara_InitArmadilloAiParams           FUN_overlay_27__0219bf34
#define EnemyMakara_InitArmadilloUncurlParams       FUN_overlay_27__0219bf80
#define EnemyMakara_InitArmadilloBounceParams       FUN_overlay_27__0219bf94
#define EnemyMakara_InitArmadilloRollParams         FUN_overlay_27__0219bffc
#define EnemyMakara_InitArmadilloWanderParams       FUN_overlay_27__0219c048
#define EnemyMakara_InitMoleProjectileParams        FUN_overlay_27__0219c068
#define EnemyMakara_InitMoleAiParams                FUN_overlay_27__0219c088
#define EnemyMakara_InitMoleChaseParams             FUN_overlay_27__0219c0a8
#define EnemyMakara_InitMoleBurrowParams            FUN_overlay_27__0219c0f4
#define EnemyMakara_InitBatAiParams                 FUN_overlay_27__0219c118
#define EnemyMakara_InitBatSwoopParams              FUN_overlay_27__0219c12c
#define EnemyMakara_InitBatDeathParams              FUN_overlay_27__0219c140
#define EnemyMakara_InitBatHoverParams              FUN_overlay_27__0219c154
#define EnemyMakara_InitTigerStrafeParams           FUN_overlay_27__0219c188
#define EnemyMakara_InitTigerAiParams               FUN_overlay_27__0219c1b4
#define EnemyMakara_InitTigerSpawnParams            FUN_overlay_27__0219c1c8
#define EnemyMakara_InitTigerProwlParams            FUN_overlay_27__0219c1ec
#define EnemyMakara_InitTigerLungeParams            FUN_overlay_27__0219c210

/* ---- External global declarations ---- */
extern unsigned char          g_EnemyMakara_QueueNextThumb[];
extern unsigned char          g_EnemyMakara_StaticFxInitThumb[];
extern unsigned char          g_EnemyMakara_GetActorPosThumb[];
extern const int              g_EnemyMakara_InvalidPropHandle;
extern const int              g_EnemyMakara_InvalidColliderHandle;
extern const short            g_EnemyMakara_SinCosTable[];
extern unsigned char          g_EnemyMakara_StateBaseVtable[];
extern EnemyMakaraVec3        g_EnemyMakara_ZeroVec;
extern int                    g_EnemyMakara_ZeroFx;
extern unsigned int           g_EnemyMakara_ZeroFxSym;
extern void                  *g_EnemyMakara_FieldActorMgr;
extern void                  *g_EnemyMakara_EnemyPoolMgr;
extern int                    g_EnemyMakara_GameConfig;
extern unsigned long long     g_EnemyMakara_RngState[3];
extern const int              g_EnemyMakara_BatHoverParamsRaw[];

extern unsigned char          g_EnemyMakara_ArmadilloDisableHitThumb[];
extern unsigned char          g_EnemyMakara_MolePacket0Thumb[];
extern unsigned char          g_EnemyMakara_MoleMarkAlertThumb[];
extern const unsigned short   g_EnemyMakara_BatHoverAngleTable[2][3];

extern int                    g_EnemyMakara_ArmadilloPatrolBase;
extern int                    g_EnemyMakara_ArmadilloAttackDelayMax;
extern int                    g_EnemyMakara_ArmadilloFlinchDecay;
extern int                    g_EnemyMakara_ArmadilloCooldownMax;
extern int                    g_EnemyMakara_ArmadilloCooldownMin;
extern unsigned char          g_EnemyMakara_ArmadilloAiVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloSpawnVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloDeathVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloUncurlDur[];
extern unsigned char          g_EnemyMakara_ArmadilloUncurlVtable[];
extern int                    g_EnemyMakara_ArmadilloBounceParams[];
extern int                    g_EnemyMakara_ArmadilloBounceHeightMin;
extern int                    g_EnemyMakara_ArmadilloBounceHopDur;
extern int                    g_EnemyMakara_ArmadilloBounceHopAmp;
extern int                    g_EnemyMakara_ArmadilloBounceSlamDur;
extern int                    g_EnemyMakara_ArmadilloBounceHopSpeed;
extern int                    g_EnemyMakara_ArmadilloBounceFxDelay;
extern EnemyMakaraVec3        g_EnemyMakara_ArmadilloBounceFxScale;
extern unsigned char          g_EnemyMakara_ArmadilloBounceVtable[];
extern int                    g_EnemyMakara_ArmadilloRollParams[];
extern int                    g_EnemyMakara_ArmadilloRollProbeDist;
extern int                    g_EnemyMakara_ArmadilloRollMinDur;
extern int                    g_EnemyMakara_ArmadilloRollDecel;
extern int                    g_EnemyMakara_ArmadilloRollSpeed;
extern int                    g_EnemyMakara_ArmadilloRollWindup;
extern unsigned char          g_EnemyMakara_ArmadilloRollVtable[];
extern int                    g_EnemyMakara_ArmadilloWanderParams[];
extern int                    g_EnemyMakara_ArmadilloWanderDur;
extern int                    g_EnemyMakara_ArmadilloWanderSpeed;
extern unsigned char          g_EnemyMakara_ArmadilloWanderVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloCurlUpVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloIdleVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloFlinchVtable[];
extern unsigned char          g_EnemyMakara_ArmadilloActorVtable[];

extern int                    g_EnemyMakara_MoleProjColDist;
extern int                    g_EnemyMakara_MoleProjFxDist;
extern unsigned char          g_EnemyMakara_MoleActorVtable[];
extern int                    g_EnemyMakara_MoleCounterRanges[2];
extern int                    g_EnemyMakara_MoleCounterRangeFar;
extern unsigned char          g_EnemyMakara_MoleAiVtable[];
extern unsigned char          g_EnemyMakara_MoleEmergeVtable[];
extern int                    g_EnemyMakara_MoleChaseRanges[3];
extern int                    g_EnemyMakara_MoleChaseRangeMid;
extern int                    g_EnemyMakara_MoleChaseStopDistSq;
extern int                    g_EnemyMakara_MoleChaseStopDist;
extern int                    g_EnemyMakara_MoleChaseSpeed;
extern unsigned char          g_EnemyMakara_MoleChaseVtable[];
extern unsigned char          g_EnemyMakara_MoleClawVtable[];
extern unsigned char          g_EnemyMakara_MoleFlinchVtable[];
extern unsigned char          g_EnemyMakara_MoleDeathVtable[];
extern unsigned char          g_EnemyMakara_MoleRockVtable[];
extern unsigned char          g_EnemyMakara_MoleIdleVtable[];
extern int                    g_EnemyMakara_MoleBurrowDepthRate;
extern int                    g_EnemyMakara_MoleBurrowDepthMax;
extern unsigned char          g_EnemyMakara_MoleBurrowVtable[];

extern unsigned char          g_EnemyMakara_BatActorVtable[];
extern int                    g_EnemyMakara_BatSwoopDistSq;
extern unsigned char          g_EnemyMakara_BatAiVtable[];
extern unsigned char          g_EnemyMakara_BatSpawnVtable[];
extern int                    g_EnemyMakara_BatSwoopSpeed;
extern unsigned char          g_EnemyMakara_BatSwoopVtable[];
extern unsigned char          g_EnemyMakara_BatFlinchVtable[];
extern int                    g_EnemyMakara_BatDeathSpeed;
extern unsigned char          g_EnemyMakara_BatDeathVtable[];
extern int                    g_EnemyMakara_BatHoverSpeed;
extern int                    g_EnemyMakara_BatHoverDistSq;
extern int                    g_EnemyMakara_BatHoverSteerSpeed;
extern unsigned char          g_EnemyMakara_BatHoverVtable[];

extern unsigned char          g_EnemyMakara_MoleGuardVtable[];
extern int                    g_EnemyMakara_TigerStrafeDistSq;
extern int                    g_EnemyMakara_TigerStrafeSpeed;
extern int                    g_EnemyMakara_TigerStrafeSteerSpeed;
extern unsigned char          g_EnemyMakara_TigerStrafeVtable[];
extern unsigned char          g_EnemyMakara_TigerActorVtable[];
extern int                    g_EnemyMakara_TigerAggroDistSq[];
extern unsigned char          g_EnemyMakara_TigerAiVtable[];
extern int                    g_EnemyMakara_TigerSpawnParams[];
extern int                    g_EnemyMakara_TigerSpawnEntrySpeed;
extern unsigned char          g_EnemyMakara_TigerSpawnVtable[];
extern int                    g_EnemyMakara_TigerProwlSteerSpeed;
extern int                    g_EnemyMakara_TigerProwlMoveSpeed;
extern unsigned char          g_EnemyMakara_TigerProwlVtable[];
extern int                    g_EnemyMakara_TigerLungeSteerSpeed;
extern int                    g_EnemyMakara_TigerLungeMoveSpeed;
extern unsigned char          g_EnemyMakara_TigerLungeVtable[];
extern unsigned char          g_EnemyMakara_TigerFlinchVtable[];
extern unsigned char          g_EnemyMakara_TigerDeathVtable[];
extern unsigned char          g_EnemyMakara_TigerIdleVtable[];

extern int                    g_EnemyMakara_ArmadilloBounceInitMask[];
extern int                    g_EnemyMakara_ArmadilloRollInitMask[];
extern unsigned int           g_EnemyMakara_ArmadilloWanderInitMask;

/* ---- ARM9 function prototypes ---- */
extern int            G10_FloorCheckValid(const void *, int);
extern void          *FieldActorMgr_FindSlot(void *, int);
extern void          *EnemyActor_Ctor(void *, unsigned int, unsigned int);
#ifndef OV027_VEC_VAL_API
extern void           vec3_set(void *, int, int, int);
extern void           G10_Vec3Sub(void *, const void *, const void *);
extern void           G8EnemyActor_SetPos(void *, const void *);
extern void           Vec3Fx_CopyNormalize(void *, const void *);
#endif
extern void           StageActor_BaseDtorV5(void *);
extern int            FieldRand_Mod(int);
extern void           G8Vec3_NormalizeInPlace(void *);
extern void           G10_Vec3Add(void *, const void *, const void *);
extern void           G10_Vec3AddInPlace(void *, const void *);
extern int            G8EnemyActor_GetSpeed(void *);
extern void           StageActor_UnlockFxBit(void *, int);
extern void           StageActor_LockFxBit(void *, int);
extern void           G8EnemyActor_GetForward(void *, void *);
extern void           StageActor_SteerTowardDirV5(void *, const void *);
extern int            StageActor_GetDeltaToTarget(void *, int, void *);
extern int            PartyActor_GetForwardVector(void *, int, void *);
extern int            StageActor_RandRange(void *, int);
extern int            EnemyAI_FindNearestTarget(void *, const void *);
extern void           StageActor_SetStateFlagBit3(void *);
extern void           StageActor_ClearStateFlagBit3(void *);
extern int            Actor_IsInactive(void *);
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
extern void           ModelPartList_SetPartOffset(void *, int, void *);
extern void           ModelPartList_SetPartRotX(void *, int, int);
extern void           G9EnemyPart_SetHitFlag(void *, int, int);
extern void           ColliderList_SetSlotActive(void *, int, int);
extern void           G9EnemyPart_SetGuardFlag(void *, int, int);
extern void           EffectNode_RefreshTransform(void *);
#ifdef OV027_ARM_MATH_PRAGMA
#pragma thumb off
#endif
extern int            Arm_VecDotV5(const void *, const void *);
extern int            VecFx32_LengthV5(const void *);
extern void           StageVec3_NormalizeHw(const void *, void *);
extern unsigned short FX_AcosIdx(int);
#ifdef OV027_ARM_MATH_PRAGMA
#pragma thumb on
#endif
extern int            EffectPool_AllocSlot(void *, int, int, int);
extern void           ColliderPool_ReleaseSlot(void *, int);
extern void           ColliderPool_SetSlotPos(void *, int, const void *);
extern void           ColliderPool_SetSlotYaw(void *, int, unsigned int);
extern void           ActionEntryPool_RemoveByKey(void *, int, int);
extern void           FieldCache_InsertOrUpdate(void *, int, int, int, int, int);
extern int            ActionEntryPool_CountByKey(void *, int);
extern int            FieldPropMgr_SpawnActor(void *, int, int, int);
extern void          *HandleTable_ResolveObject(void *, int);
extern void           FieldHandleTable_ReleaseEntry(void *, int);
extern int            HandleTable_IsEmpty(void *);
extern int            ActorSub_GetKind(void *);
extern int            GameConfig_IsLocalPlayerContext(void *);
extern int            G10_ActorGetWorldPos(int, void *);
extern int            ActorQuery_IsValidTargetId(int);
extern int            EnemyAI_SelectBestTarget(void *);
extern int            FieldActor_FindNearestOther(int, void *);
extern void           SaveUtil_RandInRange(void *, const void *, const void *);
extern void          *SubHud_GetGlobalContext(void);
extern void           SubHud_CalcSpatialAudio(void *, void *, const void *, int);
extern void           CurveVec3_ScaleFx32(void *, const void *, const void *);
extern void           CurveSpline_ScaleVec3InPlace(void *, const void *);
extern void          *psz_new(unsigned int);
extern void           psz_delete(void *);
extern void           Math_RotateVecY(void *, unsigned int);
extern void           Fx32_MulToDst(void *, const void *, const void *);
extern void           Fx32_MulInPlace(void *, const void *);
extern unsigned int   NetSession_SendPacket(void *);
extern void           StageAudio_PlayCue(int, int, int, int, int);
extern void           AudioMgr_PlayStreamSlot(int, int, int, int, int);

/* ---- ov027 function prototypes (OV_SELF guarded for mwccarm C99) ---- */
#ifndef OV_SELF_02197FD0
extern void EnemyMakara_ArmadilloSendTargetPacket(const void *, int);
#endif
#ifndef OV_SELF_02198000
extern void *EnemyMakara_ArmadilloAiCtor(void *);
#endif
#ifndef OV_SELF_02198100
extern void *EnemyMakara_ArmadilloSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198114
extern void *EnemyMakara_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02198124
extern void *EnemyMakara_ArmadilloDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02198138
extern void *EnemyMakara_ArmadilloIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219814C
extern void *EnemyMakara_ArmadilloWanderStateCtor(void *);
#endif
#ifndef OV_SELF_02198160
extern void *EnemyMakara_ArmadilloCurlUpStateCtor(void *);
#endif
#ifndef OV_SELF_02198174
extern void *EnemyMakara_ArmadilloUncurlStateCtor(void *);
#endif
#ifndef OV_SELF_02198188
extern void *EnemyMakara_ArmadilloRollChargeStateCtor(void *);
#endif
#ifndef OV_SELF_0219819C
extern void *EnemyMakara_ArmadilloBounceRollStateCtor(void *);
#endif
#ifndef OV_SELF_021981B0
extern void *EnemyMakara_ArmadilloFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02198600
extern void EnemyMakara_ArmadilloAiRefreshTarget(void *);
#endif
#ifndef OV_SELF_021986AC
extern int EnemyMakara_ArmadilloAiSetSyncedTarget(void *, int);
#endif
#ifndef OV_SELF_0219965C
extern void *EnemyMakara_ArmadilloCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02199790
extern void EnemyMakara_ArmadilloStartRoll(void *);
#endif
#ifndef OV_SELF_021997A0
extern void EnemyMakara_ArmadilloRequestStopRoll(void *);
#endif
#ifndef OV_SELF_021997A8
extern int EnemyMakara_ArmadilloIsRolling(void *);
#endif
#ifndef OV_SELF_021997BC
extern void EnemyMakara_ArmadilloSyncHitParts(void *);
#endif
#ifndef OV_SELF_021997FC
extern void EnemyMakara_ArmadilloDisableHitParts(void *);
#endif
#ifndef OV_SELF_02199814
extern void EnemyMakara_ArmadilloDisableGuard(void *);
#endif
#ifndef OV_SELF_0219982C
extern void EnemyMakara_ArmadilloEnableGuard(void *);
#endif
#ifndef OV_SELF_02199A94
extern unsigned short EnemyMakara_MoleCalcHeadingDiff(void *, const void *);
#endif
#ifndef OV_SELF_02199AE4
extern unsigned short EnemyMakara_MoleTurnTowardTarget(void *, const void *);
#endif
#ifndef OV_SELF_02199BEC
extern int EnemyMakara_MoleTurnTowardFixed(void *, const void *);
#endif
#ifndef OV_SELF_02199D1C
extern void *EnemyMakara_MoleAiCtor(void *);
#endif
#ifndef OV_SELF_02199DDC
extern void *EnemyMakara_MoleEmergeStateCtor(void *);
#endif
#ifndef OV_SELF_02199DF0
extern void *EnemyMakara_MoleBurrowStateCtor(void *);
#endif
#ifndef OV_SELF_02199E04
extern void *EnemyMakara_MoleIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02199E18
extern void *EnemyMakara_MoleChaseStateCtor(void *);
#endif
#ifndef OV_SELF_02199E2C
extern void *EnemyMakara_MoleClawStateCtor(void *);
#endif
#ifndef OV_SELF_02199E40
extern void *EnemyMakara_MoleRockStateCtor(void *);
#endif
#ifndef OV_SELF_02199E54
extern void *EnemyMakara_MoleGuardStateCtor(void *);
#endif
#ifndef OV_SELF_02199E68
extern void *EnemyMakara_MoleFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02199E7C
extern void *EnemyMakara_MoleDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219A014
extern void EnemyMakara_MoleAiMarkAlert(void *);
#endif
#ifndef OV_SELF_0219A1F0
extern int EnemyMakara_MoleAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_0219AA9C
extern void *EnemyMakara_BatCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219AB54
extern void *EnemyMakara_BatAiCtor(void *);
#endif
#ifndef OV_SELF_0219ABCC
extern void *EnemyMakara_BatSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219ABE0
extern void *EnemyMakara_BatSwoopStateCtor(void *);
#endif
#ifndef OV_SELF_0219ABF4
extern void *EnemyMakara_BatFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219AC08
extern void *EnemyMakara_BatDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219AC1C
extern void *EnemyMakara_BatHoverStateCtor(void *);
#endif
#ifndef OV_SELF_0219AD94
extern void EnemyMakara_BatAiFindTarget(void *);
#endif
#ifndef OV_SELF_0219ADB8
extern int EnemyMakara_BatAiCanSwoop(void *, void *);
#endif
#ifndef OV_SELF_0219B5A4
extern void *EnemyMakara_TigerCtor(void *, void *);
#endif
#ifndef OV_SELF_0219B600
extern void EnemyMakara_TigerMoveByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219B640
extern void EnemyMakara_TigerSteerByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219B674
extern int EnemyMakara_TigerHasFlagBit1(void *);
#endif
#ifndef OV_SELF_0219B6B4
extern void *EnemyMakara_TigerAiCtor(void *);
#endif
#ifndef OV_SELF_0219B750
extern void *EnemyMakara_TigerSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219B764
extern void *EnemyMakara_TigerProwlStateCtor(void *);
#endif
#ifndef OV_SELF_0219B778
extern void *EnemyMakara_TigerStrafeStateCtor(void *);
#endif
#ifndef OV_SELF_0219B78C
extern void *EnemyMakara_TigerIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219B7A0
extern void *EnemyMakara_TigerLungeStateCtor(void *);
#endif
#ifndef OV_SELF_0219B7B4
extern void *EnemyMakara_TigerFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219B7C8
extern void *EnemyMakara_TigerDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219BA14
extern void EnemyMakara_TigerAiFindTarget(void *);
#endif
#ifndef OV_SELF_0219BA38
extern int EnemyMakara_TigerAiShouldLunge(void *, const int *);
#endif
#ifndef OV_SELF_0219BA6C
extern int EnemyMakara_TigerAiInStrafeRange(void *, const int *);
#endif
#ifndef OV_SELF_0219BA8C
extern int EnemyMakara_TigerAiIsBusy(void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
struct EnemyMakaraVec3Cpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyMakaraVec3Cpp() {}
    inline EnemyMakaraVec3Cpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

struct EnemyMakaraActorCpp {
    unsigned char     pad_00[0x38];
    EnemyMakaraVec3Cpp pos;
    unsigned short     yaw;
    inline EnemyMakaraVec3Cpp get_pos() const { return pos; }
};

struct EnemyMakaraMoleChaseStateCpp {
    void               *vtable;
    EnemyMakaraActorCpp *actor;
    EnemyMakaraMoleAi  *ai_ctrl;
    int                 timer;
    EnemyMakaraVec3Cpp  target_pos;
    int                 has_target;
};

class EnemyMakaraPacketScope {};
typedef void (EnemyMakaraPacketScope::*EnemyMakaraPacketAction)(const signed char *);

extern "C" {
extern EnemyMakaraPacketAction g_EnemyMakara_ArmadilloPacketTable[];
extern EnemyMakaraPacketAction g_EnemyMakara_MolePacketTable[];
#ifdef OV027_VEC_VAL_API
extern EnemyMakaraVec3Cpp Vec3Fx_CopyNormalize(const EnemyMakaraVec3Cpp &);
#ifdef OV027_VEC_SUB_PTR
extern void G10_Vec3Sub(void *, const void *, const void *);
#else
extern EnemyMakaraVec3Cpp G10_Vec3Sub(const EnemyMakaraVec3Cpp &, const EnemyMakaraVec3Cpp &);
#endif
extern EnemyMakaraVec3Cpp vec3_set(int, int, int);
extern void G8EnemyActor_SetPos(void *, const EnemyMakaraVec3Cpp &);
#endif
}
#endif

#endif /* PSZ_OV027_H */
