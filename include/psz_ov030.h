/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov030 (EnemyShrine — Dark Shrine enemy actors, AI state machines,
 * and attacks: Eulid [leg/lower], Eulad [circle], and Phobos/Zaphobos [swordman]).
 */
#ifndef PSZ_OV030_H
#define PSZ_OV030_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum EnemyShrineBoolEnum {
    ENEMY_SHRINE_FALSE = 0,
    ENEMY_SHRINE_TRUE  = 1
} EnemyShrineBoolEnum;

#define OV030_ENUM_BOOL(cond)           ((cond) ? ENEMY_SHRINE_TRUE : ENEMY_SHRINE_FALSE)
#define OV030_BOOL_NEZ(expr)            ((expr) != 0)
#define OV030_CPP_BOOL_NZ(cond)         (OV_BOOL_TEST(cond) != 0)
#define OV030_CPP_BOOL_ZERO(cond)       (OV_BOOL_TEST(cond) == 0)
#define OV030_FX_MUL(a, b)              ((int)(((long long)(a) * (b) + 0x800LL) >> 12))
#define OV030_FX_ROUND_LL(prod)         ((int)(((prod) + 0x800LL) >> 12))
#define OV030_FX_MUL_I(a, b)            ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV030_FX_MUL_U16(a, b)          ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV030_FX_MUL_U16_LL(a, b)       ((unsigned short)(((long long)(a) * (b) + 0x800LL) >> 12))
#define OV030_FX_SQ(v)                  ((int)(((long long)(v) * (v) + 0x800LL) >> 12))
#define OV030_FX_SQ_I(v)                ((int)(((long long)(v) * (v) + 0x800) >> 12))
#define OV030_FX_SQ_U32(v)              ((unsigned int)(((long long)(v) * (v) + 2048) >> 12))
#define OV030_SINCOS_IDX(yaw)           (((int)(yaw) >> 4) * 2)
#define OV030_PTR_U32(sym)              ((unsigned int)(sym))
#define OV030_PTR_VPTR(sym)             ((void *)((unsigned int)(sym)))
#define OV030_VCALL4_RELEASE(obj)       (((EnemyShrineReleaseFn)(*(unsigned int **)(obj))[4])(obj))
#define OV030_ADDR_PASSTHRU(T, expr)    ((T)(unsigned int)((unsigned long long)(unsigned int)(expr) & 0xFFFFFFFFFFFFFFFFULL))

/* 64-bit LCG random step used by Eulid and Eulad state timers */
#define OV030_RNG_STEP(out_next) \
    ((out_next) = g_EnemyShrine_RngState[1] * g_EnemyShrine_RngState[0] + g_EnemyShrine_RngState[2], \
     g_EnemyShrine_RngState[0] = (out_next))
#define OV030_RNG_MOD(val, range)       ((unsigned int)((((val) >> 32) * (unsigned long long)(range)) >> 32))
#define OV030_RNG_MOD_U32(val, range)   ((unsigned int)(((unsigned long long)(range) * (unsigned int)((val) >> 32)) >> 32))

typedef void (*EnemyShrineReleaseFn)(void *);
typedef void (*EnemyShrineFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyShrineGetPosFn)(int, void *);
typedef void (*EnemyShrineSetPartFn)(void *, int, int);
typedef void (*EnemyShrineApplySyncFn)(void *, int);

#define OV030_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyShrineFxInitFn)((unsigned int)(g_EnemyShrine_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV030_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyShrineGetPosFn)((unsigned int)(g_EnemyShrine_GetActorPosThumb) + 0u))((handle), (out)))
#define OV030_CALL_SET_PART_VISIBLE(actor, slot, enabled) \
    (((EnemyShrineSetPartFn)((unsigned int)(g_EnemyShrine_SetPartVisibleThumb) + 0u))((actor), (slot), (enabled)))
#define OV030_CALL_APPLY_SYNC_TARGET(ai, target_id) \
    (((EnemyShrineApplySyncFn)((unsigned int)(g_EnemyShrine_PhobosApplySyncTargetThumb) + 0u))((ai), (target_id)))

/* ---- EnemyShrine constants ---- */
#define ENEMY_SHRINE_FX_ONE                 0x1000
#define ENEMY_SHRINE_FX_HALF                0x800
#define ENEMY_SHRINE_ANGLE_QUARTER          0x4000u
#define ENEMY_SHRINE_ANGLE_HALF             0x8000u
#define ENEMY_SHRINE_ANGLE_FULL             0x10000u
#define ENEMY_SHRINE_HANDLE_NONE            (-1)
#define ENEMY_SHRINE_HANDLE_NONE_U          (~0u)
#define ENEMY_SHRINE_FLAG_DEAD_DONE         0x10000u
#define ENEMY_SHRINE_STATUS_CONFUSED        3

#define ENEMY_SHRINE_SPECIES_EULAD          42
#define ENEMY_SHRINE_SPECIES_EULAD_BLACK    43
#define ENEMY_SHRINE_SPECIES_EULID_LEG      44
#define ENEMY_SHRINE_SPECIES_EULID_LEG_B    45
#define ENEMY_SHRINE_SPECIES_EULID_LOW      46
#define ENEMY_SHRINE_SPECIES_EULID_LOW_B    47
#define ENEMY_SHRINE_SPECIES_PHOBOS         48
#define ENEMY_SHRINE_SPECIES_ZAPHOBOS       49
#define ENEMY_SHRINE_SPECIES_PHOBOS_DYNA    50
#define ENEMY_SHRINE_SPECIES_ZAPHOBOS_DYNA  51

#define ENEMY_SHRINE_EULID_ACTOR_SIZE       0xd4u
#define ENEMY_SHRINE_EULID_AI_SIZE          0x50u
#define ENEMY_SHRINE_EULAD_ACTOR_SIZE       0xd4u
#define ENEMY_SHRINE_EULAD_AI_SIZE          0x50u
#define ENEMY_SHRINE_PHOBOS_ACTOR_SIZE      216u
#define ENEMY_SHRINE_PHOBOS_AI_SIZE         0x84u
#define ENEMY_SHRINE_PHOBOS_BLADE_SIZE      60u

#define ENEMY_SHRINE_EULAD_LOCK_HEIGHT      0x1333

/* ---- Core math & actor structures ---- */
typedef struct EnemyShrineVec3 {
    int x;
    int y;
    int z;
} EnemyShrineVec3;

typedef struct EnemyShrineU32Vec3 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
} EnemyShrineU32Vec3;

typedef struct EnemyShrineMtx33 {
    int m[9];
} EnemyShrineMtx33;

typedef struct EnemyShrineMtx43 {
    int m[12];
} EnemyShrineMtx43;

typedef struct EnemyShrinePlayerActor {
    unsigned char   pad_00[0x9c];
    EnemyShrineVec3 pos;
} EnemyShrinePlayerActor;

typedef struct EnemyShrineEffectObj {
    unsigned char    pad_00[0x5c];
    EnemyShrineVec3  pos;
    int              pad_68[2];
    EnemyShrineMtx33 rot_mtx;
} EnemyShrineEffectObj;

typedef struct EnemyShrineProjDesc {
    unsigned short  slot_ids[7];
    int             param_a;
    int             param_b;
    int             speed_scale;
    unsigned int    flags;
    EnemyShrineVec3 pos;
    EnemyShrineVec3 scale;
    short           rot[4];
    int             extra_a;
    int             extra_b;
    int             extra_c;
    int             extra_d;
    int             extra_flags;
    int             proj_kind;
    int             owner_id;
    int             user_a;
    int             user_b;
} EnemyShrineProjDesc;

typedef struct EnemyShrineProjEffect {
    unsigned char pad_00[0x44];
    int           start_time;
    int           end_time;
} EnemyShrineProjEffect;

typedef struct EnemyShrineConeQuery {
    int             target_id;
    unsigned int    min_dist_sq;
    unsigned int    max_dist_sq;
    EnemyShrineVec3 origin;
    unsigned short  yaw;
    unsigned short  half_angle;
    unsigned int    flags;
} EnemyShrineConeQuery;

typedef struct EnemyShrineNetTargetMsg {
    OvVu8         length;
    OvVu8         zero;
    OvVu8         type;
    OvVu8         reserved;
    int           sender;
    OvVu8         opcode;
    unsigned char padding[3];
    OvVs32        value;
} EnemyShrineNetTargetMsg;

/* ---- Thrown boomerang blade state owned by Phobos/Zaphobos (+0xd4, 60 bytes) ---- */
typedef struct EnemyShrinePhobosBlade {
    EnemyShrineVec3 pos;
    int             speed;
    int             anim_elapsed;
    unsigned short  yaw;
    unsigned short  spin;
    int             bank;
    int             target_id;
    int             col_handle;
    int             timer;
    int             returning;
    unsigned short  turn_rate;
    unsigned short  pad_2e;
    int             effect_id;
    unsigned int    flags;
    int             paused;
} EnemyShrinePhobosBlade;

typedef struct EnemyShrinePhobosBladeInit {
    EnemyShrineU32Vec3 pos;
    unsigned int       speed;
    unsigned int       anim_elapsed;
    unsigned short     yaw;
    unsigned short     spin;
    unsigned int       bank;
    int                target_id;
    float              col_handle_f;
    unsigned int       timer;
    unsigned int       returning;
    unsigned short     turn_rate;
    unsigned short     pad_2e;
    float              effect_id_f;
    unsigned int       flags;
    int                paused;
} EnemyShrinePhobosBladeInit;

/* ---- Base and derived Dark Shrine enemy actors ---- */
typedef struct EnemyShrineActor {
    void            *vtable;
    unsigned int     pad_04[2];
    int              actor_id;
    void            *ai_ctrl;
    unsigned int     pad_14;
    short            max_hp;
    short            pad_1a;
    unsigned int     pad_1c[6];
    int              cur_hp;
    EnemyShrineVec3  pos;
    unsigned short   yaw;
    unsigned short   pad_46;
    unsigned int     pad_48[7];
    int              status_sub[12];
    unsigned int     flags;
    unsigned int     pad_98[15];
} EnemyShrineActor;

typedef struct EnemyShrinePhobosActor {
    void                   *vtable;
    unsigned int            pad_04[2];
    int                     actor_id;
    void                   *ai_ctrl;
    unsigned int            pad_14;
    short                   max_hp;
    short                   pad_1a;
    unsigned int            pad_1c[6];
    int                     cur_hp;
    EnemyShrineVec3         pos;
    unsigned short          yaw;
    unsigned short          pad_46;
    unsigned int            pad_48[7];
    int                     status_sub[12];
    unsigned int            flags;
    unsigned int            pad_98[15];
    EnemyShrinePhobosBlade *blade;
} EnemyShrinePhobosActor;

/* ---- AI state machine state objects ---- */
typedef struct EnemyShrineStateBase {
    void             *vtable;
    EnemyShrineActor *actor;
    void             *ai_ctrl;
} EnemyShrineStateBase;

typedef struct EnemyShrineDeathState {
    void             *vtable;
    EnemyShrineActor *actor;
    void             *ai_ctrl;
    int               phase;
} EnemyShrineDeathState;

typedef struct EnemyShrineTimedState {
    void             *vtable;
    EnemyShrineActor *actor;
    void             *ai_ctrl;
    int               timer;
} EnemyShrineTimedState;

typedef struct EnemyShrineEulidMoveState {
    void             *vtable;
    EnemyShrineActor *actor;
    void             *ai_ctrl;
    int               timer;
    int               enraged_mode;
} EnemyShrineEulidMoveState;

typedef struct EnemyShrineEuladStrafeState {
    void             *vtable;
    EnemyShrineActor *actor;
    void             *ai_ctrl;
    EnemyShrineVec3   move_dir;
    int               cycles_left;
    int               elapsed;
} EnemyShrineEuladStrafeState;

typedef struct EnemyShrinePhobosPhaseState {
    void                   *vtable;
    EnemyShrinePhobosActor *actor;
    void                   *ai_ctrl;
    int                     phase;
    int                     timer;
} EnemyShrinePhobosPhaseState;

typedef struct EnemyShrinePhobosThrowState {
    void                   *vtable;
    EnemyShrinePhobosActor *actor;
    void                   *ai_ctrl;
    int                     step;
} EnemyShrinePhobosThrowState;

typedef struct EnemyShrinePhobosDashState {
    void                   *vtable;
    EnemyShrinePhobosActor *actor;
    void                   *ai_ctrl;
    int                     step;
    int                     dash_mode;
    int                     duration;
    int                     elapsed;
    unsigned short          dash_yaw;
    unsigned short          turn_speed;
} EnemyShrinePhobosDashState;

/* ---- AI controllers ---- */
typedef struct EnemyShrineSimpleAi {
    void             *vtable;
    EnemyShrineActor *actor;
    void             *cur_state;
    void             *next_state;
    void             *default_state;
    int               base_pad[6];
    unsigned int      state_flags;
    void             *spawn_state;
    void             *flinch_state;
    void             *death_state;
    void             *idle_state;
    void             *move_state;
    void             *attack_state;
    int               next_action;
    int               target_id;
} EnemyShrineSimpleAi;

typedef struct EnemyShrinePhobosAi {
    void                   *vtable;
    EnemyShrinePhobosActor *actor;
    void                   *cur_state;
    void                   *next_state;
    void                   *default_state;
    int                     base_pad[6];
    unsigned int            state_flags;
    void                   *spawn_state;
    void                   *death_state;
    void                   *slash_state;
    void                   *bash_state;
    void                   *throw_state;
    void                   *dash_state;
    void                   *approach_state;
    int                     retarget_timer;
    int                     target_id;
    int                     prev_status_kind;
    int                     sync_pending;
    int                     in_melee_cone;
    int                     melee_hold_timer;
    int                     slash_cooldown;
    int                     bash_cooldown;
    int                     throw_cooldown;
    int                     close_dmg_accum;
    int                     far_dmg_accum;
    int                     pending_dash_mode;
    int                     pending_dash_dur;
    unsigned short          pending_dash_turn;
    unsigned short          pad_82;
} EnemyShrinePhobosAi;

/* ---- ARM9 external symbol bridges (established names from arm9_bridges.json) ---- */
#define G9Math_Abs                          FUN_02000ec4
#define FieldActorMgr_FindSlot              FUN_020352a4
#define EnemyActor_Ctor                     FUN_020352dc
#define vec3_set                            FUN_02035408
#define StageActor_BaseDtorV5               FUN_02035518
#define FieldRand_Mod                       FUN_02035b60
#define G10_Vec3Sub                         FUN_02036348
#define G8Vec3_NormalizeInPlace             FUN_02036368
#define G8EnemyActor_SetPos                 FUN_02036384
#define G8EnemyActor_GetSpeed               FUN_02036c34
#define G9AnimSys_GetBaseDelta              FUN_02036c64
#define G9Actor_GetModelSlot                FUN_02036c88
#define StageActor_LockFxBit                FUN_02036f08
#define StageAudio_PlaySfxAtPos             FUN_02037254
#define EnemyAI_FindNearestTarget           FUN_02037294
#define G10_Vec3Length                      FUN_02037390
#define StageStateHost_CtorA                FUN_02037760
#define StageStateHost_DtorB                FUN_02037848
#define StageStateMachine_QueueNext         FUN_02037910
#define StageStateMachine_QueueDefault      FUN_02037924
#define ActorReg_GetPlayer                  FUN_02039200
#define StageEvent_StartTrack               FUN_02040c0c
#define StageEvent_TestTrackBit             FUN_02040ce8
#define StageEvent_IsTrackEmpty             FUN_02040d2c
#define G10_ModelGetJointTransform          FUN_0204260c
#define Upper4_StaticFxParam_Init           FUN_02042960
#define ModelPartList_SetPartVisible        FUN_02043ea4
#define ModelPartList_SetPartOffset         FUN_02043f30
#define ModelPartList_SetPartRotMtx         FUN_02043f48
#define G9EnemyPart_SetHitFlag              FUN_02044570
#define ColliderList_SetSlotActive          FUN_020445a8
#define G9EnemyPart_SetGuardFlag            FUN_02044630
#define G10_ProjSpawnObject                 FUN_02046d94
#define NITRO_V4_MtxIdentity33              FUN_0205aa80
#define G10_MtxRotY33                       FUN_0205abac
#define G9Mtx_RotZ33                        FUN_0205abc8
#define FbMtx33_Concat                      FUN_0205aed0
#define StageVec3_NormalizeHw               FUN_0205c8cc
#define AT1_FX_Atan2Idx                     FUN_0205c9e4
#define FX_AcosIdx                          FUN_0205cc08
#define EffectPool_AllocSlot                FUN_02072650
#define ColliderPool_ReleaseSlot            FUN_02072724
#define ColliderPool_SetSlotPos             FUN_02072750
#define FieldPropMgr_SpawnActor             FUN_02074e9c
#define HandleTable_ResolveObject           FUN_02075040
#define FieldHandleTable_ReleaseEntry       FUN_02075068
#define HandleTable_IsEmpty                 FUN_02075090
#define ActorSub_GetKind                    FUN_0207f770
#define GameConfig_IsLocalPlayerContext     FUN_02084d00
#define TargetQuery_TestRangeCone           FUN_020865fc
#define G10_ActorGetWorldPos                FUN_020866b4
#define ActorQuery_IsValidTargetId          FUN_02086a44
#define EnemyAI_SelectBestTarget            FUN_02086a90
#define FieldActor_FindNearestOther         FUN_02086bd8
#define CurveSpline_ScaleVec3InPlace        FUN_02092654
#define Vec3Fx_CopyNormalize                FUN_020b78d0
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define Fx32_MulToDst                       FUN_020bc5cc
#define Fx32_DivPtr                         FUN_020bc610
#define NetSession_SendPacket               FUN_020bce3c

/* ---- ARM9 external data bridges ---- */
#define g_EnemyShrine_StaticFxInitThumb     DAT_02042961
#define g_EnemyShrine_SetPartVisibleThumb   DAT_02043ea5
#define g_EnemyShrine_GetActorPosThumb      DAT_020866b5
#define g_EnemyShrine_InvalidEffectFloat    DAT_020ed09c
#define g_EnemyShrine_InvalidColliderFloat  DAT_020ed0a0
#define g_EnemyShrine_SinCosTable           DAT_020ed83c
#define g_EnemyShrine_StateBaseVtable       DAT_020f6fb0
#define g_EnemyShrine_ZeroVec               DAT_020fc958
#define g_EnemyShrine_ZeroFx                DAT_020fc988
#define g_EnemyShrine_ZeroFxVolatile        D_020fc988
#define g_EnemyShrine_FieldActorMgr         DAT_02108cf4
#define g_EnemyShrine_DifficultyState       DAT_0211a3c4
#define g_EnemyShrine_GameConfigCtx         DAT_0211a51c
#define g_EnemyShrine_RngState              DAT_0211c844

/* ---- Overlay ov030 data bridges ---- */
#define g_EnemyShrine_PhobosApplySyncTargetThumb DAT_overlay_30__02199e89
#define g_EnemyShrine_EulidSpawnStateVtable      DAT_overlay_30__0219ad28
#define g_EnemyShrine_EulidAttackStateVtable     DAT_overlay_30__0219ad44
#define g_EnemyShrine_EulidFlinchStateVtable     DAT_overlay_30__0219ad60
#define g_EnemyShrine_EulidDeathStateVtable      DAT_overlay_30__0219ad7c
#define g_EnemyShrine_EulidIdleStateVtable       DAT_overlay_30__0219ad98
#define g_EnemyShrine_EulidMoveParams            DAT_overlay_30__0219adac
#define g_EnemyShrine_EulidEnragedRange          D_overlay_30__0219adac
#define g_EnemyShrine_EulidEnragedSpeed          DAT_overlay_30__0219adb0
#define g_EnemyShrine_EulidNormalRange           DAT_overlay_30__0219adb4
#define g_EnemyShrine_EulidNormalSpeed           DAT_overlay_30__0219adb8
#define g_EnemyShrine_EulidMoveStateVtable       DAT_overlay_30__0219adc4
#define g_EnemyShrine_EulidActorVtable           DAT_overlay_30__0219ade0
#define g_EnemyShrine_EulidAiVtable              DAT_overlay_30__0219ae3c

#define g_EnemyShrine_EuladAttackStateVtable     DAT_overlay_30__0219ae60
#define g_EnemyShrine_EuladFlinchStateVtable     DAT_overlay_30__0219ae7c
#define g_EnemyShrine_EuladDeathStateVtable      DAT_overlay_30__0219ae98
#define g_EnemyShrine_EuladIdleStateVtable       DAT_overlay_30__0219aeb4
#define g_EnemyShrine_EuladStrafePeriod          DAT_overlay_30__0219aec8
#define g_EnemyShrine_EuladStrafeSpeed           DAT_overlay_30__0219aecc
#define g_EnemyShrine_EuladStrafeDistThresh      DAT_overlay_30__0219aed0
#define g_EnemyShrine_EuladStrafeStateVtable     DAT_overlay_30__0219aedc
#define g_EnemyShrine_EuladActorVtable           DAT_overlay_30__0219aef8
#define g_EnemyShrine_EuladAiVtable              DAT_overlay_30__0219af54
#define g_EnemyShrine_EuladSpawnStateVtable      DAT_overlay_30__0219af78

#define g_EnemyShrine_PhobosActorVtable          DAT_overlay_30__0219af94
#define g_EnemyShrine_PhobosNetActionTable       DAT_overlay_30__0219afe8
#define g_EnemyShrine_PhobosAiParams             DAT_overlay_30__0219aff0
#define g_EnemyShrine_PhobosRetargetCooldown     DAT_overlay_30__0219aff4
#define g_EnemyShrine_PhobosFarDmgDistSq         DAT_overlay_30__0219aff8
#define g_EnemyShrine_PhobosFarDmgDist           DAT_overlay_30__0219affc
#define g_EnemyShrine_PhobosCloseDmgDistSq       DAT_overlay_30__0219b000
#define g_EnemyShrine_PhobosCloseDmgDist         DAT_overlay_30__0219b004
#define g_EnemyShrine_PhobosRetreatDashDur       DAT_overlay_30__0219b008
#define g_EnemyShrine_PhobosAdvanceDashDur       DAT_overlay_30__0219b00c
#define g_EnemyShrine_PhobosThrowCooldown        DAT_overlay_30__0219b010
#define g_EnemyShrine_PhobosBashCooldown         DAT_overlay_30__0219b014
#define g_EnemyShrine_PhobosSlashCooldown        DAT_overlay_30__0219b018
#define g_EnemyShrine_PhobosAiVtable             DAT_overlay_30__0219b024
#define g_EnemyShrine_PhobosBladeParams          DAT_overlay_30__0219b040
#define g_EnemyShrine_PhobosBladeCatchDistSq     UNK_overlay_30__0219b040
#define g_EnemyShrine_PhobosBladeCatchDist       DAT_overlay_30__0219b044
#define g_EnemyShrine_PhobosBladeFlightDur       DAT_overlay_30__0219b048
#define g_EnemyShrine_PhobosBladeSpawnY          DAT_overlay_30__0219b04c
#define g_EnemyShrine_PhobosBladeSpeed           DAT_overlay_30__0219b050
#define g_EnemyShrine_PhobosSpawnWaitDur         DAT_overlay_30__0219b054
#define g_EnemyShrine_PhobosSpawnStateVtable     DAT_overlay_30__0219b060
#define g_EnemyShrine_PhobosDeathStateVtable     DAT_overlay_30__0219b07c
#define g_EnemyShrine_PhobosBashWaitDur          DAT_overlay_30__0219b090
#define g_EnemyShrine_PhobosBashStateVtable      DAT_overlay_30__0219b09c
#define g_EnemyShrine_PhobosSlashStateVtable     DAT_overlay_30__0219b0b8
#define g_EnemyShrine_PhobosThrowStateVtable     DAT_overlay_30__0219b0d4
#define g_EnemyShrine_PhobosDashMinDist          DAT_overlay_30__0219b0e8
#define g_EnemyShrine_PhobosDashMaxDistSq        DAT_overlay_30__0219b0ec
#define g_EnemyShrine_PhobosDashMaxDist          DAT_overlay_30__0219b0f0
#define g_EnemyShrine_PhobosDashSpeed            DAT_overlay_30__0219b0f4
#define g_EnemyShrine_PhobosDashStateVtable      DAT_overlay_30__0219b100
#define g_EnemyShrine_PhobosApproachStopDistSq   DAT_overlay_30__0219b114
#define g_EnemyShrine_PhobosApproachStopDist     DAT_overlay_30__0219b118
#define g_EnemyShrine_PhobosApproachSpeed        DAT_overlay_30__0219b11c
#define g_EnemyShrine_PhobosApproachStateVtable  DAT_overlay_30__0219b128
#define g_EnemyShrine_PhobosBladeInitGuards      DAT_overlay_30__0219b140

/* ---- Overlay ov030 function bridges: Eulid [leg/lower, 44..47] ---- */
#define EnemyShrine_EulidSpawnUpdate             FUN_overlay_30__02197fa4
#define EnemyShrine_EulidSpawnDelDtor            FUN_overlay_30__02197fd0
#define EnemyShrine_EulidAttackEnter             FUN_overlay_30__02197fdc
#define EnemyShrine_EulidAttackUpdate            FUN_overlay_30__02198080
#define EnemyShrine_EulidAttackDelDtor           FUN_overlay_30__021980a4
#define EnemyShrine_EulidFlinchEnter             FUN_overlay_30__021980b0
#define EnemyShrine_EulidFlinchUpdate            FUN_overlay_30__021980c4
#define EnemyShrine_EulidFlinchDelDtor           FUN_overlay_30__021980e4
#define EnemyShrine_EulidDeathEnter              FUN_overlay_30__021980f0
#define EnemyShrine_EulidDeathUpdate             FUN_overlay_30__02198118
#define EnemyShrine_EulidDeathDelDtor            FUN_overlay_30__02198174
#define EnemyShrine_EulidIdleEnter               FUN_overlay_30__02198180
#define EnemyShrine_EulidIdleDelDtor             FUN_overlay_30__02198210
#define EnemyShrine_EulidMoveEnter               FUN_overlay_30__0219821c
#define EnemyShrine_EulidMoveUpdate              FUN_overlay_30__02198284
#define EnemyShrine_EulidMoveDelDtor             FUN_overlay_30__02198498
#define EnemyShrine_EulidActorCtor               FUN_overlay_30__021984a4
#define EnemyShrine_EulidActorDtor               FUN_overlay_30__021984b8
#define EnemyShrine_EulidActorDelDtor            FUN_overlay_30__021984c4
#define EnemyShrine_EulidCreate                  FUN_overlay_30__021984d8
#define EnemyShrine_EulidCreateAi                FUN_overlay_30__021984f4
#define EnemyShrine_EulidGetLockHeight           FUN_overlay_30__02198508
#define EnemyShrine_EulidOnAnimEvent             FUN_overlay_30__02198530
#define EnemyShrine_EulidHookA                   FUN_overlay_30__02198534
#define EnemyShrine_EulidHookB                   FUN_overlay_30__02198538
#define EnemyShrine_EulidHookC                   FUN_overlay_30__0219853c
#define EnemyShrine_EulidPostUpdate              FUN_overlay_30__02198540
#define EnemyShrine_EulidIsEnraged               FUN_overlay_30__02198544
#define EnemyShrine_EulidCalcYawDiff             FUN_overlay_30__02198568
#define EnemyShrine_EulidTurnToward              FUN_overlay_30__021985b8
#define EnemyShrine_EulidAiCtor                  FUN_overlay_30__0219868c
#define EnemyShrine_EulidSpawnStateCtor          FUN_overlay_30__02198714
#define EnemyShrine_StateBaseCtor                FUN_overlay_30__02198728
#define EnemyShrine_EulidFlinchStateCtor         FUN_overlay_30__02198738
#define EnemyShrine_EulidDeathStateCtor          FUN_overlay_30__0219874c
#define EnemyShrine_EulidIdleStateCtor           FUN_overlay_30__02198760
#define EnemyShrine_EulidMoveStateCtor           FUN_overlay_30__02198774
#define EnemyShrine_EulidAttackStateCtor         FUN_overlay_30__02198788
#define EnemyShrine_EulidAiDtor                  FUN_overlay_30__0219879c
#define EnemyShrine_EulidAiDelDtor               FUN_overlay_30__02198820
#define EnemyShrine_EulidAiUpdate                FUN_overlay_30__021988a8
#define EnemyShrine_EulidAiOnDamage              FUN_overlay_30__0219890c
#define EnemyShrine_EulidAiOnDeath               FUN_overlay_30__02198920
#define EnemyShrine_EulidAiGetTargetPos          FUN_overlay_30__021989b0
#define EnemyShrine_EulidAiGetSpawnState         FUN_overlay_30__021989bc

/* ---- Overlay ov030 function bridges: Eulad [circle, 42..43] ---- */
#define EnemyShrine_EuladAttackEnter             FUN_overlay_30__021989c0
#define EnemyShrine_EuladAttackUpdate            FUN_overlay_30__021989e0
#define EnemyShrine_EuladAttackDelDtor           FUN_overlay_30__02198a24
#define EnemyShrine_EuladFlinchEnter             FUN_overlay_30__02198a30
#define EnemyShrine_EuladFlinchUpdate            FUN_overlay_30__02198a44
#define EnemyShrine_EuladFlinchDelDtor           FUN_overlay_30__02198a64
#define EnemyShrine_EuladDeathEnter              FUN_overlay_30__02198a70
#define EnemyShrine_EuladDeathUpdate             FUN_overlay_30__02198a98
#define EnemyShrine_EuladDeathDelDtor            FUN_overlay_30__02198af4
#define EnemyShrine_EuladIdleEnter               FUN_overlay_30__02198b00
#define EnemyShrine_EuladIdleUpdate              FUN_overlay_30__02198b40
#define EnemyShrine_EuladIdleDelDtor             FUN_overlay_30__02198ba0
#define EnemyShrine_EuladStrafeEnter             FUN_overlay_30__02198bac
#define EnemyShrine_EuladStrafeUpdate            FUN_overlay_30__02198be0
#define EnemyShrine_EuladStrafePickDir           FUN_overlay_30__02198d68
#define EnemyShrine_EuladStrafeDelDtor           FUN_overlay_30__02198e98
#define EnemyShrine_EuladActorCtor               FUN_overlay_30__02198ea4
#define EnemyShrine_EuladActorDtor               FUN_overlay_30__02198eb8
#define EnemyShrine_EuladActorDelDtor            FUN_overlay_30__02198ec4
#define EnemyShrine_EuladCreate                  FUN_overlay_30__02198ed8
#define EnemyShrine_EuladCreateAi                FUN_overlay_30__02198ef4
#define EnemyShrine_EuladGetLockHeight           FUN_overlay_30__02198f08
#define EnemyShrine_EuladOnAnimEvent             FUN_overlay_30__02198f14
#define EnemyShrine_EuladHookA                   FUN_overlay_30__02198f20
#define EnemyShrine_EuladHookB                   FUN_overlay_30__02198f24
#define EnemyShrine_EuladHookC                   FUN_overlay_30__02198f28
#define EnemyShrine_EuladPostUpdate              FUN_overlay_30__02198f2c
#define EnemyShrine_EuladSpawnProjectile         FUN_overlay_30__02198f30
#define EnemyShrine_EuladCalcYawDiff             FUN_overlay_30__0219901c
#define EnemyShrine_EuladTurnToward              FUN_overlay_30__0219906c
#define EnemyShrine_EuladAiCtor                  FUN_overlay_30__02199140
#define EnemyShrine_EuladSpawnStateCtor          FUN_overlay_30__021991c8
#define EnemyShrine_EuladFlinchStateCtor         FUN_overlay_30__021991dc
#define EnemyShrine_EuladDeathStateCtor          FUN_overlay_30__021991f0
#define EnemyShrine_EuladIdleStateCtor           FUN_overlay_30__02199204
#define EnemyShrine_EuladStrafeStateCtor         FUN_overlay_30__02199218
#define EnemyShrine_EuladAttackStateCtor         FUN_overlay_30__0219922c
#define EnemyShrine_EuladAiDtor                  FUN_overlay_30__02199240
#define EnemyShrine_EuladAiDelDtor               FUN_overlay_30__021992c4
#define EnemyShrine_EuladAiUpdate                FUN_overlay_30__0219934c
#define EnemyShrine_EuladAiOnDamage              FUN_overlay_30__021993b0
#define EnemyShrine_EuladAiOnDeath               FUN_overlay_30__021993c4
#define EnemyShrine_EuladAiGetTargetPos          FUN_overlay_30__02199454
#define EnemyShrine_EuladAiGetSpawnState         FUN_overlay_30__02199460
#define EnemyShrine_EuladSpawnEnter              FUN_overlay_30__02199464
#define EnemyShrine_EuladSpawnUpdate             FUN_overlay_30__02199488
#define EnemyShrine_EuladSpawnDelDtor            FUN_overlay_30__021994b4

/* ---- Overlay ov030 function bridges: Phobos/Zaphobos [swordman, 48..51] ---- */
#define EnemyShrine_PhobosCreate                 FUN_overlay_30__021994c0
#define EnemyShrine_PhobosCreateAi               FUN_overlay_30__021994dc
#define EnemyShrine_PhobosActorCtor              FUN_overlay_30__021994f0
#define EnemyShrine_PhobosActorDtor              FUN_overlay_30__02199548
#define EnemyShrine_PhobosActorDelDtor           FUN_overlay_30__02199564
#define EnemyShrine_PhobosPostUpdate             FUN_overlay_30__02199584
#define EnemyShrine_PhobosSetSheathedVisible     FUN_overlay_30__0219958c
#define EnemyShrine_PhobosSetHeldVisible         FUN_overlay_30__02199598
#define EnemyShrine_PhobosHookA                  FUN_overlay_30__021995a4
#define EnemyShrine_PhobosOnPartShow             FUN_overlay_30__021995a8
#define EnemyShrine_PhobosHookB                  FUN_overlay_30__021995c4
#define EnemyShrine_PhobosOnPartHide             FUN_overlay_30__021995c8
#define EnemyShrine_PhobosGetNetSyncSize         FUN_overlay_30__021995e4
#define EnemyShrine_PhobosPackNetTarget          FUN_overlay_30__021995e8
#define EnemyShrine_PhobosUnpackNetTarget        FUN_overlay_30__021995f0
#define EnemyShrine_PhobosDispatchNetPacket      FUN_overlay_30__021995fc
#define EnemyShrine_PhobosHandleNetTarget        FUN_overlay_30__02199640
#define EnemyShrine_PhobosSendTargetPacket       FUN_overlay_30__0219964c
#define EnemyShrine_PhobosAiCtor                 FUN_overlay_30__0219967c
#define EnemyShrine_PhobosSpawnStateCtor         FUN_overlay_30__02199748
#define EnemyShrine_PhobosDeathStateCtor         FUN_overlay_30__0219975c
#define EnemyShrine_PhobosSlashStateCtor         FUN_overlay_30__02199770
#define EnemyShrine_PhobosBashStateCtor          FUN_overlay_30__02199784
#define EnemyShrine_PhobosThrowStateCtor         FUN_overlay_30__02199798
#define EnemyShrine_PhobosDashStateCtor          FUN_overlay_30__021997ac
#define EnemyShrine_PhobosApproachStateCtor      FUN_overlay_30__021997c0
#define EnemyShrine_PhobosAiDtor                 FUN_overlay_30__021997d4
#define EnemyShrine_PhobosAiDelDtor              FUN_overlay_30__02199868
#define EnemyShrine_PhobosAiUpdate               FUN_overlay_30__02199904
#define EnemyShrine_PhobosAiOnDamage             FUN_overlay_30__021999b8
#define EnemyShrine_PhobosAiOnDeath              FUN_overlay_30__02199aa0
#define EnemyShrine_PhobosAiGetTargetPos         FUN_overlay_30__02199ab4
#define EnemyShrine_PhobosAiTryAttack            FUN_overlay_30__02199ac0
#define EnemyShrine_PhobosConeQueryInit          FUN_overlay_30__02199cd8
#define EnemyShrine_PhobosConeQuerySetMinDist    FUN_overlay_30__02199d04
#define EnemyShrine_PhobosConeQuerySetMaxDist    FUN_overlay_30__02199d30
#define EnemyShrine_PhobosAiTryDamageDash        FUN_overlay_30__02199d5c
#define EnemyShrine_PhobosAiSyncTarget           FUN_overlay_30__02199ddc
#define EnemyShrine_PhobosAiApplySyncTarget      FUN_overlay_30__02199e88
#define EnemyShrine_PhobosAiGetSpawnState        FUN_overlay_30__02199ebc
#define EnemyShrine_PhobosBladeAlloc             FUN_overlay_30__02199ec0
#define EnemyShrine_PhobosBladeReset             FUN_overlay_30__02199edc
#define EnemyShrine_PhobosBladeTick              FUN_overlay_30__02199f30
#define EnemyShrine_PhobosBladeUpdate            FUN_overlay_30__02199f60
#define EnemyShrine_PhobosBladeFree              FUN_overlay_30__0219a298
#define EnemyShrine_PhobosBladeLaunch            FUN_overlay_30__0219a2c0
#define EnemyShrine_PhobosBladeRecall            FUN_overlay_30__0219a340
#define EnemyShrine_PhobosIsBladeHeld            FUN_overlay_30__0219a36c
#define EnemyShrine_PhobosSpawnEnter             FUN_overlay_30__0219a388
#define EnemyShrine_PhobosSpawnDelDtor           FUN_overlay_30__0219a414
#define EnemyShrine_PhobosDeathEnter             FUN_overlay_30__0219a420
#define EnemyShrine_PhobosDeathUpdate            FUN_overlay_30__0219a44c
#define EnemyShrine_PhobosDeathDelDtor           FUN_overlay_30__0219a478
#define EnemyShrine_PhobosBashEnter              FUN_overlay_30__0219a484
#define EnemyShrine_PhobosBashDelDtor            FUN_overlay_30__0219a510
#define EnemyShrine_PhobosSlashEnter             FUN_overlay_30__0219a51c
#define EnemyShrine_PhobosSlashUpdate            FUN_overlay_30__0219a530
#define EnemyShrine_PhobosSlashDelDtor           FUN_overlay_30__0219a550
#define EnemyShrine_PhobosThrowEnter             FUN_overlay_30__0219a55c
#define EnemyShrine_PhobosThrowUpdate            FUN_overlay_30__0219a57c
#define EnemyShrine_PhobosThrowDelDtor           FUN_overlay_30__0219a604
#define EnemyShrine_PhobosDashEnter              FUN_overlay_30__0219a610
#define EnemyShrine_PhobosDashUpdate             FUN_overlay_30__0219a7d0
#define EnemyShrine_PhobosDashDelDtor            FUN_overlay_30__0219a8ec
#define EnemyShrine_PhobosApproachEnter          FUN_overlay_30__0219a8f8
#define EnemyShrine_PhobosApproachUpdate         FUN_overlay_30__0219a90c
#define EnemyShrine_PhobosApproachDelDtor        FUN_overlay_30__0219ab0c

/* ---- Overlay ov030 static parameter initializers ---- */
#define EnemyShrine_InitEulidParams              FUN_overlay_30__0219ab18
#define EnemyShrine_InitEuladParams              FUN_overlay_30__0219ab58
#define EnemyShrine_InitPhobosAiParams           FUN_overlay_30__0219ab88
#define EnemyShrine_InitPhobosBladeParams        FUN_overlay_30__0219ac28
#define EnemyShrine_InitPhobosSpawnWait          FUN_overlay_30__0219ac58
#define EnemyShrine_InitPhobosBashWait           FUN_overlay_30__0219ac6c
#define EnemyShrine_InitPhobosDashParams         FUN_overlay_30__0219ac80
#define EnemyShrine_InitPhobosApproachParams     FUN_overlay_30__0219acbc

/* ---- Extern data declarations ---- */
extern unsigned char        g_EnemyShrine_StaticFxInitThumb[];
extern unsigned char        g_EnemyShrine_SetPartVisibleThumb[];
extern unsigned char        g_EnemyShrine_GetActorPosThumb[];
extern const float          g_EnemyShrine_InvalidEffectFloat;
extern const float          g_EnemyShrine_InvalidColliderFloat;
extern const short          g_EnemyShrine_SinCosTable[];
extern unsigned char        g_EnemyShrine_StateBaseVtable[];
#ifdef OV030_ZERO_VEC_U32
extern EnemyShrineU32Vec3   g_EnemyShrine_ZeroVec;
#else
extern EnemyShrineVec3      g_EnemyShrine_ZeroVec;
#endif
extern int                  g_EnemyShrine_ZeroFx;
extern OvVs32               g_EnemyShrine_ZeroFxVolatile[];
extern void                *g_EnemyShrine_FieldActorMgr;
extern signed char          g_EnemyShrine_DifficultyState[];
extern int                  g_EnemyShrine_GameConfigCtx;
extern unsigned long long   g_EnemyShrine_RngState[3];

extern unsigned char g_EnemyShrine_PhobosApplySyncTargetThumb[];
extern unsigned char g_EnemyShrine_EulidSpawnStateVtable[];
extern unsigned char g_EnemyShrine_EulidAttackStateVtable[];
extern unsigned char g_EnemyShrine_EulidFlinchStateVtable[];
extern unsigned char g_EnemyShrine_EulidDeathStateVtable[];
extern unsigned char g_EnemyShrine_EulidIdleStateVtable[];
extern int           g_EnemyShrine_EulidMoveParams[];
extern int           g_EnemyShrine_EulidEnragedRange;
extern int           g_EnemyShrine_EulidEnragedSpeed;
extern int           g_EnemyShrine_EulidNormalRange;
extern int           g_EnemyShrine_EulidNormalSpeed;
extern unsigned char g_EnemyShrine_EulidMoveStateVtable[];
extern unsigned char g_EnemyShrine_EulidActorVtable[];
extern unsigned char g_EnemyShrine_EulidAiVtable[];

extern unsigned char g_EnemyShrine_EuladAttackStateVtable[];
extern unsigned char g_EnemyShrine_EuladFlinchStateVtable[];
extern unsigned char g_EnemyShrine_EuladDeathStateVtable[];
extern unsigned char g_EnemyShrine_EuladIdleStateVtable[];
extern int           g_EnemyShrine_EuladStrafePeriod;
extern int           g_EnemyShrine_EuladStrafeSpeed;
extern int           g_EnemyShrine_EuladStrafeDistThresh;
extern unsigned char g_EnemyShrine_EuladStrafeStateVtable[];
extern unsigned char g_EnemyShrine_EuladActorVtable[];
extern unsigned char g_EnemyShrine_EuladAiVtable[];
extern unsigned char g_EnemyShrine_EuladSpawnStateVtable[];

extern unsigned char g_EnemyShrine_PhobosActorVtable[];
extern int           g_EnemyShrine_PhobosAiParams[];
extern int           g_EnemyShrine_PhobosRetargetCooldown;
extern int           g_EnemyShrine_PhobosFarDmgDistSq;
extern int           g_EnemyShrine_PhobosFarDmgDist;
extern int           g_EnemyShrine_PhobosCloseDmgDistSq;
extern int           g_EnemyShrine_PhobosCloseDmgDist;
extern int           g_EnemyShrine_PhobosRetreatDashDur;
extern int           g_EnemyShrine_PhobosAdvanceDashDur;
extern int           g_EnemyShrine_PhobosThrowCooldown;
extern int           g_EnemyShrine_PhobosBashCooldown;
extern int           g_EnemyShrine_PhobosSlashCooldown;
extern unsigned char g_EnemyShrine_PhobosAiVtable[];
extern int           g_EnemyShrine_PhobosBladeParams[];
extern int           g_EnemyShrine_PhobosBladeCatchDistSq[];
extern int           g_EnemyShrine_PhobosBladeCatchDist;
extern int           g_EnemyShrine_PhobosBladeFlightDur;
extern int           g_EnemyShrine_PhobosBladeSpawnY;
extern int           g_EnemyShrine_PhobosBladeSpeed;
extern unsigned char g_EnemyShrine_PhobosSpawnWaitDur[];
extern unsigned char g_EnemyShrine_PhobosSpawnStateVtable[];
extern unsigned char g_EnemyShrine_PhobosDeathStateVtable[];
extern unsigned char g_EnemyShrine_PhobosBashWaitDur[];
extern unsigned char g_EnemyShrine_PhobosBashStateVtable[];
extern unsigned char g_EnemyShrine_PhobosSlashStateVtable[];
extern unsigned char g_EnemyShrine_PhobosThrowStateVtable[];
extern int           g_EnemyShrine_PhobosDashMinDist;
extern int           g_EnemyShrine_PhobosDashMaxDistSq;
extern int           g_EnemyShrine_PhobosDashMaxDist;
extern int           g_EnemyShrine_PhobosDashSpeed;
extern unsigned char g_EnemyShrine_PhobosDashStateVtable[];
extern int           g_EnemyShrine_PhobosApproachStopDistSq;
extern int           g_EnemyShrine_PhobosApproachStopDist;
extern int           g_EnemyShrine_PhobosApproachSpeed;
extern unsigned char g_EnemyShrine_PhobosApproachStateVtable[];
extern int           g_EnemyShrine_PhobosBladeInitGuards[];

/* ---- Extern ARM9 function declarations ---- */
#ifdef OV030_ARM_MATH_PRAGMA
#pragma thumb off
#endif
extern int            G9Math_Abs(int);
#ifdef OV030_ARM_MATH_PRAGMA
#pragma thumb on
#endif
extern void          *FieldActorMgr_FindSlot(void *, int);
extern void          *EnemyActor_Ctor(void *, unsigned int, unsigned int);
extern void           vec3_set(void *, int, int, int);
extern void           StageActor_BaseDtorV5(void *);
extern int            FieldRand_Mod(int);
extern void           G10_Vec3Sub(void *, const void *, const void *);
extern void           G8Vec3_NormalizeInPlace(void *);
extern void           G8EnemyActor_SetPos(void *, const void *);
extern int            G8EnemyActor_GetSpeed(void *);
extern int            G9AnimSys_GetBaseDelta(void *);
extern void          *G9Actor_GetModelSlot(void *, int);
extern void           StageActor_LockFxBit(void *, int);
extern void           StageAudio_PlaySfxAtPos(void *, int, int, const void *, int);
extern int            EnemyAI_FindNearestTarget(void *, void *);
extern void           G10_Vec3Length(int *, const void *);
extern void          *StageStateHost_CtorA(void *);
extern void          *StageStateHost_DtorB(void *);
extern void           StageStateMachine_QueueNext(void *, void *);
extern void           StageStateMachine_QueueDefault(void *);
extern void          *ActorReg_GetPlayer(void *);
extern void           StageEvent_StartTrack(void *, int, int, int, int);
extern int            StageEvent_TestTrackBit(void *, unsigned int, unsigned int);
extern int            StageEvent_IsTrackEmpty(void *, int);
extern int            G10_ModelGetJointTransform(void *, int, void *, void *);
extern void           Upper4_StaticFxParam_Init(void *, unsigned int);
extern void           ModelPartList_SetPartVisible(void *, int, int);
extern void           ModelPartList_SetPartOffset(void *, int, void *);
extern void           ModelPartList_SetPartRotMtx(void *, int, void *);
extern void           G9EnemyPart_SetHitFlag(void *, int, int);
extern void           ColliderList_SetSlotActive(void *, int, int);
extern void           G9EnemyPart_SetGuardFlag(void *, int, int);
extern void          *G10_ProjSpawnObject(void *, int, int);
#ifdef OV030_ARM_MATH_PRAGMA
#pragma thumb off
#endif
extern void           NITRO_V4_MtxIdentity33(void *);
#ifdef OV030_ARM_MATH_PRAGMA
#pragma thumb on
#endif
extern void           G10_MtxRotY33(void *, int, int);
extern void           G9Mtx_RotZ33(void *, int, int);
#ifdef OV030_ARM_MATH_PRAGMA
#pragma thumb off
#endif
extern void           FbMtx33_Concat(void *, void *, void *);
extern void           StageVec3_NormalizeHw(void *, void *);
extern unsigned short AT1_FX_Atan2Idx(int, int);
extern unsigned short FX_AcosIdx(int);
#ifdef OV030_ARM_MATH_PRAGMA
#pragma thumb on
#endif
extern int            EffectPool_AllocSlot(void *, int, int, int);
extern void           ColliderPool_ReleaseSlot(void *, int);
extern void           ColliderPool_SetSlotPos(void *, int, void *);
extern int            FieldPropMgr_SpawnActor(void *, int, int, int);
extern void          *HandleTable_ResolveObject(void *, int);
extern void           FieldHandleTable_ReleaseEntry(void *, int);
extern int            HandleTable_IsEmpty(void *);
extern int            ActorSub_GetKind(void *);
extern int            GameConfig_IsLocalPlayerContext(void *);
extern int            TargetQuery_TestRangeCone(void *);
extern int            G10_ActorGetWorldPos(int, void *);
extern int            ActorQuery_IsValidTargetId(int);
extern int            EnemyAI_SelectBestTarget(void *);
extern int            FieldActor_FindNearestOther(int, void *);
extern void           CurveSpline_ScaleVec3InPlace(void *, const int *);
extern void          *psz_new(unsigned int);
extern void           psz_delete(void *);
extern void           Fx32_MulToDst(void *, const void *, const void *);
extern void           Fx32_DivPtr(void *, const void *, const void *);
extern unsigned int   NetSession_SendPacket(void *);

/* ---- Extern ov030 function declarations (self-guarded per file) ---- */
#ifndef OV_SELF_021984A4
extern void *EnemyShrine_EulidActorCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198544
extern int EnemyShrine_EulidIsEnraged(void *);
#endif
#ifndef OV_SELF_02198568
extern unsigned short EnemyShrine_EulidCalcYawDiff(void *, const void *);
#endif
#ifndef OV_SELF_021985B8
extern unsigned short EnemyShrine_EulidTurnToward(void *, const void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219868C
extern void *EnemyShrine_EulidAiCtor(void *);
#endif
#ifndef OV_SELF_02198714
extern void *EnemyShrine_EulidSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198728
extern void *EnemyShrine_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02198738
extern void *EnemyShrine_EulidFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219874C
extern void *EnemyShrine_EulidDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02198760
extern void *EnemyShrine_EulidIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02198774
extern void *EnemyShrine_EulidMoveStateCtor(void *);
#endif
#ifndef OV_SELF_02198788
extern void *EnemyShrine_EulidAttackStateCtor(void *);
#endif
#ifndef OV_SELF_021989B0
extern int EnemyShrine_EulidAiGetTargetPos(void *, void *);
#endif

#ifndef OV_SELF_02198D68
extern void EnemyShrine_EuladStrafePickDir(void *);
#endif
#ifndef OV_SELF_02198EA4
extern void *EnemyShrine_EuladActorCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198F30
extern void EnemyShrine_EuladSpawnProjectile(void *);
#endif
#ifndef OV_SELF_0219901C
extern unsigned short EnemyShrine_EuladCalcYawDiff(void *, const void *);
#endif
#ifndef OV_SELF_0219906C
extern unsigned short EnemyShrine_EuladTurnToward(void *, const void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02199140
extern void *EnemyShrine_EuladAiCtor(void *);
#endif
#ifndef OV_SELF_021991C8
extern void *EnemyShrine_EuladSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_021991DC
extern void *EnemyShrine_EuladFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_021991F0
extern void *EnemyShrine_EuladDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02199204
extern void *EnemyShrine_EuladIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02199218
extern void *EnemyShrine_EuladStrafeStateCtor(void *);
#endif
#ifndef OV_SELF_0219922C
extern void *EnemyShrine_EuladAttackStateCtor(void *);
#endif
#ifndef OV_SELF_02199454
extern int EnemyShrine_EuladAiGetTargetPos(void *, void *);
#endif

#ifndef OV_SELF_021994F0
extern void *EnemyShrine_PhobosActorCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219958C
extern void EnemyShrine_PhobosSetSheathedVisible(void *, int);
#endif
#ifndef OV_SELF_02199598
extern void EnemyShrine_PhobosSetHeldVisible(void *, int);
#endif
#ifndef OV_SELF_0219964C
extern void EnemyShrine_PhobosSendTargetPacket(void *, int);
#endif
#ifndef OV_SELF_0219967C
extern void *EnemyShrine_PhobosAiCtor(void *);
#endif
#ifndef OV_SELF_02199748
extern void *EnemyShrine_PhobosSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219975C
extern void *EnemyShrine_PhobosDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02199770
extern void *EnemyShrine_PhobosSlashStateCtor(void *);
#endif
#ifndef OV_SELF_02199784
extern void *EnemyShrine_PhobosBashStateCtor(void *);
#endif
#ifndef OV_SELF_02199798
extern void *EnemyShrine_PhobosThrowStateCtor(void *);
#endif
#ifndef OV_SELF_021997AC
extern void *EnemyShrine_PhobosDashStateCtor(void *);
#endif
#ifndef OV_SELF_021997C0
extern void *EnemyShrine_PhobosApproachStateCtor(void *);
#endif
#ifndef OV_SELF_02199AB4
extern int EnemyShrine_PhobosAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_02199AC0
extern int EnemyShrine_PhobosAiTryAttack(void *);
#endif
#ifndef OV_SELF_02199CD8
extern void EnemyShrine_PhobosConeQueryInit(void *);
#endif
#ifndef OV_SELF_02199D04
extern void EnemyShrine_PhobosConeQuerySetMinDist(void *, int);
#endif
#ifndef OV_SELF_02199D30
extern void EnemyShrine_PhobosConeQuerySetMaxDist(void *, int);
#endif
#ifndef OV_SELF_02199D5C
extern int EnemyShrine_PhobosAiTryDamageDash(void *);
#endif
#ifndef OV_SELF_02199DDC
extern void EnemyShrine_PhobosAiSyncTarget(void *);
#endif
extern int EnemyShrine_PhobosAiApplySyncTarget(void *, int);
#ifndef OV_SELF_02199EC0
extern void EnemyShrine_PhobosBladeAlloc(void *);
#endif
#ifndef OV_SELF_02199EDC
extern void EnemyShrine_PhobosBladeReset(void *);
#endif
#ifndef OV_SELF_02199F30
extern void EnemyShrine_PhobosBladeTick(void *);
#endif
#ifndef OV_SELF_02199F60
extern void EnemyShrine_PhobosBladeUpdate(void *);
#endif
#ifndef OV_SELF_0219A298
extern void EnemyShrine_PhobosBladeFree(void *);
#endif
#ifndef OV_SELF_0219A2C0
extern void EnemyShrine_PhobosBladeLaunch(void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_0219A340
extern void EnemyShrine_PhobosBladeRecall(void *);
#endif
#ifndef OV_SELF_0219A36C
extern int EnemyShrine_PhobosIsBladeHeld(void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
struct EnemyShrineVec3Cpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyShrineVec3Cpp() {}
    inline EnemyShrineVec3Cpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

struct EnemyShrineActorCpp {
    unsigned char      pad_00[0x38];
    EnemyShrineVec3Cpp pos;
    unsigned short     yaw;
};

struct EnemyShrinePlayerCpp {
    unsigned char      pad_00[0x9c];
    EnemyShrineVec3Cpp pos;
};

struct EnemyShrineSimpleAiCpp {
    void                *vtable;
    EnemyShrineActorCpp *actor;
    void                *cur_state;
    void                *next_state;
    void                *default_state;
    int                  base_pad[6];
    unsigned int         state_flags;
    void                *spawn_state;
    void                *flinch_state;
    void                *death_state;
    void                *idle_state;
    void                *move_state;
    void                *attack_state;
    int                  next_action;
    int                  target_id;
};

struct EnemyShrineVec3PodCpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
};

struct EnemyShrineConeQueryCpp {
    int                   target_id;
    unsigned int          min_dist_sq;
    unsigned int          max_dist_sq;
    EnemyShrineVec3PodCpp origin;
    unsigned short        yaw;
    unsigned short        half_angle;
    unsigned int          flags;
};

struct EnemyShrineActorPodCpp {
    unsigned char         pad_00[0x38];
    EnemyShrineVec3PodCpp pos;
    unsigned short        yaw;
};

struct EnemyShrinePhobosAiPodCpp {
    void                   *vtable;
    EnemyShrineActorPodCpp *actor;
    void                   *cur_state;
    void                   *next_state;
    void                   *default_state;
    int                     base_pad[6];
    unsigned int            state_flags;
    void                   *spawn_state;
    void                   *death_state;
    void                   *slash_state;
    void                   *bash_state;
    void                   *throw_state;
    void                   *dash_state;
    void                   *approach_state;
    int                     retarget_timer;
    int                     target_id;
    int                     prev_status_kind;
    int                     sync_pending;
    int                     in_melee_cone;
    int                     melee_hold_timer;
    int                     slash_cooldown;
    int                     bash_cooldown;
    int                     throw_cooldown;
    int                     close_dmg_accum;
    int                     far_dmg_accum;
    int                     pending_dash_mode;
    int                     pending_dash_dur;
    unsigned short          pending_dash_turn;
    unsigned short          pad_82;
};

class EnemyShrinePhobosNetActor {};
typedef void (EnemyShrinePhobosNetActor::*EnemyShrinePhobosNetAction)(const signed char *);
extern "C" EnemyShrinePhobosNetAction g_EnemyShrine_PhobosNetActionTable[];

#ifdef OV030_VEC3_NORMALIZE_RETVAL
extern "C" {
extern EnemyShrineVec3Cpp Vec3Fx_CopyNormalize(const EnemyShrineVec3Cpp &);
}
#endif

#endif /* __cplusplus */

#endif /* PSZ_OV030_H */
