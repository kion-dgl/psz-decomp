/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov024 (EnemyGurhacia -- Gurhacia Valley enemy actors, AI state
 * machines, and attacks: Snake [Garapython/Garahadan], Lion [Helion/Blaze Helion],
 * Lizard [Ghowl], Vulture [Vulkure], and Hyena [Korse/Akorse]).
 */
#ifndef PSZ_OV024_H
#define PSZ_OV024_H

#include "psz_ov_common.h"

#ifdef __cplusplus
struct EnemyGurhaciaCppVec {
    union {
        struct {
            int x;
            int y;
            int z;
        };
        int w[3];
    };
    inline EnemyGurhaciaCppVec() {}
    inline EnemyGurhaciaCppVec(int ax, int ay, int az) { set(ax, ay, az); }
    inline void set(int ax, int ay, int az) { x = ax; y = ay; z = az; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

class EnemyGurhaciaLionDispatch {};
typedef void (EnemyGurhaciaLionDispatch::*EnemyGurhaciaLionPacketAction)(const signed char *);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum EnemyGurhaciaBoolEnum {
    ENEMY_GURHACIA_FALSE = 0,
    ENEMY_GURHACIA_TRUE  = 1
} EnemyGurhaciaBoolEnum;

#define OV024_ENUM_BOOL(cond)           ((cond) ? ENEMY_GURHACIA_TRUE : ENEMY_GURHACIA_FALSE)
#define OV024_IS_TRUE(cond)             (OV024_ENUM_BOOL(cond) != 0)
#define OV024_IS_FALSE(cond)            (OV024_ENUM_BOOL(cond) == 0)
#define OV024_NONZERO(val)              ((val) != 0)
#define OV024_IS_ZERO_TEST(val)         (OV_BOOL_TEST((val) != 0) == 0)
#define OV024_FX_MUL(a, b)              ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV024_FX_MUL_U16(a, b)          ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV024_FX_MUL_U32(a, b)          ((unsigned int)(((long long)(a) * (b) + 2048) >> 12))
#define OV024_FX_SQ(v)                  ((int)(((long long)(v) * (v) + 0x800) >> 12))
#define OV024_FX_SQ_U32(v)              ((unsigned int)(((long long)(v) * (v) + 2048) >> 12))
#define OV024_SINCOS_IDX(yaw)           (((int)(yaw) >> 4) * 2)
#define OV024_VOLATILE_S32(expr)        (*(OvVs32 *)&(expr))
#define OV024_VCALL4_RELEASE(obj)       (((EnemyGurhaciaReleaseFn)(*(unsigned int **)(obj))[4])(obj))

typedef void (*EnemyGurhaciaReleaseFn)(void *);
typedef void (*EnemyGurhaciaStaticFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyGurhaciaGetActorVecFn)(int, void *);
typedef void (*EnemyGurhaciaSetGuardFlagFn)(void *, int, int);
typedef void (*EnemyGurhaciaQueueNextFn)(void *, void *);
typedef void (*EnemyGurhaciaLionSyncTargetFn)(void *, int);

#define OV024_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyGurhaciaStaticFxInitFn)((unsigned int)(g_EnemyGurhacia_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV024_CALL_GET_ACTOR_POS(id, out) \
    (((EnemyGurhaciaGetActorVecFn)((unsigned int)(g_EnemyGurhacia_GetActorPosThumb) + 0u))((id), (out)))
#define OV024_CALL_GET_ACTOR_VEL(id, out) \
    (((EnemyGurhaciaGetActorVecFn)((unsigned int)(g_EnemyGurhacia_GetActorVelThumb) + 0u))((id), (out)))
#define OV024_CALL_SET_GUARD_FLAG(actor, part, flag) \
    (((EnemyGurhaciaSetGuardFlagFn)((unsigned int)(g_EnemyGurhacia_SetGuardFlagThumb) + 0u))((actor), (part), (flag)))
#define OV024_CALL_QUEUE_NEXT_STATE(ai, st) \
    (((EnemyGurhaciaQueueNextFn)((unsigned int)(g_EnemyGurhacia_QueueNextThumb) + 0u))((ai), (st)))
#define OV024_CALL_LION_SET_SYNCED_TARGET(ai, id) \
    (((EnemyGurhaciaLionSyncTargetFn)((unsigned int)(g_EnemyGurhacia_LionSetSyncedTargetThumb) + 0u))((ai), (id)))

#define OV024_RNG_ADVANCE(next_var) \
    do { \
        (next_var) = g_EnemyGurhacia_FieldRng[1] * g_EnemyGurhacia_FieldRng[0] + g_EnemyGurhacia_FieldRng[2]; \
        g_EnemyGurhacia_FieldRng[0] = (next_var); \
    } while (0)
#define OV024_RNG_BOUND(next_var, bound) \
    ((unsigned int)((((next_var) >> 32) * (unsigned long long)(bound)) >> 32))

/* ---- EnemyGurhacia tuning & ABI constants ---- */
#define ENEMY_GURHACIA_FX_ONE               0x1000
#define ENEMY_GURHACIA_FX_HALF              0x800
#define ENEMY_GURHACIA_ANGLE_QUARTER        0x4000u
#define ENEMY_GURHACIA_ANGLE_HALF           0x8000u
#define ENEMY_GURHACIA_ANGLE_FULL           0x10000u
#define ENEMY_GURHACIA_HANDLE_NONE          (-1)
#define ENEMY_GURHACIA_HANDLE_NONE_U        (~0u)
#define ENEMY_GURHACIA_FLAG_DEAD_DONE       0x10000u

#define ENEMY_GURHACIA_SNAKE_ACTOR_SIZE     216u
#define ENEMY_GURHACIA_SNAKE_AI_SIZE        0x5cu
#define ENEMY_GURHACIA_LION_ACTOR_SIZE      228u
#define ENEMY_GURHACIA_LION_AI_SIZE         0x70u
#define ENEMY_GURHACIA_LIZARD_ACTOR_SIZE    220u
#define ENEMY_GURHACIA_LIZARD_AI_SIZE       0x50u
#define ENEMY_GURHACIA_VULTURE_ACTOR_SIZE   216u
#define ENEMY_GURHACIA_VULTURE_AI_SIZE      0x4cu
#define ENEMY_GURHACIA_HYENA_ACTOR_SIZE     0xd8u
#define ENEMY_GURHACIA_HYENA_AI_SIZE        0x54u

/* ---- Core math, packet, and actor structures ---- */
typedef struct EnemyGurhaciaVec3 {
    int x;
    int y;
    int z;
} EnemyGurhaciaVec3;

typedef struct EnemyGurhaciaVec3U {
    unsigned int x;
    unsigned int y;
    unsigned int z;
} EnemyGurhaciaVec3U;

typedef struct EnemyGurhaciaMtx33 {
    int m[9];
} EnemyGurhaciaMtx33;

typedef struct EnemyGurhaciaMtx43 {
    int m[12];
} EnemyGurhaciaMtx43;

typedef struct EnemyGurhaciaConeQuery {
    int              target;
    int              min_dist_sq;
    int              max_dist_sq;
    EnemyGurhaciaVec3 position;
    unsigned short   yaw;
    unsigned short   span;
    unsigned int     flags;
} EnemyGurhaciaConeQuery;

typedef struct EnemyGurhaciaProjDesc {
    unsigned short    ids[7];
    int               a16;
    int               a20;
    int               rate;
    unsigned int      flags;
    EnemyGurhaciaVec3 position;
    EnemyGurhaciaVec3 scale;
    short             rotation[4];
    int               v64;
    int               v68;
    int               v72;
    int               v76;
    int               v80;
    int               kind;
    int               owner;
    int               v92;
    int               v96;
} EnemyGurhaciaProjDesc;

typedef struct EnemyGurhaciaTargetSyncMsg {
    OvVu8         length;
    OvVu8         zero;
    OvVu8         type;
    OvVu8         reserved;
    int           sender;
    OvVu8         opcode;
    unsigned char padding[3];
    OvVs32        value;
} EnemyGurhaciaTargetSyncMsg;

typedef struct EnemyGurhaciaPlayerActor {
    unsigned char     pad_00[0x9c];
    EnemyGurhaciaVec3 pos;
} EnemyGurhaciaPlayerActor;

typedef struct EnemyGurhaciaActorCommon {
    void             *vtable;
    unsigned char     pad_04[0x08];
    int               actor_id;
    void             *ai_ctrl;
    unsigned char     pad_14[0x04];
    short             max_hp;
    short             pad_1a;
    unsigned char     pad_1c[0x1c];
    EnemyGurhaciaVec3 pos;
    unsigned short    yaw;
    unsigned short    pad_46;
    unsigned char     pad_48[0x1c];
    int               status_sub;
    unsigned char     pad_68[0x2c];
    unsigned int      actor_flags;
    unsigned char     pad_98[0x3c];
    unsigned int      ext_flags;
    int               ext_extra;
} EnemyGurhaciaActorCommon;

typedef struct EnemyGurhaciaLionActor {
    void             *vtable;
    unsigned char     pad_04[0x08];
    int               actor_id;
    void             *ai_ctrl;
    unsigned char     pad_14[0x04];
    short             max_hp;
    short             pad_1a;
    unsigned char     pad_1c[0x1c];
    EnemyGurhaciaVec3 pos;
    unsigned short    yaw;
    unsigned short    pad_46;
    unsigned char     pad_48[0x1c];
    int               status_sub;
    unsigned char     pad_68[0x2c];
    unsigned int      actor_flags;
    unsigned char     pad_98[0x3c];
    int               recoil_timer;
    EnemyGurhaciaVec3 recoil_vel;
} EnemyGurhaciaLionActor;

typedef struct EnemyGurhaciaStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} EnemyGurhaciaStateBase;

typedef struct EnemyGurhaciaTimerState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   value;
} EnemyGurhaciaTimerState;

typedef struct EnemyGurhaciaTwoStepState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
    int   aux;
} EnemyGurhaciaTwoStepState;

typedef struct EnemyGurhaciaLionIdleState {
    void             *vtable;
    void             *actor;
    void             *ai_ctrl;
    int               step_count;
    EnemyGurhaciaVec3 forward_step;
} EnemyGurhaciaLionIdleState;

typedef struct EnemyGurhaciaLizardMoveState {
    void  *vtable;
    void  *actor;
    void  *ai_ctrl;
    int    move_speed;
    short  turn_rate;
    short  pad_12;
} EnemyGurhaciaLizardMoveState;

typedef struct EnemyGurhaciaLizardAttackState {
    void             *vtable;
    void             *actor;
    void             *ai_ctrl;
    EnemyGurhaciaVec3 vel;
} EnemyGurhaciaLizardAttackState;

typedef struct EnemyGurhaciaDualVecState {
    void             *vtable;
    void             *actor;
    void             *ai_ctrl;
    EnemyGurhaciaVec3 move_vel;
    EnemyGurhaciaVec3 turn_vel;
} EnemyGurhaciaDualVecState;

typedef struct EnemyGurhaciaVultureRetreatState {
    void             *vtable;
    void             *actor;
    void             *ai_ctrl;
    int               phase;
    EnemyGurhaciaVec3 retreat_vel;
} EnemyGurhaciaVultureRetreatState;

typedef struct EnemyGurhaciaVultureWanderState {
    void             *vtable;
    void             *actor;
    void             *ai_ctrl;
    int               step_count;
    int               turn_limit;
    int               end_limit;
    EnemyGurhaciaVec3 move_vel;
    EnemyGurhaciaVec3 accel_vel;
} EnemyGurhaciaVultureWanderState;

typedef struct EnemyGurhaciaHyenaBarkState {
    void         *vtable;
    void         *actor;
    void         *ai_ctrl;
    unsigned int  loop_count;
    unsigned int  loop_target;
} EnemyGurhaciaHyenaBarkState;

typedef struct EnemyGurhaciaSnakeAi {
    void         *vtable;
    void         *actor;
    void         *cur_state;
    void         *pending_state;
    void         *default_state;
    unsigned char pad_14[0x18];
    unsigned int  host_flags;
    void         *state_idle;
    void         *state_flinch;
    void         *state_death;
    void         *state_approach;
    void         *state_burrow;
    void         *state_bite;
    void         *state_lunge;
    void         *state_emerge;
    void         *state_submerge;
    int           next_action;
    int           target_id;
} EnemyGurhaciaSnakeAi;

typedef struct EnemyGurhaciaLionAi {
    void         *vtable;
    void         *actor;
    void         *cur_state;
    void         *pending_state;
    void         *default_state;
    unsigned char pad_14[0x18];
    unsigned int  host_flags;
    int           cooldown_frames;
    int           retarget_timer;
    int           target_id;
    int           prev_status;
    int           rear_hit_count;
    int           damage_accum;
    int           sync_pending;
    int           forced_action;
    void         *state_idle;
    void         *state_flinch;
    void         *state_death;
    void         *state_walk;
    void         *state_fireball;
    void         *state_breath;
    void         *state_roar;
    void         *state_rest;
} EnemyGurhaciaLionAi;

typedef struct EnemyGurhaciaLizardAi {
    void         *vtable;
    void         *actor;
    void         *cur_state;
    void         *pending_state;
    void         *default_state;
    unsigned char pad_14[0x18];
    unsigned int  host_flags;
    void         *state_idle;
    void         *state_attack;
    void         *state_flinch;
    void         *state_death;
    void         *state_taunt;
    void         *state_move;
    int           target_id;
    int           attack_kind;
} EnemyGurhaciaLizardAi;

typedef struct EnemyGurhaciaVultureAi {
    void         *vtable;
    void         *actor;
    void         *cur_state;
    void         *pending_state;
    void         *default_state;
    unsigned char pad_14[0x18];
    unsigned int  host_flags;
    void         *state_idle;
    void         *state_attack;
    void         *state_death;
    void         *state_flinch;
    void         *state_wander;
    int           target_id;
    int           did_swoop;
} EnemyGurhaciaVultureAi;

typedef struct EnemyGurhaciaHyenaAi {
    void         *vtable;
    void         *actor;
    void         *cur_state;
    void         *pending_state;
    void         *default_state;
    unsigned char pad_14[0x18];
    unsigned int  host_flags;
    void         *state_idle;
    void         *state_approach;
    void         *state_bark;
    void         *state_strafe;
    void         *state_lunge;
    void         *state_flinch;
    void         *state_death;
    int           target_id;
    int           aux;
} EnemyGurhaciaHyenaAi;

/* ---- ARM9 data globals ---- */
#define g_EnemyGurhacia_QueueNextThumb              DAT_02037911
#define g_EnemyGurhacia_StaticFxInitThumb           DAT_02042961
#define g_EnemyGurhacia_SetGuardFlagThumb           DAT_02044631
#define g_EnemyGurhacia_GetActorPosThumb            DAT_020866b5
#define g_EnemyGurhacia_GetActorVelThumb            DAT_0208680d
#define g_EnemyGurhacia_InvalidHandle               DAT_020ed0a0
#define g_EnemyGurhacia_SinCosTable                 DAT_020ed83c
#define g_EnemyGurhacia_AiStateBaseVtable           DAT_020f6fb0
#define g_EnemyGurhacia_ZeroVec3                    DAT_020fc958
#define g_EnemyGurhacia_ZeroFx                      DAT_020fc988
#define g_EnemyGurhacia_OneFx                       DAT_020fc98c
#define g_EnemyGurhacia_FieldActorMgr               DAT_02108cf4
#define g_EnemyGurhacia_GameConfig                  DAT_0211a51c
#define g_EnemyGurhacia_FieldRng                    DAT_0211c844

extern unsigned char      DAT_02037911[];
extern unsigned char      DAT_02042961[];
extern unsigned char      DAT_02044631[];
extern unsigned char      DAT_020866b5[];
extern unsigned char      DAT_0208680d[];
extern unsigned int       DAT_020ed0a0;
extern short              DAT_020ed83c[];
extern unsigned char      DAT_020f6fb0[];
extern EnemyGurhaciaVec3  DAT_020fc958;
extern int                DAT_020fc988;
extern int                DAT_020fc98c;
extern void              *DAT_02108cf4;
extern int                DAT_0211a51c;
extern unsigned long long DAT_0211c844[3];

/* ---- Overlay ov024 data globals & vtables ---- */
#define g_EnemyGurhacia_LionSetSyncedTargetThumb    DAT_overlay_24__021998bd
#define g_EnemyGurhacia_LionUnitForwardVec          DAT_overlay_24__0219bf50
#define g_EnemyGurhacia_VultureWanderAngles         DAT_overlay_24__0219bf5c

#define g_EnemyGurhacia_SnakeAiVtable               DAT_overlay_24__0219c248
#define g_EnemyGurhacia_SnakeIdleStateVtable        DAT_overlay_24__0219c26c
#define g_EnemyGurhacia_SnakeBiteRange              DAT_overlay_24__0219c280
#define g_EnemyGurhacia_SnakeBiteStateVtable        DAT_overlay_24__0219c28c
#define g_EnemyGurhacia_SnakeSubmergeStateVtable    DAT_overlay_24__0219c2a8
#define g_EnemyGurhacia_SnakeFlinchStateVtable      DAT_overlay_24__0219c2c4
#define g_EnemyGurhacia_SnakeDeathStateVtable       DAT_overlay_24__0219c2e0
#define g_EnemyGurhacia_SnakeLungeParamsRaw         DAT_0219c2f4
#define g_EnemyGurhacia_SnakeLungeDecel             DAT_overlay_24__0219c2f4
#define g_EnemyGurhacia_SnakeLungePredictTime       DAT_overlay_24__0219c2f8
#define g_EnemyGurhacia_SnakeLungeDefaultDist       DAT_overlay_24__0219c2fc
#define g_EnemyGurhacia_SnakeLungeMaxDist           DAT_overlay_24__0219c300
#define g_EnemyGurhacia_SnakeLungeMinDist           DAT_overlay_24__0219c304
#define g_EnemyGurhacia_SnakeLungeStateVtable       DAT_overlay_24__0219c310
#define g_EnemyGurhacia_SnakeEmergeStateVtable      DAT_overlay_24__0219c32c
#define g_EnemyGurhacia_SnakeBurrowDetectRange      DAT_overlay_24__0219c340
#define g_EnemyGurhacia_SnakeBurrowStateVtable      DAT_overlay_24__0219c34c
#define g_EnemyGurhacia_SnakeApproachStopRange      DAT_overlay_24__0219c360
#define g_EnemyGurhacia_SnakeApproachSpeed          DAT_overlay_24__0219c364
#define g_EnemyGurhacia_SnakeApproachStateVtable    DAT_overlay_24__0219c370
#define g_EnemyGurhacia_SnakeActorVtable            DAT_overlay_24__0219c38c

#define g_EnemyGurhacia_LionActorVtable             DAT_overlay_24__0219c3e8
#define g_EnemyGurhacia_LionPacketTable             DAT_overlay_24__0219c43c
#define g_EnemyGurhacia_LionAggroDistSq             DAT_overlay_24__0219c444
#define g_EnemyGurhacia_LionForcedStateOffsets      DAT_overlay_24__0219c448
#define g_EnemyGurhacia_LionAiVtable                DAT_overlay_24__0219c45c
#define g_EnemyGurhacia_LionIdleStateVtable         DAT_overlay_24__0219c480
#define g_EnemyGurhacia_LionWalkRangeThresholds     DAT_overlay_24__0219c494
#define g_EnemyGurhacia_LionWalkStateVtable         DAT_overlay_24__0219c4a4
#define g_EnemyGurhacia_LionBreathCooldownMax       DAT_overlay_24__0219c4b8
#define g_EnemyGurhacia_LionBreathCooldownMin       DAT_overlay_24__0219c4bc
#define g_EnemyGurhacia_LionBreathStateVtable       DAT_overlay_24__0219c4c8
#define g_EnemyGurhacia_LionFlinchStateVtable       DAT_overlay_24__0219c4e4
#define g_EnemyGurhacia_LionDeathStateVtable        DAT_overlay_24__0219c500
#define g_EnemyGurhacia_LionRoarStateVtable         DAT_overlay_24__0219c51c
#define g_EnemyGurhacia_LionFireballStateVtable     DAT_overlay_24__0219c538
#define g_EnemyGurhacia_LionRestStateVtable         DAT_overlay_24__0219c554

#define g_EnemyGurhacia_LizardMoveSpeeds            DAT_overlay_24__0219c568
#define g_EnemyGurhacia_LizardWalkSpeed             DAT_overlay_24__0219c56c
#define g_EnemyGurhacia_LizardMoveStateVtable       DAT_overlay_24__0219c578
#define g_EnemyGurhacia_LizardActorVtable           DAT_overlay_24__0219c594
#define g_EnemyGurhacia_LizardParams                DAT_overlay_24__0219c5e8
#define g_EnemyGurhacia_LizardAggroRange            DAT_overlay_24__0219c5f0
#define g_EnemyGurhacia_LizardSpitMaxRange          DAT_overlay_24__0219c5f4
#define g_EnemyGurhacia_LizardSpitMinRange          DAT_overlay_24__0219c5f8
#define g_EnemyGurhacia_LizardAiVtable              DAT_overlay_24__0219c604
#define g_EnemyGurhacia_LizardIdleStateVtable       DAT_overlay_24__0219c628
#define g_EnemyGurhacia_LizardAttackSpeed           DAT_overlay_24__0219c63c
#define g_EnemyGurhacia_LizardAttackStateVtable     DAT_overlay_24__0219c648
#define g_EnemyGurhacia_LizardFlinchStateVtable     DAT_overlay_24__0219c664
#define g_EnemyGurhacia_LizardDeathStateVtable      DAT_overlay_24__0219c680
#define g_EnemyGurhacia_LizardTauntStateVtable      DAT_overlay_24__0219c69c

#define g_EnemyGurhacia_VultureActorVtable          DAT_overlay_24__0219c6b8
#define g_EnemyGurhacia_VultureSwoopRangeSq         DAT_overlay_24__0219c70c
#define g_EnemyGurhacia_VultureAiVtable             DAT_overlay_24__0219c718
#define g_EnemyGurhacia_VultureIdleStateVtable      DAT_overlay_24__0219c73c
#define g_EnemyGurhacia_VultureAttackTurnSpeed      DAT_overlay_24__0219c750
#define g_EnemyGurhacia_VultureAttackMoveSpeed      DAT_overlay_24__0219c754
#define g_EnemyGurhacia_VultureAttackStateVtable    DAT_overlay_24__0219c760
#define g_EnemyGurhacia_VultureFlinchStateVtable    DAT_overlay_24__0219c77c
#define g_EnemyGurhacia_VultureRetreatSpeed         DAT_overlay_24__0219c790
#define g_EnemyGurhacia_VultureRetreatStateVtable   DAT_overlay_24__0219c79c
#define g_EnemyGurhacia_VultureWanderParamsRaw      DAT_0219c7b0
#define g_EnemyGurhacia_VultureWanderMoveSpeed      DAT_overlay_24__0219c7b0
#define g_EnemyGurhacia_VultureWanderFarDistSq      DAT_overlay_24__0219c7b4
#define g_EnemyGurhacia_VultureWanderAccelSpeed     DAT_overlay_24__0219c7b8
#define g_EnemyGurhacia_VultureWanderStateVtable    DAT_overlay_24__0219c7c4

#define g_EnemyGurhacia_HyenaStrafeRangeSq          DAT_overlay_24__0219c7d8
#define g_EnemyGurhacia_HyenaStrafeTurnRate         DAT_overlay_24__0219c7dc
#define g_EnemyGurhacia_HyenaStrafeMoveSpeed        DAT_overlay_24__0219c7e0
#define g_EnemyGurhacia_HyenaStrafeStateVtable      DAT_overlay_24__0219c7ec
#define g_EnemyGurhacia_HyenaActorVtable            DAT_overlay_24__0219c808
#define g_EnemyGurhacia_HyenaAttackRangeSq          DAT_overlay_24__0219c85c
#define g_EnemyGurhacia_HyenaAiVtable               DAT_overlay_24__0219c868
#define g_EnemyGurhacia_HyenaIdleParams             DAT_overlay_24__0219c884
#define g_EnemyGurhacia_HyenaIdleDriftSpeed         DAT_overlay_24__0219c888
#define g_EnemyGurhacia_HyenaIdleStateVtable        DAT_overlay_24__0219c894
#define g_EnemyGurhacia_HyenaApproachTurnSpeed      DAT_overlay_24__0219c8a8
#define g_EnemyGurhacia_HyenaApproachMoveSpeed      DAT_overlay_24__0219c8ac
#define g_EnemyGurhacia_HyenaApproachStateVtable    DAT_overlay_24__0219c8b8
#define g_EnemyGurhacia_HyenaLungeTurnSpeed         DAT_overlay_24__0219c8cc
#define g_EnemyGurhacia_HyenaLungeMoveSpeed         DAT_overlay_24__0219c8d0
#define g_EnemyGurhacia_HyenaLungeStateVtable       DAT_overlay_24__0219c8dc
#define g_EnemyGurhacia_HyenaFlinchStateVtable      DAT_overlay_24__0219c8f8
#define g_EnemyGurhacia_HyenaDeathStateVtable       DAT_overlay_24__0219c914
#define g_EnemyGurhacia_HyenaBarkStateVtable        DAT_overlay_24__0219c930
#define g_EnemyGurhacia_LionWalkInitGuard           DAT_overlay_24__0219c960

extern unsigned char        DAT_overlay_24__021998bd[];
extern EnemyGurhaciaVec3    DAT_overlay_24__0219bf50;
extern const unsigned short DAT_overlay_24__0219bf5c[2][4];
extern unsigned char        DAT_overlay_24__0219c248[];
extern unsigned char        DAT_overlay_24__0219c26c[];
extern int                  DAT_overlay_24__0219c280;
extern unsigned char        DAT_overlay_24__0219c28c[];
extern unsigned char        DAT_overlay_24__0219c2a8[];
extern unsigned char        DAT_overlay_24__0219c2c4[];
extern unsigned char        DAT_overlay_24__0219c2e0[];
extern int                  DAT_0219c2f4[];
extern int                  DAT_overlay_24__0219c2f4[];
extern int                  DAT_overlay_24__0219c2f8;
extern int                  DAT_overlay_24__0219c2fc;
extern int                  DAT_overlay_24__0219c300;
extern int                  DAT_overlay_24__0219c304;
extern unsigned char        DAT_overlay_24__0219c310[];
extern unsigned char        DAT_overlay_24__0219c32c[];
extern int                  DAT_overlay_24__0219c340;
extern unsigned char        DAT_overlay_24__0219c34c[];
extern int                  DAT_overlay_24__0219c360;
extern int                  DAT_overlay_24__0219c364;
extern unsigned char        DAT_overlay_24__0219c370[];
extern unsigned char        DAT_overlay_24__0219c38c[];
extern unsigned char        DAT_overlay_24__0219c3e8[];
#ifdef __cplusplus
extern EnemyGurhaciaLionPacketAction DAT_overlay_24__0219c43c[];
#endif
extern int                  DAT_overlay_24__0219c444;
extern int                  DAT_overlay_24__0219c448[];
extern unsigned char        DAT_overlay_24__0219c45c[];
extern unsigned char        DAT_overlay_24__0219c480[];
extern int                  DAT_overlay_24__0219c494[];
extern unsigned char        DAT_overlay_24__0219c4a4[];
extern int                  DAT_overlay_24__0219c4b8[];
extern int                  DAT_overlay_24__0219c4bc[];
extern unsigned char        DAT_overlay_24__0219c4c8[];
extern unsigned char        DAT_overlay_24__0219c4e4[];
extern unsigned char        DAT_overlay_24__0219c500[];
extern unsigned char        DAT_overlay_24__0219c51c[];
extern unsigned char        DAT_overlay_24__0219c538[];
extern unsigned char        DAT_overlay_24__0219c554[];
extern int                  DAT_overlay_24__0219c568[];
extern int                  DAT_overlay_24__0219c56c;
extern unsigned char        DAT_overlay_24__0219c578[];
extern unsigned char        DAT_overlay_24__0219c594[];
extern int                  DAT_overlay_24__0219c5e8[];
extern int                  DAT_overlay_24__0219c5f0;
extern int                  DAT_overlay_24__0219c5f4;
extern int                  DAT_overlay_24__0219c5f8;
extern unsigned char        DAT_overlay_24__0219c604[];
extern unsigned char        DAT_overlay_24__0219c628[];
extern int                  DAT_overlay_24__0219c63c;
extern unsigned char        DAT_overlay_24__0219c648[];
extern unsigned char        DAT_overlay_24__0219c664[];
extern unsigned char        DAT_overlay_24__0219c680[];
extern unsigned char        DAT_overlay_24__0219c69c[];
extern unsigned char        DAT_overlay_24__0219c6b8[];
extern int                  DAT_overlay_24__0219c70c;
extern unsigned char        DAT_overlay_24__0219c718[];
extern unsigned char        DAT_overlay_24__0219c73c[];
extern int                  DAT_overlay_24__0219c750;
extern int                  DAT_overlay_24__0219c754;
extern unsigned char        DAT_overlay_24__0219c760[];
extern unsigned char        DAT_overlay_24__0219c77c[];
extern int                  DAT_overlay_24__0219c790;
extern unsigned char        DAT_overlay_24__0219c79c[];
extern const int            DAT_0219c7b0[];
extern int                  DAT_overlay_24__0219c7b0;
extern int                  DAT_overlay_24__0219c7b4;
extern int                  DAT_overlay_24__0219c7b8;
extern unsigned char        DAT_overlay_24__0219c7c4[];
extern int                  DAT_overlay_24__0219c7d8;
extern int                  DAT_overlay_24__0219c7dc;
extern int                  DAT_overlay_24__0219c7e0;
extern unsigned char        DAT_overlay_24__0219c7ec[];
extern unsigned char        DAT_overlay_24__0219c808[];
extern int                  DAT_overlay_24__0219c85c[];
extern unsigned char        DAT_overlay_24__0219c868[];
extern int                  DAT_overlay_24__0219c884[];
extern int                  DAT_overlay_24__0219c888;
extern unsigned char        DAT_overlay_24__0219c894[];
extern int                  DAT_overlay_24__0219c8a8;
extern int                  DAT_overlay_24__0219c8ac;
extern unsigned char        DAT_overlay_24__0219c8b8[];
extern int                  DAT_overlay_24__0219c8cc;
extern int                  DAT_overlay_24__0219c8d0;
extern unsigned char        DAT_overlay_24__0219c8dc[];
extern unsigned char        DAT_overlay_24__0219c8f8[];
extern unsigned char        DAT_overlay_24__0219c914[];
extern unsigned char        DAT_overlay_24__0219c930[];
extern unsigned int         DAT_overlay_24__0219c960[];

/* ---- ARM9 function bridges ---- */
#define G9Math_Abs                          FUN_02000ec4
#define FieldActorMgr_FindSlot              FUN_020352a4
#define EnemyActor_Ctor                     FUN_020352dc
#define vec3_set                            FUN_02035408
#define StageActor_BaseDtorV5               FUN_02035518
#define G8EnemyActor_SetPos                 FUN_02036384
#define EffectPool_FindBone                 FUN_02036888
#define G8EnemyActor_GetSpeed               FUN_02036c34
#define G9Actor_GetModelSlot                FUN_02036c88
#define StageActor_LockFxBit                FUN_02036f08
#define G8EnemyActor_GetForward             FUN_02036f7c
#define StageActor_SteerTowardDirV5         FUN_02036fbc
#define StageActor_GetDeltaToTarget         FUN_020370b8
#define PartyActor_GetForwardVector         FUN_020370ec
#define StageActor_RandRange                FUN_02037208
#define EnemyAI_FindNearestTarget           FUN_02037294
#define G10_Vec3Length                      FUN_02037390
#define StageQuest_GetDifficulty            FUN_02037578
#define StageStateHost_CtorA                FUN_02037760
#define StageStateHost_DtorB                FUN_02037848
#define StageStateMachine_QueueNext         FUN_02037910
#define StageStateMachine_QueueDefault      FUN_02037924
#define ActorReg_GetPlayer                  FUN_02039200
#define G8Actor_IsReadyForWarp              FUN_0203bf48
#define StageEvent_StartTrack               FUN_02040c0c
#define StageEvent_IsTrackEmpty             FUN_02040d2c
#define StageEvent_IsTrackEnding            FUN_02040d44
#define StageEvent_IsTrackComplete          FUN_02041474
#define G10_ModelGetJointTransform          FUN_0204260c
#define Upper4_StaticFxParam_Init           FUN_02042960
#define ModelPartList_SetPartVisible        FUN_02043ea4
#define G9EnemyPart_SetHitFlag              FUN_02044570
#define ColliderList_SetSlotActive          FUN_020445a8
#define G9EnemyPart_SetGuardFlag            FUN_02044630
#define G10_ProjSpawnObject                 FUN_02046d94
#define FbMtx33_MultVec                     FUN_0205b0f0
#define AT1_FX_Div                          FUN_0205c520
#define Arm_VecDotV5                        FUN_0205c7ac
#define VecFx32_LengthV5                    FUN_0205c86c
#define StageVec3_NormalizeHw               FUN_0205c8cc
#define FX_AcosIdx                          FUN_0205cc08
#define ColliderPool_ReleaseSlot            FUN_02072724
#define HandleTable_IsEmpty                 FUN_02075090
#define ActorSub_GetKind                    FUN_0207f770
#define GameConfig_IsLocalPlayerContext     FUN_02084d00
#define TargetQuery_TestRangeCone           FUN_020865fc
#define G10_ActorGetWorldPos                FUN_020866b4
#define PartyMgr_FindNearestMember          FUN_020868f0
#define ActorQuery_IsValidTargetId          FUN_02086a44
#define EnemyAI_SelectBestTarget            FUN_02086a90
#define FieldActor_FindNearestOther         FUN_02086bd8
#define SaveUtil_RandInRange                FUN_02086d60
#define FieldRng_RollPercentChance          FUN_02086d8c
#define CurveVec3_ScaleFx32                 FUN_02091cc0
#define CurveSpline_ScaleVec3InPlace        FUN_02092654
#define Vec3Fx_CopyNormalize                FUN_020b78d0
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define Math_RotateVecY                     FUN_020bbfbc
#define Fx32_MulToDst                       FUN_020bc5cc
#define Fx32_MulInPlace                     FUN_020bc5e8
#define Fx32_DivPtr                         FUN_020bc610
#define NetSession_SendPacket               FUN_020bce3c

#ifdef OV024_ARM_ABS
#pragma thumb off
extern int G9Math_Abs(int);
#pragma thumb on
#else
extern int G9Math_Abs(int);
#endif

extern void *FieldActorMgr_FindSlot(void *, int);
extern void *EnemyActor_Ctor(void *, unsigned int, unsigned int);
extern void  vec3_set(void *, int, int, int);
extern void  StageActor_BaseDtorV5(void *);
extern void  G8EnemyActor_SetPos(void *, const void *);
extern char *EffectPool_FindBone(void *, int);
extern int   G8EnemyActor_GetSpeed(void *);
extern void *G9Actor_GetModelSlot(void *, int);
extern void  StageActor_LockFxBit(void *, int);
extern int   G8EnemyActor_GetForward(void *, void *);
extern void  StageActor_SteerTowardDirV5(void *, const void *);
extern int   StageActor_GetDeltaToTarget(void *, int, void *);
extern int   PartyActor_GetForwardVector(void *, int, void *);
extern int   StageActor_RandRange(void *, int);
extern int   EnemyAI_FindNearestTarget(void *, const void *);
extern void  G10_Vec3Length(int *, const void *);
extern int   StageQuest_GetDifficulty(void *);
extern void *StageStateHost_CtorA(void *);
extern void *StageStateHost_DtorB(void *);
extern void  StageStateMachine_QueueNext(void *, void *);
extern void  StageStateMachine_QueueDefault(void *);
extern void *ActorReg_GetPlayer(void *);
extern int   G8Actor_IsReadyForWarp(void *);
extern void  StageEvent_StartTrack(void *, int, int, int, int);
extern int   StageEvent_IsTrackEmpty(void *, int);
extern int   StageEvent_IsTrackEnding(void *, int);
extern int   StageEvent_IsTrackComplete(void *, int);
extern int   G10_ModelGetJointTransform(void *, int, void *, void *);
extern void  Upper4_StaticFxParam_Init(void *, unsigned int);
extern void  ModelPartList_SetPartVisible(void *, int, int);
extern void  G9EnemyPart_SetHitFlag(void *, int, int);
extern void  ColliderList_SetSlotActive(void *, int, int);
extern void  G9EnemyPart_SetGuardFlag(void *, int, int);
extern char *G10_ProjSpawnObject(EnemyGurhaciaProjDesc *, int, int);
extern void  FbMtx33_MultVec(void *, void *, void *);
extern int   AT1_FX_Div(int, int);

#ifdef OV024_ARM_DOT
#pragma thumb off
extern int Arm_VecDotV5(const void *, const void *);
#pragma thumb on
#else
extern int Arm_VecDotV5(const void *, const void *);
#endif

extern int VecFx32_LengthV5(const void *);

#ifdef OV024_ARM_NORM
#pragma thumb off
extern void StageVec3_NormalizeHw(const void *, void *);
#pragma thumb on
#else
extern void StageVec3_NormalizeHw(const void *, void *);
#endif

#ifdef OV024_ARM_ACOS
#pragma thumb off
extern unsigned short FX_AcosIdx(int);
#pragma thumb on
#else
extern unsigned short FX_AcosIdx(int);
#endif

extern void  ColliderPool_ReleaseSlot(void *, int);
extern int   HandleTable_IsEmpty(void *);
extern int   ActorSub_GetKind(void *);
extern int   GameConfig_IsLocalPlayerContext(void *);
extern int   TargetQuery_TestRangeCone(EnemyGurhaciaConeQuery *);
extern int   G10_ActorGetWorldPos(int, void *);
extern int   PartyMgr_FindNearestMember(void *);
extern int   ActorQuery_IsValidTargetId(int);
extern int   EnemyAI_SelectBestTarget(void *);
extern int   FieldActor_FindNearestOther(int, void *);
extern void  SaveUtil_RandInRange(int *, int *, int *);
extern int   FieldRng_RollPercentChance(int);
extern void *CurveVec3_ScaleFx32(void *, const void *, const int *);
extern void  CurveSpline_ScaleVec3InPlace(void *, const int *);
#ifdef __cplusplus
extern EnemyGurhaciaCppVec Vec3Fx_CopyNormalize(const EnemyGurhaciaCppVec &);
#endif
extern void *psz_new(unsigned int);
extern void  psz_delete(void *);
extern void  Math_RotateVecY(void *, unsigned int);
extern void  Fx32_MulToDst(int *, const int *, const int *);
extern void  Fx32_MulInPlace(int *, const int *);
extern void  Fx32_DivPtr(int *, const int *, const int *);
extern unsigned int NetSession_SendPacket(void *);

/* ---- Overlay ov024 function semantic aliases ---- */
/* Shared state base & Snake (Garapython / Garahadan) */
#define EnemyGurhacia_SnakeAi_Ctor                  FUN_overlay_24__02197f80
#define EnemyGurhacia_SnakeIdleState_Ctor           FUN_overlay_24__02198040
#define EnemyGurhacia_AiStateBase_Ctor              FUN_overlay_24__02198054
#define EnemyGurhacia_SnakeFlinchState_Ctor         FUN_overlay_24__02198064
#define EnemyGurhacia_SnakeDeathState_Ctor          FUN_overlay_24__02198078
#define EnemyGurhacia_SnakeApproachState_Ctor       FUN_overlay_24__0219808c
#define EnemyGurhacia_SnakeBurrowState_Ctor         FUN_overlay_24__021980a0
#define EnemyGurhacia_SnakeBiteState_Ctor           FUN_overlay_24__021980b4
#define EnemyGurhacia_SnakeLungeState_Ctor          FUN_overlay_24__021980c8
#define EnemyGurhacia_SnakeEmergeState_Ctor         FUN_overlay_24__021980dc
#define EnemyGurhacia_SnakeSubmergeState_Ctor       FUN_overlay_24__021980f0
#define EnemyGurhacia_SnakeAi_Dtor                  FUN_overlay_24__02198104
#define EnemyGurhacia_SnakeAi_DeletingDtor          FUN_overlay_24__021981bc
#define EnemyGurhacia_SnakeAi_SelectState           FUN_overlay_24__0219827c
#define EnemyGurhacia_SnakeAi_OnDamage              FUN_overlay_24__021982fc
#define EnemyGurhacia_SnakeAi_OnDeathPacket         FUN_overlay_24__02198310
#define EnemyGurhacia_SnakeAi_GetTargetPos          FUN_overlay_24__021983a0
#define EnemyGurhacia_SnakeAi_GetTargetVel          FUN_overlay_24__021983ac
#define EnemyGurhacia_SnakeAi_GetDefaultState       FUN_overlay_24__021983b8
#define EnemyGurhacia_SnakeIdleState_Enter          FUN_overlay_24__021983bc
#define EnemyGurhacia_SnakeIdleState_Update         FUN_overlay_24__02198410
#define EnemyGurhacia_SnakeIdleState_DeletingDtor   FUN_overlay_24__02198458
#define EnemyGurhacia_SnakeBiteState_Enter          FUN_overlay_24__02198464
#define EnemyGurhacia_SnakeBiteState_Update         FUN_overlay_24__021984c8
#define EnemyGurhacia_SnakeBiteState_DeletingDtor   FUN_overlay_24__02198600
#define EnemyGurhacia_SnakeSubmergeState_Enter      FUN_overlay_24__0219860c
#define EnemyGurhacia_SnakeSubmergeState_Update     FUN_overlay_24__02198650
#define EnemyGurhacia_SnakeSubmergeState_DeletingDtor FUN_overlay_24__02198674
#define EnemyGurhacia_SnakeFlinchState_Enter        FUN_overlay_24__02198680
#define EnemyGurhacia_SnakeFlinchState_Update       FUN_overlay_24__02198694
#define EnemyGurhacia_SnakeFlinchState_DeletingDtor FUN_overlay_24__021986b4
#define EnemyGurhacia_SnakeDeathState_Enter         FUN_overlay_24__021986c0
#define EnemyGurhacia_SnakeDeathState_Update        FUN_overlay_24__021986e8
#define EnemyGurhacia_SnakeDeathState_DeletingDtor  FUN_overlay_24__02198744
#define EnemyGurhacia_SnakeLungeState_Enter         FUN_overlay_24__02198750
#define EnemyGurhacia_SnakeLungeState_Update        FUN_overlay_24__02198770
#define EnemyGurhacia_SnakeLungeState_DeletingDtor  FUN_overlay_24__02198944
#define EnemyGurhacia_SnakeEmergeState_Enter        FUN_overlay_24__02198950
#define EnemyGurhacia_SnakeEmergeState_Update       FUN_overlay_24__02198994
#define EnemyGurhacia_SnakeEmergeState_DeletingDtor FUN_overlay_24__021989b8
#define EnemyGurhacia_SnakeBurrowState_Enter        FUN_overlay_24__021989c4
#define EnemyGurhacia_SnakeBurrowState_Update       FUN_overlay_24__02198a08
#define EnemyGurhacia_SnakeBurrowState_DeletingDtor FUN_overlay_24__02198b44
#define EnemyGurhacia_SnakeApproachState_Enter      FUN_overlay_24__02198b50
#define EnemyGurhacia_SnakeApproachState_Update     FUN_overlay_24__02198b64
#define EnemyGurhacia_SnakeApproachState_DeletingDtor FUN_overlay_24__02198d74
#define EnemyGurhacia_SnakeActor_Ctor               FUN_overlay_24__02198d80
#define EnemyGurhacia_SnakeActor_Dtor               FUN_overlay_24__02198d9c
#define EnemyGurhacia_SnakeActor_DeletingDtor       FUN_overlay_24__02198da8
#define EnemyGurhacia_SnakeActor_Create             FUN_overlay_24__02198dbc
#define EnemyGurhacia_SnakeActor_CreateAi           FUN_overlay_24__02198dd8
#define EnemyGurhacia_SnakeActor_OnEventA           FUN_overlay_24__02198dec
#define EnemyGurhacia_SnakeActor_SetMotionFlag      FUN_overlay_24__02198df0
#define EnemyGurhacia_SnakeActor_OnEventB           FUN_overlay_24__02198e04
#define EnemyGurhacia_SnakeActor_ClearMotionFlag    FUN_overlay_24__02198e08
#define EnemyGurhacia_SnakeActor_OnTick             FUN_overlay_24__02198e1c
#define EnemyGurhacia_SnakeActor_CalcYawDiff        FUN_overlay_24__02198e20
#define EnemyGurhacia_SnakeActor_TurnToward         FUN_overlay_24__02198e70

/* Lion (Helion / Blaze Helion) */
#define EnemyGurhacia_LionActor_Create              FUN_overlay_24__02198f44
#define EnemyGurhacia_LionActor_CreateAi            FUN_overlay_24__02198f60
#define EnemyGurhacia_LionActor_Ctor                FUN_overlay_24__02198f74
#define EnemyGurhacia_LionActor_EnableGuard         FUN_overlay_24__02198fa4
#define EnemyGurhacia_LionActor_DisableGuard        FUN_overlay_24__02198fb0
#define EnemyGurhacia_LionActor_SteerAndMove        FUN_overlay_24__02198fbc
#define EnemyGurhacia_LionActor_AddPositionDelta    FUN_overlay_24__021990a0
#define EnemyGurhacia_LionActor_StartRecoil         FUN_overlay_24__021990d0
#define EnemyGurhacia_LionActor_UpdateRecoil        FUN_overlay_24__021990ec
#define EnemyGurhacia_LionActor_GetSyncSize         FUN_overlay_24__02199138
#define EnemyGurhacia_LionActor_WriteSyncTarget     FUN_overlay_24__0219913c
#define EnemyGurhacia_LionActor_ReadSyncTarget      FUN_overlay_24__02199144
#define EnemyGurhacia_LionActor_Dtor                FUN_overlay_24__02199150
#define EnemyGurhacia_LionActor_DeletingDtor        FUN_overlay_24__0219915c
#define EnemyGurhacia_LionActor_DispatchPacket      FUN_overlay_24__02199170
#define EnemyGurhacia_LionActor_OnTargetPacket      FUN_overlay_24__021991b4
#define EnemyGurhacia_LionActor_SendTargetSync      FUN_overlay_24__021991c0
#define EnemyGurhacia_LionAi_Ctor                   FUN_overlay_24__021991f0
#define EnemyGurhacia_LionIdleState_Ctor            FUN_overlay_24__021992b0
#define EnemyGurhacia_LionFlinchState_Ctor          FUN_overlay_24__021992c4
#define EnemyGurhacia_LionDeathState_Ctor           FUN_overlay_24__021992d8
#define EnemyGurhacia_LionWalkState_Ctor            FUN_overlay_24__021992ec
#define EnemyGurhacia_LionFireballState_Ctor        FUN_overlay_24__02199300
#define EnemyGurhacia_LionBreathState_Ctor          FUN_overlay_24__02199314
#define EnemyGurhacia_LionRoarState_Ctor            FUN_overlay_24__02199328
#define EnemyGurhacia_LionRestState_Ctor            FUN_overlay_24__0219933c
#define EnemyGurhacia_LionAi_Dtor                   FUN_overlay_24__02199350
#define EnemyGurhacia_LionAi_DeletingDtor           FUN_overlay_24__021993f8
#define EnemyGurhacia_LionAi_SelectState            FUN_overlay_24__021994a4
#define EnemyGurhacia_ConeQuery_Init                FUN_overlay_24__02199670
#define EnemyGurhacia_ConeQuery_SetMinDist          FUN_overlay_24__0219969c
#define EnemyGurhacia_ConeQuery_SetMaxDist          FUN_overlay_24__021996c8
#define EnemyGurhacia_LionAi_OnDamage               FUN_overlay_24__021996f4
#define EnemyGurhacia_LionAi_OnDeath                FUN_overlay_24__021997c0
#define EnemyGurhacia_LionAi_SetCooldown            FUN_overlay_24__021997d4
#define EnemyGurhacia_LionAi_GetTargetPos           FUN_overlay_24__02199804
#define EnemyGurhacia_LionAi_UpdateTarget           FUN_overlay_24__02199810
#define EnemyGurhacia_LionAi_SetSyncedTarget        FUN_overlay_24__021998bc
#define EnemyGurhacia_LionAi_GetDefaultState        FUN_overlay_24__021998f0
#define EnemyGurhacia_LionIdleState_Enter           FUN_overlay_24__021998f4
#define EnemyGurhacia_LionIdleState_DeletingDtor    FUN_overlay_24__02199a08
#define EnemyGurhacia_LionWalkState_Enter           FUN_overlay_24__02199a14
#define EnemyGurhacia_LionWalkState_Update          FUN_overlay_24__02199a28
#define EnemyGurhacia_LionWalkState_DeletingDtor    FUN_overlay_24__02199c10
#define EnemyGurhacia_LionBreathState_Enter         FUN_overlay_24__02199c1c
#define EnemyGurhacia_LionBreathState_Update        FUN_overlay_24__02199c30
#define EnemyGurhacia_LionBreathState_DeletingDtor  FUN_overlay_24__02199c8c
#define EnemyGurhacia_LionFlinchState_Enter         FUN_overlay_24__02199c98
#define EnemyGurhacia_LionFlinchState_Update        FUN_overlay_24__02199cac
#define EnemyGurhacia_LionFlinchState_DeletingDtor  FUN_overlay_24__02199ccc
#define EnemyGurhacia_LionDeathState_Enter          FUN_overlay_24__02199cd8
#define EnemyGurhacia_LionDeathState_Update         FUN_overlay_24__02199cfc
#define EnemyGurhacia_LionDeathState_DeletingDtor   FUN_overlay_24__02199d58
#define EnemyGurhacia_LionRoarState_Enter           FUN_overlay_24__02199d64
#define EnemyGurhacia_LionRoarState_Update          FUN_overlay_24__02199d84
#define EnemyGurhacia_LionRoarState_Exit            FUN_overlay_24__02199dd4
#define EnemyGurhacia_LionRoarState_DeletingDtor    FUN_overlay_24__02199e48
#define EnemyGurhacia_LionFireballState_Enter       FUN_overlay_24__02199e54
#define EnemyGurhacia_LionFireballState_Exit        FUN_overlay_24__0219a040
#define EnemyGurhacia_LionFireballState_DeletingDtor FUN_overlay_24__0219a090
#define EnemyGurhacia_LionRestState_Enter           FUN_overlay_24__0219a09c
#define EnemyGurhacia_LionRestState_DeletingDtor    FUN_overlay_24__0219a0bc

/* Lizard (Ghowl) */
#define EnemyGurhacia_LizardMoveState_Enter         FUN_overlay_24__0219a0c8
#define EnemyGurhacia_LizardMoveState_DeletingDtor  FUN_overlay_24__0219a260
#define EnemyGurhacia_LizardActor_Create            FUN_overlay_24__0219a26c
#define EnemyGurhacia_LizardActor_Ctor              FUN_overlay_24__0219a284
#define EnemyGurhacia_LizardActor_Dtor              FUN_overlay_24__0219a2a8
#define EnemyGurhacia_LizardActor_DeletingDtor      FUN_overlay_24__0219a2b4
#define EnemyGurhacia_LizardActor_CreateAi          FUN_overlay_24__0219a2c8
#define EnemyGurhacia_LizardActor_OnAnimEvent       FUN_overlay_24__0219a2dc
#define EnemyGurhacia_LizardActor_MoveScaled        FUN_overlay_24__0219a2e8
#define EnemyGurhacia_LizardActor_SteerScaled       FUN_overlay_24__0219a328
#define EnemyGurhacia_LizardActor_SpawnSpitProj     FUN_overlay_24__0219a34c
#define EnemyGurhacia_LizardActor_GetScale          FUN_overlay_24__0219a438
#define EnemyGurhacia_LizardAi_Ctor                 FUN_overlay_24__0219a440
#define EnemyGurhacia_LizardIdleState_Ctor          FUN_overlay_24__0219a4c8
#define EnemyGurhacia_LizardAttackState_Ctor        FUN_overlay_24__0219a4dc
#define EnemyGurhacia_LizardFlinchState_Ctor        FUN_overlay_24__0219a4f0
#define EnemyGurhacia_LizardDeathState_Ctor         FUN_overlay_24__0219a504
#define EnemyGurhacia_LizardTauntState_Ctor         FUN_overlay_24__0219a518
#define EnemyGurhacia_LizardMoveState_Ctor          FUN_overlay_24__0219a52c
#define EnemyGurhacia_LizardAi_Dtor                 FUN_overlay_24__0219a540
#define EnemyGurhacia_LizardAi_DeletingDtor         FUN_overlay_24__0219a5d0
#define EnemyGurhacia_LizardAi_OnDamage             FUN_overlay_24__0219a664
#define EnemyGurhacia_LizardAi_OnDeath              FUN_overlay_24__0219a688
#define EnemyGurhacia_LizardAi_SelectState          FUN_overlay_24__0219a69c
#define EnemyGurhacia_LizardAi_AcquireTarget        FUN_overlay_24__0219a720
#define EnemyGurhacia_LizardAi_CanBiteTarget        FUN_overlay_24__0219a7d8
#define EnemyGurhacia_LizardAi_CanSpitTarget        FUN_overlay_24__0219a820
#define EnemyGurhacia_LizardAi_IsAtDefaultState     FUN_overlay_24__0219a884
#define EnemyGurhacia_LizardAi_GetDefaultState      FUN_overlay_24__0219a8a0
#define EnemyGurhacia_LizardIdleState_Enter         FUN_overlay_24__0219a8a4
#define EnemyGurhacia_LizardIdleState_Update        FUN_overlay_24__0219a8c8
#define EnemyGurhacia_LizardIdleState_DeletingDtor  FUN_overlay_24__0219a8f4
#define EnemyGurhacia_LizardAttackState_Enter       FUN_overlay_24__0219a900
#define EnemyGurhacia_LizardAttackState_DeletingDtor FUN_overlay_24__0219aa00
#define EnemyGurhacia_LizardFlinchState_Enter       FUN_overlay_24__0219aa0c
#define EnemyGurhacia_LizardFlinchState_Update      FUN_overlay_24__0219aa20
#define EnemyGurhacia_LizardFlinchState_DeletingDtor FUN_overlay_24__0219aa40
#define EnemyGurhacia_LizardDeathState_Enter        FUN_overlay_24__0219aa4c
#define EnemyGurhacia_LizardDeathState_Update       FUN_overlay_24__0219aa74
#define EnemyGurhacia_LizardDeathState_DeletingDtor FUN_overlay_24__0219aad0
#define EnemyGurhacia_LizardTauntState_Enter        FUN_overlay_24__0219aadc
#define EnemyGurhacia_LizardTauntState_Update       FUN_overlay_24__0219aaf0
#define EnemyGurhacia_LizardTauntState_DeletingDtor FUN_overlay_24__0219ab10

/* Vulture (Vulkure) */
#define EnemyGurhacia_VultureActor_Create           FUN_overlay_24__0219ab1c
#define EnemyGurhacia_VultureActor_Ctor             FUN_overlay_24__0219ab34
#define EnemyGurhacia_VultureActor_CreateAi         FUN_overlay_24__0219ab54
#define EnemyGurhacia_VultureActor_SetMotionBit     FUN_overlay_24__0219ab68
#define EnemyGurhacia_VultureActor_ClearMotionBit   FUN_overlay_24__0219ab7c
#define EnemyGurhacia_VultureActor_MoveScaled       FUN_overlay_24__0219ab90
#define EnemyGurhacia_VultureActor_SteerScaled      FUN_overlay_24__0219abd0
#define EnemyGurhacia_VultureActor_IsMoveBitSet     FUN_overlay_24__0219abf4
#define EnemyGurhacia_VultureActor_GetScale         FUN_overlay_24__0219ac04
#define EnemyGurhacia_VultureActor_Dtor             FUN_overlay_24__0219ac10
#define EnemyGurhacia_VultureActor_DeletingDtor     FUN_overlay_24__0219ac1c
#define EnemyGurhacia_VultureAi_Ctor                FUN_overlay_24__0219ac30
#define EnemyGurhacia_VultureIdleState_Ctor         FUN_overlay_24__0219aca8
#define EnemyGurhacia_VultureAttackState_Ctor       FUN_overlay_24__0219acbc
#define EnemyGurhacia_VultureFlinchState_Ctor       FUN_overlay_24__0219acd0
#define EnemyGurhacia_VultureRetreatState_Ctor      FUN_overlay_24__0219ace4
#define EnemyGurhacia_VultureWanderState_Ctor       FUN_overlay_24__0219acf8
#define EnemyGurhacia_VultureAi_Dtor                FUN_overlay_24__0219ad0c
#define EnemyGurhacia_VultureAi_DeletingDtor        FUN_overlay_24__0219ad7c
#define EnemyGurhacia_VultureAi_OnDamage            FUN_overlay_24__0219adf4
#define EnemyGurhacia_VultureAi_OnDeath             FUN_overlay_24__0219ae00
#define EnemyGurhacia_VultureAi_SelectState         FUN_overlay_24__0219ae18
#define EnemyGurhacia_VultureAi_AcquireTarget       FUN_overlay_24__0219ae70
#define EnemyGurhacia_VultureAi_CanSwoopTarget      FUN_overlay_24__0219ae94
#define EnemyGurhacia_VultureAi_GetDefaultState     FUN_overlay_24__0219af2c
#define EnemyGurhacia_VultureIdleState_Enter        FUN_overlay_24__0219af30
#define EnemyGurhacia_VultureIdleState_Update       FUN_overlay_24__0219af54
#define EnemyGurhacia_VultureIdleState_DeletingDtor FUN_overlay_24__0219af80
#define EnemyGurhacia_VultureAttackState_Enter      FUN_overlay_24__0219af8c
#define EnemyGurhacia_VultureAttackState_DeletingDtor FUN_overlay_24__0219b058
#define EnemyGurhacia_VultureFlinchState_Enter      FUN_overlay_24__0219b064
#define EnemyGurhacia_VultureFlinchState_Update     FUN_overlay_24__0219b078
#define EnemyGurhacia_VultureFlinchState_DeletingDtor FUN_overlay_24__0219b098
#define EnemyGurhacia_VultureRetreatState_Enter     FUN_overlay_24__0219b0a4
#define EnemyGurhacia_VultureRetreatState_DeletingDtor FUN_overlay_24__0219b1e0
#define EnemyGurhacia_VultureWanderState_Enter      FUN_overlay_24__0219b1ec
#define EnemyGurhacia_VultureWanderState_DeletingDtor FUN_overlay_24__0219b3b0

/* Hyena (Korse / Akorse) */
#define EnemyGurhacia_HyenaStrafeState_Enter        FUN_overlay_24__0219b3bc
#define EnemyGurhacia_HyenaStrafeState_DeletingDtor FUN_overlay_24__0219b56c
#define EnemyGurhacia_HyenaActor_Create             FUN_overlay_24__0219b578
#define EnemyGurhacia_HyenaActor_Ctor               FUN_overlay_24__0219b594
#define EnemyGurhacia_HyenaActor_CreateAi           FUN_overlay_24__0219b5b0
#define EnemyGurhacia_HyenaActor_SetMotionBit       FUN_overlay_24__0219b5c4
#define EnemyGurhacia_HyenaActor_ClearMotionBit     FUN_overlay_24__0219b5d8
#define EnemyGurhacia_HyenaActor_MoveScaled         FUN_overlay_24__0219b5ec
#define EnemyGurhacia_HyenaActor_SteerScaled        FUN_overlay_24__0219b62c
#define EnemyGurhacia_HyenaActor_IsMoveBit0Set      FUN_overlay_24__0219b650
#define EnemyGurhacia_HyenaActor_IsMoveBit1Set      FUN_overlay_24__0219b660
#define EnemyGurhacia_HyenaActor_GetScale           FUN_overlay_24__0219b674
#define EnemyGurhacia_HyenaActor_Dtor               FUN_overlay_24__0219b680
#define EnemyGurhacia_HyenaActor_DeletingDtor       FUN_overlay_24__0219b68c
#define EnemyGurhacia_HyenaAi_Ctor                  FUN_overlay_24__0219b6a0
#define EnemyGurhacia_HyenaIdleState_Ctor           FUN_overlay_24__0219b73c
#define EnemyGurhacia_HyenaApproachState_Ctor       FUN_overlay_24__0219b750
#define EnemyGurhacia_HyenaStrafeState_Ctor         FUN_overlay_24__0219b764
#define EnemyGurhacia_HyenaBarkState_Ctor           FUN_overlay_24__0219b778
#define EnemyGurhacia_HyenaLungeState_Ctor          FUN_overlay_24__0219b78c
#define EnemyGurhacia_HyenaFlinchState_Ctor         FUN_overlay_24__0219b7a0
#define EnemyGurhacia_HyenaDeathState_Ctor          FUN_overlay_24__0219b7b4
#define EnemyGurhacia_HyenaAi_Dtor                  FUN_overlay_24__0219b7c8
#define EnemyGurhacia_HyenaAi_DeletingDtor          FUN_overlay_24__0219b85c
#define EnemyGurhacia_HyenaAi_OnDamage              FUN_overlay_24__0219b8f8
#define EnemyGurhacia_HyenaAi_OnDeath               FUN_overlay_24__0219b90c
#define EnemyGurhacia_HyenaAi_SelectState           FUN_overlay_24__0219b920
#define EnemyGurhacia_HyenaAi_AcquireTarget         FUN_overlay_24__0219ba00
#define EnemyGurhacia_HyenaAi_CanLungeTarget        FUN_overlay_24__0219ba24
#define EnemyGurhacia_HyenaAi_CanStrafeTarget       FUN_overlay_24__0219ba58
#define EnemyGurhacia_HyenaAi_IsBusy                FUN_overlay_24__0219ba78
#define EnemyGurhacia_HyenaAi_GetDefaultState       FUN_overlay_24__0219ba94
#define EnemyGurhacia_HyenaIdleState_Enter          FUN_overlay_24__0219ba98
#define EnemyGurhacia_HyenaIdleState_DeletingDtor   FUN_overlay_24__0219bc18
#define EnemyGurhacia_HyenaApproachState_Enter      FUN_overlay_24__0219bc24
#define EnemyGurhacia_HyenaApproachState_DeletingDtor FUN_overlay_24__0219bd3c
#define EnemyGurhacia_HyenaLungeState_Enter         FUN_overlay_24__0219bd48
#define EnemyGurhacia_HyenaLungeState_Update        FUN_overlay_24__0219bdcc
#define EnemyGurhacia_HyenaLungeState_DeletingDtor  FUN_overlay_24__0219be18
#define EnemyGurhacia_HyenaFlinchState_Enter        FUN_overlay_24__0219be24
#define EnemyGurhacia_HyenaFlinchState_Update       FUN_overlay_24__0219be38
#define EnemyGurhacia_HyenaFlinchState_DeletingDtor FUN_overlay_24__0219be58
#define EnemyGurhacia_HyenaDeathState_Enter         FUN_overlay_24__0219be64
#define EnemyGurhacia_HyenaDeathState_Update        FUN_overlay_24__0219be8c
#define EnemyGurhacia_HyenaDeathState_DeletingDtor  FUN_overlay_24__0219bee8
#define EnemyGurhacia_HyenaBarkState_Enter          FUN_overlay_24__0219bef4
#define EnemyGurhacia_HyenaBarkState_Update         FUN_overlay_24__0219bf18
#define EnemyGurhacia_HyenaBarkState_DeletingDtor   FUN_overlay_24__0219bf44

/* Static parameter initializers */
#define EnemyGurhacia_InitSnakeBiteParams           FUN_overlay_24__0219bf74
#define EnemyGurhacia_InitSnakeLungeParams          FUN_overlay_24__0219bf88
#define EnemyGurhacia_InitSnakeBurrowParams         FUN_overlay_24__0219bfd4
#define EnemyGurhacia_InitSnakeApproachParams       FUN_overlay_24__0219bfe8
#define EnemyGurhacia_InitLionAggroParams           FUN_overlay_24__0219c00c
#define EnemyGurhacia_InitLionBreathParams          FUN_overlay_24__0219c020
#define EnemyGurhacia_InitLizardMoveParams          FUN_overlay_24__0219c040
#define EnemyGurhacia_InitLizardAiParams            FUN_overlay_24__0219c060
#define EnemyGurhacia_InitLizardAttackParams        FUN_overlay_24__0219c09c
#define EnemyGurhacia_InitVultureAiParams           FUN_overlay_24__0219c0b0
#define EnemyGurhacia_InitVultureAttackParams       FUN_overlay_24__0219c0c4
#define EnemyGurhacia_InitVultureRetreatParams      FUN_overlay_24__0219c0e8
#define EnemyGurhacia_InitVultureWanderParams       FUN_overlay_24__0219c0fc
#define EnemyGurhacia_InitHyenaStrafeParams         FUN_overlay_24__0219c130
#define EnemyGurhacia_InitHyenaAiParams             FUN_overlay_24__0219c15c
#define EnemyGurhacia_InitHyenaIdleParams           FUN_overlay_24__0219c170
#define EnemyGurhacia_InitHyenaApproachParams       FUN_overlay_24__0219c194
#define EnemyGurhacia_InitHyenaLungeParams          FUN_overlay_24__0219c1b8

/* ---- Overlay ov024 function prototypes (guarded with OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_02197F80
extern void *EnemyGurhacia_SnakeAi_Ctor(void *);
#endif
#ifndef OV_SELF_02198040
extern void *EnemyGurhacia_SnakeIdleState_Ctor(void *);
#endif
#ifndef OV_SELF_02198054
extern void *EnemyGurhacia_AiStateBase_Ctor(void *);
#endif
#ifndef OV_SELF_02198064
extern void *EnemyGurhacia_SnakeFlinchState_Ctor(void *);
#endif
#ifndef OV_SELF_02198078
extern void *EnemyGurhacia_SnakeDeathState_Ctor(void *);
#endif
#ifndef OV_SELF_0219808C
extern void *EnemyGurhacia_SnakeApproachState_Ctor(void *);
#endif
#ifndef OV_SELF_021980A0
extern void *EnemyGurhacia_SnakeBurrowState_Ctor(void *);
#endif
#ifndef OV_SELF_021980B4
extern void *EnemyGurhacia_SnakeBiteState_Ctor(void *);
#endif
#ifndef OV_SELF_021980C8
extern void *EnemyGurhacia_SnakeLungeState_Ctor(void *);
#endif
#ifndef OV_SELF_021980DC
extern void *EnemyGurhacia_SnakeEmergeState_Ctor(void *);
#endif
#ifndef OV_SELF_021980F0
extern void *EnemyGurhacia_SnakeSubmergeState_Ctor(void *);
#endif
#ifndef OV_SELF_021983A0
extern int EnemyGurhacia_SnakeAi_GetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_021983AC
extern int EnemyGurhacia_SnakeAi_GetTargetVel(void *, void *);
#endif
#ifndef OV_SELF_02198D80
extern void *EnemyGurhacia_SnakeActor_Ctor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198E20
extern unsigned int EnemyGurhacia_SnakeActor_CalcYawDiff(void *, const void *);
#endif
#ifndef OV_SELF_02198E70
extern unsigned short EnemyGurhacia_SnakeActor_TurnToward(void *, const void *, int, int);
#endif
#ifndef OV_SELF_02198F74
extern void *EnemyGurhacia_LionActor_Ctor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198FBC
extern void EnemyGurhacia_LionActor_SteerAndMove(void *, const void *, int, unsigned short);
#endif
#ifndef OV_SELF_021990A0
extern void EnemyGurhacia_LionActor_AddPositionDelta(void *, const void *);
#endif
#ifndef OV_SELF_021990D0
extern void EnemyGurhacia_LionActor_StartRecoil(void *, const void *);
#endif
#ifndef OV_SELF_021991C0
extern void EnemyGurhacia_LionActor_SendTargetSync(const void *, int);
#endif
#ifndef OV_SELF_021991F0
extern void *EnemyGurhacia_LionAi_Ctor(void *);
#endif
#ifndef OV_SELF_021992B0
extern void *EnemyGurhacia_LionIdleState_Ctor(void *);
#endif
#ifndef OV_SELF_021992C4
extern void *EnemyGurhacia_LionFlinchState_Ctor(void *);
#endif
#ifndef OV_SELF_021992D8
extern void *EnemyGurhacia_LionDeathState_Ctor(void *);
#endif
#ifndef OV_SELF_021992EC
extern void *EnemyGurhacia_LionWalkState_Ctor(void *);
#endif
#ifndef OV_SELF_02199300
extern void *EnemyGurhacia_LionFireballState_Ctor(void *);
#endif
#ifndef OV_SELF_02199314
extern void *EnemyGurhacia_LionBreathState_Ctor(void *);
#endif
#ifndef OV_SELF_02199328
extern void *EnemyGurhacia_LionRoarState_Ctor(void *);
#endif
#ifndef OV_SELF_0219933C
extern void *EnemyGurhacia_LionRestState_Ctor(void *);
#endif
#ifndef OV_SELF_02199670
extern void EnemyGurhacia_ConeQuery_Init(EnemyGurhaciaConeQuery *);
#endif
#ifndef OV_SELF_0219969C
extern void EnemyGurhacia_ConeQuery_SetMinDist(EnemyGurhaciaConeQuery *, int);
#endif
#ifndef OV_SELF_021996C8
extern void EnemyGurhacia_ConeQuery_SetMaxDist(EnemyGurhaciaConeQuery *, int);
#endif
#ifndef OV_SELF_021997D4
extern void EnemyGurhacia_LionAi_SetCooldown(void *, int);
#endif
#ifndef OV_SELF_02199804
extern int EnemyGurhacia_LionAi_GetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_02199810
extern void EnemyGurhacia_LionAi_UpdateTarget(void *);
#endif
extern int EnemyGurhacia_LionAi_SetSyncedTarget(void *, int);
#ifndef OV_SELF_0219A284
extern void *EnemyGurhacia_LizardActor_Ctor(void *, void *);
#endif
#ifndef OV_SELF_0219A34C
extern void EnemyGurhacia_LizardActor_SpawnSpitProj(void *);
#endif
#ifndef OV_SELF_0219A440
extern void *EnemyGurhacia_LizardAi_Ctor(void *);
#endif
#ifndef OV_SELF_0219A4C8
extern void *EnemyGurhacia_LizardIdleState_Ctor(void *);
#endif
#ifndef OV_SELF_0219A4DC
extern void *EnemyGurhacia_LizardAttackState_Ctor(void *);
#endif
#ifndef OV_SELF_0219A4F0
extern void *EnemyGurhacia_LizardFlinchState_Ctor(void *);
#endif
#ifndef OV_SELF_0219A504
extern void *EnemyGurhacia_LizardDeathState_Ctor(void *);
#endif
#ifndef OV_SELF_0219A518
extern void *EnemyGurhacia_LizardTauntState_Ctor(void *);
#endif
#ifndef OV_SELF_0219A52C
extern void *EnemyGurhacia_LizardMoveState_Ctor(void *);
#endif
#ifndef OV_SELF_0219A720
extern void EnemyGurhacia_LizardAi_AcquireTarget(void *);
#endif
#ifndef OV_SELF_0219A7D8
extern int EnemyGurhacia_LizardAi_CanBiteTarget(void *, void *);
#endif
#ifndef OV_SELF_0219A820
extern int EnemyGurhacia_LizardAi_CanSpitTarget(void *, void *);
#endif
#ifndef OV_SELF_0219A884
extern int EnemyGurhacia_LizardAi_IsAtDefaultState(void *);
#endif
#ifndef OV_SELF_0219AB34
extern void *EnemyGurhacia_VultureActor_Ctor(void *, void *);
#endif
#ifndef OV_SELF_0219AC30
extern void *EnemyGurhacia_VultureAi_Ctor(void *);
#endif
#ifndef OV_SELF_0219ACA8
extern void *EnemyGurhacia_VultureIdleState_Ctor(void *);
#endif
#ifndef OV_SELF_0219ACBC
extern void *EnemyGurhacia_VultureAttackState_Ctor(void *);
#endif
#ifndef OV_SELF_0219ACD0
extern void *EnemyGurhacia_VultureFlinchState_Ctor(void *);
#endif
#ifndef OV_SELF_0219ACE4
extern void *EnemyGurhacia_VultureRetreatState_Ctor(void *);
#endif
#ifndef OV_SELF_0219ACF8
extern void *EnemyGurhacia_VultureWanderState_Ctor(void *);
#endif
#ifndef OV_SELF_0219AE70
extern void EnemyGurhacia_VultureAi_AcquireTarget(void *);
#endif
#ifndef OV_SELF_0219AE94
extern int EnemyGurhacia_VultureAi_CanSwoopTarget(void *, void *);
#endif
#ifndef OV_SELF_0219B594
extern void *EnemyGurhacia_HyenaActor_Ctor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219B5EC
extern void EnemyGurhacia_HyenaActor_MoveScaled(void *, const void *);
#endif
#ifndef OV_SELF_0219B62C
extern void EnemyGurhacia_HyenaActor_SteerScaled(void *, const void *);
#endif
#ifndef OV_SELF_0219B660
extern int EnemyGurhacia_HyenaActor_IsMoveBit1Set(void *);
#endif
#ifndef OV_SELF_0219B6A0
extern void *EnemyGurhacia_HyenaAi_Ctor(void *);
#endif
#ifndef OV_SELF_0219B73C
extern void *EnemyGurhacia_HyenaIdleState_Ctor(void *);
#endif
#ifndef OV_SELF_0219B750
extern void *EnemyGurhacia_HyenaApproachState_Ctor(void *);
#endif
#ifndef OV_SELF_0219B764
extern void *EnemyGurhacia_HyenaStrafeState_Ctor(void *);
#endif
#ifndef OV_SELF_0219B778
extern void *EnemyGurhacia_HyenaBarkState_Ctor(void *);
#endif
#ifndef OV_SELF_0219B78C
extern void *EnemyGurhacia_HyenaLungeState_Ctor(void *);
#endif
#ifndef OV_SELF_0219B7A0
extern void *EnemyGurhacia_HyenaFlinchState_Ctor(void *);
#endif
#ifndef OV_SELF_0219B7B4
extern void *EnemyGurhacia_HyenaDeathState_Ctor(void *);
#endif
#ifndef OV_SELF_0219BA00
extern void EnemyGurhacia_HyenaAi_AcquireTarget(void *);
#endif
#ifndef OV_SELF_0219BA24
extern int EnemyGurhacia_HyenaAi_CanLungeTarget(void *, const int *);
#endif
#ifndef OV_SELF_0219BA58
extern int EnemyGurhacia_HyenaAi_CanStrafeTarget(void *, const int *);
#endif
#ifndef OV_SELF_0219BA78
extern int EnemyGurhacia_HyenaAi_IsBusy(void *);
#endif

#ifdef __cplusplus
}
#endif

#endif /* PSZ_OV024_H */
