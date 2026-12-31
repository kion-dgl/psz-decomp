/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov025 (EnemyOzette — Ozette Wetlands enemy actors, AI state
 * machines, and attacks: Roc [Pelcatobur/Pelcatraz], Seal [Porel/Pomarr],
 * and Frog [Bolix/Goldix]).
 */
#ifndef PSZ_OV025_H
#define PSZ_OV025_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum EnemyOzetteBoolEnum {
    ENEMY_OZETTE_FALSE = 0,
    ENEMY_OZETTE_TRUE  = 1
} EnemyOzetteBoolEnum;

#define OV025_ENUM_BOOL(cond)         ((cond) ? ENEMY_OZETTE_TRUE : ENEMY_OZETTE_FALSE)
#define OV025_IS_TRUE(cond)           (OV025_ENUM_BOOL(cond) != 0)
#define OV025_IS_ZERO_TEST(cond)      (OV_BOOL_TEST(cond) == 0)
#define OV025_FX_MUL(a, b)            ((int)(((long long)(a) * (b) + 0x800LL) >> 12))
#define OV025_FX_MUL_I(a, b)          ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV025_FX_MUL_U(a, b)          ((int)((unsigned long long)((long long)(a) * (b) + 2048) >> 12))
#define OV025_FX_MUL_U16(a, b)        ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV025_FX_ROUND_SHIFT(v64)     ((int)(((v64) + 0x800LL) >> 12))
#define OV025_FX_ROUND_SHIFT_I(v64)   ((int)(((v64) + 0x800) >> 12))
#define OV025_SINCOS_IDX(yaw)         (((int)(yaw) >> 4) * 2)
#define OV025_SINCOS_IDX_SHIFT(yaw)   (((int)(yaw) >> 4) << 1)
#define OV025_VOLATILE_S32(expr)      (*(OvVs32 *)&(expr))
#define OV025_VCALL4_RELEASE(obj)     (((EnemyOzetteReleaseFn)(*(unsigned int **)(obj))[4])(obj))

static inline int ov025_fx_mul(int a, int b)
{
    return (int)(((long long)a * b + 0x800LL) >> 12);
}

typedef void (*EnemyOzetteReleaseFn)(void *);
typedef void (*EnemyOzetteFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyOzetteGetPosFn)(int, void *);

#define OV025_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyOzetteFxInitFn)((unsigned int)(g_EnemyOzette_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV025_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyOzetteGetPosFn)((unsigned int)(g_EnemyOzette_GetActorPosThumb) + 0u))((handle), (out)))

/* ---- EnemyOzette tuning constants ---- */
#define ENEMY_OZETTE_FX_ONE                 0x1000
#define ENEMY_OZETTE_FX_HALF                0x800
#define ENEMY_OZETTE_ANGLE_QUARTER          0x4000u
#define ENEMY_OZETTE_ANGLE_HALF             0x8000u
#define ENEMY_OZETTE_ANGLE_FULL             0x10000u
#define ENEMY_OZETTE_HANDLE_NONE            (-1)
#define ENEMY_OZETTE_HANDLE_NONE_U          (~0u)
#define ENEMY_OZETTE_FLAG_DEAD_DONE         0x10000u

#define ENEMY_OZETTE_ROC_RARE_SPECIES_ID    14
#define ENEMY_OZETTE_SEAL_BASE_KIND         11
#define ENEMY_OZETTE_FROG_BASE_KIND         9

#define ENEMY_OZETTE_ROC_ACTOR_SIZE         0xd8u
#define ENEMY_OZETTE_ROC_AI_SIZE            0x54u
#define ENEMY_OZETTE_SEAL_ACTOR_SIZE        220u
#define ENEMY_OZETTE_SEAL_AI_SIZE           0x5cu
#define ENEMY_OZETTE_FROG_AI_SIZE           0x5cu

/* ---- Core math & actor structures ---- */
typedef struct EnemyOzetteVec3 {
    int x;
    int y;
    int z;
} EnemyOzetteVec3;

typedef struct EnemyOzetteVec3Box {
    EnemyOzetteVec3 value;
} EnemyOzetteVec3Box;

typedef struct EnemyOzetteMtx33 {
    int m[9];
} EnemyOzetteMtx33;

typedef struct EnemyOzetteMtx43 {
    int m[12];
} EnemyOzetteMtx43;

typedef struct EnemyOzetteSlideFrame {
    int             scale;
    EnemyOzetteVec3 moved;
    EnemyOzetteVec3 step;
    EnemyOzetteVec3 direction;
    EnemyOzetteVec3 target;
} EnemyOzetteSlideFrame;

typedef struct EnemyOzetteEffectObj {
    unsigned char   pad_00[0x5c];
    EnemyOzetteVec3 pos;
    unsigned short  pad_68;
    unsigned short  yaw;
    unsigned char   pad_6c[0x78];
    unsigned int    flags;
} EnemyOzetteEffectObj;

typedef struct EnemyOzettePlayerActor {
    unsigned char   pad_00[0x9c];
    EnemyOzetteVec3 pos;
} EnemyOzettePlayerActor;

typedef struct EnemyOzetteRocActor {
    void           *vtable;
    unsigned char   pad_04[0x10];
    signed char   **species_info;
    short           current_hp;
    short           pad_1a;
    unsigned char   pad_1c[0x18];
    int             hp_threshold_unit;
    EnemyOzetteVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x4c];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
    int             move_speed;
} EnemyOzetteRocActor;

typedef struct EnemyOzetteSealActor {
    void           *vtable;
    unsigned char   pad_04[0x0c];
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyOzetteVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x4c];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
    int             variant;
    int             breath_fx_handle;
} EnemyOzetteSealActor;

typedef struct EnemyOzetteFrogActor {
    void           *vtable;
    unsigned char   pad_04[0x0c];
    void           *ai_ctrl;
    unsigned char   pad_14[0x24];
    EnemyOzetteVec3 pos;
    unsigned short  yaw;
    unsigned short  pad_46;
    unsigned char   pad_48[0x4c];
    unsigned int    actor_flags;
    unsigned char   pad_98[0x3c];
    EnemyOzetteVec3 hop_vel;
    int             variant;
    int             spit_collider_handle;
    int             spit_fx_handle;
    EnemyOzetteVec3 spit_col_pos;
    EnemyOzetteVec3 spit_fx_pos;
    EnemyOzetteVec3 spit_col_vel;
    EnemyOzetteVec3 spit_fx_vel;
    int             spit_state;
} EnemyOzetteFrogActor;

/* ---- AI Controller & State structures ---- */
typedef struct EnemyOzetteStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} EnemyOzetteStateBase;

typedef struct EnemyOzetteTimedState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   timer;
    int   extra;
} EnemyOzetteTimedState;

typedef struct EnemyOzetteTargetState {
    void           *vtable;
    void           *actor;
    void           *ai_ctrl;
    EnemyOzetteVec3 target_pos;
    int             timer;
} EnemyOzetteTargetState;

typedef struct EnemyOzetteRocAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    void        *state_spawn;
    void        *state_flinch;
    void        *state_death;
    void        *state_hover;
    void        *state_circle;
    void        *state_attack;
    int          next_action;
    int          target_handle;
    unsigned int hp_trigger_mask;
} EnemyOzetteRocAi;

typedef struct EnemyOzetteSealAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    void        *state_spawn;
    void        *state_idle;
    void        *state_chase;
    void        *state_spin_dash;
    void        *state_breath;
    void        *state_flinch;
    void        *state_death;
    int          pending_action;
    int          phase;
    int          target_handle;
    int          hit_count;
} EnemyOzetteSealAi;

typedef struct EnemyOzetteFrogAi {
    void        *vtable;
    void        *actor;
    void        *current_state;
    void        *pad_0c;
    void        *default_state;
    unsigned int pad_14[6];
    unsigned int lock_flags;
    void        *state_spawn;
    void        *state_decide;
    void        *state_flinch;
    void        *state_death;
    void        *state_spit;
    void        *state_tongue;
    void        *state_hop;
    void        *state_turn;
    int          next_action;
    int          target_handle;
    int          move_count;
} EnemyOzetteFrogAi;

/* ---- Established ARM9 symbol bridges ---- */
#define FbMem_ZeroBytes                 FUN_0200c938
#define vec3_copy                       FUN_020345f0
#define FieldActorMgr_FindSlot          FUN_020352a4
#define EnemyActor_Ctor                 FUN_020352dc
#define vec3_set                        FUN_02035408
#define StageActor_BaseDtorV5           FUN_02035518
#define FieldRand_Mod                   FUN_02035b60
#define G10_Vec3Sub                     FUN_02036348
#define G8Vec3_NormalizeInPlace         FUN_02036368
#define G8EnemyActor_SetPos             FUN_02036384
#define G10_Vec3AddInPlace              FUN_02036848
#define G8EnemyActor_GetSpeed           FUN_02036c34
#define G9Actor_GetModelSlot            FUN_02036c88
#define StageActor_LockFxBit            FUN_02036f08
#define G8EnemyActor_GetForward         FUN_02036f7c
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
#define G10_ModelGetJointTransform      FUN_0204260c
#define Upper4_StaticFxParam_Init       FUN_02042960
#define ModelPartList_SetPartVisible    FUN_02043ea4
#define G9EnemyPart_SetHitFlag          FUN_02044570
#define ColliderList_SetSlotActive      FUN_020445a8
#define EffectNode_RefreshTransform     FUN_0204bf88
#define FbMtx33_MultVec                 FUN_0205b0f0
#define NITRO_V4_MtxMultVec43           FUN_0205b960
#define StageVec3_NormalizeHw           FUN_0205c8cc
#define AT1_FX_Atan2Idx                 FUN_0205c9e4
#define FX_AcosIdx                      FUN_0205cc08
#define EffectPool_AllocSlot            FUN_02072650
#define ColliderPool_ReleaseSlot        FUN_02072724
#define ColliderPool_SetSlotPos         FUN_02072750
#define ColliderPool_GetSlotState       FUN_0207281c
#define FieldPropMgr_SpawnActor         FUN_02074e9c
#define HandleTable_ResolveObject       FUN_02075040
#define FieldHandleTable_ReleaseEntry   FUN_02075068
#define HandleTable_IsEmpty             FUN_02075090
#define G10_ActorGetWorldPos            FUN_020866b4
#define CurveVec3_ScaleFx32             FUN_02091cc0
#define Vec3Fx_CopyNormalize            FUN_020b78d0
#define psz_new                         FUN_020ba894
#define psz_delete                      FUN_020ba8ac
#define Math_RotateVecY                 FUN_020bbfbc
#define Fx32_MulToDst                   FUN_020bc5cc
#define Fx32_DivPtr                     FUN_020bc610
#define BattleKnockback_ScaleValue      FUN_020bc628

/* ---- ARM9 global symbol bridges ---- */
#define g_EnemyOzette_StaticFxInitThumb DAT_02042961
#define g_EnemyOzette_GetActorPosThumb  DAT_020866b5
#define g_EnemyOzette_SinCosTable       DAT_020ed83c
#define g_EnemyOzette_StateBaseVtable   DAT_020f6fb0
#define g_EnemyOzette_ZeroVec3          DAT_020fc958
#define g_EnemyOzette_ZeroFx            DAT_020fc988
#define g_EnemyOzette_EntityRegistry    DAT_02108cf4
#define g_EnemyOzette_RngState          DAT_0211c844

/* ---- ov025 function bridges: Roc (Pelcatobur / Pelcatraz) ---- */
#define EnemyOzette_RocFlinchUpdate         FUN_overlay_25__02197f94
#define EnemyOzette_RocFlinchDelDtor        FUN_overlay_25__02197fb4
#define EnemyOzette_RocDeathEnter           FUN_overlay_25__02197fc0
#define EnemyOzette_RocDeathUpdate          FUN_overlay_25__02197fe8
#define EnemyOzette_RocDeathDelDtor         FUN_overlay_25__02198044
#define EnemyOzette_RocCircleEnter          FUN_overlay_25__02198050
#define EnemyOzette_RocCircleUpdate         FUN_overlay_25__02198088
#define EnemyOzette_RocCircleDelDtor        FUN_overlay_25__02198218
#define EnemyOzette_RocHoverEnter           FUN_overlay_25__02198224
#define EnemyOzette_RocHoverDelDtor         FUN_overlay_25__021982d4
#define EnemyOzette_RocCtor                 FUN_overlay_25__021982e0
#define EnemyOzette_RocDtor                 FUN_overlay_25__02198304
#define EnemyOzette_RocDeletingDtor         FUN_overlay_25__02198310
#define EnemyOzette_RocCreate               FUN_overlay_25__02198324
#define EnemyOzette_RocCreateAi             FUN_overlay_25__02198340
#define EnemyOzette_RocReadJointY           FUN_overlay_25__02198354
#define EnemyOzette_RocHookA                FUN_overlay_25__0219837c
#define EnemyOzette_RocHookB                FUN_overlay_25__02198380
#define EnemyOzette_RocHookC                FUN_overlay_25__02198384
#define EnemyOzette_RocHookD                FUN_overlay_25__02198388
#define EnemyOzette_RocStepGlide            FUN_overlay_25__0219838c
#define EnemyOzette_RocAccelerate           FUN_overlay_25__02198474
#define EnemyOzette_RocCalcHeadingDiff      FUN_overlay_25__021984d0
#define EnemyOzette_RocTurnToward           FUN_overlay_25__02198520
#define EnemyOzette_RocAiCtor               FUN_overlay_25__021985f4
#define EnemyOzette_RocSpawnStateCtor       FUN_overlay_25__02198680
#define EnemyOzette_StateBaseCtor           FUN_overlay_25__02198694
#define EnemyOzette_RocFlinchStateCtor      FUN_overlay_25__021986a4
#define EnemyOzette_RocDeathStateCtor       FUN_overlay_25__021986b8
#define EnemyOzette_RocHoverStateCtor       FUN_overlay_25__021986cc
#define EnemyOzette_RocCircleStateCtor      FUN_overlay_25__021986e0
#define EnemyOzette_RocAttackStateCtor      FUN_overlay_25__021986f4
#define EnemyOzette_RocAiDtor               FUN_overlay_25__02198708
#define EnemyOzette_RocAiDeletingDtor       FUN_overlay_25__0219878c
#define EnemyOzette_RocAiUpdate             FUN_overlay_25__02198814
#define EnemyOzette_RocAiOnHit              FUN_overlay_25__02198868
#define EnemyOzette_RocAiOnDeath            FUN_overlay_25__021988ac
#define EnemyOzette_RocAiGetTargetPos       FUN_overlay_25__0219893c
#define EnemyOzette_RocAiGetInitialState    FUN_overlay_25__02198948
#define EnemyOzette_RocSpawnEnter           FUN_overlay_25__0219894c
#define EnemyOzette_RocSpawnUpdate          FUN_overlay_25__02198978
#define EnemyOzette_RocSpawnExit            FUN_overlay_25__021989f0
#define EnemyOzette_RocSpawnDelDtor         FUN_overlay_25__02198a30
#define EnemyOzette_RocAttackEnter          FUN_overlay_25__02198a3c
#define EnemyOzette_RocAttackUpdate         FUN_overlay_25__02198ab8
#define EnemyOzette_RocAttackDelDtor        FUN_overlay_25__02198adc

/* ---- ov025 function bridges: Seal (Porel / Pomarr) ---- */
#define EnemyOzette_SealIdleEnter           FUN_overlay_25__02198ae8
#define EnemyOzette_SealIdleUpdate          FUN_overlay_25__02198b10
#define EnemyOzette_SealIdleDelDtor         FUN_overlay_25__02198b54
#define EnemyOzette_SealCreate              FUN_overlay_25__02198b60
#define EnemyOzette_SealCreateAi            FUN_overlay_25__02198b7c
#define EnemyOzette_SealCtor                FUN_overlay_25__02198b90
#define EnemyOzette_SealDtor                FUN_overlay_25__02198bb8
#define EnemyOzette_SealDeletingDtor        FUN_overlay_25__02198bd4
#define EnemyOzette_SealSpawnAttackFx       FUN_overlay_25__02198bf4
#define EnemyOzette_SealHookA               FUN_overlay_25__02198cd0
#define EnemyOzette_SealStepSlide           FUN_overlay_25__02198cd4
#define EnemyOzette_SealHookB               FUN_overlay_25__02198d68
#define EnemyOzette_SealTurnToward          FUN_overlay_25__02198d6c
#define EnemyOzette_SealReleaseAttackFx     FUN_overlay_25__02198e7c
#define EnemyOzette_SealDispatchPacket      FUN_overlay_25__02198e9c
#define EnemyOzette_SealPacketNoOp          FUN_overlay_25__02198ee0
#define EnemyOzette_SealAiCtor              FUN_overlay_25__02198ee4
#define EnemyOzette_SealSpawnStateCtor      FUN_overlay_25__02198f84
#define EnemyOzette_SealIdleStateCtor       FUN_overlay_25__02198f98
#define EnemyOzette_SealChaseStateCtor      FUN_overlay_25__02198fac
#define EnemyOzette_SealSpinDashStateCtor   FUN_overlay_25__02198fc0
#define EnemyOzette_SealBreathStateCtor     FUN_overlay_25__02198fd4
#define EnemyOzette_SealFlinchStateCtor     FUN_overlay_25__02198fe8
#define EnemyOzette_SealDeathStateCtor      FUN_overlay_25__02198ffc
#define EnemyOzette_SealAiDtor              FUN_overlay_25__02199010
#define EnemyOzette_SealAiDeletingDtor      FUN_overlay_25__021990a4
#define EnemyOzette_SealAiUpdate            FUN_overlay_25__02199140
#define EnemyOzette_SealAiOnHit             FUN_overlay_25__02199290
#define EnemyOzette_SealAiOnDeath           FUN_overlay_25__021992b0
#define EnemyOzette_SealAiGetTargetPos      FUN_overlay_25__021992c4
#define EnemyOzette_SealAiGetInitialState   FUN_overlay_25__021992dc
#define EnemyOzette_SealSpawnEnter          FUN_overlay_25__021992e0
#define EnemyOzette_SealSpawnUpdate         FUN_overlay_25__02199304
#define EnemyOzette_SealSpawnDelDtor        FUN_overlay_25__02199330
#define EnemyOzette_SealChaseEnter          FUN_overlay_25__0219933c
#define EnemyOzette_SealChaseUpdate         FUN_overlay_25__02199358
#define EnemyOzette_SealChaseDelDtor        FUN_overlay_25__02199540
#define EnemyOzette_SealFlinchEnter         FUN_overlay_25__0219954c
#define EnemyOzette_SealFlinchUpdate        FUN_overlay_25__02199560
#define EnemyOzette_SealFlinchDelDtor       FUN_overlay_25__02199580
#define EnemyOzette_SealDeathEnter          FUN_overlay_25__0219958c
#define EnemyOzette_SealDeathUpdate         FUN_overlay_25__021995b4
#define EnemyOzette_SealDeathDelDtor        FUN_overlay_25__02199610
#define EnemyOzette_SealBreathEnter         FUN_overlay_25__0219961c
#define EnemyOzette_SealBreathUpdate        FUN_overlay_25__02199638
#define EnemyOzette_SealBreathDelDtor       FUN_overlay_25__021996a8
#define EnemyOzette_SealSpinDashEnter       FUN_overlay_25__021996b4
#define EnemyOzette_SealSpinDashUpdate      FUN_overlay_25__021996d4
#define EnemyOzette_SealSpinDashDelDtor     FUN_overlay_25__0219981c

/* ---- ov025 function bridges: Frog (Bolix / Goldix) ---- */
#define EnemyOzette_FrogCtor                FUN_overlay_25__02199828
#define EnemyOzette_FrogDtor                FUN_overlay_25__021998ac
#define EnemyOzette_FrogDeletingDtor        FUN_overlay_25__021998e8
#define EnemyOzette_FrogCreateAi            FUN_overlay_25__02199948
#define EnemyOzette_FrogFireSpit            FUN_overlay_25__0219995c
#define EnemyOzette_FrogStartHop            FUN_overlay_25__02199afc
#define EnemyOzette_FrogStepHop             FUN_overlay_25__02199c68
#define EnemyOzette_FrogResetHopVel         FUN_overlay_25__02199ca4
#define EnemyOzette_FrogUpdateSpit          FUN_overlay_25__02199cb8
#define EnemyOzette_FrogCalcHeadingDiff     FUN_overlay_25__02199e58
#define EnemyOzette_FrogTurnToward          FUN_overlay_25__02199ebc
#define EnemyOzette_FrogDispatchPacket      FUN_overlay_25__02199fe0
#define EnemyOzette_FrogPacketNoOp          FUN_overlay_25__0219a024
#define EnemyOzette_FrogAiCtor              FUN_overlay_25__0219a028
#define EnemyOzette_FrogSpawnStateCtor      FUN_overlay_25__0219a0d8
#define EnemyOzette_FrogDecideStateCtor     FUN_overlay_25__0219a0ec
#define EnemyOzette_FrogFlinchStateCtor     FUN_overlay_25__0219a100
#define EnemyOzette_FrogDeathStateCtor      FUN_overlay_25__0219a114
#define EnemyOzette_FrogSpitStateCtor       FUN_overlay_25__0219a128
#define EnemyOzette_FrogTongueStateCtor     FUN_overlay_25__0219a13c
#define EnemyOzette_FrogHopStateCtor        FUN_overlay_25__0219a150
#define EnemyOzette_FrogTurnStateCtor       FUN_overlay_25__0219a164
#define EnemyOzette_FrogAiDtor              FUN_overlay_25__0219a178
#define EnemyOzette_FrogAiDeletingDtor      FUN_overlay_25__0219a220
#define EnemyOzette_FrogAiUpdate            FUN_overlay_25__0219a2cc
#define EnemyOzette_FrogAiOnHit             FUN_overlay_25__0219a34c
#define EnemyOzette_FrogAiOnDeath           FUN_overlay_25__0219a360
#define EnemyOzette_FrogAiGetTargetPos      FUN_overlay_25__0219a3f0
#define EnemyOzette_FrogAiGetInitialState   FUN_overlay_25__0219a3fc
#define EnemyOzette_FrogSpawnEnter          FUN_overlay_25__0219a400
#define EnemyOzette_FrogSpawnUpdate         FUN_overlay_25__0219a424
#define EnemyOzette_FrogSpawnDelDtor        FUN_overlay_25__0219a464
#define EnemyOzette_FrogDecideEnter         FUN_overlay_25__0219a470
#define EnemyOzette_FrogDecideUpdate        FUN_overlay_25__0219a4c8
#define EnemyOzette_FrogDecideDelDtor       FUN_overlay_25__0219a704
#define EnemyOzette_FrogFlinchEnter         FUN_overlay_25__0219a710
#define EnemyOzette_FrogFlinchUpdate        FUN_overlay_25__0219a724
#define EnemyOzette_FrogFlinchDelDtor       FUN_overlay_25__0219a744
#define EnemyOzette_FrogDeathEnter          FUN_overlay_25__0219a750
#define EnemyOzette_FrogDeathUpdate         FUN_overlay_25__0219a778
#define EnemyOzette_FrogDeathDelDtor        FUN_overlay_25__0219a7e8
#define EnemyOzette_FrogTongueEnter         FUN_overlay_25__0219a7f4
#define EnemyOzette_FrogTongueUpdate        FUN_overlay_25__0219a808
#define EnemyOzette_FrogTongueDelDtor       FUN_overlay_25__0219a82c
#define EnemyOzette_FrogSpitEnter           FUN_overlay_25__0219a838
#define EnemyOzette_FrogSpitUpdate          FUN_overlay_25__0219a864
#define EnemyOzette_FrogSpitDelDtor         FUN_overlay_25__0219a8b0
#define EnemyOzette_FrogHopEnter            FUN_overlay_25__0219a8bc
#define EnemyOzette_FrogHopUpdate           FUN_overlay_25__0219a8d0
#define EnemyOzette_FrogHopDelDtor          FUN_overlay_25__0219a8f4
#define EnemyOzette_FrogTurnEnter           FUN_overlay_25__0219a900
#define EnemyOzette_FrogTurnUpdate          FUN_overlay_25__0219a930
#define EnemyOzette_FrogTurnDelDtor         FUN_overlay_25__0219a978

/* ---- ov025 function bridges: Static parameter initializers ---- */
#define EnemyOzette_InitRocOrbitRadii       FUN_overlay_25__0219a990
#define EnemyOzette_InitRocSpeedParams      FUN_overlay_25__0219a9b4
#define EnemyOzette_InitRocSpawnParams      FUN_overlay_25__0219aa18
#define EnemyOzette_InitSealFxOffset        FUN_overlay_25__0219aa3c
#define EnemyOzette_InitSealAttackRange     FUN_overlay_25__0219aa50
#define EnemyOzette_InitSealChaseStopRange  FUN_overlay_25__0219aa70
#define EnemyOzette_InitFrogSpitParams      FUN_overlay_25__0219aa90
#define EnemyOzette_InitFrogAttackRanges    FUN_overlay_25__0219aae8

/* ---- ov025 global data bridges ---- */
#define g_EnemyOzette_SpitForwardUnit       DAT_overlay_25__0219a984
#define g_EnemyOzette_RocFlinchVtable       DAT_overlay_25__0219ab68
#define g_EnemyOzette_RocDeathVtable        DAT_overlay_25__0219ab84
#define g_EnemyOzette_RocOrbitOuterRadius   DAT_overlay_25__0219ab98
#define g_EnemyOzette_RocOrbitRadiiArr      G_overlay_25__0219ab98
#define g_EnemyOzette_RocOrbitInnerRadius   DAT_overlay_25__0219ab9c
#define g_EnemyOzette_RocCircleVtable       DAT_overlay_25__0219aba8
#define g_EnemyOzette_RocHoverVtable        DAT_overlay_25__0219abc4
#define g_EnemyOzette_RocMinSpeed           DAT_overlay_25__0219abd8
#define g_EnemyOzette_RocRareMaxSpeed       DAT_overlay_25__0219abdc
#define g_EnemyOzette_RocNormalMaxSpeed     DAT_overlay_25__0219abe0
#define g_EnemyOzette_RocDecelRate          DAT_overlay_25__0219abe4
#define g_EnemyOzette_RocAccelRate          DAT_overlay_25__0219abe8
#define g_EnemyOzette_RocSpeedParam5        DAT_overlay_25__0219abec
#define g_EnemyOzette_RocSpeedParam6        DAT_overlay_25__0219abf0
#define g_EnemyOzette_RocActorVtable        DAT_overlay_25__0219abfc
#define g_EnemyOzette_RocAiVtable           DAT_overlay_25__0219ac58
#define g_EnemyOzette_RocSpawnTimer         DAT_overlay_25__0219ac74
#define g_EnemyOzette_RocSpawnDescentRate   DAT_overlay_25__0219ac78
#define g_EnemyOzette_RocSpawnVtable        DAT_overlay_25__0219ac84
#define g_EnemyOzette_RocAttackVtable       DAT_overlay_25__0219aca0
#define g_EnemyOzette_SealIdleVtable        DAT_overlay_25__0219acbc
#define g_EnemyOzette_SealFxSideOffset      DAT_overlay_25__0219acd0
#define g_EnemyOzette_SealActorVtable       DAT_overlay_25__0219acdc
#define g_EnemyOzette_SealPacketTable       DAT_overlay_25__0219ad30
#define g_EnemyOzette_SealAttackRange       DAT_overlay_25__0219ad38
#define g_EnemyOzette_SealAttackRangeSq     DAT_overlay_25__0219ad3c
#define g_EnemyOzette_SealAiVtable          DAT_overlay_25__0219ad48
#define g_EnemyOzette_SealSpawnVtable       DAT_overlay_25__0219ad6c
#define g_EnemyOzette_SealChaseStopRangeSq  DAT_overlay_25__0219ad80
#define g_EnemyOzette_SealChaseStopRange    DAT_overlay_25__0219ad84
#define g_EnemyOzette_SealChaseVtable       DAT_overlay_25__0219ad90
#define g_EnemyOzette_SealFlinchVtable      DAT_overlay_25__0219adac
#define g_EnemyOzette_SealDeathVtable       DAT_overlay_25__0219adc8
#define g_EnemyOzette_SealBreathVtable      DAT_overlay_25__0219ade4
#define g_EnemyOzette_SealSpinDashVtable    DAT_overlay_25__0219ae00
#define g_EnemyOzette_FrogHopStartFrame     DAT_overlay_25__0219ae14
#define g_EnemyOzette_FrogSpitGravity       DAT_overlay_25__0219ae18
#define g_EnemyOzette_FrogSpitSpeed         DAT_overlay_25__0219ae1c
#define g_EnemyOzette_FrogSpitUpVel         DAT_overlay_25__0219ae20
#define g_EnemyOzette_FrogHopDist           DAT_overlay_25__0219ae24
#define g_EnemyOzette_FrogHopEndFrame       DAT_overlay_25__0219ae28
#define g_EnemyOzette_FrogActorVtable       DAT_overlay_25__0219ae34
#define g_EnemyOzette_FrogPacketTable       DAT_overlay_25__0219ae88
#define g_EnemyOzette_FrogAiVtable          DAT_overlay_25__0219ae98
#define g_EnemyOzette_FrogSpawnVtable       DAT_overlay_25__0219aebc
#define g_EnemyOzette_FrogTongueRangeSq     DAT_overlay_25__0219aed0
#define g_EnemyOzette_FrogTongueRange       DAT_overlay_25__0219aed4
#define g_EnemyOzette_FrogSpitRangeSq       DAT_overlay_25__0219aed8
#define g_EnemyOzette_FrogSpitRange         DAT_overlay_25__0219aedc
#define g_EnemyOzette_FrogDecideVtable      DAT_overlay_25__0219aee8
#define g_EnemyOzette_FrogFlinchVtable      DAT_overlay_25__0219af04
#define g_EnemyOzette_FrogDeathVtable       DAT_overlay_25__0219af20
#define g_EnemyOzette_FrogTongueVtable      DAT_overlay_25__0219af3c
#define g_EnemyOzette_FrogSpitVtable        DAT_overlay_25__0219af58
#define g_EnemyOzette_FrogHopVtable         DAT_overlay_25__0219af74
#define g_EnemyOzette_FrogTurnVtable        DAT_overlay_25__0219af90

/* ---- ARM9 global declarations ---- */
extern unsigned char        g_EnemyOzette_StaticFxInitThumb[];
extern unsigned char        g_EnemyOzette_GetActorPosThumb[];
extern const short          g_EnemyOzette_SinCosTable[];
extern unsigned char        g_EnemyOzette_StateBaseVtable[];
extern EnemyOzetteVec3Box   g_EnemyOzette_ZeroVec3;
#if defined(OV025_ZERO_FX_VOLATILE)
extern OvVs32               g_EnemyOzette_ZeroFx;
#elif !defined(OV025_ZERO_FX_FIXED)
extern int                  g_EnemyOzette_ZeroFx;
#endif
extern void                *g_EnemyOzette_EntityRegistry;
extern unsigned long long   g_EnemyOzette_RngState[3];

/* ---- ov025 global declarations ---- */
extern const EnemyOzetteVec3 g_EnemyOzette_SpitForwardUnit;
extern unsigned char g_EnemyOzette_RocFlinchVtable[];
extern unsigned char g_EnemyOzette_RocDeathVtable[];
#ifndef OV025_ROC_ORBIT_FIXED
extern unsigned char g_EnemyOzette_RocOrbitOuterRadius[];
extern unsigned char g_EnemyOzette_RocOrbitInnerRadius[];
#endif
extern unsigned char g_EnemyOzette_RocCircleVtable[];
extern unsigned char g_EnemyOzette_RocHoverVtable[];
#ifdef OV025_ROC_SPEED_VOLATILE_ARR
extern OvVs32        g_EnemyOzette_RocMinSpeed[];
#else
extern int           g_EnemyOzette_RocMinSpeed;
extern int           g_EnemyOzette_RocRareMaxSpeed;
extern int           g_EnemyOzette_RocNormalMaxSpeed;
extern int           g_EnemyOzette_RocDecelRate;
extern int           g_EnemyOzette_RocAccelRate;
extern int           g_EnemyOzette_RocSpeedParam5;
extern int           g_EnemyOzette_RocSpeedParam6;
#endif
extern unsigned char g_EnemyOzette_RocActorVtable[];
extern unsigned char g_EnemyOzette_RocAiVtable[];
extern int           g_EnemyOzette_RocSpawnTimer;
extern int           g_EnemyOzette_RocSpawnDescentRate;
extern unsigned char g_EnemyOzette_RocSpawnVtable[];
extern unsigned char g_EnemyOzette_RocAttackVtable[];
extern unsigned char g_EnemyOzette_SealIdleVtable[];
extern int           g_EnemyOzette_SealFxSideOffset;
extern unsigned char g_EnemyOzette_SealActorVtable[];
extern int           g_EnemyOzette_SealAttackRange[];
extern int           g_EnemyOzette_SealAttackRangeSq[];
extern unsigned char g_EnemyOzette_SealAiVtable[];
extern unsigned char g_EnemyOzette_SealSpawnVtable[];
extern int           g_EnemyOzette_SealChaseStopRangeSq;
extern int           g_EnemyOzette_SealChaseStopRange;
extern unsigned char g_EnemyOzette_SealChaseVtable[];
extern unsigned char g_EnemyOzette_SealFlinchVtable[];
extern unsigned char g_EnemyOzette_SealDeathVtable[];
extern unsigned char g_EnemyOzette_SealBreathVtable[];
extern unsigned char g_EnemyOzette_SealSpinDashVtable[];
extern int           g_EnemyOzette_FrogHopStartFrame[];
extern int           g_EnemyOzette_FrogSpitGravity;
extern int           g_EnemyOzette_FrogSpitSpeed;
extern int           g_EnemyOzette_FrogSpitUpVel;
extern int           g_EnemyOzette_FrogHopDist;
extern int           g_EnemyOzette_FrogHopEndFrame;
extern unsigned char g_EnemyOzette_FrogActorVtable[];
extern unsigned char g_EnemyOzette_FrogAiVtable[];
extern unsigned char g_EnemyOzette_FrogSpawnVtable[];
extern int           g_EnemyOzette_FrogTongueRangeSq[];
extern int           g_EnemyOzette_FrogTongueRange[];
extern int           g_EnemyOzette_FrogSpitRangeSq[];
extern int           g_EnemyOzette_FrogSpitRange[];
extern unsigned char g_EnemyOzette_FrogDecideVtable[];
extern unsigned char g_EnemyOzette_FrogFlinchVtable[];
extern unsigned char g_EnemyOzette_FrogDeathVtable[];
extern unsigned char g_EnemyOzette_FrogTongueVtable[];
extern unsigned char g_EnemyOzette_FrogSpitVtable[];
extern unsigned char g_EnemyOzette_FrogHopVtable[];
extern unsigned char g_EnemyOzette_FrogTurnVtable[];

/* ---- ARM9 function prototypes (with optional ARM-mode BLX wrappers) ---- */
#ifdef OV025_ARM_MTX_MEM
#pragma thumb off
extern void           FbMem_ZeroBytes(void *, unsigned int);
extern void           NITRO_V4_MtxMultVec43(const EnemyOzetteVec3 *, const EnemyOzetteMtx43 *, EnemyOzetteVec3 *);
extern void           FbMtx33_MultVec(const EnemyOzetteVec3 *, const EnemyOzetteMtx33 *, EnemyOzetteVec3 *);
extern unsigned short FX_AcosIdx(int);
#pragma thumb on
#else
extern void           FbMem_ZeroBytes(void *, unsigned int);
extern void           NITRO_V4_MtxMultVec43(const EnemyOzetteVec3 *, const EnemyOzetteMtx43 *, EnemyOzetteVec3 *);
extern void           FbMtx33_MultVec(const EnemyOzetteVec3 *, const EnemyOzetteMtx33 *, EnemyOzetteVec3 *);
#ifdef OV025_ARM_ACOS
#pragma thumb off
extern unsigned short FX_AcosIdx(int);
#pragma thumb on
#else
extern unsigned short FX_AcosIdx(int);
#endif
#endif

extern void           vec3_copy(EnemyOzetteVec3 *, const EnemyOzetteVec3 *);
extern void          *FieldActorMgr_FindSlot(void *, int);
extern void          *EnemyActor_Ctor(void *, unsigned int, int);
extern void           vec3_set(void *, int, int, int);
extern void          *StageActor_BaseDtorV5(void *);
extern unsigned int   FieldRand_Mod(int);
extern void           G10_Vec3Sub(EnemyOzetteVec3 *, const EnemyOzetteVec3 *, const EnemyOzetteVec3 *);
extern void           G8Vec3_NormalizeInPlace(EnemyOzetteVec3 *);
extern void           G8EnemyActor_SetPos(void *, const void *);
extern void           G10_Vec3AddInPlace(EnemyOzetteVec3 *, EnemyOzetteVec3 *);
extern int            G8EnemyActor_GetSpeed(void *);
extern void          *G9Actor_GetModelSlot(void *, int);
extern void           StageActor_LockFxBit(void *, int);
extern void           G8EnemyActor_GetForward(void *, EnemyOzetteVec3 *);
extern unsigned int   StageActor_RandRange(void *, unsigned int);
extern int            EnemyAI_FindNearestTarget(void *, const void *);
extern void           G10_Vec3Length(int *, const EnemyOzetteVec3 *);
extern int            StageQuest_GetDifficulty(void *);
extern void          *StageStateHost_CtorA(void *);
extern void          *StageStateHost_DtorB(void *);
extern void           StageStateMachine_QueueNext(void *, void *);
extern void           StageStateMachine_QueueDefault(void *);
extern void          *ActorReg_GetPlayer(void *);
extern void           StageEvent_StartTrack(void *, int, int, int, int);
extern int            StageEvent_IsTrackEmpty(void *, int);
extern int            G10_ModelGetJointTransform(void *, int, void *, void *);
extern void           Upper4_StaticFxParam_Init(void *, unsigned int);
extern void           ModelPartList_SetPartVisible(void *, int, int);
extern void           G9EnemyPart_SetHitFlag(void *, int, int);
extern void           ColliderList_SetSlotActive(void *, int, int);
extern void           EffectNode_RefreshTransform(void *);
extern void           StageVec3_NormalizeHw(EnemyOzetteVec3 *, EnemyOzetteVec3 *);
extern unsigned short AT1_FX_Atan2Idx(int, int);
extern int            EffectPool_AllocSlot(void *, int, int, int);
extern void           ColliderPool_ReleaseSlot(void *, int);
extern void           ColliderPool_SetSlotPos(void *, int, EnemyOzetteVec3 *);
extern int            ColliderPool_GetSlotState(void *, int);
extern int            FieldPropMgr_SpawnActor(void *, int, int, int);
extern void          *HandleTable_ResolveObject(void *, int);
extern void           FieldHandleTable_ReleaseEntry(void *, int);
extern int            HandleTable_IsEmpty(void *);
extern int            G10_ActorGetWorldPos(unsigned int, void *);
extern void           CurveVec3_ScaleFx32(void *, const void *, const int *);
extern void          *psz_new(unsigned int);
extern void           psz_delete(void *);
extern void           Math_RotateVecY(EnemyOzetteVec3 *, unsigned short);
extern void           Fx32_MulToDst(void *, const void *, const void *);
extern void           Fx32_DivPtr(int *, const int *, const int *);
extern void           BattleKnockback_ScaleValue(void *, const void *);

/* ---- ov025 function prototypes (OV_SELF guarded for mwccarm C99) ---- */
#ifndef OV_SELF_021982E0
extern void *EnemyOzette_RocCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198474
extern void EnemyOzette_RocAccelerate(void *);
#endif
#ifndef OV_SELF_021984D0
extern unsigned short EnemyOzette_RocCalcHeadingDiff(void *, const EnemyOzetteVec3 *);
#endif
#ifndef OV_SELF_02198520
extern unsigned short EnemyOzette_RocTurnToward(void *, const void *, int, unsigned short);
#endif
#ifndef OV_SELF_021985F4
extern void *EnemyOzette_RocAiCtor(void *);
#endif
#ifndef OV_SELF_02198680
extern void *EnemyOzette_RocSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198694
extern void *EnemyOzette_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_021986A4
extern void *EnemyOzette_RocFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_021986B8
extern void *EnemyOzette_RocDeathStateCtor(void *);
#endif
#ifndef OV_SELF_021986CC
extern void *EnemyOzette_RocHoverStateCtor(void *);
#endif
#ifndef OV_SELF_021986E0
extern void *EnemyOzette_RocCircleStateCtor(void *);
#endif
#ifndef OV_SELF_021986F4
extern void *EnemyOzette_RocAttackStateCtor(void *);
#endif
#ifndef OV_SELF_0219893C
extern int EnemyOzette_RocAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_02198B90
extern void *EnemyOzette_SealCtor(void *, unsigned int, int);
#endif
#ifndef OV_SELF_02198D6C
extern unsigned int EnemyOzette_SealTurnToward(void *, const void *);
#endif
#ifndef OV_SELF_02198E7C
extern void EnemyOzette_SealReleaseAttackFx(void *);
#endif
#ifndef OV_SELF_02198EE4
extern void *EnemyOzette_SealAiCtor(void *);
#endif
#ifndef OV_SELF_02198F84
extern void *EnemyOzette_SealSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198F98
extern void *EnemyOzette_SealIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02198FAC
extern void *EnemyOzette_SealChaseStateCtor(void *);
#endif
#ifndef OV_SELF_02198FC0
extern void *EnemyOzette_SealSpinDashStateCtor(void *);
#endif
#ifndef OV_SELF_02198FD4
extern void *EnemyOzette_SealBreathStateCtor(void *);
#endif
#ifndef OV_SELF_02198FE8
extern void *EnemyOzette_SealFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02198FFC
extern void *EnemyOzette_SealDeathStateCtor(void *);
#endif
#ifndef OV_SELF_021992C4
extern int EnemyOzette_SealAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_02199E58
extern unsigned short EnemyOzette_FrogCalcHeadingDiff(void *, const EnemyOzetteVec3 *);
#endif
#ifndef OV_SELF_02199EBC
extern unsigned int EnemyOzette_FrogTurnToward(void *, const void *, int, int);
#endif
#ifndef OV_SELF_0219A028
extern void *EnemyOzette_FrogAiCtor(void *);
#endif
#ifndef OV_SELF_0219A0D8
extern void *EnemyOzette_FrogSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219A0EC
extern void *EnemyOzette_FrogDecideStateCtor(void *);
#endif
#ifndef OV_SELF_0219A100
extern void *EnemyOzette_FrogFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219A114
extern void *EnemyOzette_FrogDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219A128
extern void *EnemyOzette_FrogSpitStateCtor(void *);
#endif
#ifndef OV_SELF_0219A13C
extern void *EnemyOzette_FrogTongueStateCtor(void *);
#endif
#ifndef OV_SELF_0219A150
extern void *EnemyOzette_FrogHopStateCtor(void *);
#endif
#ifndef OV_SELF_0219A164
extern void *EnemyOzette_FrogTurnStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3F0
extern int EnemyOzette_FrogAiGetTargetPos(void *, void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
struct EnemyOzetteFixed {
    int value;
    inline int operator>(const EnemyOzetteFixed &other) const { if (value > other.value) return 1; return 0; }
    inline int operator>=(const EnemyOzetteFixed &other) const { if (value >= other.value) return 1; return 0; }
};

struct EnemyOzetteVec3Cpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyOzetteVec3Cpp() {}
    inline EnemyOzetteVec3Cpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

struct EnemyOzetteRocCircleState {
    int                  vtable;
    EnemyOzetteRocActor *actor;
    EnemyOzetteRocAi    *ai_ctrl;
    EnemyOzetteFixed     timer;
    int                  orbit_dir;
};

struct EnemyOzetteFrogHopObj {
    int             pad_00[14];
    EnemyOzetteVec3 pos;
    int             pad_44[36];
    int             hop_x;
    int             hop_y;
    int             hop_z;
    const EnemyOzetteVec3 &get_pos() const { return pos; }
};

class EnemyOzettePacketScope {};
typedef void (EnemyOzettePacketScope::*EnemyOzettePacketAction)(const signed char *);

extern "C" {
extern EnemyOzetteVec3Cpp Vec3Fx_CopyNormalize(const EnemyOzetteVec3Cpp &);
extern EnemyOzettePacketAction g_EnemyOzette_SealPacketTable[];
extern EnemyOzettePacketAction g_EnemyOzette_FrogPacketTable[];
#ifdef OV025_ROC_ORBIT_FIXED
extern EnemyOzetteFixed g_EnemyOzette_RocOrbitOuterRadius;
extern EnemyOzetteFixed g_EnemyOzette_RocOrbitInnerRadius;
extern EnemyOzetteFixed g_EnemyOzette_RocOrbitRadiiArr[];
#endif
#ifdef OV025_ZERO_FX_FIXED
extern EnemyOzetteFixed g_EnemyOzette_ZeroFx;
#endif
}
#endif

#endif /* PSZ_OV025_H */
