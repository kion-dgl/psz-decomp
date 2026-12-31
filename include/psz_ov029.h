/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov029 (EnemyArca — Arca Plant enemy actors, AI state machines,
 * and attacks: Finjer [Finjer R/G/B], Korse [Korse/Akorse], and Arkzein
 * [Arkzein/Arkzein R]).
 */
#ifndef PSZ_OV029_H
#define PSZ_OV029_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum EnemyArcaBoolEnum {
    ENEMY_ARCA_FALSE = 0,
    ENEMY_ARCA_TRUE  = 1
} EnemyArcaBoolEnum;

#define OV029_ENUM_BOOL(cond)         ((cond) ? ENEMY_ARCA_TRUE : ENEMY_ARCA_FALSE)
#define OV029_IS_TRUE(cond)           (OV029_ENUM_BOOL(cond) != 0)
#define OV029_IS_ZERO_TEST(cond)      (OV029_ENUM_BOOL(cond) == 0)
#define OV029_BOOL_NEZ(expr)          ((expr) != 0)
#define OV029_CPP_BOOL_EQ(cond)       (OV_BOOL_TEST(cond) == 1)
#define OV029_CPP_BOOL_NZ(cond)       (OV_BOOL_TEST(cond) != 0)
#define OV029_FX_MUL(a, b)            ((int)(((long long)(a) * (b) + 0x800LL) >> 12))
#define OV029_FX_MUL_I(a, b)          ((int)(((long long)(a) * (b) + 2048) >> 12))
#define OV029_FX_MUL_U(a, b)          ((int)((unsigned long long)((long long)(a) * (b) + 2048) >> 12))
#define OV029_FX_MUL_U16(a, b)        ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV029_FX_SQ_I(v)              ((int)(((long long)(v) * (v) + 0x800) >> 12))
#define OV029_FX_SQ_U(v)              ((int)(((unsigned long long)((long long)(v) * (v) + 2048)) >> 12))
#define OV029_SINCOS_IDX(yaw)         (((int)(yaw) >> 4) * 2)
#define OV029_VOLATILE_S32(expr)      (*(OvVs32 *)&(expr))
#define OV029_VOLATILE_S32_VAL(expr)  ((int)(OvVs32)(expr))
#define OV029_VCALL4_RELEASE(obj)     (((EnemyArcaReleaseFn)(*(unsigned int **)(obj))[4])(obj))
#define OV029_VCALL11_EVENT(obj, ev)  (((EnemyArcaEventFn)(*(unsigned int **)(obj))[11])((obj), (ev)))
#define OV029_PTR_U32(sym)            ((unsigned int)(sym))
#define OV029_PTR_U32_OFF(sym)        ((unsigned int)(sym) + 0u)
#define OV029_PTR_VPTR(sym)           ((void *)((unsigned int)(sym)))

typedef void (*EnemyArcaReleaseFn)(void *);
typedef void (*EnemyArcaEventFn)(void *, unsigned int);
typedef void (*EnemyArcaFxInitFn)(unsigned int *, unsigned int);
typedef int  (*EnemyArcaGetPosFn)(int, void *);

#define OV029_CALL_STATIC_FX_INIT(sym, val) \
    (((EnemyArcaFxInitFn)((unsigned int)(g_EnemyArca_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV029_CALL_GET_ACTOR_POS(handle, out) \
    (((EnemyArcaGetPosFn)((unsigned int)(g_EnemyArca_GetActorPosThumb) + 0u))((handle), (out)))

/* ---- EnemyArca tuning constants ---- */
#define ENEMY_ARCA_FX_ONE                   0x1000
#define ENEMY_ARCA_FX_TWO                   0x2000
#define ENEMY_ARCA_FX_NEG_ONE               (-4096)
#define ENEMY_ARCA_ANGLE_QUARTER            0x4000u
#define ENEMY_ARCA_ANGLE_HALF               0x8000u
#define ENEMY_ARCA_ANGLE_THREE_QUARTER      0xc000u
#define ENEMY_ARCA_ANGLE_FULL               0x10000u
#define ENEMY_ARCA_HANDLE_NONE              (-1)
#define ENEMY_ARCA_HANDLE_NONE_U            (~0u)
#define ENEMY_ARCA_FLAG_DEAD_DONE           0x10000u
#define ENEMY_ARCA_STATUS_CONFUSED          3

#define ENEMY_ARCA_SPECIES_KORSE            35
#define ENEMY_ARCA_SPECIES_AKORSE           36
#define ENEMY_ARCA_SPECIES_FINJER_R         37
#define ENEMY_ARCA_SPECIES_FINJER_G         38
#define ENEMY_ARCA_SPECIES_FINJER_B         39
#define ENEMY_ARCA_SPECIES_ARKZEIN          40
#define ENEMY_ARCA_SPECIES_ARKZEIN_R        41

#define ENEMY_ARCA_FINJER_AI_SIZE           0x54u
#define ENEMY_ARCA_KORSE_ACTOR_SIZE         220u
#define ENEMY_ARCA_KORSE_AI_SIZE            0x6cu
#define ENEMY_ARCA_ARKZEIN_ACTOR_SIZE       324u
#define ENEMY_ARCA_ARKZEIN_AI_SIZE          0x60u

#define ENEMY_ARCA_FINJER_LOCK_HEIGHT       0x1ccd
#define ENEMY_ARCA_KORSE_LOCK_HEIGHT        0x199a
#define ENEMY_ARCA_ARKZEIN_LOCK_HEIGHT      0x1800

/* ---- Core math & actor structures ---- */
typedef struct EnemyArcaVec3 {
    int x;
    int y;
    int z;
} EnemyArcaVec3;

typedef struct EnemyArcaMtx33 {
    int m[9];
} EnemyArcaMtx33;

typedef struct EnemyArcaMtx43 {
    int m[12];
} EnemyArcaMtx43;

typedef struct EnemyArcaJointFrame {
    EnemyArcaVec3 copy;
    EnemyArcaVec3 position;
    EnemyArcaMtx33 matrix33;
    EnemyArcaMtx43 matrix43;
} EnemyArcaJointFrame;

typedef struct EnemyArcaEffectObj {
    unsigned char pad_00[0x50];
    EnemyArcaVec3 scale;
    EnemyArcaVec3 pos;
    unsigned short pad_68;
    unsigned short yaw;
    unsigned short pitch;
    unsigned short pad_6e;
    EnemyArcaMtx33 rot_mtx;
} EnemyArcaEffectObj;

typedef struct EnemyArcaPlayerActor {
    unsigned char pad_00[0x9c];
    EnemyArcaVec3 pos;
} EnemyArcaPlayerActor;

typedef struct EnemyArcaNetRecord {
    int key_a;
    int key_b;
    int meta;
    int payload;
} EnemyArcaNetRecord;

typedef struct EnemyArcaProjDesc {
    unsigned short hdr[7];
    unsigned short pad_0e;
    unsigned int   pad_10[3];
    unsigned int   flags;
    EnemyArcaVec3  pos;
    EnemyArcaVec3  scale;
    unsigned int   pad_38[7];
    int            effect_id;
    int            owner_id;
    unsigned int   pad_5c[2];
} EnemyArcaProjDesc;

typedef struct EnemyArcaKorseOrder {
    int command;
    int next_slot;
} EnemyArcaKorseOrder;

typedef struct EnemyArcaArkzeinMissile {
    int           timer;
    int           fx_handle;
    int           col_handle;
    EnemyArcaVec3 vel;
} EnemyArcaArkzeinMissile;

typedef struct EnemyArcaArkzeinOrb {
    int           timer;
    int           col_handle;
    int           aux_col_handle;
    int           fx_handle;
    EnemyArcaVec3 pos;
    EnemyArcaVec3 dir;
} EnemyArcaArkzeinOrb;

/* ---- Enemy Actor structures ---- */
typedef struct EnemyArcaFinjerActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    signed char  **species_info;
    unsigned char  pad_18[0x20];
    EnemyArcaVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned int   pad_48;
    EnemyArcaVec3  scale;
    unsigned char  pad_58[0x0c];
    unsigned char  status_sub[0x30];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    int            boost_fx_handle;
    int            boost_cooldown;
    EnemyArcaVec3  glide_vel;
    int            is_leader;
    int            is_circling;
} EnemyArcaFinjerActor;

typedef struct EnemyArcaKorseActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    unsigned char  pad_14[0x24];
    EnemyArcaVec3  pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x1c];
    unsigned char  status_sub[0x30];
    unsigned int   actor_flags;
    unsigned char  pad_98[0x3c];
    int            is_leader;
    int            self_destruct_armed;
} EnemyArcaKorseActor;

typedef struct EnemyArcaArkzeinActor {
    void                   *vtable;
    unsigned char           pad_04[0x08];
    int                     actor_id;
    void                   *ai_ctrl;
    signed char           **species_info;
    short                   current_hp;
    short                   pad_1a;
    unsigned char           pad_1c[0x18];
    int                     hp_threshold_unit;
    EnemyArcaVec3           pos;
    unsigned short          yaw;
    unsigned short          pad_46;
    unsigned char           pad_48[0x4c];
    unsigned int            actor_flags;
    unsigned char           pad_98[0x3c];
    EnemyArcaArkzeinMissile missiles[3];
    EnemyArcaArkzeinOrb     homing_orb;
} EnemyArcaArkzeinActor;

/* ---- AI Controller & State structures ---- */
typedef struct EnemyArcaStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} EnemyArcaStateBase;

typedef struct EnemyArcaTimedState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   timer;
    int   extra;
} EnemyArcaTimedState;

typedef struct EnemyArcaKorseStrafeState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    int            elapsed;
    unsigned short strafe_angle;
    unsigned short pad_12;
} EnemyArcaKorseStrafeState;

typedef struct EnemyArcaKorsePanicState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   cycle_count;
    short spin_rate;
    short pad_12;
    int   frame_count;
} EnemyArcaKorsePanicState;

typedef struct EnemyArcaArkzeinChargeState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   phase;
    int   rush_cycles;
} EnemyArcaArkzeinChargeState;

typedef struct EnemyArcaFinjerAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_flinch;
    void         *state_death;
    void         *state_idle;
    void         *state_charge;
    void         *state_attack;
    void         *state_orbit;
    int           next_action;
    int           target_id;
} EnemyArcaFinjerAi;

typedef struct EnemyArcaKorseAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_strafe;
    void         *state_flinch;
    void         *state_death;
    void         *state_panic;
    void         *state_shoot;
    void         *state_aim;
    int           local_target_id;
    int           formation_slot;
    int           aim_cooldown_flag;
    int           shoot_cooldown_flag;
    int           strafe_repeat_limit;
    int           strafe_repeat_count;
    int           last_synced_order;
    int           has_leader;
} EnemyArcaKorseAi;

typedef struct EnemyArcaArkzeinAi {
    void         *vtable;
    void         *actor;
    void         *current_state;
    void         *pad_0c;
    void         *default_state;
    unsigned int  pad_14[6];
    unsigned int  lock_flags;
    void         *state_spawn;
    void         *state_death;
    void         *state_flinch;
    void         *state_idle;
    void         *state_approach;
    void         *state_charge;
    void         *state_missile;
    void         *state_orb_shot;
    void         *state_rear_attack;
    int           target_id;
    int           attack_cooldown_flag;
    unsigned int  hp_flinch_mask;
} EnemyArcaArkzeinAi;

/* ---- ARM9 global bridges ---- */
#define g_EnemyArca_StaticFxInitThumb       DAT_02042961
#define g_EnemyArca_GetActorPosThumb        DAT_020866b5
#define g_EnemyArca_InvalidFxHandle         DAT_020ed09c
#define g_EnemyArca_InvalidColliderHandle   DAT_020ed0a0
#define g_EnemyArca_SinCosTable             DAT_020ed83c
#define g_EnemyArca_StateBaseVtable         DAT_020f6fb0
#define g_EnemyArca_ZeroVec3                DAT_020fc958
#define g_EnemyArca_ZeroFx                  DAT_020fc988
#define g_EnemyArca_FieldActorMgr           DAT_02108cf4
#define g_EnemyArca_EnemyResourceCache      DAT_02108d5c
#define g_EnemyArca_FieldStateMgr           DAT_0210e24c
#define g_EnemyArca_RngState                DAT_0211c844

extern unsigned char      g_EnemyArca_StaticFxInitThumb[];
extern unsigned char      g_EnemyArca_GetActorPosThumb[];
extern int                g_EnemyArca_InvalidFxHandle;
extern int                g_EnemyArca_InvalidColliderHandle;
extern const short        g_EnemyArca_SinCosTable[];
extern unsigned char      g_EnemyArca_StateBaseVtable[];
extern EnemyArcaVec3      g_EnemyArca_ZeroVec3;
extern int                g_EnemyArca_ZeroFx;
extern void              *g_EnemyArca_FieldActorMgr;
extern void              *g_EnemyArca_EnemyResourceCache;
extern char              *g_EnemyArca_FieldStateMgr;
extern unsigned long long g_EnemyArca_RngState[3];

/* ---- ov029 global bridges ---- */
#define g_EnemyArca_FinjerShotOffset        DAT_overlay_29__0219b880
#define g_EnemyArca_KorseShotForward        DAT_overlay_29__0219b898
#define g_EnemyArca_ArkzeinMissileForward   DAT_overlay_29__0219b8b4
#define g_EnemyArca_ArkzeinOrbForward       DAT_overlay_29__0219b8c0

#define g_EnemyArca_FinjerChargeParams      DAT_overlay_29__0219bb60
#define g_EnemyArca_FinjerChargeDurationRef data_overlay_29__0219bb60
#define g_EnemyArca_FinjerChargeBoostScale  DAT_overlay_29__0219bb64
#define g_EnemyArca_FinjerChargeMinSpeed    DAT_overlay_29__0219bb68
#define g_EnemyArca_FinjerChargeBrakeScale  DAT_overlay_29__0219bb6c
#define g_EnemyArca_FinjerChargeLeadFactor  DAT_overlay_29__0219bb70
#define g_EnemyArca_FinjerChargeAccel       DAT_overlay_29__0219bb74

#define g_EnemyArca_FinjerChargeStateVt     DAT_overlay_29__0219bb80
#define g_EnemyArca_FinjerFlinchStateVt     DAT_overlay_29__0219bb9c
#define g_EnemyArca_FinjerDeathStateVt      DAT_overlay_29__0219bbb8

#define g_EnemyArca_FinjerOrbitMaxDist      DAT_overlay_29__0219bbcc
#define g_EnemyArca_FinjerOrbitBoostScale   DAT_overlay_29__0219bbd0
#define g_EnemyArca_FinjerOrbitNearDist     DAT_overlay_29__0219bbd4
#define g_EnemyArca_FinjerOrbitFarDist      DAT_overlay_29__0219bbd8
#define g_EnemyArca_FinjerOrbitLeadFactor   DAT_overlay_29__0219bbdc
#define g_EnemyArca_FinjerOrbitAccel        DAT_overlay_29__0219bbe0

#define g_EnemyArca_FinjerOrbitStateVt      DAT_overlay_29__0219bbec
#define g_EnemyArca_FinjerAttackStateVt     DAT_overlay_29__0219bc08
#define g_EnemyArca_FinjerIdleStateVt       DAT_overlay_29__0219bc24
#define g_EnemyArca_FinjerGlideParams       DAT_overlay_29__0219bc38
#define g_EnemyArca_FinjerGlideDampRef      data_overlay_29__0219bc38
#define g_EnemyArca_FinjerGlideSfxThresh    DAT_overlay_29__0219bc3c
#define g_EnemyArca_FinjerActorVt           DAT_overlay_29__0219bc48
#define g_EnemyArca_FinjerAiVt              DAT_overlay_29__0219bca4
#define g_EnemyArca_FinjerSpawnStateVt      DAT_overlay_29__0219bcc8

#define g_EnemyArca_KorseDeathStateVt       DAT_overlay_29__0219bce4
#define g_EnemyArca_KorseActorVt            DAT_overlay_29__0219bd00
#define g_EnemyArca_KorseSquadState         DAT_overlay_29__0219bd54
#define g_EnemyArca_KorseLeaderId           DAT_overlay_29__0219bd5c
#define g_EnemyArca_KorseAiVt               DAT_overlay_29__0219bd68
#define g_EnemyArca_KorseSpawnStateVt       DAT_overlay_29__0219bd8c
#define g_EnemyArca_KorseAimSpeed           DAT_overlay_29__0219bda0
#define g_EnemyArca_KorseAimStateVt         DAT_overlay_29__0219bdac
#define g_EnemyArca_KorseStrafeParams       DAT_overlay_29__0219bdc0
#define g_EnemyArca_KorseStrafeDurRefA      DAT_a_0219bdc0
#define g_EnemyArca_KorseStrafeDurLimit     lbl_0219bdc0
#define g_EnemyArca_KorseFormationSpacing   DAT_overlay_29__0219bdc4
#define g_EnemyArca_KorseFollowerTurnSpeed  DAT_overlay_29__0219bdc8
#define g_EnemyArca_KorseFollowerMoveSpeed  DAT_overlay_29__0219bdcc
#define g_EnemyArca_KorseLeaderTurnSpeed    DAT_overlay_29__0219bdd0
#define g_EnemyArca_KorseLeaderMoveSpeed    DAT_overlay_29__0219bdd4
#define g_EnemyArca_KorseStrafeStateVt      DAT_overlay_29__0219bde0
#define g_EnemyArca_KorseFlinchStateVt      DAT_overlay_29__0219bdfc
#define g_EnemyArca_KorseShootStateVt       DAT_overlay_29__0219be18
#define g_EnemyArca_KorsePanicSpeed         DAT_overlay_29__0219be2c
#define g_EnemyArca_KorsePanicStateVt       DAT_overlay_29__0219be38

#define g_EnemyArca_ArkzeinApproachSpeed    DAT_overlay_29__0219be4c
#define g_EnemyArca_ArkzeinApproachKeepCos  DAT_overlay_29__0219be50
#define g_EnemyArca_ArkzeinApproachEnterCos DAT_overlay_29__0219be54
#define g_EnemyArca_ArkzeinApproachStateVt  DAT_overlay_29__0219be60
#define g_EnemyArca_ArkzeinProjSpeeds       DAT_overlay_29__0219be74
#define g_EnemyArca_ArkzeinMissileSpeed     DAT_overlay_29__0219be78
#define g_EnemyArca_ArkzeinOrbSpawnOffset   DAT_overlay_29__0219be7c
#define g_EnemyArca_ArkzeinOrbFxOffset      DAT_overlay_29__0219be88
#define g_EnemyArca_ArkzeinActorVt          DAT_overlay_29__0219be9c
#define g_EnemyArca_ArkzeinAiParams         DAT_overlay_29__0219bef0
#define g_EnemyArca_ArkzeinFrontCosThresh   DAT_overlay_29__0219bef4
#define g_EnemyArca_ArkzeinOrbCosThresh     DAT_overlay_29__0219bef8
#define g_EnemyArca_ArkzeinChargeRangeSq    DAT_overlay_29__0219befc
#define g_EnemyArca_ArkzeinMissileRangeSq   DAT_overlay_29__0219bf00
#define g_EnemyArca_ArkzeinAiVt             DAT_overlay_29__0219bf0c
#define g_EnemyArca_ArkzeinSpawnStateVt     DAT_overlay_29__0219bf30
#define g_EnemyArca_ArkzeinFlinchStateVt    DAT_overlay_29__0219bf4c
#define g_EnemyArca_ArkzeinDeathStateVt     DAT_overlay_29__0219bf68
#define g_EnemyArca_ArkzeinRearAttackVt     DAT_overlay_29__0219bf84
#define g_EnemyArca_ArkzeinOrbShotStateVt   DAT_overlay_29__0219bfa0
#define g_EnemyArca_ArkzeinChargeSpeed      DAT_overlay_29__0219bfb4
#define g_EnemyArca_ArkzeinChargeStateVt    DAT_overlay_29__0219bfc0
#define g_EnemyArca_ArkzeinMissileStateVt   DAT_overlay_29__0219bfdc
#define g_EnemyArca_ArkzeinIdleStateVt      DAT_overlay_29__0219bff8
#define g_EnemyArca_KorseOrder              DAT_overlay_29__0219c020

extern const EnemyArcaVec3  g_EnemyArca_FinjerShotOffset;
extern const EnemyArcaVec3  g_EnemyArca_KorseShotForward;
extern const EnemyArcaVec3  g_EnemyArca_ArkzeinMissileForward;
extern const EnemyArcaVec3  g_EnemyArca_ArkzeinOrbForward;

extern int                  g_EnemyArca_FinjerChargeParams[];
extern const int            g_EnemyArca_FinjerChargeDurationRef[];
extern int                  g_EnemyArca_FinjerChargeBoostScale;
extern int                  g_EnemyArca_FinjerChargeMinSpeed;
extern int                  g_EnemyArca_FinjerChargeBrakeScale;
extern int                  g_EnemyArca_FinjerChargeLeadFactor;
extern int                  g_EnemyArca_FinjerChargeAccel;

extern unsigned char        g_EnemyArca_FinjerChargeStateVt[];
extern unsigned char        g_EnemyArca_FinjerFlinchStateVt[];
extern unsigned char        g_EnemyArca_FinjerDeathStateVt[];

extern int                  g_EnemyArca_FinjerOrbitMaxDist;
extern int                  g_EnemyArca_FinjerOrbitBoostScale;
extern int                  g_EnemyArca_FinjerOrbitNearDist;
extern int                  g_EnemyArca_FinjerOrbitFarDist;
extern int                  g_EnemyArca_FinjerOrbitLeadFactor;
extern int                  g_EnemyArca_FinjerOrbitAccel;

extern unsigned char        g_EnemyArca_FinjerOrbitStateVt[];
extern unsigned char        g_EnemyArca_FinjerAttackStateVt[];
extern unsigned char        g_EnemyArca_FinjerIdleStateVt[];
extern int                  g_EnemyArca_FinjerGlideParams[];
extern int                  g_EnemyArca_FinjerGlideDampRef[];
extern int                  g_EnemyArca_FinjerGlideSfxThresh;
extern unsigned char        g_EnemyArca_FinjerActorVt[];
extern unsigned char        g_EnemyArca_FinjerAiVt[];
extern unsigned char        g_EnemyArca_FinjerSpawnStateVt[];

extern unsigned char        g_EnemyArca_KorseDeathStateVt[];
extern unsigned char        g_EnemyArca_KorseActorVt[];
extern int                  g_EnemyArca_KorseSquadState[];
extern int                  g_EnemyArca_KorseLeaderId;
extern unsigned char        g_EnemyArca_KorseAiVt[];
extern unsigned char        g_EnemyArca_KorseSpawnStateVt[];
extern int                  g_EnemyArca_KorseAimSpeed;
extern unsigned char        g_EnemyArca_KorseAimStateVt[];
extern int                  g_EnemyArca_KorseStrafeParams[];
extern int                  g_EnemyArca_KorseStrafeDurRefA[];
extern const int            g_EnemyArca_KorseStrafeDurLimit;
extern int                  g_EnemyArca_KorseFormationSpacing;
extern int                  g_EnemyArca_KorseFollowerTurnSpeed;
extern int                  g_EnemyArca_KorseFollowerMoveSpeed;
extern int                  g_EnemyArca_KorseLeaderTurnSpeed;
extern int                  g_EnemyArca_KorseLeaderMoveSpeed;
extern unsigned char        g_EnemyArca_KorseStrafeStateVt[];
extern unsigned char        g_EnemyArca_KorseFlinchStateVt[];
extern unsigned char        g_EnemyArca_KorseShootStateVt[];
extern int                  g_EnemyArca_KorsePanicSpeed;
extern unsigned char        g_EnemyArca_KorsePanicStateVt[];

extern int                  g_EnemyArca_ArkzeinApproachSpeed;
extern int                  g_EnemyArca_ArkzeinApproachKeepCos;
extern int                  g_EnemyArca_ArkzeinApproachEnterCos;
extern unsigned char        g_EnemyArca_ArkzeinApproachStateVt[];
extern int                  g_EnemyArca_ArkzeinProjSpeeds[];
extern int                  g_EnemyArca_ArkzeinMissileSpeed;
extern EnemyArcaVec3        g_EnemyArca_ArkzeinOrbSpawnOffset;
extern EnemyArcaVec3        g_EnemyArca_ArkzeinOrbFxOffset;
extern unsigned char        g_EnemyArca_ArkzeinActorVt[];
extern int                  g_EnemyArca_ArkzeinAiParams[];
extern int                  g_EnemyArca_ArkzeinFrontCosThresh;
extern int                  g_EnemyArca_ArkzeinOrbCosThresh;
extern int                  g_EnemyArca_ArkzeinChargeRangeSq;
extern int                  g_EnemyArca_ArkzeinMissileRangeSq;
extern unsigned char        g_EnemyArca_ArkzeinAiVt[];
extern unsigned char        g_EnemyArca_ArkzeinSpawnStateVt[];
extern unsigned char        g_EnemyArca_ArkzeinFlinchStateVt[];
extern unsigned char        g_EnemyArca_ArkzeinDeathStateVt[];
extern unsigned char        g_EnemyArca_ArkzeinRearAttackVt[];
extern unsigned char        g_EnemyArca_ArkzeinOrbShotStateVt[];
extern int                  g_EnemyArca_ArkzeinChargeSpeed;
extern unsigned char        g_EnemyArca_ArkzeinChargeStateVt[];
extern unsigned char        g_EnemyArca_ArkzeinMissileStateVt[];
extern unsigned char        g_EnemyArca_ArkzeinIdleStateVt[];
extern EnemyArcaKorseOrder  g_EnemyArca_KorseOrder;

/* ---- ARM9 function bridges (arm9_bridges.json) ---- */
#define FbMem_ZeroBytes                     FUN_0200c938
#define vec3_copy                           FUN_020345f0
#define FieldActorMgr_FindSlot              FUN_020352a4
#define EnemyActor_Ctor                     FUN_020352dc
#define vec3_set                            FUN_02035408
#define StageActor_BaseDtorV5               FUN_02035518
#define FieldRand_Mod                       FUN_02035b60
#define G10_Vec3Sub                         FUN_02036348
#define G8Vec3_NormalizeInPlace             FUN_02036368
#define G8EnemyActor_SetPos                 FUN_02036384
#define G10_Vec3Add                         FUN_0203647c
#define G10_ProjDescInit                    FUN_0203666c
#define G10_Vec3AddInPlace                  FUN_02036848
#define G8EnemyActor_GetSpeed               FUN_02036c34
#define G9AnimSys_GetBaseDelta              FUN_02036c64
#define G9Actor_GetModelSlot                FUN_02036c88
#define StageActor_LockFxBit                FUN_02036f08
#define G8EnemyActor_GetForward             FUN_02036f7c
#define StageActor_SetYawFromVec            FUN_02036fa8
#define StageActor_SteerTowardDirV5         FUN_02036fbc
#define StageActor_GetDeltaToTarget         FUN_020370b8
#define PartyActor_GetForwardVector         FUN_020370ec
#define StageActor_RandRange                FUN_02037208
#define StageAudio_PlaySfxAtPos             FUN_02037254
#define EnemyAI_FindNearestTarget           FUN_02037294
#define G10_Vec3Length                      FUN_02037390
#define Enemy_SpawnRangedAttack             FUN_02037404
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
#define CombatActor_NotifyHitV5             FUN_020439ac
#define ModelPartList_SetPartVisible        FUN_02043ea4
#define ModelPartList_SetPartOffset         FUN_02043f30
#define ModelPartList_SetPartRotY           FUN_02043f94
#define ModelPartList_SetPartRotZ           FUN_02043fb4
#define G9EnemyPart_SetHitFlag              FUN_02044570
#define ColliderList_SetSlotActive          FUN_020445a8
#define G10_ProjSpawnObject                 FUN_02046d94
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
#define FieldCache_InsertOrUpdate           FUN_020729a4
#define NetRecordTable_FindByPair           FUN_02072a14
#define NetRecordTable_FindNthByKey         FUN_02072a40
#define ActionEntryPool_CountByKey          FUN_02072a70
#define FieldPropMgr_SpawnActor             FUN_02074e9c
#define HandleTable_FindFreeSlot            FUN_02074f94
#define HandleTable_BindSlot                FUN_02074fc4
#define HandleTable_ResolveObject           FUN_02075040
#define FieldHandleTable_ReleaseEntry       FUN_02075068
#define HandleTable_IsEmpty                 FUN_02075090
#define ActorSub_GetKind                    FUN_0207f770
#define PartyMgr_FindNearestMember          FUN_020868f0
#define ActorQuery_IsValidTargetId          FUN_02086a44
#define CurveVec3_ScaleFx32                 FUN_02091cc0
#define CurveSpline_ScaleVec3InPlace        FUN_02092654
#define Vec3Fx_CopyNormalize                FUN_020b78d0
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define Math_RotateVecY                     FUN_020bbfbc
#define Fx32_MulToDst                       FUN_020bc5cc
#define Fx32_DivPtr                         FUN_020bc610

/* ---- ov029 function name bridges ---- */
#define EnemyArca_FinjerChargeUpdate        FUN_overlay_29__02197fd8
#define EnemyArca_FinjerChargeDelDtor       FUN_overlay_29__021981c0
#define EnemyArca_FinjerFlinchEnter         FUN_overlay_29__021981cc
#define EnemyArca_FinjerFlinchUpdate        FUN_overlay_29__021981ec
#define EnemyArca_FinjerFlinchDelDtor       FUN_overlay_29__0219820c
#define EnemyArca_FinjerDeathEnter          FUN_overlay_29__02198218
#define EnemyArca_FinjerDeathUpdate         FUN_overlay_29__0219823c
#define EnemyArca_FinjerDeathDelDtor        FUN_overlay_29__02198298
#define EnemyArca_FinjerOrbitEnter          FUN_overlay_29__021982a4
#define EnemyArca_FinjerOrbitDelDtor        FUN_overlay_29__021985b8
#define EnemyArca_FinjerAttackEnter         FUN_overlay_29__021985c4
#define EnemyArca_FinjerAttackUpdate        FUN_overlay_29__021985e4
#define EnemyArca_FinjerAttackDelDtor       FUN_overlay_29__02198608
#define EnemyArca_FinjerIdleEnter           FUN_overlay_29__02198614
#define EnemyArca_FinjerIdleUpdate          FUN_overlay_29__021986c0
#define EnemyArca_FinjerIsActiveLeader      FUN_overlay_29__0219871c
#define EnemyArca_FinjerIdleDelDtor         FUN_overlay_29__0219874c
#define EnemyArca_FinjerCtor                FUN_overlay_29__02198758
#define EnemyArca_FinjerDtor                FUN_overlay_29__02198804
#define EnemyArca_FinjerDelDtor             FUN_overlay_29__02198824
#define EnemyArca_FinjerCreateAi            FUN_overlay_29__02198868
#define EnemyArca_FinjerGetLockOnHeight     FUN_overlay_29__0219887c
#define EnemyArca_FinjerHandleAnimEvent     FUN_overlay_29__02198888
#define EnemyArca_FinjerNoopEventA          FUN_overlay_29__021988ac
#define EnemyArca_FinjerOnSyncOrder         FUN_overlay_29__021988b0
#define EnemyArca_FinjerNoopEventB          FUN_overlay_29__021988c8
#define EnemyArca_FinjerUpdateGlide         FUN_overlay_29__021988cc
#define EnemyArca_FinjerApplyBoost          FUN_overlay_29__021989d4
#define EnemyArca_FinjerSyncBoostFx         FUN_overlay_29__02198a80
#define EnemyArca_FinjerSpawnSpeciesFx      FUN_overlay_29__02198afc
#define EnemyArca_FinjerSpawnJointFx        FUN_overlay_29__02198b90
#define EnemyArca_FinjerFireShot            FUN_overlay_29__02198c10
#define EnemyArca_FinjerApplyLeaderOrder    FUN_overlay_29__02198c8c
#define EnemyArca_FinjerTurnToward          FUN_overlay_29__02198cf8
#define EnemyArca_FinjerAiCtor              FUN_overlay_29__02198dcc
#define EnemyArca_FinjerSpawnStateCtor      FUN_overlay_29__02198e68
#define EnemyArca_StateBaseCtor             FUN_overlay_29__02198e7c
#define EnemyArca_FinjerFlinchStateCtor     FUN_overlay_29__02198e8c
#define EnemyArca_FinjerDeathStateCtor      FUN_overlay_29__02198ea0
#define EnemyArca_FinjerIdleStateCtor       FUN_overlay_29__02198eb4
#define EnemyArca_FinjerChargeStateCtor     FUN_overlay_29__02198ec8
#define EnemyArca_FinjerAttackStateCtor     FUN_overlay_29__02198edc
#define EnemyArca_FinjerOrbitStateCtor      FUN_overlay_29__02198ef0
#define EnemyArca_FinjerAiDtor              FUN_overlay_29__02198f04
#define EnemyArca_FinjerAiDelDtor           FUN_overlay_29__02198f98
#define EnemyArca_FinjerAiDecideState       FUN_overlay_29__02199034
#define EnemyArca_FinjerAiOnHit             FUN_overlay_29__02199094
#define EnemyArca_FinjerAiOnDeath           FUN_overlay_29__021990a8
#define EnemyArca_FinjerAiAcquireTarget     FUN_overlay_29__02199138
#define EnemyArca_FinjerAiGetTargetPos      FUN_overlay_29__02199170
#define EnemyArca_FinjerAiGetSpawnState     FUN_overlay_29__0219917c
#define EnemyArca_FinjerSpawnEnter          FUN_overlay_29__02199180
#define EnemyArca_FinjerSpawnUpdate         FUN_overlay_29__021991a4
#define EnemyArca_FinjerSpawnDelDtor        FUN_overlay_29__021991d0

#define EnemyArca_KorseDeathEnter           FUN_overlay_29__021991dc
#define EnemyArca_KorseDeathUpdate          FUN_overlay_29__02199290
#define EnemyArca_KorseDeathExit            FUN_overlay_29__021992d0
#define EnemyArca_KorseDeathDelDtor         FUN_overlay_29__021992f0
#define EnemyArca_KorseCreate               FUN_overlay_29__021992fc
#define EnemyArca_KorseCtor                 FUN_overlay_29__02199318
#define EnemyArca_KorseDtor                 FUN_overlay_29__0219935c
#define EnemyArca_KorseDelDtor              FUN_overlay_29__02199388
#define EnemyArca_KorseCreateAi             FUN_overlay_29__021993bc
#define EnemyArca_KorseHandleAnimEvent      FUN_overlay_29__021993d0
#define EnemyArca_KorseForwardAnimEvent     FUN_overlay_29__021993e8
#define EnemyArca_KorseNoopEvent            FUN_overlay_29__021993f4
#define EnemyArca_KorseMoveByDir            FUN_overlay_29__021993f8
#define EnemyArca_KorseSteerTowardDir       FUN_overlay_29__02199438
#define EnemyArca_KorseSpawnJointFx         FUN_overlay_29__0219945c
#define EnemyArca_KorseFireShot             FUN_overlay_29__021994bc
#define EnemyArca_KorseSpawnBlastFx         FUN_overlay_29__02199538
#define EnemyArca_KorseEvalParabolaEase     FUN_overlay_29__02199598
#define EnemyArca_KorseGetLockOnHeight      FUN_overlay_29__02199604
#define EnemyArca_KorseAiCtor               FUN_overlay_29__02199610
#define EnemyArca_KorseSpawnStateCtor       FUN_overlay_29__021996b8
#define EnemyArca_KorseStrafeStateCtor      FUN_overlay_29__021996cc
#define EnemyArca_KorseFlinchStateCtor      FUN_overlay_29__021996e0
#define EnemyArca_KorseDeathStateCtor       FUN_overlay_29__021996f4
#define EnemyArca_KorsePanicStateCtor       FUN_overlay_29__02199708
#define EnemyArca_KorseShootStateCtor       FUN_overlay_29__0219971c
#define EnemyArca_KorseAimStateCtor         FUN_overlay_29__02199730
#define EnemyArca_KorseAiDtor               FUN_overlay_29__02199744
#define EnemyArca_KorseAiDelDtor            FUN_overlay_29__021997d8
#define EnemyArca_KorseAiOnHit              FUN_overlay_29__02199874
#define EnemyArca_KorseAiOnDeath            FUN_overlay_29__021998a4
#define EnemyArca_KorseAiDecideState        FUN_overlay_29__021998c0
#define EnemyArca_KorseAiAcquireTarget      FUN_overlay_29__021998fc
#define EnemyArca_KorseAiDecideLeader       FUN_overlay_29__02199950
#define EnemyArca_KorseAiSyncFollowerOrder  FUN_overlay_29__02199a8c
#define EnemyArca_KorseAiBroadcastOrder     FUN_overlay_29__02199afc
#define EnemyArca_KorseAiCheckAimWindow     FUN_overlay_29__02199b18
#define EnemyArca_KorseAiAdvanceStrafeCount FUN_overlay_29__02199b4c
#define EnemyArca_KorseAiCheckShootWindow   FUN_overlay_29__02199b60
#define EnemyArca_KorseAiGetTargetId        FUN_overlay_29__02199b94
#define EnemyArca_KorseAiClearTargetId      FUN_overlay_29__02199ba8
#define EnemyArca_KorseAiIsFollower         FUN_overlay_29__02199bb8
#define EnemyArca_KorseAiGetSpawnState      FUN_overlay_29__02199bd4
#define EnemyArca_KorseSpawnEnter           FUN_overlay_29__02199bd8
#define EnemyArca_KorseSpawnUpdate          FUN_overlay_29__02199bfc
#define EnemyArca_KorseSpawnDelDtor         FUN_overlay_29__02199c28
#define EnemyArca_KorseAimEnter             FUN_overlay_29__02199c34
#define EnemyArca_KorseAimUpdate            FUN_overlay_29__02199c48
#define EnemyArca_KorseAimDelDtor           FUN_overlay_29__02199d0c
#define EnemyArca_KorseStrafeEnter          FUN_overlay_29__02199d18
#define EnemyArca_KorseStrafeUpdateLeader   FUN_overlay_29__02199db0
#define EnemyArca_KorseStrafeUpdateFollower FUN_overlay_29__02199e50
#define EnemyArca_KorseCalcFormationOffset  FUN_overlay_29__0219a038
#define EnemyArca_KorseStrafeDelDtor        FUN_overlay_29__0219a0ec
#define EnemyArca_KorseFlinchEnter          FUN_overlay_29__0219a0f8
#define EnemyArca_KorseFlinchUpdate         FUN_overlay_29__0219a10c
#define EnemyArca_KorseFlinchDelDtor        FUN_overlay_29__0219a130
#define EnemyArca_KorseShootEnter           FUN_overlay_29__0219a13c
#define EnemyArca_KorseShootUpdate          FUN_overlay_29__0219a188
#define EnemyArca_KorseShootDelDtor         FUN_overlay_29__0219a1a8
#define EnemyArca_KorsePanicEnter           FUN_overlay_29__0219a1b4
#define EnemyArca_KorsePanicUpdate          FUN_overlay_29__0219a1fc
#define EnemyArca_KorsePanicDelDtor         FUN_overlay_29__0219a2e4

#define EnemyArca_ArkzeinApproachEnter      FUN_overlay_29__0219a2f0
#define EnemyArca_ArkzeinApproachUpdate     FUN_overlay_29__0219a304
#define EnemyArca_ArkzeinApproachDelDtor    FUN_overlay_29__0219a4b4
#define EnemyArca_ArkzeinCreate             FUN_overlay_29__0219a4c0
#define EnemyArca_ArkzeinMissileSlotCtor    FUN_overlay_29__0219a4dc
#define EnemyArca_ArkzeinOrbSlotCtor        FUN_overlay_29__0219a4fc
#define EnemyArca_ArkzeinCtor               FUN_overlay_29__0219a52c
#define EnemyArca_ArkzeinDtor               FUN_overlay_29__0219a568
#define EnemyArca_ArkzeinDelDtor            FUN_overlay_29__0219a61c
#define EnemyArca_ArkzeinCreateAi           FUN_overlay_29__0219a6d8
#define EnemyArca_ArkzeinHandleAnimEvent    FUN_overlay_29__0219a6ec
#define EnemyArca_ArkzeinUpdateProjectiles  FUN_overlay_29__0219a730
#define EnemyArca_ArkzeinUpdateOrb          FUN_overlay_29__0219a740
#define EnemyArca_ArkzeinUpdateMissiles     FUN_overlay_29__0219a9d8
#define EnemyArca_ArkzeinMoveByDir          FUN_overlay_29__0219aad8
#define EnemyArca_ArkzeinSpawnBurstFx       FUN_overlay_29__0219ab08
#define EnemyArca_ArkzeinLaunchMissile      FUN_overlay_29__0219ab88
#define EnemyArca_ArkzeinLaunchOrb          FUN_overlay_29__0219acdc
#define EnemyArca_ArkzeinGetLockOnHeight    FUN_overlay_29__0219adc0
#define EnemyArca_ArkzeinAiCtor             FUN_overlay_29__0219adc8
#define EnemyArca_ArkzeinSpawnStateCtor     FUN_overlay_29__0219ae88
#define EnemyArca_ArkzeinFlinchStateCtor    FUN_overlay_29__0219ae9c
#define EnemyArca_ArkzeinDeathStateCtor     FUN_overlay_29__0219aeb0
#define EnemyArca_ArkzeinRearAttackStateCtor FUN_overlay_29__0219aec4
#define EnemyArca_ArkzeinOrbShotStateCtor   FUN_overlay_29__0219aed8
#define EnemyArca_ArkzeinChargeStateCtor    FUN_overlay_29__0219aeec
#define EnemyArca_ArkzeinMissileStateCtor   FUN_overlay_29__0219af00
#define EnemyArca_ArkzeinIdleStateCtor      FUN_overlay_29__0219af14
#define EnemyArca_ArkzeinApproachStateCtor  FUN_overlay_29__0219af28
#define EnemyArca_ArkzeinAiDtor             FUN_overlay_29__0219af3c
#define EnemyArca_ArkzeinAiDelDtor          FUN_overlay_29__0219aff4
#define EnemyArca_ArkzeinAiOnHit            FUN_overlay_29__0219b0b4
#define EnemyArca_ArkzeinAiOnDeath          FUN_overlay_29__0219b174
#define EnemyArca_ArkzeinAiDecideState      FUN_overlay_29__0219b188
#define EnemyArca_ArkzeinAiAcquireTarget    FUN_overlay_29__0219b254
#define EnemyArca_ArkzeinAiCanCharge        FUN_overlay_29__0219b278
#define EnemyArca_ArkzeinAiIsCloseRange     FUN_overlay_29__0219b2ac
#define EnemyArca_ArkzeinAiCanMissile       FUN_overlay_29__0219b2cc
#define EnemyArca_ArkzeinAiCanRearAttack    FUN_overlay_29__0219b32c
#define EnemyArca_ArkzeinAiCanOrbShot       FUN_overlay_29__0219b394
#define EnemyArca_ArkzeinAiIsBusy           FUN_overlay_29__0219b3e8
#define EnemyArca_ArkzeinAiGetSpawnState    FUN_overlay_29__0219b444
#define EnemyArca_ArkzeinSpawnEnter         FUN_overlay_29__0219b448
#define EnemyArca_ArkzeinSpawnUpdate        FUN_overlay_29__0219b46c
#define EnemyArca_ArkzeinSpawnDelDtor       FUN_overlay_29__0219b498
#define EnemyArca_ArkzeinFlinchEnter        FUN_overlay_29__0219b4a4
#define EnemyArca_ArkzeinFlinchUpdate       FUN_overlay_29__0219b4b8
#define EnemyArca_ArkzeinFlinchDelDtor      FUN_overlay_29__0219b4d8
#define EnemyArca_ArkzeinDeathEnter         FUN_overlay_29__0219b4e4
#define EnemyArca_ArkzeinDeathUpdate        FUN_overlay_29__0219b508
#define EnemyArca_ArkzeinDeathDelDtor       FUN_overlay_29__0219b544
#define EnemyArca_ArkzeinRearAttackEnter    FUN_overlay_29__0219b550
#define EnemyArca_ArkzeinRearAttackUpdate   FUN_overlay_29__0219b564
#define EnemyArca_ArkzeinRearAttackDelDtor  FUN_overlay_29__0219b58c
#define EnemyArca_ArkzeinOrbShotEnter       FUN_overlay_29__0219b598
#define EnemyArca_ArkzeinOrbShotUpdate      FUN_overlay_29__0219b5ac
#define EnemyArca_ArkzeinOrbShotDelDtor     FUN_overlay_29__0219b5d4
#define EnemyArca_ArkzeinChargeEnter        FUN_overlay_29__0219b5e0
#define EnemyArca_ArkzeinChargeUpdate       FUN_overlay_29__0219b5f8
#define EnemyArca_ArkzeinChargeAim          FUN_overlay_29__0219b628
#define EnemyArca_ArkzeinChargeRush         FUN_overlay_29__0219b708
#define EnemyArca_ArkzeinChargeRecover      FUN_overlay_29__0219b7dc
#define EnemyArca_ArkzeinChargeDelDtor      FUN_overlay_29__0219b7f8
#define EnemyArca_ArkzeinMissileEnter       FUN_overlay_29__0219b804
#define EnemyArca_ArkzeinMissileUpdate      FUN_overlay_29__0219b818
#define EnemyArca_ArkzeinMissileDelDtor     FUN_overlay_29__0219b840
#define EnemyArca_ArkzeinIdleEnter          FUN_overlay_29__0219b84c
#define EnemyArca_ArkzeinIdleDelDtor        FUN_overlay_29__0219b86c

#define EnemyArca_InitFinjerChargeParams    FUN_overlay_29__0219b8cc
#define EnemyArca_InitFinjerOrbitParams     FUN_overlay_29__0219b928
#define EnemyArca_InitFinjerGlideParams     FUN_overlay_29__0219b97c
#define EnemyArca_InitKorseRangeParam       FUN_overlay_29__0219b99c
#define EnemyArca_InitKorseAimSpeed         FUN_overlay_29__0219b9b0
#define EnemyArca_InitKorseStrafeParams     FUN_overlay_29__0219b9c4
#define EnemyArca_InitKorsePanicSpeed       FUN_overlay_29__0219ba24
#define EnemyArca_InitArkzeinApproachParams FUN_overlay_29__0219ba38
#define EnemyArca_InitArkzeinProjectileParams FUN_overlay_29__0219ba6c
#define EnemyArca_InitArkzeinAiParams       FUN_overlay_29__0219bab8
#define EnemyArca_InitArkzeinChargeSpeed    FUN_overlay_29__0219bb04

/* ---- ARM9 function prototypes ---- */
extern void           FbMem_ZeroBytes(void *, unsigned int);
extern void           vec3_copy(EnemyArcaVec3 *, const EnemyArcaVec3 *);
extern void          *FieldActorMgr_FindSlot(void *, int);
extern void          *EnemyActor_Ctor(void *, int, int);
extern void           vec3_set(void *, int, int, int);
extern void          *StageActor_BaseDtorV5(void *);
extern unsigned int   FieldRand_Mod(unsigned int);
extern void           G10_Vec3Sub(EnemyArcaVec3 *, const EnemyArcaVec3 *, const EnemyArcaVec3 *);
extern void           G8Vec3_NormalizeInPlace(EnemyArcaVec3 *);
extern void           G8EnemyActor_SetPos(void *, const void *);
extern void           G10_Vec3Add(void *, const void *, const void *);
extern void           G10_ProjDescInit(void *);
extern void           G10_Vec3AddInPlace(EnemyArcaVec3 *, const EnemyArcaVec3 *);
extern int            G8EnemyActor_GetSpeed(void *);
extern int            G9AnimSys_GetBaseDelta(void *);
extern void          *G9Actor_GetModelSlot(void *, int);
extern void           StageActor_LockFxBit(void *, int);
extern int            G8EnemyActor_GetForward(void *, void *);
extern void           StageActor_SetYawFromVec(void *, const void *);
extern void           StageActor_SteerTowardDirV5(void *, const EnemyArcaVec3 *);
extern int            StageActor_GetDeltaToTarget(void *, int, void *);
extern int            PartyActor_GetForwardVector(void *, int, void *);
extern unsigned int   StageActor_RandRange(void *, unsigned int);
extern int            StageAudio_PlaySfxAtPos(void *, int, int, const void *, int);
extern int            EnemyAI_FindNearestTarget(void *, const void *);
extern void           G10_Vec3Length(int *, const void *);
extern void           Enemy_SpawnRangedAttack(void *, void *, int, unsigned int, unsigned int, int);
extern void          *StageStateHost_CtorA(void *);
extern void          *StageStateHost_DtorB(void *);
extern void           StageStateMachine_QueueNext(void *, void *);
extern void           StageStateMachine_QueueDefault(void *);
extern void          *ActorReg_GetPlayer(void *);
extern int            G8Actor_IsReadyForWarp(void *);
extern unsigned short *EnemyResourceCache_GetSubResource(void *, int, int);
extern void           StageEvent_StartTrack(void *, int, int, int, int);
extern int            StageEvent_IsTrackEmpty(void *, int);
extern int            StageEvent_IsTrackEnding(void *, int);
extern int            StageEvent_IsTrackComplete(void *, int);
extern int            G10_ModelGetJointTransform(void *, int, void *, void *);
extern void           Upper4_StaticFxParam_Init(void *, unsigned int);
extern void           CombatActor_NotifyHitV5(int);
extern void           ModelPartList_SetPartVisible(void *, int, int);
extern void           ModelPartList_SetPartOffset(void *, int, const void *);
extern void           ModelPartList_SetPartRotY(void *, int, int);
extern void           ModelPartList_SetPartRotZ(void *, int, int);
extern void           G9EnemyPart_SetHitFlag(void *, int, int);
extern void           ColliderList_SetSlotActive(void *, int, int);
extern void          *G10_ProjSpawnObject(void *, int, int);
extern void           EffectNode_RefreshTransform(void *);
extern void           FbMtx33_MultVec(const EnemyArcaVec3 *, const EnemyArcaMtx33 *, EnemyArcaVec3 *);
extern void           NITRO_V4_MtxMultVec43(const EnemyArcaVec3 *, const EnemyArcaMtx43 *, EnemyArcaVec3 *);
#ifdef OV029_ARM_DOT_PRAGMA
#pragma thumb off
#endif
extern int            Arm_VecDotV5(const void *, const void *);
#ifdef OV029_ARM_DOT_PRAGMA
#pragma thumb on
#endif
#ifdef OV029_ARM_NORM_PRAGMA
#pragma thumb off
#endif
extern void           StageVec3_NormalizeHw(const void *, void *);
#ifdef OV029_ARM_NORM_PRAGMA
#pragma thumb on
#endif
extern unsigned short AT1_FX_Atan2Idx(int, int);
#ifdef OV029_ARM_ACOS_PRAGMA
#pragma thumb off
#endif
extern unsigned short FX_AcosIdx(int);
#ifdef OV029_ARM_ACOS_PRAGMA
#pragma thumb on
#endif
extern int            EffectPool_AllocSlot(void *, int, int, int);
extern void           ColliderPool_ReleaseSlot(void *, int);
extern void           ColliderPool_SetSlotPos(void *, int, const void *);
extern int            ColliderPool_GetSlotState(void *, int);
extern void           FieldCache_InsertOrUpdate(void *, int, int, void *, int, int);
extern void          *NetRecordTable_FindByPair(void *, int, int);
extern void          *NetRecordTable_FindNthByKey(void *, int, int);
extern int            ActionEntryPool_CountByKey(void *, int);
extern int            FieldPropMgr_SpawnActor(void *, int, int, int);
extern int            HandleTable_FindFreeSlot(void *);
extern int            HandleTable_BindSlot(void *, void *, int, int);
extern void          *HandleTable_ResolveObject(void *, int);
extern void           FieldHandleTable_ReleaseEntry(void *, int);
extern int            HandleTable_IsEmpty(void *);
extern int            ActorSub_GetKind(void *);
extern int            PartyMgr_FindNearestMember(const void *);
extern int            ActorQuery_IsValidTargetId(int);
extern void           CurveVec3_ScaleFx32(void *, const void *, const int *);
extern void           CurveSpline_ScaleVec3InPlace(void *, const int *);
#ifndef OV029_VEC3_NORMALIZE_RETVAL
extern void           Vec3Fx_CopyNormalize(void *, const void *);
#endif
extern void          *psz_new(unsigned int);
extern void           psz_delete(void *);
extern void           Math_RotateVecY(void *, unsigned short);
extern void           Fx32_MulToDst(void *, const void *, const void *);
extern void           Fx32_DivPtr(int *, const int *, const int *);

/* ---- ov029 function prototypes (OV_SELF guarded for mwccarm C99) ---- */
#ifndef OV_SELF_0219871C
extern int EnemyArca_FinjerIsActiveLeader(void *);
#endif
#ifndef OV_SELF_021989D4
extern void EnemyArca_FinjerApplyBoost(void *, const int *, const int *);
#endif
#ifndef OV_SELF_02198A80
extern void EnemyArca_FinjerSyncBoostFx(void *);
#endif
#ifndef OV_SELF_02198AFC
extern void EnemyArca_FinjerSpawnSpeciesFx(void *);
#endif
#ifndef OV_SELF_02198B90
extern void EnemyArca_FinjerSpawnJointFx(void *);
#endif
#ifndef OV_SELF_02198C10
extern void EnemyArca_FinjerFireShot(void *);
#endif
#ifndef OV_SELF_02198C8C
extern void EnemyArca_FinjerApplyLeaderOrder(void *);
#endif
#ifndef OV_SELF_02198CF8
extern unsigned short EnemyArca_FinjerTurnToward(void *, const EnemyArcaVec3 *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_02198DCC
extern void *EnemyArca_FinjerAiCtor(void *);
#endif
#ifndef OV_SELF_02198E68
extern void *EnemyArca_FinjerSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_02198E7C
extern void *EnemyArca_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_02198E8C
extern void *EnemyArca_FinjerFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_02198EA0
extern void *EnemyArca_FinjerDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02198EB4
extern void *EnemyArca_FinjerIdleStateCtor(void *);
#endif
#ifndef OV_SELF_02198EC8
extern void *EnemyArca_FinjerChargeStateCtor(void *);
#endif
#ifndef OV_SELF_02198EDC
extern void *EnemyArca_FinjerAttackStateCtor(void *);
#endif
#ifndef OV_SELF_02198EF0
extern void *EnemyArca_FinjerOrbitStateCtor(void *);
#endif
#ifndef OV_SELF_02199138
extern void EnemyArca_FinjerAiAcquireTarget(void *);
#endif
#ifndef OV_SELF_02199170
extern int EnemyArca_FinjerAiGetTargetPos(void *, EnemyArcaVec3 *);
#endif

#ifndef OV_SELF_02199318
extern void *EnemyArca_KorseCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021993F8
extern void EnemyArca_KorseMoveByDir(void *, const EnemyArcaVec3 *);
#endif
#ifndef OV_SELF_02199438
extern void EnemyArca_KorseSteerTowardDir(void *, const EnemyArcaVec3 *);
#endif
#ifndef OV_SELF_0219945C
extern void EnemyArca_KorseSpawnJointFx(void *);
#endif
#ifndef OV_SELF_021994BC
extern void EnemyArca_KorseFireShot(void *);
#endif
#ifndef OV_SELF_02199538
extern void EnemyArca_KorseSpawnBlastFx(void *);
#endif
#ifndef OV_SELF_02199598
extern void EnemyArca_KorseEvalParabolaEase(int *, void *, const int *, const int *);
#endif
#ifndef OV_SELF_02199610
extern void *EnemyArca_KorseAiCtor(void *);
#endif
#ifndef OV_SELF_021996B8
extern void *EnemyArca_KorseSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_021996CC
extern void *EnemyArca_KorseStrafeStateCtor(void *);
#endif
#ifndef OV_SELF_021996E0
extern void *EnemyArca_KorseFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_021996F4
extern void *EnemyArca_KorseDeathStateCtor(void *);
#endif
#ifndef OV_SELF_02199708
extern void *EnemyArca_KorsePanicStateCtor(void *);
#endif
#ifndef OV_SELF_0219971C
extern void *EnemyArca_KorseShootStateCtor(void *);
#endif
#ifndef OV_SELF_02199730
extern void *EnemyArca_KorseAimStateCtor(void *);
#endif
#ifndef OV_SELF_021998FC
extern void EnemyArca_KorseAiAcquireTarget(void *);
#endif
#ifndef OV_SELF_02199950
extern void EnemyArca_KorseAiDecideLeader(void *);
#endif
#ifndef OV_SELF_02199A8C
extern void EnemyArca_KorseAiSyncFollowerOrder(void *);
#endif
#ifndef OV_SELF_02199AFC
extern void EnemyArca_KorseAiBroadcastOrder(void *, int);
#endif
#ifndef OV_SELF_02199B18
extern int EnemyArca_KorseAiCheckAimWindow(void *, const int *);
#endif
#ifndef OV_SELF_02199B4C
extern int EnemyArca_KorseAiAdvanceStrafeCount(void *);
#endif
#ifndef OV_SELF_02199B60
extern int EnemyArca_KorseAiCheckShootWindow(void *, const int *);
#endif
#ifndef OV_SELF_02199B94
extern int EnemyArca_KorseAiGetTargetId(void *);
#endif
#ifndef OV_SELF_02199BA8
extern void *EnemyArca_KorseAiClearTargetId(void *);
#endif
#ifndef OV_SELF_02199BB8
extern int EnemyArca_KorseAiIsFollower(void *);
#endif
#ifndef OV_SELF_0219A038
extern int EnemyArca_KorseCalcFormationOffset(void *, int, EnemyArcaVec3 *);
#endif

#ifndef OV_SELF_0219A4DC
extern void *EnemyArca_ArkzeinMissileSlotCtor(void *);
#endif
#ifndef OV_SELF_0219A4FC
extern void *EnemyArca_ArkzeinOrbSlotCtor(void *);
#endif
#ifndef OV_SELF_0219A52C
extern void *EnemyArca_ArkzeinCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_0219A740
extern void EnemyArca_ArkzeinUpdateOrb(void *);
#endif
#ifndef OV_SELF_0219A9D8
extern void EnemyArca_ArkzeinUpdateMissiles(void *);
#endif
#ifndef OV_SELF_0219AAD8
extern void EnemyArca_ArkzeinMoveByDir(void *, const void *);
#endif
#ifndef OV_SELF_0219AB08
extern void EnemyArca_ArkzeinSpawnBurstFx(void *);
#endif
#ifndef OV_SELF_0219AB88
extern void EnemyArca_ArkzeinLaunchMissile(void *, int);
#endif
#ifndef OV_SELF_0219ACDC
extern void EnemyArca_ArkzeinLaunchOrb(void *, int);
#endif
#ifndef OV_SELF_0219ADC8
extern void *EnemyArca_ArkzeinAiCtor(void *);
#endif
#ifndef OV_SELF_0219AE88
extern void *EnemyArca_ArkzeinSpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219AE9C
extern void *EnemyArca_ArkzeinFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219AEB0
extern void *EnemyArca_ArkzeinDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219AEC4
extern void *EnemyArca_ArkzeinRearAttackStateCtor(void *);
#endif
#ifndef OV_SELF_0219AED8
extern void *EnemyArca_ArkzeinOrbShotStateCtor(void *);
#endif
#ifndef OV_SELF_0219AEEC
extern void *EnemyArca_ArkzeinChargeStateCtor(void *);
#endif
#ifndef OV_SELF_0219AF00
extern void *EnemyArca_ArkzeinMissileStateCtor(void *);
#endif
#ifndef OV_SELF_0219AF14
extern void *EnemyArca_ArkzeinIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219AF28
extern void *EnemyArca_ArkzeinApproachStateCtor(void *);
#endif
#ifndef OV_SELF_0219B254
extern void EnemyArca_ArkzeinAiAcquireTarget(void *);
#endif
#ifndef OV_SELF_0219B278
extern int EnemyArca_ArkzeinAiCanCharge(void *, const int *);
#endif
#ifndef OV_SELF_0219B2AC
extern int EnemyArca_ArkzeinAiIsCloseRange(void *, const int *);
#endif
#ifndef OV_SELF_0219B2CC
extern int EnemyArca_ArkzeinAiCanMissile(void *, const void *);
#endif
#ifndef OV_SELF_0219B32C
extern int EnemyArca_ArkzeinAiCanRearAttack(void *, const void *);
#endif
#ifndef OV_SELF_0219B394
extern int EnemyArca_ArkzeinAiCanOrbShot(void *, const void *);
#endif
#ifndef OV_SELF_0219B3E8
extern int EnemyArca_ArkzeinAiIsBusy(void *);
#endif
#ifndef OV_SELF_0219B628
extern void EnemyArca_ArkzeinChargeAim(void *);
#endif
#ifndef OV_SELF_0219B708
extern void EnemyArca_ArkzeinChargeRush(void *);
#endif
#ifndef OV_SELF_0219B7DC
extern void EnemyArca_ArkzeinChargeRecover(void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
struct EnemyArcaVec3Cpp {
    union {
        struct { int x, y, z; };
        int w[3];
    };
    inline EnemyArcaVec3Cpp() {}
    inline EnemyArcaVec3Cpp(int vx, int vy, int vz) { set(vx, vy, vz); }
    inline void set(int vx, int vy, int vz) { x = vx; y = vy; z = vz; }
    inline int z_val() const { return z; }
    inline int y_val() const { return y; }
    inline int x_val() const { return x; }
};

struct EnemyArcaFixed {
    int value;
    inline EnemyArcaFixed() {}
    inline EnemyArcaFixed(int raw) : value(raw) {}
    inline int operator>(const EnemyArcaFixed &other) const { return (value > other.value) ? 1 : 0; }
};

struct EnemyArcaApproachActor {
    char             pad_00[0x38];
    EnemyArcaVec3Cpp pos;
    unsigned short   yaw;
};

struct EnemyArcaApproachState {
    void                   *vtable;
    EnemyArcaApproachActor *actor;
    EnemyArcaArkzeinAi     *ai_ctrl;
    int                     aligned;
};

#ifdef OV029_VEC3_NORMALIZE_RETVAL
extern "C" {
extern EnemyArcaVec3Cpp Vec3Fx_CopyNormalize(const EnemyArcaVec3Cpp &);
}
#endif

#endif /* __cplusplus */

#endif /* PSZ_OV029_H */
