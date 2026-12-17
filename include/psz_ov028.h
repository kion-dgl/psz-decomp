/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov028 (EnemyParu — Oblivion City Paru enemy actors, AI state
 * machines, and attacks: Pobomma [frog_bomb], Frunaked [orangutan],
 * Bolix [shrimp], and Izmaela [quad]).
 */
#ifndef PSZ_OV028_H
#define PSZ_OV028_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, volatile, and dispatch helpers ---- */
typedef enum EnemyParuBoolEnum {
    ENEMY_PARU_FALSE = 0,
    ENEMY_PARU_TRUE  = 1
} EnemyParuBoolEnum;

#define OV028_ENUM_BOOL(cond)           ((cond) ? ENEMY_PARU_TRUE : ENEMY_PARU_FALSE)
#define OV028_IS_TRUE(cond)             (OV028_ENUM_BOOL(cond) != 0)
#define OV028_IS_ZERO_TEST(cond)        (OV028_ENUM_BOOL(cond) == 0)
#define OV028_IS_ZERO_NZ(val)           (OV028_ENUM_BOOL((val) != 0) == 0)
#define OV028_BOOL_NEZ(expr)            ((expr) != 0)
#define OV028_CPP_BOOL_NZ(cond)         (OV_BOOL_TEST(cond) != 0)
#define OV028_CPP_BOOL_ZERO(cond)       (OV_BOOL_TEST(cond) == 0)
#define OV028_CPP_IS_ZERO_NZ(val)       (OV_BOOL_TEST((val) != 0) == 0)

#define OV028_FX_MUL(a, b)              ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV028_FX_MUL_I(a, b)            ((int)(((long long)(a) * (b) + 2048) >> 12))
#define OV028_FX_MUL_U16(a, b)          ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV028_FX_ROUND_SHIFT(v64)       ((int)(((v64) + 2048) >> 12))
#define OV028_FX_ROUND_SHIFT_H(v64)     ((int)(((v64) + 0x800) >> 12))
#define OV028_FX_ROUND_SHIFT_LL(v64)    ((int)(((v64) + 2048LL) >> 12))
#define OV028_FX_ROUND_SHIFT_U(v64)     ((unsigned int)(((v64) + 2048) >> 12))
#define OV028_SINCOS_IDX(yaw)           (((int)(yaw) >> 4) * 2)
#define OV028_HALF_ANGLE_SIN_IDX(gap)   (((int)((unsigned int)(gap) >> 1) >> 4) * 2)

#define OV028_VOLATILE_S32(expr)        (*(OvVs32 *)&(expr))
#define OV028_VCALL4_RELEASE(obj)       (((EnemyParuReleaseFn)(*(unsigned int **)(obj))[4])(obj))
#define OV028_VCALL11_EVENT(obj, ev)    (((EnemyParuEventFn)(*(unsigned int **)(obj))[11])((obj), (ev)))
#define OV028_PTR_U32(sym)              ((unsigned int)(sym))
#define OV028_PTR_VPTR(sym)             ((void *)((unsigned int)(sym)))
#define OV028_SUB_U32(a, b)             ((unsigned int)(a) - (unsigned int)(b))
#define OV028_ADD_U32(a, b)             ((unsigned int)(a) + (unsigned int)(b))
#define OV028_RNG_STEP(arr)             ((arr)[1] * (arr)[0] + (arr)[2])
#define OV028_RNG_SCALE(next, span)     ((unsigned int)((((next) >> 32) * (unsigned long long)(span)) >> 32))
#define OV028_RNG_STEP_STRUCT(rng)      ((rng).multiplier * (rng).state + (rng).increment)
#define OV028_RNG_SCALE_U32(state, n)   ((int)(((unsigned long long)(unsigned int)((state) >> 32) * (n)) >> 32))

typedef void (*EnemyParuReleaseFn)(void *);
typedef void (*EnemyParuEventFn)(void *, unsigned int);
typedef void (*EnemyParuFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyParuGetPosFn)(int, void *);

#define OV028_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyParuFxInitFn)((unsigned int)(g_EnemyParu_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV028_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyParuGetPosFn)((unsigned int)(g_EnemyParu_GetActorPosThumb) + 0u))((handle), (out)))

/* ---- EnemyParu tuning constants ---- */
#define ENEMY_PARU_FX_ONE                   0x1000
#define ENEMY_PARU_FX_HALF                  0x800
#define ENEMY_PARU_FX_TWO                   0x2000
#define ENEMY_PARU_ANGLE_EIGHTH             0x2000
#define ENEMY_PARU_ANGLE_QUARTER            0x4000u
#define ENEMY_PARU_ANGLE_HALF               0x8000u
#define ENEMY_PARU_ANGLE_THREE_QUARTER      0xc000u
#define ENEMY_PARU_ANGLE_FULL               0x10000u
#define ENEMY_PARU_ANGLE_STRAFE_LEFT        0x3c00
#define ENEMY_PARU_ANGLE_STRAFE_RIGHT       0xc400
#define ENEMY_PARU_ANGLE_HOP_SPREAD         0x2aaa
#define ENEMY_PARU_ANGLE_HOP_HALF_SPREAD    0x1555
#define ENEMY_PARU_TURN_DEG_TO_IDX          182

#define ENEMY_PARU_HANDLE_NONE              (-1)
#define ENEMY_PARU_HANDLE_NONE_U            (~0u)
#define ENEMY_PARU_FLAG_DEAD_DONE           0x10000u
#define ENEMY_PARU_STATUS_CONFUSED          3

#define ENEMY_PARU_POBOMMA_AI_SIZE          0x5cu
#define ENEMY_PARU_FRUNAKED_ACTOR_SIZE      0xd8u
#define ENEMY_PARU_FRUNAKED_AI_SIZE         0x60u
#define ENEMY_PARU_BOLIX_ACTOR_SIZE         220u
#define ENEMY_PARU_BOLIX_AI_SIZE            0x50u
#define ENEMY_PARU_IZMAELA_ACTOR_SIZE       0xecu
#define ENEMY_PARU_IZMAELA_AI_SIZE          0x60u

#define ENEMY_PARU_BOLIX_LOCK_HEIGHT        0xccd
#define ENEMY_PARU_IZMAELA_LOCK_HEIGHT      0x1333

#define ENEMY_PARU_VFX_DEFAULT_KIND         149
#define ENEMY_PARU_VFX_POBOMMA_BLAST        39
#define ENEMY_PARU_VFX_FRUNAKED_BREATH      56
#define ENEMY_PARU_VFX_IZMAELA_BURST        38

/* ---- Core math, RNG, effect, & collision structures ---- */
typedef struct EnemyParuVec3 {
    int x;
    int y;
    int z;
} EnemyParuVec3;

typedef struct EnemyParuMtx33 {
    int m[9];
} EnemyParuMtx33;

typedef struct EnemyParuMtx43 {
    int m[12];
} EnemyParuMtx43;

typedef struct EnemyParuRng {
    unsigned long long state;
    unsigned long long multiplier;
    unsigned long long increment;
} EnemyParuRng;

typedef struct EnemyParuColBody8 {
    int words[8];
} EnemyParuColBody8;

typedef struct EnemyParuCircleShape {
    int              head;
    EnemyParuColBody8 body;
} EnemyParuCircleShape;

typedef struct EnemyParuEffectDesc {
    unsigned short res_id0;
    unsigned short res_id1;
    unsigned short res_slots[5];
    unsigned short pad_0e;
    int            param_10;
    int            param_14;
    int            speed;
    unsigned int   flags;
    EnemyParuVec3  pos;
    EnemyParuVec3  scale;
    short          rot_x;
    short          rot_y;
    short          rot_z;
    short          rot_pad;
    int            param_40;
    int            param_44;
    int            param_48;
    int            param_4c;
    int            subtype;
    int            effect_id;
    int            owner_id;
    int            param_5c;
    int            param_60;
} EnemyParuEffectDesc;

typedef struct EnemyParuEffectObj {
    unsigned char  pad_00[0x50];
    EnemyParuVec3  scale;
    EnemyParuVec3  pos;
    unsigned short pitch;
    unsigned short yaw;
    unsigned char  pad_6c[0x78];
    unsigned int   flags;
} EnemyParuEffectObj;

typedef struct EnemyParuPlayerActor {
    unsigned char pad_00[0x9c];
    EnemyParuVec3 pos;
} EnemyParuPlayerActor;

/* ---- Enemy Actor structures ---- */
typedef struct EnemyParuActorBase {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    signed char  **species_info;
    unsigned char  pad_18[0x20];
    EnemyParuVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x1c];
    unsigned char  status_sub[0x30];
    unsigned int   actor_flags;
} EnemyParuActorBase;

typedef struct EnemyParuPobommaActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    unsigned char  pad_14[0x24];
    EnemyParuVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x4c];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    EnemyParuVec3  hop_vel;
    int            bomb_col_handle;
    int            bomb_fx_handle;
    EnemyParuVec3  bomb_col_pos;
    EnemyParuVec3  bomb_fx_pos;
    EnemyParuVec3  bomb_col_vel;
    EnemyParuVec3  bomb_fx_vel;
    int            bomb_timer;
    unsigned int   bomb_bounces;
    int            bomb_grounded;
    int            bomb_phase;
} EnemyParuPobommaActor;

typedef struct EnemyParuFrunakedActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    signed char  **species_info;
    unsigned char  pad_18[0x20];
    EnemyParuVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x1c];
    unsigned char  status_sub[0x30];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    int            breath_fx_handle;
} EnemyParuFrunakedActor;

typedef struct EnemyParuBolixActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    unsigned char  pad_14[0x24];
    EnemyParuVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x4c];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    int            armored_mode;
    unsigned int   move_flags;
} EnemyParuBolixActor;

typedef struct EnemyParuIzmaelaActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    unsigned char  pad_14[0x24];
    EnemyParuVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x4c];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    int            orb_fx_handle;
    int            blast_fx_handle;
    int            blast_col_handle;
    EnemyParuVec3  orb_vel;
} EnemyParuIzmaelaActor;

/* ---- AI Controller structures ---- */
typedef struct EnemyParuPobommaAi {
    void          *vtable;
    void          *actor;
    void          *cur_state;
    void          *prev_state;
    void          *default_state;
    unsigned char  pad_14[0x18];
    unsigned int   ai_flags;
    void          *state_spawn;
    void          *state_idle;
    void          *state_flinch;
    void          *state_death;
    void          *state_bomb_throw;
    void          *state_melee;
    void          *state_hop_forward;
    void          *state_turn_hop;
    int            next_action;
    int            target_handle;
    int            hop_counter;
} EnemyParuPobommaAi;

typedef struct EnemyParuFrunakedAi {
    void          *vtable;
    void          *actor;
    void          *cur_state;
    void          *prev_state;
    void          *default_state;
    unsigned char  pad_14[0x18];
    unsigned int   ai_flags;
    void          *state_spawn;
    void          *state_walk;
    void          *state_idle;
    void          *state_turn_wait;
    void          *state_charge_attack;
    void          *state_ranged_attack;
    void          *state_flinch;
    void          *state_death;
    int            next_action;
    int            cycle_phase;
    int            keep_target;
    int            target_handle;
} EnemyParuFrunakedAi;

typedef struct EnemyParuBolixAi {
    void          *vtable;
    void          *actor;
    void          *cur_state;
    void          *prev_state;
    void          *default_state;
    unsigned char  pad_14[0x18];
    unsigned int   ai_flags;
    void          *state_uncurl;
    void          *state_melee;
    void          *state_flinch;
    void          *state_death;
    void          *state_idle;
    void          *state_charge;
    int            target_handle;
    int            just_attacked;
} EnemyParuBolixAi;

typedef struct EnemyParuIzmaelaAi {
    void          *vtable;
    void          *actor;
    void          *cur_state;
    void          *prev_state;
    void          *default_state;
    unsigned char  pad_14[0x18];
    unsigned int   ai_flags;
    void          *state_spawn;
    void          *state_approach;
    void          *state_flinch;
    void          *state_death;
    void          *state_backstep_orb;
    void          *state_ranged_shot;
    void          *state_strafe;
    void          *state_idle;
    int            target_handle;
    int            shot_quota;
    int            strafe_dir;
    int            orb_armed;
} EnemyParuIzmaelaAi;

/* ---- AI State structures ---- */
typedef struct EnemyParuStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} EnemyParuStateBase;

typedef struct EnemyParuDeathState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
} EnemyParuDeathState;

typedef struct EnemyParuPobommaIdleState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   wait_limit;
    int   elapsed;
} EnemyParuPobommaIdleState;

typedef struct EnemyParuPobommaBombState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    EnemyParuVec3 target_pos;
} EnemyParuPobommaBombState;

typedef struct EnemyParuPobommaTurnHopState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    EnemyParuVec3 target_pos;
    int           elapsed;
} EnemyParuPobommaTurnHopState;

typedef struct EnemyParuFrunakedWalkState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   elapsed;
    int   duration;
} EnemyParuFrunakedWalkState;

typedef struct EnemyParuFrunakedChargeState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
    int   variant;
    int   elapsed;
    int   hold_limit;
} EnemyParuFrunakedChargeState;

typedef struct EnemyParuBolixUncurlState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   anim_time;
} EnemyParuBolixUncurlState;

typedef struct EnemyParuBolixMeleeState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    EnemyParuVec3 lunge_vel;
} EnemyParuBolixMeleeState;

typedef struct EnemyParuBolixIdleState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    int           initialized;
    int           wait_anim;
    unsigned int  elapsed;
    unsigned int  duration;
} EnemyParuBolixIdleState;

typedef struct EnemyParuBolixChargeState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    EnemyParuVec3 steer_vel;
    int           forward_speed;
} EnemyParuBolixChargeState;

typedef struct EnemyParuIzmaelaMoveState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    EnemyParuVec3 move_vel;
    EnemyParuVec3 steer_dir;
    int           elapsed;
} EnemyParuIzmaelaMoveState;

typedef struct EnemyParuIzmaelaStrafeState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    unsigned short strafe_angle;
    unsigned short pad_0e;
    int            elapsed;
} EnemyParuIzmaelaStrafeState;

/* ---- ARM9 function bridges (arm9_bridges.json) ---- */
#define crt_mul64                           FUN_0200a380
#define FbMem_ZeroBytes                     FUN_0200c938
#define vec3_copy                           FUN_020345f0
#define FieldActorMgr_FindSlot              FUN_020352a4
#define EnemyActor_Ctor                     FUN_020352dc
#define vec3_set                            FUN_02035408
#define StageActor_BaseDtorV5               FUN_02035518
#define StageActorTable_BindSlotAnim        FUN_02035880
#define StageActor_SetModelSlot             FUN_020358e8
#define FieldRand_Mod                       FUN_02035b60
#define G10_Vec3Sub                         FUN_02036348
#define G8Vec3_NormalizeInPlace             FUN_02036368
#define G8EnemyActor_SetPos                 FUN_02036384
#define G10_Vec3Add                         FUN_0203647c
#define G10_Vec3AddInPlace                  FUN_02036848
#define G8EnemyActor_GetSpeed               FUN_02036c34
#define G9AnimSys_GetBaseDelta              FUN_02036c64
#define G9Actor_GetModelSlot                FUN_02036c88
#define StageActor_LockFxBit                FUN_02036f08
#define G8EnemyActor_GetForward             FUN_02036f7c
#define StageActor_SteerTowardDirV5         FUN_02036fbc
#define StageActor_GetDeltaToTarget         FUN_020370b8
#define PartyActor_GetForwardVector         FUN_020370ec
#define StageActor_RandRange                FUN_02037208
#define StageAudio_PlaySfxAtPos             FUN_02037254
#define EnemyAI_FindNearestTarget           FUN_02037294
#define G10_Vec3Length                      FUN_02037390
#define Enemy_SpawnRangedAttack             FUN_02037404
#define StageActor_SetStateFlagBit3         FUN_02037558
#define StageActor_ClearStateFlagBit3       FUN_02037568
#define StageQuest_GetDifficulty            FUN_02037578
#define StageStateHost_CtorA                FUN_02037760
#define StageStateHost_DtorB                FUN_02037848
#define StageStateMachine_QueueNext         FUN_02037910
#define StageStateMachine_QueueDefault      FUN_02037924
#define ActorReg_GetPlayer                  FUN_02039200
#define G8Actor_IsReadyForWarp              FUN_0203bf48
#define EnemyResourceCache_GetSubResource   FUN_0203ffe8
#define StageEvent_StartTrack               FUN_02040c0c
#define StageEvent_IsTrackEmpty             FUN_02040d2c
#define StageEvent_IsTrackEnding            FUN_02040d44
#define StageEvent_IsTrackComplete          FUN_02041474
#define G10_ModelGetJointTransform          FUN_0204260c
#define Upper4_StaticFxParam_Init           FUN_02042960
#define ModelPartList_SetPartVisible        FUN_02043ea4
#define G9EnemyPart_SetHitFlag              FUN_02044570
#define ColliderList_SetSlotActive          FUN_020445a8
#define G10_ProjSpawnObject                 FUN_02046d94
#define EffectSpawnReq_BindKind             FUN_020472cc
#define G9Effect_RegisterHazardVol          FUN_020478ec
#define G9Effect_SpawnProjectileEx          FUN_02049f0c
#define EffectNode_RefreshTransform         FUN_0204bf88
#define FbMtx33_MultVec                     FUN_0205b0f0
#define NITRO_V4_MtxMultVec43               FUN_0205b960
#define Arm_VecDotV5                        FUN_0205c7ac
#define StageVec3_NormalizeHw               FUN_0205c8cc
#define AT1_FX_Atan2Idx                     FUN_0205c9e4
#define FX_AcosIdx                          FUN_0205cc08
#define EffectPool_AllocSlot                FUN_02072650
#define ColliderPool_ReleaseSlot            FUN_02072724
#define ColliderPool_SetSlotPos             FUN_02072750
#define ColliderPool_GetSlotState           FUN_0207281c
#define FieldPropMgr_SpawnActor             FUN_02074e9c
#define HandleTable_FindFreeSlot            FUN_02074f94
#define HandleTable_BindSlot                FUN_02074fc4
#define HandleTable_ResolveObject           FUN_02075040
#define FieldHandleTable_ReleaseEntry       FUN_02075068
#define HandleTable_IsEmpty                 FUN_02075090
#define ActorSub_GetKind                    FUN_0207f770
#define G8Vec3_ScaleFixed                   FUN_02083a70
#define G10_ActorGetWorldPos                FUN_020866b4
#define SubHud_GetGlobalContext             FUN_02090c20
#define SubHud_CalcSpatialAudio             FUN_02090f74
#define CurveVec3_ScaleFx32                 FUN_02091cc0
#define Vec3Fx_CopyNormalize                FUN_020b78d0
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define Math_RotateVecY                     FUN_020bbfbc
#define Fx32_MulToDst                       FUN_020bc5cc
#define Fx32_DivPtr                         FUN_020bc610
#define ColCircle_Init                      FUN_020bf680
#define Col2D_OnNullNotify                  FUN_020c0484
#define Col2DQueryWork_Reset                FUN_020c0488
#define StageAudio_PlayCue                  FUN_020c193c

/* ---- ARM9 data symbol bridges ---- */
#define g_EnemyParu_StaticFxInitThumb       DAT_02042961
#define g_EnemyParu_GetActorPosThumb        DAT_020866b5
#define g_EnemyParu_SinCosTable             DAT_020ed83c
#define g_EnemyParu_StateBaseVtable         DAT_020f6fb0
#define g_EnemyParu_ZeroVec3                DAT_020fc958
#define g_EnemyParu_FieldActorMgr           DAT_02108cf4
#define g_EnemyParu_EnemyResourceCache      DAT_02108d5c
#define g_EnemyParu_GlobalRng               DAT_0211c844

/* ---- ov028 data symbol bridges ---- */
#define g_EnemyParu_PobommaBoneAxis         DAT_overlay_28__0219bb50
#define g_EnemyParu_FrunakedBoneAxis        DAT_overlay_28__0219bb60
#define g_EnemyParu_IzmaelaShotBoneAxis     DAT_overlay_28__0219bb78
#define g_EnemyParu_IzmaelaOrbBoneAxis      DAT_overlay_28__0219bb84

#define g_EnemyParu_PobommaParams           DAT_overlay_28__0219be80
#define g_EnemyParu_PobommaBombMinY         DAT_overlay_28__0219be84
#define g_EnemyParu_PobommaBombFloorY       DAT_overlay_28__0219be88
#define g_EnemyParu_PobommaBombGravity      DAT_overlay_28__0219be8c
#define g_EnemyParu_PobommaBombLaunchY      DAT_overlay_28__0219be90
#define g_EnemyParu_PobommaHopDist          DAT_overlay_28__0219be94
#define g_EnemyParu_PobommaHopEndFrame      DAT_overlay_28__0219be98
#define g_EnemyParu_PobommaActorVtable      DAT_overlay_28__0219bea4
#define g_EnemyParu_PobommaPacketTable      DAT_overlay_28__0219bef8
#define g_EnemyParu_PobommaAiVtable         DAT_overlay_28__0219bf08
#define g_EnemyParu_PobommaSpawnVtable      DAT_overlay_28__0219bf2c
#define g_EnemyParu_PobommaRanges           DAT_overlay_28__0219bf40
#define g_EnemyParu_PobommaMeleeRange       DAT_overlay_28__0219bf44
#define g_EnemyParu_PobommaBombRangeSq      DAT_overlay_28__0219bf48
#define g_EnemyParu_PobommaBombRange        DAT_overlay_28__0219bf4c
#define g_EnemyParu_PobommaIdleVtable       DAT_overlay_28__0219bf58
#define g_EnemyParu_PobommaFlinchVtable     DAT_overlay_28__0219bf74
#define g_EnemyParu_PobommaDeathVtable      DAT_overlay_28__0219bf90
#define g_EnemyParu_PobommaMeleeVtable      DAT_overlay_28__0219bfac
#define g_EnemyParu_PobommaBombThrowVtable  DAT_overlay_28__0219bfc8
#define g_EnemyParu_PobommaTurnHopVtable    DAT_overlay_28__0219bfe4
#define g_EnemyParu_PobommaHopFwdVtable     DAT_overlay_28__0219c000

#define g_EnemyParu_FrunakedIdleVtable      DAT_overlay_28__0219c01c
#define g_EnemyParu_FrunakedBreathScale     DAT_overlay_28__0219c030
#define g_EnemyParu_FrunakedBreathScaleVec  UNK_overlay_28__0219c030
#define g_EnemyParu_FrunakedBreathOffset    DAT_overlay_28__0219c03c
#define g_EnemyParu_FrunakedActorVtable     DAT_overlay_28__0219c050
#define g_EnemyParu_FrunakedPacketTable     DAT_overlay_28__0219c0a4
#define g_EnemyParu_FrunakedRanges          DAT_overlay_28__0219c0ac
#define g_EnemyParu_FrunakedMeleeRangeSq    DAT_overlay_28__0219c0b0
#define g_EnemyParu_FrunakedMeleeRange      DAT_overlay_28__0219c0b4
#define g_EnemyParu_FrunakedApproachRangeSq DAT_overlay_28__0219c0b8
#define g_EnemyParu_FrunakedAiVtable        DAT_overlay_28__0219c0c4
#define g_EnemyParu_FrunakedSpawnVtable     DAT_overlay_28__0219c0e8
#define g_EnemyParu_FrunakedWalkStopDistSq  DAT_overlay_28__0219c0fc
#define g_EnemyParu_FrunakedWalkStopDist    DAT_overlay_28__0219c100
#define g_EnemyParu_FrunakedWalkVtable      DAT_overlay_28__0219c10c
#define g_EnemyParu_FrunakedRangedVtable    DAT_overlay_28__0219c128
#define g_EnemyParu_FrunakedChargeVtable    DAT_overlay_28__0219c144
#define g_EnemyParu_FrunakedFlinchVtable    DAT_overlay_28__0219c160
#define g_EnemyParu_FrunakedDeathVtable     DAT_overlay_28__0219c17c
#define g_EnemyParu_FrunakedTurnWaitVtable  DAT_overlay_28__0219c198

#define g_EnemyParu_BolixChargeSpeeds       DAT_overlay_28__0219c1ac
#define g_EnemyParu_BolixArmoredSpeed       DAT_overlay_28__0219c1b0
#define g_EnemyParu_BolixUncurledSpeed      DAT_overlay_28__0219c1b4
#define g_EnemyParu_BolixChargeVtable       DAT_overlay_28__0219c1c0
#define g_EnemyParu_BolixActorVtable        DAT_overlay_28__0219c1dc
#define g_EnemyParu_BolixAttackRangeSq      DAT_overlay_28__0219c230
#define g_EnemyParu_BolixAiVtable           DAT_overlay_28__0219c23c
#define g_EnemyParu_BolixUncurlVtable       DAT_overlay_28__0219c260
#define g_EnemyParu_BolixMeleeSpeed         DAT_overlay_28__0219c274
#define g_EnemyParu_BolixMeleeVtable        DAT_overlay_28__0219c280
#define g_EnemyParu_BolixFlinchVtable       DAT_overlay_28__0219c29c
#define g_EnemyParu_BolixDeathVtable        DAT_overlay_28__0219c2b8
#define g_EnemyParu_BolixIdleVtable         DAT_overlay_28__0219c2d4

#define g_EnemyParu_IzmaelaIdleTurnRate     DAT_overlay_28__0219c2e8
#define g_EnemyParu_IzmaelaIdleVtable       DAT_overlay_28__0219c2f4
#define g_EnemyParu_IzmaelaOrbParams        DAT_overlay_28__0219c308
#define g_EnemyParu_IzmaelaOrbParamsAlt     DAT_a_0219c308
#define g_EnemyParu_IzmaelaOrbGravity       DAT_overlay_28__0219c30c
#define g_EnemyParu_IzmaelaOrbLaunchY       DAT_overlay_28__0219c310
#define g_EnemyParu_IzmaelaOrbMaxFall       DAT_overlay_28__0219c314
#define g_EnemyParu_IzmaelaShotOffset       DAT_overlay_28__0219c318
#define g_EnemyParu_IzmaelaActorVtable      DAT_overlay_28__0219c32c
#define g_EnemyParu_IzmaelaRanges           DAT_overlay_28__0219c380
#define g_EnemyParu_IzmaelaCloseRangeSq     DAT_overlay_28__0219c384
#define g_EnemyParu_IzmaelaAiVtable         DAT_overlay_28__0219c390
#define g_EnemyParu_IzmaelaSpawnVtable      DAT_overlay_28__0219c3b4
#define g_EnemyParu_IzmaelaApproachDur      DAT_overlay_28__0219c3c8
#define g_EnemyParu_IzmaelaApproachTurn     DAT_overlay_28__0219c3cc
#define g_EnemyParu_IzmaelaApproachSpeed    DAT_overlay_28__0219c3d0
#define g_EnemyParu_IzmaelaApproachVtable   DAT_overlay_28__0219c3dc
#define g_EnemyParu_IzmaelaFlinchVtable     DAT_overlay_28__0219c3f8
#define g_EnemyParu_IzmaelaDeathVtable      DAT_overlay_28__0219c414
#define g_EnemyParu_IzmaelaBackstepDur      DAT_overlay_28__0219c428
#define g_EnemyParu_IzmaelaBackstepTurn     DAT_overlay_28__0219c42c
#define g_EnemyParu_IzmaelaBackstepSpeed    DAT_overlay_28__0219c430
#define g_EnemyParu_IzmaelaBackstepVtable   DAT_overlay_28__0219c43c
#define g_EnemyParu_IzmaelaShotVtable       DAT_overlay_28__0219c458
#define g_EnemyParu_IzmaelaStrafeDur        DAT_overlay_28__0219c46c
#define g_EnemyParu_IzmaelaStrafeTurn       DAT_overlay_28__0219c470
#define g_EnemyParu_IzmaelaStrafeSpeed      DAT_overlay_28__0219c474
#define g_EnemyParu_IzmaelaStrafeVtable     DAT_overlay_28__0219c480

/* ---- ov028 function symbol bridges ---- */
/* Pobomma (frog_bomb) actor & AI */
#define EnemyParu_PobommaDtor                   FUN_overlay_28__0219800c
#define EnemyParu_PobommaDeletingDtor           FUN_overlay_28__02198048
#define EnemyParu_PobommaCreateAi               FUN_overlay_28__021980a8
#define EnemyParu_PobommaLaunchBomb             FUN_overlay_28__021980bc
#define EnemyParu_PobommaPrepareHop             FUN_overlay_28__02198280
#define EnemyParu_PobommaStepHop                FUN_overlay_28__02198354
#define EnemyParu_PobommaResetHopVel            FUN_overlay_28__02198390
#define EnemyParu_PobommaUpdateBomb             FUN_overlay_28__021983a4
#define EnemyParu_PobommaAngleDiffToDir         FUN_overlay_28__02198660
#define EnemyParu_PobommaTurnTowardTarget       FUN_overlay_28__021986c4
#define EnemyParu_PobommaDispatchPacket         FUN_overlay_28__021987e8
#define EnemyParu_PobommaPacketNoop             FUN_overlay_28__0219882c
#define EnemyParu_PobommaAiCtor                 FUN_overlay_28__02198830
#define EnemyParu_PobommaSpawnStateCtor         FUN_overlay_28__021988e0
#define EnemyParu_StateBaseCtor                 FUN_overlay_28__021988f4
#define EnemyParu_PobommaIdleStateCtor          FUN_overlay_28__02198904
#define EnemyParu_PobommaFlinchStateCtor        FUN_overlay_28__02198918
#define EnemyParu_PobommaDeathStateCtor         FUN_overlay_28__0219892c
#define EnemyParu_PobommaBombThrowStateCtor     FUN_overlay_28__02198940
#define EnemyParu_PobommaMeleeStateCtor         FUN_overlay_28__02198954
#define EnemyParu_PobommaHopFwdStateCtor        FUN_overlay_28__02198968
#define EnemyParu_PobommaTurnHopStateCtor       FUN_overlay_28__0219897c
#define EnemyParu_PobommaAiDtor                 FUN_overlay_28__02198990
#define EnemyParu_PobommaAiDeletingDtor         FUN_overlay_28__02198a38
#define EnemyParu_PobommaAiThink                FUN_overlay_28__02198ae4
#define EnemyParu_PobommaAiOnHit                FUN_overlay_28__02198b68
#define EnemyParu_PobommaAiOnDeath              FUN_overlay_28__02198b80
#define EnemyParu_PobommaAiGetTargetPos         FUN_overlay_28__02198c10
#define EnemyParu_PobommaAiGetDefaultState      FUN_overlay_28__02198c1c
#define EnemyParu_PobommaSpawnEnter             FUN_overlay_28__02198c20
#define EnemyParu_PobommaSpawnUpdate            FUN_overlay_28__02198c44
#define EnemyParu_PobommaSpawnDeletingDtor      FUN_overlay_28__02198c84
#define EnemyParu_PobommaIdleEnter              FUN_overlay_28__02198c90
#define EnemyParu_PobommaIdleUpdate             FUN_overlay_28__02198cd8
#define EnemyParu_PobommaIdleDeletingDtor       FUN_overlay_28__02198de0
#define EnemyParu_PobommaFlinchEnter            FUN_overlay_28__02198dec
#define EnemyParu_PobommaFlinchUpdate           FUN_overlay_28__02198e00
#define EnemyParu_PobommaFlinchDeletingDtor     FUN_overlay_28__02198e20
#define EnemyParu_PobommaDeathEnter             FUN_overlay_28__02198e2c
#define EnemyParu_PobommaDeathUpdate            FUN_overlay_28__02198e54
#define EnemyParu_PobommaDeathDeletingDtor      FUN_overlay_28__02198ec4
#define EnemyParu_PobommaMeleeEnter             FUN_overlay_28__02198ed0
#define EnemyParu_PobommaMeleeUpdate            FUN_overlay_28__02198ee4
#define EnemyParu_PobommaMeleeDeletingDtor      FUN_overlay_28__02198f08
#define EnemyParu_PobommaBombThrowEnter         FUN_overlay_28__02198f14
#define EnemyParu_PobommaBombThrowUpdate        FUN_overlay_28__02198f40
#define EnemyParu_PobommaBombThrowDeletingDtor  FUN_overlay_28__02198f8c
#define EnemyParu_PobommaTurnHopEnter           FUN_overlay_28__02198f98
#define EnemyParu_PobommaTurnHopUpdate          FUN_overlay_28__02198fc8
#define EnemyParu_PobommaTurnHopDeletingDtor    FUN_overlay_28__02199010
#define EnemyParu_PobommaHopFwdEnter            FUN_overlay_28__0219901c
#define EnemyParu_PobommaHopFwdUpdate           FUN_overlay_28__02199030
#define EnemyParu_PobommaHopFwdDeletingDtor     FUN_overlay_28__02199054

/* Frunaked (orangutan) actor & AI */
#define EnemyParu_FrunakedIdleEnter             FUN_overlay_28__02199060
#define EnemyParu_FrunakedIdleUpdate            FUN_overlay_28__02199074
#define EnemyParu_FrunakedIdleDeletingDtor      FUN_overlay_28__02199094
#define EnemyParu_FrunakedCreate                FUN_overlay_28__021990a0
#define EnemyParu_FrunakedCreateAi              FUN_overlay_28__021990bc
#define EnemyParu_FrunakedCtor                  FUN_overlay_28__021990d0
#define EnemyParu_FrunakedDtor                  FUN_overlay_28__021990f0
#define EnemyParu_FrunakedDeletingDtor          FUN_overlay_28__021990fc
#define EnemyParu_FrunakedOnEventNoop           FUN_overlay_28__02199110
#define EnemyParu_FrunakedSpawnBreath           FUN_overlay_28__02199114
#define EnemyParu_FrunakedOnUpdateNoop          FUN_overlay_28__021993fc
#define EnemyParu_FrunakedReleaseBreathFx       FUN_overlay_28__02199400
#define EnemyParu_FrunakedTurnTowardTarget      FUN_overlay_28__02199420
#define EnemyParu_FrunakedDispatchPacket        FUN_overlay_28__02199544
#define EnemyParu_FrunakedPacketNoop            FUN_overlay_28__02199588
#define EnemyParu_FrunakedAiCtor                FUN_overlay_28__0219958c
#define EnemyParu_FrunakedSpawnStateCtor        FUN_overlay_28__02199640
#define EnemyParu_FrunakedWalkStateCtor         FUN_overlay_28__02199654
#define EnemyParu_FrunakedIdleStateCtor         FUN_overlay_28__02199668
#define EnemyParu_FrunakedTurnWaitStateCtor     FUN_overlay_28__0219967c
#define EnemyParu_FrunakedChargeStateCtor       FUN_overlay_28__02199690
#define EnemyParu_FrunakedRangedStateCtor       FUN_overlay_28__021996a4
#define EnemyParu_FrunakedFlinchStateCtor       FUN_overlay_28__021996b8
#define EnemyParu_FrunakedDeathStateCtor        FUN_overlay_28__021996cc
#define EnemyParu_FrunakedAiDtor                FUN_overlay_28__021996e0
#define EnemyParu_FrunakedAiDeletingDtor        FUN_overlay_28__02199788
#define EnemyParu_FrunakedAiThink               FUN_overlay_28__02199834
#define EnemyParu_FrunakedAiOnHit               FUN_overlay_28__0219999c
#define EnemyParu_FrunakedAiOnDeath             FUN_overlay_28__021999c4
#define EnemyParu_FrunakedAiGetTargetPos        FUN_overlay_28__021999d8
#define EnemyParu_FrunakedAiGetDefaultState     FUN_overlay_28__021999f0
#define EnemyParu_FrunakedSpawnEnter            FUN_overlay_28__021999f4
#define EnemyParu_FrunakedSpawnUpdate           FUN_overlay_28__02199a18
#define EnemyParu_FrunakedSpawnDeletingDtor     FUN_overlay_28__02199a44
#define EnemyParu_FrunakedWalkEnter             FUN_overlay_28__02199a50
#define EnemyParu_FrunakedWalkUpdate            FUN_overlay_28__02199a9c
#define EnemyParu_FrunakedWalkDeletingDtor      FUN_overlay_28__02199cac
#define EnemyParu_FrunakedRangedEnter           FUN_overlay_28__02199cb8
#define EnemyParu_FrunakedRangedUpdate          FUN_overlay_28__02199cdc
#define EnemyParu_FrunakedRangedDeletingDtor    FUN_overlay_28__02199d28
#define EnemyParu_FrunakedChargeEnter           FUN_overlay_28__02199d34
#define EnemyParu_FrunakedChargeUpdate          FUN_overlay_28__02199d98
#define EnemyParu_FrunakedChargeDeletingDtor    FUN_overlay_28__02199e40
#define EnemyParu_FrunakedFlinchEnter           FUN_overlay_28__02199e4c
#define EnemyParu_FrunakedFlinchUpdate          FUN_overlay_28__02199e60
#define EnemyParu_FrunakedFlinchDeletingDtor    FUN_overlay_28__02199e80
#define EnemyParu_FrunakedDeathEnter            FUN_overlay_28__02199e8c
#define EnemyParu_FrunakedDeathUpdate           FUN_overlay_28__02199eb4
#define EnemyParu_FrunakedDeathDeletingDtor     FUN_overlay_28__02199f10
#define EnemyParu_FrunakedTurnWaitEnter         FUN_overlay_28__02199f1c
#define EnemyParu_FrunakedTurnWaitUpdate        FUN_overlay_28__02199f30
#define EnemyParu_FrunakedTurnWaitDeletingDtor  FUN_overlay_28__02199f70

/* Bolix (shrimp) actor & AI */
#define EnemyParu_BolixChargeEnter              FUN_overlay_28__02199f7c
#define EnemyParu_BolixChargeUpdate             FUN_overlay_28__0219a058
#define EnemyParu_BolixChargeDeletingDtor       FUN_overlay_28__0219a110
#define EnemyParu_BolixCreate                   FUN_overlay_28__0219a11c
#define EnemyParu_BolixCtor                     FUN_overlay_28__0219a138
#define EnemyParu_BolixCreateAi                 FUN_overlay_28__0219a18c
#define EnemyParu_BolixSetMoveFlagBit           FUN_overlay_28__0219a1a0
#define EnemyParu_BolixClearMoveFlagBit         FUN_overlay_28__0219a1b4
#define EnemyParu_BolixMoveByDir                FUN_overlay_28__0219a1c8
#define EnemyParu_BolixSteerByDir               FUN_overlay_28__0219a208
#define EnemyParu_BolixCanSteer                 FUN_overlay_28__0219a22c
#define EnemyParu_BolixCanAdvance               FUN_overlay_28__0219a250
#define EnemyParu_BolixGetLockHeight            FUN_overlay_28__0219a284
#define EnemyParu_BolixDtor                     FUN_overlay_28__0219a290
#define EnemyParu_BolixDeletingDtor             FUN_overlay_28__0219a29c
#define EnemyParu_BolixIdleStateCtor            FUN_overlay_28__0219a2b0
#define EnemyParu_BolixAiCtor                   FUN_overlay_28__0219a2d0
#define EnemyParu_BolixUncurlStateCtor          FUN_overlay_28__0219a358
#define EnemyParu_BolixMeleeStateCtor           FUN_overlay_28__0219a36c
#define EnemyParu_BolixFlinchStateCtor          FUN_overlay_28__0219a380
#define EnemyParu_BolixDeathStateCtor           FUN_overlay_28__0219a394
#define EnemyParu_BolixChargeStateCtor          FUN_overlay_28__0219a3a8
#define EnemyParu_BolixAiDtor                   FUN_overlay_28__0219a3bc
#define EnemyParu_BolixAiDeletingDtor           FUN_overlay_28__0219a440
#define EnemyParu_BolixAiOnHit                  FUN_overlay_28__0219a4c8
#define EnemyParu_BolixAiOnDeath                FUN_overlay_28__0219a4f0
#define EnemyParu_BolixAiThink                  FUN_overlay_28__0219a504
#define EnemyParu_BolixAiFindTarget             FUN_overlay_28__0219a5a0
#define EnemyParu_BolixAiInAttackRange          FUN_overlay_28__0219a5c4
#define EnemyParu_BolixAiShouldCharge           FUN_overlay_28__0219a680
#define EnemyParu_BolixAiGetDefaultState        FUN_overlay_28__0219a6c0
#define EnemyParu_BolixUncurlEnter              FUN_overlay_28__0219a6c4
#define EnemyParu_BolixUncurlUpdate             FUN_overlay_28__0219a6fc
#define EnemyParu_BolixUncurlDeletingDtor       FUN_overlay_28__0219a740
#define EnemyParu_BolixMeleeEnter               FUN_overlay_28__0219a74c
#define EnemyParu_BolixMeleeDeletingDtor        FUN_overlay_28__0219a840
#define EnemyParu_BolixFlinchEnter              FUN_overlay_28__0219a84c
#define EnemyParu_BolixFlinchUpdate             FUN_overlay_28__0219a860
#define EnemyParu_BolixFlinchDeletingDtor       FUN_overlay_28__0219a880
#define EnemyParu_BolixDeathEnter               FUN_overlay_28__0219a88c
#define EnemyParu_BolixDeathUpdate              FUN_overlay_28__0219a8bc
#define EnemyParu_BolixDeathDeletingDtor        FUN_overlay_28__0219a918
#define EnemyParu_BolixIdleEnter                FUN_overlay_28__0219a924
#define EnemyParu_BolixIdleUpdate               FUN_overlay_28__0219a988
#define EnemyParu_BolixIdleDeletingDtor         FUN_overlay_28__0219a9c4

/* Izmaela (quad) actor & AI */
#define EnemyParu_IzmaelaIdleEnter              FUN_overlay_28__0219a9d0
#define EnemyParu_IzmaelaIdleUpdate             FUN_overlay_28__0219a9e4
#define EnemyParu_IzmaelaIdleDeletingDtor       FUN_overlay_28__0219aaa4
#define EnemyParu_IzmaelaCreate                 FUN_overlay_28__0219aab0
#define EnemyParu_IzmaelaCtor                   FUN_overlay_28__0219aacc
#define EnemyParu_IzmaelaDtor                   FUN_overlay_28__0219ab04
#define EnemyParu_IzmaelaDeletingDtor           FUN_overlay_28__0219ab2c
#define EnemyParu_IzmaelaCreateAi               FUN_overlay_28__0219ab58
#define EnemyParu_IzmaelaOnAnimEvent            FUN_overlay_28__0219ab6c
#define EnemyParu_IzmaelaForwardAnimEvent       FUN_overlay_28__0219abac
#define EnemyParu_IzmaelaOnActionEnd            FUN_overlay_28__0219abb8
#define EnemyParu_IzmaelaUpdateOrb              FUN_overlay_28__0219abc4
#define EnemyParu_IzmaelaMoveByDir              FUN_overlay_28__0219ac88
#define EnemyParu_IzmaelaCalcEaseEnvelope       FUN_overlay_28__0219acb8
#define EnemyParu_IzmaelaSteerByDir             FUN_overlay_28__0219ad24
#define EnemyParu_IzmaelaSpawnBurstFx           FUN_overlay_28__0219ad48
#define EnemyParu_IzmaelaFireShot               FUN_overlay_28__0219ae10
#define EnemyParu_IzmaelaLaunchOrb              FUN_overlay_28__0219aeb8
#define EnemyParu_IzmaelaDetonateOrb            FUN_overlay_28__0219af98
#define EnemyParu_IzmaelaReleaseOrbFx           FUN_overlay_28__0219b05c
#define EnemyParu_IzmaelaReleaseBlastFx         FUN_overlay_28__0219b07c
#define EnemyParu_IzmaelaSpawnBlastCol          FUN_overlay_28__0219b09c
#define EnemyParu_IzmaelaReleaseBlastCol        FUN_overlay_28__0219b0f0
#define EnemyParu_IzmaelaGetLockHeight          FUN_overlay_28__0219b110
#define EnemyParu_IzmaelaAiCtor                 FUN_overlay_28__0219b11c
#define EnemyParu_IzmaelaSpawnStateCtor         FUN_overlay_28__0219b1cc
#define EnemyParu_IzmaelaApproachStateCtor      FUN_overlay_28__0219b1e0
#define EnemyParu_IzmaelaFlinchStateCtor        FUN_overlay_28__0219b1f4
#define EnemyParu_IzmaelaDeathStateCtor         FUN_overlay_28__0219b208
#define EnemyParu_IzmaelaBackstepStateCtor      FUN_overlay_28__0219b21c
#define EnemyParu_IzmaelaShotStateCtor          FUN_overlay_28__0219b230
#define EnemyParu_IzmaelaStrafeStateCtor        FUN_overlay_28__0219b244
#define EnemyParu_IzmaelaIdleStateCtor          FUN_overlay_28__0219b258
#define EnemyParu_IzmaelaAiDtor                 FUN_overlay_28__0219b26c
#define EnemyParu_IzmaelaAiDeletingDtor         FUN_overlay_28__0219b314
#define EnemyParu_IzmaelaAiOnHit                FUN_overlay_28__0219b3c0
#define EnemyParu_IzmaelaAiOnDeath              FUN_overlay_28__0219b3e8
#define EnemyParu_IzmaelaAiThink                FUN_overlay_28__0219b3fc
#define EnemyParu_IzmaelaAiFindTarget           FUN_overlay_28__0219b4f0
#define EnemyParu_IzmaelaAiIsInCloseRange       FUN_overlay_28__0219b514
#define EnemyParu_IzmaelaAiCheckShotQuota       FUN_overlay_28__0219b534
#define EnemyParu_IzmaelaAiIsInMidRange         FUN_overlay_28__0219b58c
#define EnemyParu_IzmaelaAiGetDefaultState      FUN_overlay_28__0219b5ac
#define EnemyParu_IzmaelaSpawnEnter             FUN_overlay_28__0219b5b0
#define EnemyParu_IzmaelaSpawnUpdate            FUN_overlay_28__0219b5d4
#define EnemyParu_IzmaelaSpawnDeletingDtor      FUN_overlay_28__0219b600
#define EnemyParu_IzmaelaApproachEnter          FUN_overlay_28__0219b60c
#define EnemyParu_IzmaelaApproachUpdate         FUN_overlay_28__0219b710
#define EnemyParu_IzmaelaApproachDeletingDtor   FUN_overlay_28__0219b790
#define EnemyParu_IzmaelaFlinchEnter            FUN_overlay_28__0219b79c
#define EnemyParu_IzmaelaFlinchUpdate           FUN_overlay_28__0219b7b0
#define EnemyParu_IzmaelaFlinchDeletingDtor     FUN_overlay_28__0219b7d0
#define EnemyParu_IzmaelaDeathEnter             FUN_overlay_28__0219b7dc
#define EnemyParu_IzmaelaDeathUpdate            FUN_overlay_28__0219b800
#define EnemyParu_IzmaelaDeathDeletingDtor      FUN_overlay_28__0219b83c
#define EnemyParu_IzmaelaBackstepEnter          FUN_overlay_28__0219b848
#define EnemyParu_IzmaelaBackstepUpdate         FUN_overlay_28__0219b8d4
#define EnemyParu_IzmaelaBackstepDeletingDtor   FUN_overlay_28__0219b960
#define EnemyParu_IzmaelaShotEnter              FUN_overlay_28__0219b96c
#define EnemyParu_IzmaelaShotUpdate             FUN_overlay_28__0219b9b0
#define EnemyParu_IzmaelaShotDeletingDtor       FUN_overlay_28__0219b9d0
#define EnemyParu_IzmaelaStrafeEnter            FUN_overlay_28__0219b9dc
#define EnemyParu_IzmaelaStrafeUpdate           FUN_overlay_28__0219ba70
#define EnemyParu_IzmaelaStrafeDeletingDtor     FUN_overlay_28__0219bb44

/* Static parameter initializers */
#define EnemyParu_InitPobommaActorParams        FUN_overlay_28__0219bb90
#define EnemyParu_InitPobommaAiRanges           FUN_overlay_28__0219bbf8
#define EnemyParu_InitFrunakedBreathOffsets     FUN_overlay_28__0219bc34
#define EnemyParu_InitFrunakedAiRanges          FUN_overlay_28__0219bc64
#define EnemyParu_InitFrunakedWalkStopDist      FUN_overlay_28__0219bca0
#define EnemyParu_InitBolixChargeSpeeds         FUN_overlay_28__0219bcc0
#define EnemyParu_InitBolixAttackRangeSq        FUN_overlay_28__0219bcec
#define EnemyParu_InitBolixMeleeSpeed           FUN_overlay_28__0219bd00
#define EnemyParu_InitIzmaelaIdleTurnRate       FUN_overlay_28__0219bd14
#define EnemyParu_InitIzmaelaActorParams        FUN_overlay_28__0219bd28
#define EnemyParu_InitIzmaelaAiRanges           FUN_overlay_28__0219bd84
#define EnemyParu_InitIzmaelaApproachParams     FUN_overlay_28__0219bda4
#define EnemyParu_InitIzmaelaBackstepParams     FUN_overlay_28__0219bdd4
#define EnemyParu_InitIzmaelaStrafeParams       FUN_overlay_28__0219be08

/* ---- ARM9 extern data declarations ---- */
extern unsigned char        g_EnemyParu_StaticFxInitThumb[];
extern unsigned char        g_EnemyParu_GetActorPosThumb[];
extern const short          g_EnemyParu_SinCosTable[];
extern unsigned char        g_EnemyParu_StateBaseVtable[];
extern const EnemyParuVec3  g_EnemyParu_ZeroVec3;
extern void                *g_EnemyParu_FieldActorMgr;
extern void                *g_EnemyParu_EnemyResourceCache;
#ifdef OV028_RNG_ARRAY_API
extern unsigned long long   g_EnemyParu_GlobalRng[3];
#else
extern EnemyParuRng         g_EnemyParu_GlobalRng;
#endif

/* ---- ov028 extern data declarations ---- */
extern EnemyParuVec3        g_EnemyParu_PobommaBoneAxis;
extern EnemyParuVec3        g_EnemyParu_FrunakedBoneAxis;
extern EnemyParuVec3        g_EnemyParu_IzmaelaShotBoneAxis;
extern EnemyParuVec3        g_EnemyParu_IzmaelaOrbBoneAxis;

extern int                  g_EnemyParu_PobommaParams[];
extern int                  g_EnemyParu_PobommaBombMinY[];
extern int                  g_EnemyParu_PobommaBombFloorY[];
extern int                  g_EnemyParu_PobommaBombGravity[];
extern int                  g_EnemyParu_PobommaBombLaunchY[];
extern int                  g_EnemyParu_PobommaHopDist;
extern int                  g_EnemyParu_PobommaHopEndFrame[];
extern unsigned char        g_EnemyParu_PobommaActorVtable[];
extern unsigned char        g_EnemyParu_PobommaAiVtable[];
extern unsigned char        g_EnemyParu_PobommaSpawnVtable[];
extern int                  g_EnemyParu_PobommaRanges[];
extern int                  g_EnemyParu_PobommaMeleeRange[];
extern int                  g_EnemyParu_PobommaBombRangeSq[];
extern int                  g_EnemyParu_PobommaBombRange[];
extern unsigned char        g_EnemyParu_PobommaIdleVtable[];
extern unsigned char        g_EnemyParu_PobommaFlinchVtable[];
extern unsigned char        g_EnemyParu_PobommaDeathVtable[];
extern unsigned char        g_EnemyParu_PobommaMeleeVtable[];
extern unsigned char        g_EnemyParu_PobommaBombThrowVtable[];
extern unsigned char        g_EnemyParu_PobommaTurnHopVtable[];
extern unsigned char        g_EnemyParu_PobommaHopFwdVtable[];

extern unsigned char        g_EnemyParu_FrunakedIdleVtable[];
extern EnemyParuVec3        g_EnemyParu_FrunakedBreathScale;
extern EnemyParuVec3        g_EnemyParu_FrunakedBreathScaleVec;
extern EnemyParuVec3        g_EnemyParu_FrunakedBreathOffset;
extern unsigned char        g_EnemyParu_FrunakedActorVtable[];
extern int                  g_EnemyParu_FrunakedRanges[];
extern int                  g_EnemyParu_FrunakedMeleeRangeSq[];
extern int                  g_EnemyParu_FrunakedMeleeRange[];
extern int                  g_EnemyParu_FrunakedApproachRangeSq[];
extern unsigned char        g_EnemyParu_FrunakedAiVtable[];
extern unsigned char        g_EnemyParu_FrunakedSpawnVtable[];
#ifndef OV028_WALK_STOP_FX_CPP
extern int                  g_EnemyParu_FrunakedWalkStopDistSq[];
#endif
extern int                  g_EnemyParu_FrunakedWalkStopDist[];
extern unsigned char        g_EnemyParu_FrunakedWalkVtable[];
extern unsigned char        g_EnemyParu_FrunakedRangedVtable[];
extern unsigned char        g_EnemyParu_FrunakedChargeVtable[];
extern unsigned char        g_EnemyParu_FrunakedFlinchVtable[];
extern unsigned char        g_EnemyParu_FrunakedDeathVtable[];
extern unsigned char        g_EnemyParu_FrunakedTurnWaitVtable[];

extern int                  g_EnemyParu_BolixChargeSpeeds[];
extern int                  g_EnemyParu_BolixArmoredSpeed[];
extern int                  g_EnemyParu_BolixUncurledSpeed[];
extern unsigned char        g_EnemyParu_BolixChargeVtable[];
extern unsigned char        g_EnemyParu_BolixActorVtable[];
extern int                  g_EnemyParu_BolixAttackRangeSq;
extern unsigned char        g_EnemyParu_BolixAiVtable[];
extern unsigned char        g_EnemyParu_BolixUncurlVtable[];
extern int                  g_EnemyParu_BolixMeleeSpeed;
extern unsigned char        g_EnemyParu_BolixMeleeVtable[];
extern unsigned char        g_EnemyParu_BolixFlinchVtable[];
extern unsigned char        g_EnemyParu_BolixDeathVtable[];
extern unsigned char        g_EnemyParu_BolixIdleVtable[];

extern int                  g_EnemyParu_IzmaelaIdleTurnRate;
extern unsigned char        g_EnemyParu_IzmaelaIdleVtable[];
extern int                  g_EnemyParu_IzmaelaOrbParams[];
typedef struct EnemyParuOrbParamTriple {
    int speed;
    int gravity;
    int launch_y;
} EnemyParuOrbParamTriple;
extern EnemyParuOrbParamTriple g_EnemyParu_IzmaelaOrbParamsAlt;
extern int                  g_EnemyParu_IzmaelaOrbGravity[];
extern int                  g_EnemyParu_IzmaelaOrbLaunchY[];
extern int                  g_EnemyParu_IzmaelaOrbMaxFall[];
extern EnemyParuVec3        g_EnemyParu_IzmaelaShotOffset;
extern unsigned char        g_EnemyParu_IzmaelaActorVtable[];
extern int                  g_EnemyParu_IzmaelaRanges[];
extern int                  g_EnemyParu_IzmaelaCloseRangeSq[];
extern unsigned char        g_EnemyParu_IzmaelaAiVtable[];
extern unsigned char        g_EnemyParu_IzmaelaSpawnVtable[];
extern int                  g_EnemyParu_IzmaelaApproachDur[];
extern const int            g_EnemyParu_IzmaelaApproachTurn;
extern const int            g_EnemyParu_IzmaelaApproachSpeed;
extern unsigned char        g_EnemyParu_IzmaelaApproachVtable[];
extern unsigned char        g_EnemyParu_IzmaelaFlinchVtable[];
extern unsigned char        g_EnemyParu_IzmaelaDeathVtable[];
extern int                  g_EnemyParu_IzmaelaBackstepDur[];
extern int                  g_EnemyParu_IzmaelaBackstepTurn[];
extern int                  g_EnemyParu_IzmaelaBackstepSpeed[];
extern unsigned char        g_EnemyParu_IzmaelaBackstepVtable[];
extern unsigned char        g_EnemyParu_IzmaelaShotVtable[];
extern int                  g_EnemyParu_IzmaelaStrafeDur[];
extern int                  g_EnemyParu_IzmaelaStrafeTurn[];
extern int                  g_EnemyParu_IzmaelaStrafeSpeed[];
extern unsigned char        g_EnemyParu_IzmaelaStrafeVtable[];

/* ---- ARM9 extern function prototypes ---- */
extern long long        crt_mul64(long long, long long);
extern void             FbMem_ZeroBytes(void *, int);
extern void             vec3_copy(void *, const void *);
extern void            *FieldActorMgr_FindSlot(void *, int);
extern void            *EnemyActor_Ctor(void *, unsigned int, unsigned int);
extern void             vec3_set(void *, int, int, int);
extern void            *StageActor_BaseDtorV5(void *);
extern void             StageActorTable_BindSlotAnim(void *, int, int, int, int);
extern void             StageActor_SetModelSlot(void *, int, int, int);
extern int              FieldRand_Mod(int);
extern void             G10_Vec3Sub(void *, const void *, const void *);
extern void             G8Vec3_NormalizeInPlace(void *);
extern void             G8EnemyActor_SetPos(void *, const void *);
extern void             G10_Vec3Add(void *, const void *, const void *);
extern void             G10_Vec3AddInPlace(void *, const void *);
extern int              G8EnemyActor_GetSpeed(void *);
extern int              G9AnimSys_GetBaseDelta(void *);
extern void            *G9Actor_GetModelSlot(void *, int);
extern void             StageActor_LockFxBit(void *, int);
extern int              G8EnemyActor_GetForward(void *, void *);
extern void             StageActor_SteerTowardDirV5(void *, const void *);
extern int              StageActor_GetDeltaToTarget(void *, int, void *);
extern int              PartyActor_GetForwardVector(void *, int, void *);
extern int              StageActor_RandRange(void *, int);
extern int              StageAudio_PlaySfxAtPos(void *, int, int, void *, int);
extern int              EnemyAI_FindNearestTarget(void *, const void *);
extern void             G10_Vec3Length(int *, const void *);
extern void             Enemy_SpawnRangedAttack(void *, void *, unsigned short, int, int, int);
extern void             StageActor_SetStateFlagBit3(void *);
extern void             StageActor_ClearStateFlagBit3(void *);
extern int              StageQuest_GetDifficulty(void *);
extern void            *StageStateHost_CtorA(void *);
extern void            *StageStateHost_DtorB(void *);
extern void             StageStateMachine_QueueNext(void *, void *);
extern void             StageStateMachine_QueueDefault(void *);
extern void            *ActorReg_GetPlayer(void *);
extern int              G8Actor_IsReadyForWarp(void *);
extern unsigned short  *EnemyResourceCache_GetSubResource(void *, int, int);
extern void             StageEvent_StartTrack(void *, int, int, int, int);
extern int              StageEvent_IsTrackEmpty(void *, int);
extern int              StageEvent_IsTrackEnding(void *, int);
extern int              StageEvent_IsTrackComplete(void *, int);
extern int              G10_ModelGetJointTransform(void *, int, void *, void *);
extern void             Upper4_StaticFxParam_Init(void *, int);
extern void             ModelPartList_SetPartVisible(void *, int, int);
extern void             G9EnemyPart_SetHitFlag(void *, int, int);
extern void             ColliderList_SetSlotActive(void *, int, int);
extern void            *G10_ProjSpawnObject(void *, int, int);
extern void             EffectSpawnReq_BindKind(void *, int);
extern void             G9Effect_RegisterHazardVol(void *, const void *, const int *, const int *);
extern void            *G9Effect_SpawnProjectileEx(void *, int);
extern void             EffectNode_RefreshTransform(void *);
#ifdef OV028_MTX33_MULTVEC_2ARG
extern void             FbMtx33_MultVec(void *, void *);
#else
extern void             FbMtx33_MultVec(const void *, const void *, void *);
#endif
extern void             NITRO_V4_MtxMultVec43(const void *, const void *, void *);
#ifdef OV028_ARM_MATH_PRAGMA
#pragma thumb off
#endif
extern int              Arm_VecDotV5(const void *, const void *);
extern unsigned short   FX_AcosIdx(int);
#ifdef OV028_ARM_MATH_PRAGMA
#pragma thumb on
#endif
extern void             StageVec3_NormalizeHw(const void *, void *);
extern unsigned short   AT1_FX_Atan2Idx(int, int);
extern int              EffectPool_AllocSlot(void *, int, int, int);
extern void             ColliderPool_ReleaseSlot(void *, int);
extern void             ColliderPool_SetSlotPos(void *, int, const void *);
extern int              ColliderPool_GetSlotState(void *, int);
extern int              FieldPropMgr_SpawnActor(void *, int, int, int);
extern int              HandleTable_FindFreeSlot(void *);
extern void             HandleTable_BindSlot(void *, void *, int, int);
extern void            *HandleTable_ResolveObject(void *, int);
extern void             FieldHandleTable_ReleaseEntry(void *, int);
extern int              HandleTable_IsEmpty(void *);
extern int              ActorSub_GetKind(void *);
extern void             G8Vec3_ScaleFixed(void *, int);
extern int              G10_ActorGetWorldPos(unsigned int, void *);
extern void            *SubHud_GetGlobalContext(void);
extern void             SubHud_CalcSpatialAudio(short *, void *, const void *, int);
extern void             CurveVec3_ScaleFx32(void *, const void *, const void *);
extern void            *psz_new(unsigned int);
extern void             psz_delete(void *);
extern void             Math_RotateVecY(void *, unsigned int);
extern void             Fx32_MulToDst(void *, const void *, const void *);
extern void             Fx32_DivPtr(int *, const int *, const int *);
extern void             ColCircle_Init(void *, const int *, int);
extern void             Col2D_OnNullNotify(void *, int);
extern void             Col2DQueryWork_Reset(void *);
extern void             StageAudio_PlayCue(int, int, int, int, int);

/* ---- ov028 internal function prototypes (OV_SELF guarded for mwccarm C99) ---- */
#ifndef OV_SELF_02198660
extern unsigned short EnemyParu_PobommaAngleDiffToDir(void *, const void *);
#endif
#ifndef OV_SELF_021986C4
extern unsigned int EnemyParu_PobommaTurnTowardTarget(void *, const void *, int, int);
#endif
#ifndef OV_SELF_02198830
extern void *EnemyParu_PobommaAiCtor(void *);
#endif
#ifndef OV_SELF_021988E0
extern void *EnemyParu_PobommaSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_021988F4
extern void *EnemyParu_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02198904
extern void *EnemyParu_PobommaIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02198918
extern void *EnemyParu_PobommaFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219892C
extern void *EnemyParu_PobommaDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02198940
extern void *EnemyParu_PobommaBombThrowStateCtor(void *);
#endif
#ifndef OV_SELF_02198954
extern void *EnemyParu_PobommaMeleeStateCtor(void *);
#endif
#ifndef OV_SELF_02198968
extern void *EnemyParu_PobommaHopFwdStateCtor(void *);
#endif
#ifndef OV_SELF_0219897C
extern void *EnemyParu_PobommaTurnHopStateCtor(void *);
#endif
#ifndef OV_SELF_02198C10
extern int EnemyParu_PobommaAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_021990D0
extern void *EnemyParu_FrunakedCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02199420
extern unsigned int EnemyParu_FrunakedTurnTowardTarget(void *, const void *, int);
#endif
#ifndef OV_SELF_0219958C
extern void *EnemyParu_FrunakedAiCtor(void *);
#endif
#ifndef OV_SELF_02199640
extern void *EnemyParu_FrunakedSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02199654
extern void *EnemyParu_FrunakedWalkStateCtor(void *);
#endif
#ifndef OV_SELF_02199668
extern void *EnemyParu_FrunakedIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219967C
extern void *EnemyParu_FrunakedTurnWaitStateCtor(void *);
#endif
#ifndef OV_SELF_02199690
extern void *EnemyParu_FrunakedChargeStateCtor(void *);
#endif
#ifndef OV_SELF_021996A4
extern void *EnemyParu_FrunakedRangedStateCtor(void *);
#endif
#ifndef OV_SELF_021996B8
extern void *EnemyParu_FrunakedFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_021996CC
extern void *EnemyParu_FrunakedDeathStateCtor(void *);
#endif
#ifndef OV_SELF_021999D8
extern int EnemyParu_FrunakedAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_0219A138
extern void *EnemyParu_BolixCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219A1C8
extern void EnemyParu_BolixMoveByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219A208
extern void EnemyParu_BolixSteerByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219A22C
extern int EnemyParu_BolixCanSteer(void *);
#endif
#ifndef OV_SELF_0219A250
extern int EnemyParu_BolixCanAdvance(void *);
#endif
#ifndef OV_SELF_0219A2B0
extern void *EnemyParu_BolixIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219A2D0
extern void *EnemyParu_BolixAiCtor(void *);
#endif
#ifndef OV_SELF_0219A358
extern void *EnemyParu_BolixUncurlStateCtor(void *);
#endif
#ifndef OV_SELF_0219A36C
extern void *EnemyParu_BolixMeleeStateCtor(void *);
#endif
#ifndef OV_SELF_0219A380
extern void *EnemyParu_BolixFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219A394
extern void *EnemyParu_BolixDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3A8
extern void *EnemyParu_BolixChargeStateCtor(void *);
#endif
#ifndef OV_SELF_0219A5A0
extern void EnemyParu_BolixAiFindTarget(void *);
#endif
#ifndef OV_SELF_0219A5C4
extern int EnemyParu_BolixAiInAttackRange(void *, void *);
#endif
#ifndef OV_SELF_0219A680
extern int EnemyParu_BolixAiShouldCharge(void *, void *);
#endif
#ifndef OV_SELF_0219AACC
extern void *EnemyParu_IzmaelaCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219AC88
extern void EnemyParu_IzmaelaMoveByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219ACB8
extern void EnemyParu_IzmaelaCalcEaseEnvelope(void *, void *, const void *, const void *);
#endif
#ifndef OV_SELF_0219AD24
extern void EnemyParu_IzmaelaSteerByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219AD48
extern void EnemyParu_IzmaelaSpawnBurstFx(void *);
#endif
#ifndef OV_SELF_0219AE10
extern void EnemyParu_IzmaelaFireShot(void *);
#endif
#ifndef OV_SELF_0219AEB8
extern void EnemyParu_IzmaelaLaunchOrb(void *);
#endif
#ifndef OV_SELF_0219AF98
extern void EnemyParu_IzmaelaDetonateOrb(void *);
#endif
#ifndef OV_SELF_0219B05C
extern void EnemyParu_IzmaelaReleaseOrbFx(void *);
#endif
#ifndef OV_SELF_0219B07C
extern void EnemyParu_IzmaelaReleaseBlastFx(void *);
#endif
#ifndef OV_SELF_0219B09C
extern void EnemyParu_IzmaelaSpawnBlastCol(void *);
#endif
#ifndef OV_SELF_0219B0F0
extern void EnemyParu_IzmaelaReleaseBlastCol(void *);
#endif
#ifndef OV_SELF_0219B11C
extern void *EnemyParu_IzmaelaAiCtor(void *);
#endif
#ifndef OV_SELF_0219B1CC
extern void *EnemyParu_IzmaelaSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219B1E0
extern void *EnemyParu_IzmaelaApproachStateCtor(void *);
#endif
#ifndef OV_SELF_0219B1F4
extern void *EnemyParu_IzmaelaFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219B208
extern void *EnemyParu_IzmaelaDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219B21C
extern void *EnemyParu_IzmaelaBackstepStateCtor(void *);
#endif
#ifndef OV_SELF_0219B230
extern void *EnemyParu_IzmaelaShotStateCtor(void *);
#endif
#ifndef OV_SELF_0219B244
extern void *EnemyParu_IzmaelaStrafeStateCtor(void *);
#endif
#ifndef OV_SELF_0219B258
extern void *EnemyParu_IzmaelaIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219B4F0
extern void EnemyParu_IzmaelaAiFindTarget(void *);
#endif
#ifndef OV_SELF_0219B514
extern int EnemyParu_IzmaelaAiIsInCloseRange(void *, const int *);
#endif
#ifndef OV_SELF_0219B534
extern int EnemyParu_IzmaelaAiCheckShotQuota(void *);
#endif
#ifndef OV_SELF_0219B58C
extern int EnemyParu_IzmaelaAiIsInMidRange(void *, const int *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
struct EnemyParuVec3Cpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyParuVec3Cpp() {}
    inline EnemyParuVec3Cpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

struct EnemyParuFxCpp {
    int val;
    inline EnemyParuFxCpp() {}
    inline EnemyParuFxCpp(int x) : val(x) {}
    inline int operator<(const EnemyParuFxCpp &other) const { return OV_BOOL_TEST(val < other.val); }
};

struct EnemyParuPobommaHopActorCpp {
    unsigned char   pad_00[0x38];
    EnemyParuVec3Cpp pos;
    unsigned char   pad_44[0x90];
    int             hop_dx;
    int             hop_dy;
    int             hop_dz;
    inline const EnemyParuVec3Cpp &get_pos() const { return pos; }
};

struct EnemyParuActorPosCpp {
    unsigned char   pad_00[0x38];
    EnemyParuVec3Cpp pos;
};

struct EnemyParuFrunakedWalkStateCpp {
    void                *vtable;
    EnemyParuActorPosCpp *actor;
    void                *ai_ctrl;
    int                  elapsed;
    int                  duration;
};

static inline int ov028_fx_mul(int lhs, int rhs)
{
    return (int)(((long long)lhs * rhs + 0x800) >> 12);
}

class EnemyParuPacketScope {};
typedef void (EnemyParuPacketScope::*EnemyParuPacketAction)(const signed char *);

extern "C" {
extern EnemyParuPacketAction g_EnemyParu_PobommaPacketTable[];
extern EnemyParuPacketAction g_EnemyParu_FrunakedPacketTable[];
#ifdef OV028_WALK_STOP_FX_CPP
extern EnemyParuFxCpp g_EnemyParu_FrunakedWalkStopDistSq;
#endif
#ifdef OV028_VEC_COPY_NORM_CPP
extern EnemyParuVec3Cpp Vec3Fx_CopyNormalize(const EnemyParuVec3Cpp &);
#endif
}
#endif

#endif /* PSZ_OV028_H */
