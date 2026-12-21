/* Readable-layer structs, constants, fixed-point helpers, and symbol bridges
 * for overlay ov031 (BossMother — Mother Trinity & Heaven's Mother final boss
 * AI, 5x5 arena grid, three floating blades, orbiting orbs, and hazard effects).
 */
#ifndef PSZ_OV031_H
#define PSZ_OV031_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral fixed-point, bool, and dispatch helpers ---- */
typedef enum BossMotherBoolEnum {
    BOSS_MOTHER_FALSE = 0,
    BOSS_MOTHER_TRUE  = 1
} BossMotherBoolEnum;

#define OV031_ENUM_BOOL(cond)           ((cond) ? BOSS_MOTHER_TRUE : BOSS_MOTHER_FALSE)
#define OV031_IS_TRUE(cond)             (OV031_ENUM_BOOL(cond) != 0)
#define OV031_IS_ZERO(cond)             (OV031_ENUM_BOOL(cond) == 0)
#define OV031_BOOL_EQ1(cond)            (OV031_ENUM_BOOL(cond) == 1)
#define OV031_BOOL_NEZ(expr)            ((expr) != 0)
#define OV031_CPP_BOOL_EQ1(cond)        (OV_BOOL_TEST(cond) == 1)
#define OV031_CPP_BOOL_NZ(cond)         (OV_BOOL_TEST(cond) != 0)
#define OV031_CPP_BOOL_Z(cond)          (OV_BOOL_TEST(cond) == 0)
#define OV031_FX_MUL(a, b)              ((int)(((long long)(a) * (b) + 0x800) >> 12))
#define OV031_FX_MUL_I(a, b)            ((int)(((long long)(a) * (b) + 2048) >> 12))
#define OV031_FX_MUL_U16(a, b)          ((unsigned short)(((long long)(a) * (b) + 2048) >> 12))
#define OV031_FX_SQ(v)                  ((int)(((long long)(v) * (v) + 0x800) >> 12))
#define OV031_INT_TO_FX_F(v)            ((int)((v) > 0 ? 0.5f + (float)((v) << 12) : (float)((v) << 12) - 0.5f))
#define OV031_SINCOS_IDX_MUL(yaw)       (((unsigned short)(yaw) >> 4) * 2)
#define OV031_SINCOS_IDX_SHL(yaw)       (((yaw) >> 4) << 1)
#define OV031_VOLATILE_S32(expr)        (*(OvVs32 *)&(expr))
#define OV031_VCALL4_RELEASE(obj)       (((BossMotherReleaseFn)(*(unsigned int **)(obj))[4])(obj))
#define OV031_VCALL21_EVENT(obj, ev)    (((BossMotherEventFn)(*(unsigned int **)(obj))[21])((obj), (ev)))
#define OV031_VCALL22_EVENT(obj, ev)    (((BossMotherEventFn)(*(unsigned int **)(obj))[22])((obj), (ev)))
#define OV031_PTR_U32(sym)              ((unsigned int)(sym))
#define OV031_PTR_VPTR(sym)             ((void *)((unsigned int)(sym)))
#define OV031_PTR_S8(sym)               ((signed char *)(sym))
#define OV031_VOLATILE_PKT(f)           ((volatile BossMotherBladeNetFrame *)&(f))
#define OV031_ACTION_POOL()             (g_BossMother_ActionMgr + 0x74)
#define OV031_ZERO_VEC3_BY_ADDR()       (*(const BossMotherVec3 *)((unsigned int)&g_BossMother_ZeroVec3))
#define OV031_ZERO_VEC3_BY_RAW()        (*(const BossMotherVec3 *)((unsigned int)g_BossMother_ZeroVec3))
#define OV031_IS_PHASE2_BIT(core)       (((core)->phase_flags & 2) ? 1 : 0)

typedef void (*BossMotherReleaseFn)(void *);
typedef void (*BossMotherEventFn)(void *, int);
typedef void (*BossMotherFxInitFn)(unsigned int *, unsigned int);
typedef int  (*BossMotherGetPosFn)(int, void *);
typedef void (*BossMotherOrbLaunchFn)(void *, const void *, int);

#define OV031_CALL_STATIC_FX_INIT(sym, val) \
    (((BossMotherFxInitFn)((unsigned int)(g_BossMother_StaticFxInitThumb) + 0u))( \
        (unsigned int *)((unsigned int)(sym) + 0u), (val)))
#define OV031_CALL_GET_ACTOR_POS(handle, out) \
    (((BossMotherGetPosFn)((unsigned int)(g_BossMother_GetActorPosThumb) + 0u))((handle), (out)))
#define OV031_CALL_ORB_LAUNCH(orb, pos, scalar) \
    (((BossMotherOrbLaunchFn)((unsigned int)(g_BossMother_OrbLaunchThumb) + 0u))((orb), (pos), (scalar)))

/* ---- BossMother tuning constants ---- */
#define BOSS_MOTHER_FX_ONE                  4096
#define BOSS_MOTHER_FX_TWO                  8192
#define BOSS_MOTHER_HANDLE_NONE             (-1)
#define BOSS_MOTHER_HANDLE_NONE_U           (~0u)
#define BOSS_MOTHER_GRID_DIM                5
#define BOSS_MOTHER_GRID_CELLS              25
#define BOSS_MOTHER_BLADE_COUNT             3
#define BOSS_MOTHER_MAX_PLAYERS             4
#define BOSS_MOTHER_ANGLE_EIGHTH            0x2000u
#define BOSS_MOTHER_ANGLE_QUARTER           0x4000u
#define BOSS_MOTHER_ANGLE_HALF              0x8000u
#define BOSS_MOTHER_ANGLE_THREE_QUARTER     0xc000u
#define BOSS_MOTHER_ANGLE_FULL              0x10000u
#define BOSS_MOTHER_METEOR_YAW_BASE         0x5000
#define BOSS_MOTHER_DEBRIS_MIN_VEL          0x99a
#define BOSS_MOTHER_FLAG_DEAD_DONE          0x10000u
#define BOSS_MOTHER_HALF_FLOAT_BITS         0x3f000000u
#define BOSS_MOTHER_SFX_BANK                28
#define BOSS_MOTHER_RES_CORE                66
#define BOSS_MOTHER_RES_BLADE               67
#define BOSS_MOTHER_BARRIER_RADIUS          0x5e66

/* ---- Core math & collision structures ---- */
typedef struct BossMotherVec3 {
    int x;
    int y;
    int z;
} BossMotherVec3;

typedef struct BossMotherUVec3 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
} BossMotherUVec3;

typedef struct BossMotherMtx33 {
    int m[9];
} BossMotherMtx33;

typedef struct BossMotherMtx43 {
    int m[12];
} BossMotherMtx43;

typedef struct BossMotherColBody8 {
    unsigned int words[8];
} BossMotherColBody8;

typedef struct BossMotherColShape9 {
    int                head;
    BossMotherColBody8 body;
} BossMotherColShape9;

typedef struct BossMotherGridOffset {
    signed char col;
    signed char row;
} BossMotherGridOffset;

typedef struct BossMotherFx {
    int v;
} BossMotherFx;

typedef struct BossMotherGridPattern {
    const BossMotherGridOffset *offsets;
    int                         count;
    int                         hit_value;
} BossMotherGridPattern;

typedef struct BossMotherComboSpec {
    int *blade_indices;
    int  count;
} BossMotherComboSpec;

typedef struct BossMotherGridCfg {
    int          scale_row;
    int          scale_col;
    unsigned int off_x;
    unsigned int off_y;
    unsigned int off_z;
} BossMotherGridCfg;

typedef struct BossMotherFxReq {
    unsigned short ids[7];
    unsigned short pad_0e;
    int            slot_a;
    int            slot_b;
    int            life;
    unsigned int   flags;
    BossMotherVec3 pos;
    BossMotherVec3 scale;
    short          rot[4];
    int            param_40;
    int            param_44;
    int            param_48;
    int            param_4c;
    int            param_50;
    int            kind;
    int            owner_id;
    int            damage_scale;
    int            tier;
} BossMotherFxReq;

typedef struct BossMotherBurstReq {
    unsigned char  prefix[32];
    BossMotherVec3 pos;
    BossMotherVec3 scale;
    unsigned char  middle[28];
    int            kind;
    int            owner_id;
    unsigned char  tail[8];
} BossMotherBurstReq;

typedef struct BossMotherCoreNetPkt {
    OvVu8         length;
    OvVu8         zero;
    OvVu8         type;
    OvVu8         reserved;
    int           sender_id;
    OvVu8         opcode;
    unsigned char padding[3];
    OvVu8         cmd;
    OvVu8         arg;
    volatile short yaw;
} BossMotherCoreNetPkt;

typedef struct BossMotherBladeNetPkt {
    unsigned char  length;
    unsigned char  zero;
    unsigned char  type;
    unsigned char  reserved;
    int            sender_id;
    unsigned char  opcode[4];
    signed char    cmd;
    signed char    cell;
    unsigned short yaw;
} BossMotherBladeNetPkt;

typedef struct BossMotherBladeNetFrame {
    signed char           cell;
    BossMotherBladeNetPkt pkt;
} BossMotherBladeNetFrame;

/* ---- BossMother actor, orb, grid, and AI structures ---- */
typedef struct BossMotherGrid {
    unsigned int cells[25];
} BossMotherGrid;

typedef struct BossMotherOrbPart {
    int            state;
    void          *owner_actor;
    int            part_index;
    int            frame_timer;
    int            move_delay;
    BossMotherVec3 current_pos;
    BossMotherVec3 target_pos;
} BossMotherOrbPart;

typedef struct BossMotherBladeActor {
    void             *vtable;
    unsigned char     pad_04[0x08];
    int               actor_id;
    void             *ai_ctrl;
    signed char     **species_info;
    unsigned char     pad_18[0x20];
    BossMotherVec3    pos;
    unsigned short    yaw;
    unsigned short    pad_46;
    unsigned char     pad_48[0x4c];
    unsigned int      actor_flags;
    unsigned char     pad_98[0x1c];
    int               lock_kind;
    unsigned char     pad_b8[0x1c];
    unsigned int      phase_flags;
    int               blade_slot;
    signed char       cur_cell;
    signed char       reserved_cell;
    unsigned short    pad_de;
    int               anim_channel;
    int               orb_part_index;
    int               hit_group;
    int               aura_handle;
    BossMotherOrbPart orb;
    int               haste_timer;
    unsigned int      aura_timer;
} BossMotherBladeActor;

typedef struct BossMotherBladeAi {
    void          *vtable;
    void          *actor;
    void          *current_state;
    void          *prev_state;
    void          *default_state;
    unsigned char  pad_14[0x18];
    unsigned int   ctrl_flags;
    void          *st_entry;
    void          *st_death;
    void          *st_attack;
    void          *st_idle;
    void          *st_jump;
    void          *st_turn;
    void          *st_combo;
    void          *st_flinch;
    int            pending_cmd;
    int            active_cmd;
    int            target_handle;
    signed char    target_cell;
    unsigned char  pad_5d;
    unsigned short target_yaw;
    short          stagger_hp;
    unsigned short pad_62;
} BossMotherBladeAi;

typedef struct BossMotherCoreActor {
    void          *vtable;
    unsigned char  pad_04[0x08];
    int            actor_id;
    void          *ai_ctrl;
    unsigned char  pad_14[0x24];
    BossMotherVec3 pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char  pad_48[0x6c];
    int            lock_kind;
    unsigned char  pad_b8[0x1c];
    unsigned int   phase_flags;
    BossMotherGrid grid;
    int            combo_id;
    int            barrier_handle;
} BossMotherCoreActor;

typedef struct BossMotherCoreAi {
    void          *vtable;
    void          *actor;
    void          *current_state;
    void          *prev_state;
    void          *default_state;
    unsigned char  pad_14[0x18];
    unsigned int   ctrl_flags;
    void          *st_intro;
    void          *st_death;
    void          *st_flinch;
    void          *st_idle;
    void          *st_cast;
    void          *st_rage;
    void          *st_summon;
    void          *st_meteor;
    void          *st_swipe;
    void          *st_beam;
    int            pending_cmd;
    int            active_cmd;
    int            target_handle;
    short          stagger_hp;
    unsigned short aim_yaw;
    int            repeat_count;
    int            blade_count;
} BossMotherCoreAi;

typedef struct BossMotherStateBase {
    void *vtable;
    void *actor;
    void *ai_ctrl;
} BossMotherStateBase;

typedef struct BossMotherTimedState {
    void *vtable;
    void *actor;
    void *ai_ctrl;
    int   timer;
} BossMotherTimedState;

typedef struct BossMotherTurnState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    unsigned short start_yaw;
    unsigned short target_yaw;
    int            duration;
} BossMotherTurnState;

typedef struct BossMotherEntryState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    int            step;
    BossMotherVec3 base_pos;
    int            elapsed;
    int            countdown;
} BossMotherEntryState;

typedef struct BossMotherJumpState {
    void          *vtable;
    void          *actor;
    void          *ai_ctrl;
    int            step;
    signed char    target_cell;
    unsigned char  pad_11[3];
    BossMotherVec3 start_pos;
    BossMotherVec3 end_pos;
    int            elapsed;
} BossMotherJumpState;

/* ---- Helper stack frames for exact mwccarm stack-layout parity ---- */
typedef struct BossMotherPillarCtorFrame {
    BossMotherVec3 spawn_pos;
    int            request[25];
} BossMotherPillarCtorFrame;

typedef struct BossMotherPillarSetupFrame {
    int            payload[2];
    int            upper[2];
    int            lower[2];
    BossMotherVec3 mask;
} BossMotherPillarSetupFrame;

typedef struct BossMotherOrbUpdateFrame {
    BossMotherVec3 fourth;
    BossMotherVec3 third;
    BossMotherVec3 second;
    BossMotherVec3 first;
} BossMotherOrbUpdateFrame;

typedef struct BossMotherMoveTowardFrame {
    int            reciprocal;
    int            delta;
    int            length;
    int            step;
    BossMotherVec3 sum;
    BossMotherVec3 scaled;
    BossMotherVec3 difference;
} BossMotherMoveTowardFrame;

typedef struct BossMotherDebrisSpawnFrame {
    int owner_id;
    int speed_scale;
    int vel_x;
    int vel_y;
    int vel_z;
} BossMotherDebrisSpawnFrame;

/* ---- ARM9 function symbol bridges ---- */
#define SoftFloat_Mul                       FUN_0200923c
#define SoftFloat_ToInt                     FUN_02009c50
#define SoftFloat_FromInt                   FUN_02009c84
#define SoftFloat_FromUint                  FUN_02009ccc
#define SoftFloat_Div                       FUN_02009f00
#define crt_mul64                           FUN_0200a380
#define crt_register_atexit                 FUN_0200c594
#define FbMem_ZeroBytes                     FUN_0200c938
#define G8ColMgr_GetInstance                FUN_02034b78
#define G8ColMgr_Register                   FUN_020350d0
#define G9TriggerMgr_RemoveBox              FUN_02035144
#define FieldActorMgr_FindSlot              FUN_020352a4
#define FieldActorSlot_GetActor             FUN_020352c0
#define EnemyActor_Ctor                     FUN_020352dc
#define vec3_set                            FUN_02035408
#define StageActor_BaseDtorV5               FUN_02035518
#define FieldRand_Mod                       FUN_02035b60
#define G10_Vec3Sub                         FUN_02036348
#define G10_Vec3Add                         FUN_0203647c
#define G10_ProjDescInit                    FUN_0203666c
#define G10_Vec3AddInPlace                  FUN_02036848
#define StageActor_SetScaleAndRefresh       FUN_02036b24
#define G8EnemyActor_GetSpeed               FUN_02036c34
#define StageActor_LockFxBit                FUN_02036f08
#define StageActor_RandRange                FUN_02037208
#define StageAudio_PlayCueAtPos             FUN_02037214
#define StageActor_SetStateFlagBit3         FUN_02037558
#define StageActor_ClearStateFlagBit3       FUN_02037568
#define StageQuest_GetDifficulty            FUN_02037578
#define StageStateHost_CtorA                FUN_02037760
#define StageStateHost_DtorB                FUN_02037848
#define StageStateMachine_QueueNext         FUN_02037910
#define PlayerActor_TeleportVec             FUN_02037ff0
#define ActorReg_GetPlayer                  FUN_02039200
#define PlayerActor_IsActive                FUN_0203bf3c
#define G8Actor_IsReadyForWarp              FUN_0203bf48
#define EnemyResourceCache_GetSubResource   FUN_0203ffe8
#define StageEvent_StartTrack               FUN_02040c0c
#define StageEvent_IsTrackEmpty             FUN_02040d2c
#define G10_ModelGetJointTransform          FUN_0204260c
#define Upper4_StaticFxParam_Init           FUN_02042960
#define CombatActor_NotifyHitV5             FUN_020439ac
#define ModelPartList_SetPartVisible        FUN_02043ea4
#define ModelPartList_SetPartOffset         FUN_02043f30
#define G9EnemyPart_SetHitFlag              FUN_02044570
#define ColliderList_SetSlotActive          FUN_020445a8
#define G10_ProjSpawnObject                 FUN_02046d94
#define EffectSpawnReq_BindKind             FUN_020472cc
#define FieldEnemy_InitBase                 FUN_0204734c
#define AuraFx_InitFromRequest              FUN_020473e8
#define Gp4_SaveActorBaseDtor               FUN_02047434
#define EffectBase_Update                   FUN_02047440
#define AuraFx_IsStateFinished              FUN_0204770c
#define G9ColShape_Copy                     FUN_02047798
#define G9Effect_RegisterHazardVol          FUN_020478ec
#define G9Effect_SpawnProjectileEx          FUN_02049f0c
#define TechHit_SubmitParams                FUN_0204ac24
#define EffectNode_CopyHeader               FUN_0204b268
#define EffectNode_RefreshTransform         FUN_0204bf88
#define BattleParty_GetMember               FUN_0204daa8
#define VecFx32_LengthV5                    FUN_0205c86c
#define AT1_FX_Atan2Idx                     FUN_0205c9e4
#define FieldCache_InsertOrUpdate           FUN_020729a4
#define NetRecordTable_FindByPair           FUN_02072a14
#define NetRecordTable_FindNthByKey         FUN_02072a40
#define ActionEntryPool_CountByKey          FUN_02072a70
#define HandleTable_FindFreeSlot            FUN_02074f94
#define HandleTable_BindSlot                FUN_02074fc4
#define HandleTable_ResolveObject           FUN_02075040
#define FieldHandleTable_ReleaseEntry       FUN_02075068
#define HandleTable_IsEmpty                 FUN_02075090
#define FieldActorId_IsValid                FUN_02078198
#define GameConfig_IsLocalPlayerContext     FUN_02084d00
#define G10_ActorGetWorldPos                FUN_020866b4
#define PartyMgr_FindNearestMember          FUN_020868f0
#define Vec3_CopyFromPtrs                   FUN_0208e78c
#define SubHud_GetGlobalContext             FUN_02090c20
#define SubHud_CalcSpatialAudio             FUN_02090f74
#define CurveSpline_ScaleVec3InPlace        FUN_02092654
#define psz_new                             FUN_020ba894
#define psz_delete                          FUN_020ba8ac
#define Fx32_MulToDst                       FUN_020bc5cc
#define Fx32_DivPtr                         FUN_020bc610
#define Fx32_InvPtr                         FUN_020bc648
#define Fx32_AbsToDst                       FUN_020bc658
#define NetSession_SendPacket               FUN_020bce3c
#define ColliderMgr_GetInstance             FUN_020be450
#define Col2D_SetSlotGroup                  FUN_020be4f8
#define Col2DMgr_RegisterObject             FUN_020beccc
#define ColliderMgr_ReleaseHandle           FUN_020bed1c
#define ColCircle_Init                      FUN_020bf680
#define Col2DSegment_Init                   FUN_020bf694
#define Col2D_OnNullNotify                  FUN_020c0484
#define Col2DQueryWork_Reset                FUN_020c0488
#define StageAudio_PlayCue                  FUN_020c193c
#define AudioMgr_PlayStreamSlot             FUN_020c1d7c

/* ---- Overlay ov031 function symbol bridges (BossMother) ---- */
#define BossMother_CoreCastUpdate           FUN_overlay_31__02197f94
#define BossMother_CoreCastDelDtor          FUN_overlay_31__02197fd0
#define BossMother_DebrisFxCtor             FUN_overlay_31__02197fdc
#define BossMother_DebrisFxDtor             FUN_overlay_31__02198064
#define BossMother_DebrisFxDelDtor          FUN_overlay_31__02198070
#define BossMother_DebrisFxUpdate           FUN_overlay_31__02198084
#define BossMother_CoreFlinchUpdate         FUN_overlay_31__02198168
#define BossMother_CoreFlinchDelDtor        FUN_overlay_31__021981ac
#define BossMother_PillarFxCtor             FUN_overlay_31__021981b8
#define BossMother_PillarFxDtor             FUN_overlay_31__02198250
#define BossMother_PillarFxDelDtor          FUN_overlay_31__02198288
#define BossMother_PillarFxSetup            FUN_overlay_31__021982c8
#define BossMother_PillarFxUpdate           FUN_overlay_31__02198384
#define BossMother_RingFxCtor               FUN_overlay_31__021983b4
#define BossMother_RingFxDtor               FUN_overlay_31__02198418
#define BossMother_RingFxDelDtor            FUN_overlay_31__02198424
#define BossMother_RingFxUpdate             FUN_overlay_31__02198438
#define BossMother_ShockwaveFxCtor          FUN_overlay_31__02198440
#define BossMother_ShockwaveFxDtor          FUN_overlay_31__021984b0
#define BossMother_ShockwaveFxDelDtor       FUN_overlay_31__021984e8
#define BossMother_ShockwaveFxSetup         FUN_overlay_31__02198528
#define BossMother_ShockwaveFxUpdate        FUN_overlay_31__0219858c
#define BossMother_BladeAttackDelDtor       FUN_overlay_31__021986f4
#define BossMother_OrbPartCtor              FUN_overlay_31__02198700
#define BossMother_OrbPartDtor              FUN_overlay_31__02198738
#define BossMother_OrbPartBind              FUN_overlay_31__0219873c
#define BossMother_OrbPartUpdate            FUN_overlay_31__0219876c
#define BossMother_OrbPartIsReady           FUN_overlay_31__0219883c
#define BossMother_OrbPartRecall            FUN_overlay_31__0219886c
#define BossMother_OrbPartDestroy           FUN_overlay_31__021988b4
#define BossMother_OrbPartCalcHomePos       FUN_overlay_31__02198968
#define BossMother_OrbPartLerpPos           FUN_overlay_31__021989ec
#define BossMother_BladeEntryEnter          FUN_overlay_31__02198af0
#define BossMother_BladeEntryUpdate         FUN_overlay_31__02198b24
#define BossMother_BladeEntryDelDtor        FUN_overlay_31__02198cfc
#define BossMother_BladeComboEnter          FUN_overlay_31__02198d08
#define BossMother_BladeComboUpdate         FUN_overlay_31__02198d78
#define BossMother_BladeComboDelDtor        FUN_overlay_31__02198dbc
#define BossMother_BladeDeathEnter          FUN_overlay_31__02198dc8
#define BossMother_BladeDeathUpdate         FUN_overlay_31__02198e0c
#define BossMother_BladeDeathDelDtor        FUN_overlay_31__02198eb8
#define BossMother_BladeFlinchEnter         FUN_overlay_31__02198ec4
#define BossMother_BladeFlinchDelDtor       FUN_overlay_31__02198f08
#define BossMother_BladeTurnEnter           FUN_overlay_31__02198f14
#define BossMother_BladeTurnCalcYaw         FUN_overlay_31__02198fd8
#define BossMother_BladeTurnDelDtor         FUN_overlay_31__02199048
#define BossMother_BladeIdleEnter           FUN_overlay_31__02199054
#define BossMother_BladeIdleDelDtor         FUN_overlay_31__021990e8
#define BossMother_BladeJumpEnter           FUN_overlay_31__021990f4
#define BossMother_BladeJumpUpdate          FUN_overlay_31__021991a4
#define BossMother_BladeJumpDelDtor         FUN_overlay_31__02199434
#define BossMother_BladeCtor                FUN_overlay_31__02199440
#define BossMother_GridGetInstance          FUN_overlay_31__021995ec
#define BossMother_BladeDtor                FUN_overlay_31__02199634
#define BossMother_BladeDelDtor             FUN_overlay_31__0219965c
#define BossMother_BladeCreateAi            FUN_overlay_31__021996a8
#define BossMother_BladeInitPosition        FUN_overlay_31__021996bc
#define BossMother_BladeHandleEvent         FUN_overlay_31__02199720
#define BossMother_BladePlayModeSfx         FUN_overlay_31__0219979c
#define BossMother_BladeNoopHookA           FUN_overlay_31__021997c4
#define BossMother_BladeNoopHookB           FUN_overlay_31__021997c8
#define BossMother_BladeUpdate              FUN_overlay_31__021997cc
#define BossMother_BladeMoveGridCell        FUN_overlay_31__0219982c
#define BossMother_BladeReleaseGridCells    FUN_overlay_31__02199860
#define BossMother_BladePlayRiseSfx         FUN_overlay_31__02199880
#define BossMother_BladePlayJumpSfx         FUN_overlay_31__021998a4
#define BossMother_BladePlayLandSfx         FUN_overlay_31__021998c8
#define BossMother_BladePlayTurnSfx         FUN_overlay_31__021998ec
#define BossMother_BladeLaunchOrb           FUN_overlay_31__02199910
#define BossMother_BladeResolveCombo        FUN_overlay_31__0219991c
#define BossMother_BladeSelectNextCell      FUN_overlay_31__021999bc
#define BossMother_BladeCalcCardinalYaw     FUN_overlay_31__02199bcc
#define BossMother_BladeSyncRageState       FUN_overlay_31__02199c5c
#define BossMother_BladeGetLockTarget       FUN_overlay_31__02199cb0
#define BossMother_BladeUpdateEnragedAura   FUN_overlay_31__02199cf4
#define BossMother_BladeFireWave            FUN_overlay_31__02199dd8
#define BossMother_BladeSpawnPillarGrid     FUN_overlay_31__02199f50
#define BossMother_BladeSpawnBurstFx        FUN_overlay_31__0219a06c
#define BossMother_BladeSpawnPillarFx       FUN_overlay_31__0219a0ac
#define BossMother_BladeSpawnRingFx         FUN_overlay_31__0219a0ec
#define BossMother_BladeSpawnShockwaveFx    FUN_overlay_31__0219a128
#define BossMother_CopyFxParam              FUN_overlay_31__0219a17c
#define BossMother_BladeDispatchNetPkt      FUN_overlay_31__0219a184
#define BossMother_BladeHandleNetCmd        FUN_overlay_31__0219a1c8
#define BossMother_BladeSendNetCmd          FUN_overlay_31__0219a1e4
#define BossMother_BladeAiCtor              FUN_overlay_31__0219a2b4
#define BossMother_BladeEntryStateCtor      FUN_overlay_31__0219a374
#define BossMother_StateBaseCtor            FUN_overlay_31__0219a388
#define BossMother_BladeDeathStateCtor      FUN_overlay_31__0219a398
#define BossMother_BladeAttackStateCtor     FUN_overlay_31__0219a3ac
#define BossMother_BladeIdleStateCtor       FUN_overlay_31__0219a3c0
#define BossMother_BladeJumpStateCtor       FUN_overlay_31__0219a3d4
#define BossMother_BladeTurnStateCtor       FUN_overlay_31__0219a3e8
#define BossMother_BladeComboStateCtor      FUN_overlay_31__0219a3fc
#define BossMother_BladeFlinchStateCtor     FUN_overlay_31__0219a410
#define BossMother_BladeAiDtor              FUN_overlay_31__0219a424
#define BossMother_BladeAiDelDtor           FUN_overlay_31__0219a4cc
#define BossMother_BladeAiUpdate            FUN_overlay_31__0219a578
#define BossMother_BladeAiAccumDamage       FUN_overlay_31__0219a600
#define BossMother_BladeAiForceDeath        FUN_overlay_31__0219a624
#define BossMother_BladeAiQueueCmd          FUN_overlay_31__0219a638
#define BossMother_BladeAiApplyNetCmd       FUN_overlay_31__0219a658
#define BossMother_BladeAiScaleStagger      FUN_overlay_31__0219a714
#define BossMother_BladeAiGetEntryState     FUN_overlay_31__0219a74c
#define BossMother_GridCtor                 FUN_overlay_31__0219a750
#define BossMother_GridDtor                 FUN_overlay_31__0219a768
#define BossMother_GridIsCellFree           FUN_overlay_31__0219a774
#define BossMother_GridIsValidCell          FUN_overlay_31__0219a798
#define BossMother_GridReserveCell          FUN_overlay_31__0219a7ac
#define BossMother_GridOccupyCell           FUN_overlay_31__0219a7c8
#define BossMother_GridReleaseReserved      FUN_overlay_31__0219a7e8
#define BossMother_GridReleaseOccupied      FUN_overlay_31__0219a808
#define BossMother_GridBlockCell            FUN_overlay_31__0219a828
#define BossMother_GridCellToWorldPos       FUN_overlay_31__0219a844
#define BossMother_GridCoordsToCell         FUN_overlay_31__0219a914
#define BossMother_GridCellToCoords         FUN_overlay_31__0219a944
#define BossMother_CoreDispatchNetPkt       FUN_overlay_31__0219a978
#define BossMother_CoreSendNetCmd           FUN_overlay_31__0219a9d8
#define BossMother_CoreIntroEnter           FUN_overlay_31__0219aa10
#define BossMother_CoreIntroDelDtor         FUN_overlay_31__0219aac4
#define BossMother_CoreBeamEnter            FUN_overlay_31__0219aad0
#define BossMother_CoreBeamUpdate           FUN_overlay_31__0219aae4
#define BossMother_CoreBeamDelDtor          FUN_overlay_31__0219ab54
#define BossMother_CoreRageEnter            FUN_overlay_31__0219ab60
#define BossMother_CoreRageUpdate           FUN_overlay_31__0219ab80
#define BossMother_CoreRageDelDtor          FUN_overlay_31__0219abc0
#define BossMother_CoreDeathEnter           FUN_overlay_31__0219abcc
#define BossMother_CoreDeathDelDtor         FUN_overlay_31__0219aca4
#define BossMother_CoreSwipeEnter           FUN_overlay_31__0219acb0
#define BossMother_CoreSwipeUpdate          FUN_overlay_31__0219acc4
#define BossMother_CoreSwipeDelDtor         FUN_overlay_31__0219acfc
#define BossMother_CoreSummonEnter          FUN_overlay_31__0219ad08
#define BossMother_CoreSummonUpdate         FUN_overlay_31__0219ad1c
#define BossMother_CoreSummonDelDtor        FUN_overlay_31__0219ad60
#define BossMother_CoreMeteorEnter          FUN_overlay_31__0219ad6c
#define BossMother_CoreMeteorUpdate         FUN_overlay_31__0219ad80
#define BossMother_CoreMeteorDelDtor        FUN_overlay_31__0219adb8
#define BossMother_CoreIdleEnter            FUN_overlay_31__0219adc4
#define BossMother_CoreIdleUpdate           FUN_overlay_31__0219ae20
#define BossMother_CoreIdleDelDtor          FUN_overlay_31__0219af58
#define BossMother_CoreCtor                 FUN_overlay_31__0219af64
#define BossMother_CoreDtor                 FUN_overlay_31__0219aff4
#define BossMother_CoreDelDtor              FUN_overlay_31__0219b030
#define BossMother_CoreCreateAi             FUN_overlay_31__0219b08c
#define BossMother_CoreInitPosition         FUN_overlay_31__0219b0a0
#define BossMother_CoreHandleEvent          FUN_overlay_31__0219b0c0
#define BossMother_CoreEnableActionPart     FUN_overlay_31__0219b12c
#define BossMother_CoreHandleMotionEvent    FUN_overlay_31__0219b17c
#define BossMother_CoreDisableActionPart    FUN_overlay_31__0219b250
#define BossMother_CoreNoopHook             FUN_overlay_31__0219b2a0
#define BossMother_CoreTriggerRage          FUN_overlay_31__0219b2a4
#define BossMother_CoreEnterPhase2          FUN_overlay_31__0219b318
#define BossMother_Vec3ScaleFx              FUN_overlay_31__0219b488
#define BossMother_CoreBlockCenterCells     FUN_overlay_31__0219b520
#define BossMother_CoreStartFormation       FUN_overlay_31__0219b594
#define BossMother_CoreCommitCombo          FUN_overlay_31__0219b640
#define BossMother_CoreCalcClampedYaw       FUN_overlay_31__0219b6bc
#define BossMother_CoreCollectBlades        FUN_overlay_31__0219b724
#define BossMother_CoreMoveTowardPos        FUN_overlay_31__0219b78c
#define BossMother_CoreTurnTowardYaw        FUN_overlay_31__0219b80c
#define BossMother_CoreLaunchPlayerMeteor   FUN_overlay_31__0219b87c
#define BossMother_CoreSpawnMeteorFx        FUN_overlay_31__0219b9b0
#define BossMother_CoreSpawnBlastFx         FUN_overlay_31__0219b9f8
#define BossMother_CoreSpawnDebrisFx        FUN_overlay_31__0219ba38
#define BossMother_Vec3CopyRet              FUN_overlay_31__0219bad4
#define BossMother_CoreAiCtor               FUN_overlay_31__0219bae8
#define BossMother_CoreIntroStateCtor       FUN_overlay_31__0219bbcc
#define BossMother_CoreDeathStateCtor       FUN_overlay_31__0219bbe0
#define BossMother_CoreFlinchStateCtor      FUN_overlay_31__0219bbf4
#define BossMother_CoreIdleStateCtor        FUN_overlay_31__0219bc08
#define BossMother_CoreCastStateCtor        FUN_overlay_31__0219bc1c
#define BossMother_CoreRageStateCtor        FUN_overlay_31__0219bc30
#define BossMother_CoreSummonStateCtor      FUN_overlay_31__0219bc44
#define BossMother_CoreMeteorStateCtor      FUN_overlay_31__0219bc58
#define BossMother_CoreSwipeStateCtor       FUN_overlay_31__0219bc6c
#define BossMother_CoreBeamStateCtor        FUN_overlay_31__0219bc80
#define BossMother_CoreAiDtor               FUN_overlay_31__0219bc94
#define BossMother_CoreAiDelDtor            FUN_overlay_31__0219bd60
#define BossMother_CoreAiUpdate             FUN_overlay_31__0219be30
#define BossMother_CoreAiAccumDamage        FUN_overlay_31__0219bf6c
#define BossMother_CoreAiForceDeath         FUN_overlay_31__0219bf90
#define BossMother_CoreAiQueueCmd           FUN_overlay_31__0219bfa4
#define BossMother_CoreAiGetTargetPos       FUN_overlay_31__0219bfc0
#define BossMother_CoreAiScaleStagger       FUN_overlay_31__0219bfcc
#define BossMother_CoreAiGetIntroState      FUN_overlay_31__0219bff8
#define BossMother_ReticleFxCtor            FUN_overlay_31__0219bffc
#define BossMother_ReticleFxDtor            FUN_overlay_31__0219c09c
#define BossMother_ReticleFxDelDtor         FUN_overlay_31__0219c0a8
#define BossMother_ReticleFxSetup           FUN_overlay_31__0219c0bc
#define BossMother_MeteorFxCtor             FUN_overlay_31__0219c25c
#define BossMother_MeteorFxDtor             FUN_overlay_31__0219c2e4
#define BossMother_MeteorFxDelDtor          FUN_overlay_31__0219c2f0
#define BossMother_MeteorFxUpdate           FUN_overlay_31__0219c304
#define BossMother_BlastFxCtor              FUN_overlay_31__0219c32c
#define BossMother_BlastFxDtor              FUN_overlay_31__0219c398
#define BossMother_BlastFxDelDtor           FUN_overlay_31__0219c3d0
#define BossMother_BlastFxSetup             FUN_overlay_31__0219c410
#define BossMother_BlastFxUpdate            FUN_overlay_31__0219c4e8
#define BossMother_StaticInitDebrisParams   FUN_overlay_31__0219c6c0
#define BossMother_StaticInitCoreParamA     FUN_overlay_31__0219c6e8
#define BossMother_StaticInitPillarOffset   FUN_overlay_31__0219c6fc
#define BossMother_StaticInitEntryParams    FUN_overlay_31__0219c710
#define BossMother_StaticInitDeathSink      FUN_overlay_31__0219c734
#define BossMother_StaticInitFlinchScale    FUN_overlay_31__0219c748
#define BossMother_StaticInitTurnParam      FUN_overlay_31__0219c75c
#define BossMother_StaticInitIdleParam      FUN_overlay_31__0219c770
#define BossMother_StaticInitJumpParams     FUN_overlay_31__0219c784
#define BossMother_StaticInitBladeParams    FUN_overlay_31__0219c7d0
#define BossMother_StaticInitGridOrigin     FUN_overlay_31__0219c8f4
#define BossMother_StaticInitIntroParam     FUN_overlay_31__0219c958
#define BossMother_StaticInitCloseRange     FUN_overlay_31__0219c96c
#define BossMother_StaticInitCoreParams     FUN_overlay_31__0219c980
#define BossMother_StaticInitBlastParams    FUN_overlay_31__0219cab8

/* ---- ARM9 & ov031 global data symbol bridges ---- */
#define g_BossMother_StaticFxInitThumb      DAT_02042961
#define g_BossMother_GetActorPosThumb       DAT_020866b5
#define g_BossMother_HandleNone             DAT_020ed09c
#define g_BossMother_SinCosTable            DAT_020ed83c
#define g_BossMother_StateBaseVtable        DAT_020f6fb0
#define g_BossMother_ZeroVec3               DAT_020fc958
#define g_BossMother_ZeroFx                 DAT_020fc988
#define g_BossMother_HudMgr                 DAT_02108c84
#define g_BossMother_FieldActorMgr          DAT_02108cf4
#define g_BossMother_EnemyResCache          DAT_02108d5c
#define g_BossMother_ActionMgr              DAT_0210e24c
#define g_BossMother_GameConfig             DAT_0211a51c
#define g_BossMother_PrngState              DAT_0211c844
#define g_BossMother_JumpParamsRaw          DAT_0219ccd4

#define g_BossMother_OrbLaunchThumb         DAT_overlay_31__0219884d
#define g_BossMother_GridDtorThumb          DAT_overlay_31__0219a769
#define g_BossMother_PillarColMask          DAT_overlay_31__0219c548
#define g_BossMother_ShockwaveColMask       DAT_overlay_31__0219c554
#define g_BossMother_EntryDropDelays        DAT_overlay_31__0219c560
#define g_BossMother_BladeStartCells        DAT_overlay_31__0219c56c
#define g_BossMother_BladeStartYaws         DAT_overlay_31__0219c578
#define g_BossMother_BladeJumpSfx           DAT_overlay_31__0219c590
#define g_BossMother_BladeLandSfx           DAT_overlay_31__0219c59c
#define g_BossMother_BladeTurnSfx           DAT_overlay_31__0219c5a8
#define g_BossMother_BladeEventSfx          DAT_overlay_31__0219c5b4
#define g_BossMother_BladeModeSfx           DAT_overlay_31__0219c5c0
#define g_BossMother_PillarPatternNorm      DAT_overlay_31__0219c5cc
#define g_BossMother_PillarPatternRage      DAT_overlay_31__0219c5d8
#define g_BossMother_BladeRiseSfx           DAT_overlay_31__0219c5e4
#define g_BossMother_CoreNetDispatch        DAT_overlay_31__0219c654
#define g_BossMother_ComboSpecs             DAT_overlay_31__0219c68c
#define g_BossMother_BlastColMask           DAT_overlay_31__0219c6b4
#define g_BossMother_CoreCastVtable         DAT_overlay_31__0219cb28
#define g_BossMother_DebrisDamping          DAT_overlay_31__0219cb3c
#define g_BossMother_DebrisGravity          DAT_overlay_31__0219cb40
#define g_BossMother_DebrisFxVtable         DAT_overlay_31__0219cb54
#define g_BossMother_CoreParamA             DAT_overlay_31__0219cb6c
#define g_BossMother_CoreFlinchVtable       DAT_overlay_31__0219cb78
#define g_BossMother_PillarHeightOff        DAT_overlay_31__0219cb8c
#define g_BossMother_ShockwaveFxVtable      DAT_overlay_31__0219cb98
#define g_BossMother_RingFxVtable           DAT_overlay_31__0219cbb8
#define g_BossMother_PillarFxVtable         DAT_overlay_31__0219cbd8
#define g_BossMother_BladeAttackVtable      DAT_overlay_31__0219cbf8
#define g_BossMother_EntryDropY             DAT_overlay_31__0219cc0c
#define g_BossMother_EntryDropOffset        DAT_overlay_31__0219cc10
#define g_BossMother_BladeEntryVtable       DAT_overlay_31__0219cc24
#define g_BossMother_BladeComboVtable       DAT_overlay_31__0219cc40
#define g_BossMother_DeathSinkSpeed         DAT_overlay_31__0219cc54
#define g_BossMother_BladeDeathVtable       DAT_overlay_31__0219cc60
#define g_BossMother_FlinchStaggerRatio     DAT_overlay_31__0219cc74
#define g_BossMother_BladeFlinchVtable      DAT_overlay_31__0219cc80
#define g_BossMother_TurnStaticParam        DAT_overlay_31__0219cc94
#define g_BossMother_BladeTurnVtable        DAT_overlay_31__0219cca0
#define g_BossMother_IdleStaticParam        DAT_overlay_31__0219ccb4
#define g_BossMother_BladeIdleVtable        DAT_overlay_31__0219ccc0
#define g_BossMother_JumpPeakHeight         DAT_overlay_31__0219ccd4
#define g_BossMother_JumpDuration           DAT_overlay_31__0219ccd8
#define g_BossMother_JumpHideY              DAT_overlay_31__0219ccdc
#define g_BossMother_JumpLandTime           DAT_overlay_31__0219cce0
#define g_BossMother_JumpStartDelay         DAT_overlay_31__0219cce4
#define g_BossMother_BladeJumpVtable        DAT_overlay_31__0219ccf0
#define g_BossMother_BladeParams            DAT_overlay_31__0219cd04
#define g_BossMother_AuraInterval           DAT_overlay_31__0219cd08
#define g_BossMother_BladePhase2Radius      DAT_overlay_31__0219cd0c
#define g_BossMother_BladeSpawnY            DAT_overlay_31__0219cd10
#define g_BossMother_BladeWaveOffsetY       DAT_overlay_31__0219cd14
#define g_BossMother_BladeHasteDuration     DAT_overlay_31__0219cd18
#define g_BossMother_BurstScale             DAT_overlay_31__0219cd1c
#define g_BossMother_Phase2LockPos          DAT_overlay_31__0219cd28
#define g_BossMother_EnragedAuraScale       DAT_overlay_31__0219cd34
#define g_BossMother_MovePatternsNorm       DAT_overlay_31__0219cd40
#define g_BossMother_MoveRangeNorm0         DAT_overlay_31__0219cd48
#define g_BossMother_MoveRangeNorm1         DAT_overlay_31__0219cd54
#define g_BossMother_MoveRangeNorm2         DAT_overlay_31__0219cd60
#define g_BossMother_MovePatternsRage       DAT_overlay_31__0219cd64
#define g_BossMother_MoveRangeRage0         DAT_overlay_31__0219cd6c
#define g_BossMother_MoveRangeRage1         DAT_overlay_31__0219cd78
#define g_BossMother_MoveRangeRage2         DAT_overlay_31__0219cd84
#define g_BossMother_BladeVtable            DAT_overlay_31__0219cd90
#define g_BossMother_BladeNetDispatch       DAT_overlay_31__0219cde4
#define g_BossMother_BladeAiVtable          DAT_overlay_31__0219cdf4
#define g_BossMother_GridScaleRow           DAT_overlay_31__0219ce10
#define g_BossMother_GridScaleCol           DAT_overlay_31__0219ce14
#define g_BossMother_GridOrigin             DAT_overlay_31__0219ce18
#define g_BossMother_CoreIntroParam         DAT_overlay_31__0219ce24
#define g_BossMother_CoreIntroVtable        DAT_overlay_31__0219ce30
#define g_BossMother_CoreBeamVtable         DAT_overlay_31__0219ce4c
#define g_BossMother_CoreRageVtable         DAT_overlay_31__0219ce68
#define g_BossMother_CoreDeathVtable        DAT_overlay_31__0219ce84
#define g_BossMother_CoreSwipeVtable        DAT_overlay_31__0219cea0
#define g_BossMother_CoreSummonVtable       DAT_overlay_31__0219cebc
#define g_BossMother_CoreMeteorVtable       DAT_overlay_31__0219ced8
#define g_BossMother_CloseRangeDist         DAT_overlay_31__0219ceec
#define g_BossMother_CoreIdleVtable         DAT_overlay_31__0219cef8
#define g_BossMother_CoreParams             DAT_overlay_31__0219cf0c
#define g_BossMother_BlockCellRow0          DAT_overlay_31__0219cf0d
#define g_BossMother_BlockCellCol1          DAT_overlay_31__0219cf0e
#define g_BossMother_BlockCellCol2          DAT_overlay_31__0219cf0f
#define g_BossMother_BlockCellRow1          DAT_overlay_31__0219cf10
#define g_BossMother_BlockCellCol0          DAT_overlay_31__0219cf11
#define g_BossMother_CoreMoveSpeed          DAT_overlay_31__0219cf14
#define g_BossMother_MeteorSpreadRadius     DAT_overlay_31__0219cf18
#define g_BossMother_CoreDescentSteps       DAT_overlay_31__0219cf1c
#define g_BossMother_MeteorDropSpeed        DAT_overlay_31__0219cf20
#define g_BossMother_CorePhase2Stagger      DAT_overlay_31__0219cf24
#define g_BossMother_CoreStartPos           DAT_overlay_31__0219cf28
#define g_BossMother_ArenaCenterPos         DAT_overlay_31__0219cf34
#define g_BossMother_CorePhase2Pos          DAT_overlay_31__0219cf40
#define g_BossMother_CoreForwardPos         DAT_overlay_31__0219cf4c
#define g_BossMother_ComboPairPos0          DAT_overlay_31__0219cf58
#define g_BossMother_ComboPairPos1          DAT_overlay_31__0219cf68
#define g_BossMother_ComboTriplePos0        DAT_overlay_31__0219cf78
#define g_BossMother_ComboTriplePos1        DAT_overlay_31__0219cf88
#define g_BossMother_ComboTriplePos2        DAT_overlay_31__0219cf98
#define g_BossMother_CoreVtable             DAT_overlay_31__0219cfb0
#define g_BossMother_CoreAiVtable           DAT_overlay_31__0219d00c
#define g_BossMother_BlastParamA            DAT_overlay_31__0219d028
#define g_BossMother_BlastParamB            DAT_overlay_31__0219d02c
#define g_BossMother_BlastFxVtable          DAT_overlay_31__0219d038
#define g_BossMother_MeteorFxVtable         DAT_overlay_31__0219d058
#define g_BossMother_ReticleFxVtable        DAT_overlay_31__0219d078
#define g_BossMother_GridInstance           DAT_overlay_31__0219d0a0
#define g_BossMother_GridInitGuard          DAT_overlay_31__0219d0a4
#define g_BossMother_GridAtExitNodeA        DAT_overlay_31__0219d0a8
#define g_BossMother_GridStorage            DAT_overlay_31__0219d0b4
#define g_BossMother_GridAtExitNodeB        DAT_overlay_31__0219d118
#define g_BossMother_GridAtExitNodeC        DAT_overlay_31__0219d124

/* ---- Global data declarations ---- */
extern unsigned char        g_BossMother_StaticFxInitThumb[];
extern unsigned char        g_BossMother_GetActorPosThumb[];
extern int                  g_BossMother_HandleNone;
extern const short          g_BossMother_SinCosTable[];
extern unsigned char        g_BossMother_StateBaseVtable[];
#ifndef OV031_CPP_VEC3_ZERO
#if defined(OV031_ZERO_VEC3_STRUCT)
extern struct { BossMotherVec3 value; } g_BossMother_ZeroVec3;
#elif defined(OV031_ZERO_VEC3_RAW)
extern unsigned char g_BossMother_ZeroVec3[];
#else
extern const BossMotherVec3 g_BossMother_ZeroVec3;
#endif
#endif
extern int                  g_BossMother_ZeroFx;
extern void               **g_BossMother_HudMgr;
extern void                *g_BossMother_FieldActorMgr;
extern void                *g_BossMother_EnemyResCache;
extern char                *g_BossMother_ActionMgr;
extern int                  g_BossMother_GameConfig;
extern unsigned long long   g_BossMother_PrngState[3];
extern int                  g_BossMother_JumpParamsRaw[];

extern unsigned char        g_BossMother_OrbLaunchThumb[];
extern unsigned char        g_BossMother_GridDtorThumb[];
extern const BossMotherVec3 g_BossMother_PillarColMask;
extern const BossMotherVec3 g_BossMother_ShockwaveColMask;
extern int                  g_BossMother_EntryDropDelays[];
extern signed char          g_BossMother_BladeStartCells[];
extern unsigned short       g_BossMother_BladeStartYaws[];
extern unsigned int         g_BossMother_BladeJumpSfx[];
extern unsigned int         g_BossMother_BladeLandSfx[];
extern unsigned int         g_BossMother_BladeTurnSfx[];
extern int                  g_BossMother_BladeEventSfx[];
extern int                  g_BossMother_BladeModeSfx[];
extern const BossMotherGridPattern g_BossMother_PillarPatternNorm;
extern const BossMotherGridPattern g_BossMother_PillarPatternRage;
extern unsigned int         g_BossMother_BladeRiseSfx[];
extern const BossMotherComboSpec   g_BossMother_ComboSpecs[];
extern const BossMotherVec3 g_BossMother_BlastColMask;

extern unsigned char        g_BossMother_CoreCastVtable[];
extern int                  g_BossMother_DebrisDamping;
extern int                  g_BossMother_DebrisGravity[];
extern unsigned char        g_BossMother_DebrisFxVtable[];
extern unsigned char        g_BossMother_CoreParamA[];
extern unsigned char        g_BossMother_CoreFlinchVtable[];
extern int                  g_BossMother_PillarHeightOff;
extern unsigned char        g_BossMother_ShockwaveFxVtable[];
extern unsigned char        g_BossMother_RingFxVtable[];
extern unsigned char        g_BossMother_PillarFxVtable[];
extern unsigned char        g_BossMother_BladeAttackVtable[];
extern int                  g_BossMother_EntryDropY;
extern BossMotherVec3       g_BossMother_EntryDropOffset;
extern unsigned char        g_BossMother_BladeEntryVtable[];
extern unsigned char        g_BossMother_BladeComboVtable[];
extern int                  g_BossMother_DeathSinkSpeed;
extern unsigned char        g_BossMother_BladeDeathVtable[];
extern unsigned char        g_BossMother_FlinchStaggerRatio[];
extern unsigned char        g_BossMother_BladeFlinchVtable[];
extern unsigned char        g_BossMother_TurnStaticParam[];
extern unsigned char        g_BossMother_BladeTurnVtable[];
extern unsigned char        g_BossMother_IdleStaticParam[];
extern unsigned char        g_BossMother_BladeIdleVtable[];
#ifndef OV031_CPP_JUMP_FX
extern int                  g_BossMother_JumpPeakHeight;
extern int                  g_BossMother_JumpDuration;
#endif
extern int                  g_BossMother_JumpHideY;
extern int                  g_BossMother_JumpLandTime;
extern int                  g_BossMother_JumpStartDelay;
extern unsigned char        g_BossMother_BladeJumpVtable[];
extern int                  g_BossMother_BladeParams[];
extern int                  g_BossMother_AuraInterval[];
extern int                  g_BossMother_BladePhase2Radius[];
extern int                  g_BossMother_BladeSpawnY[];
extern int                  g_BossMother_BladeWaveOffsetY[];
extern int                  g_BossMother_BladeHasteDuration[];
extern BossMotherVec3       g_BossMother_BurstScale;
extern BossMotherVec3       g_BossMother_Phase2LockPos;
extern BossMotherVec3       g_BossMother_EnragedAuraScale;
#ifndef OV031_CPP_MOVE_PATTERNS
extern BossMotherGridPattern g_BossMother_MovePatternsNorm[];
extern BossMotherGridPattern g_BossMother_MovePatternsRage[];
#endif
extern int                  g_BossMother_MoveRangeNorm0[];
extern int                  g_BossMother_MoveRangeNorm1[];
extern int                  g_BossMother_MoveRangeNorm2[];
extern int                  g_BossMother_MoveRangeRage0[];
extern int                  g_BossMother_MoveRangeRage1[];
extern int                  g_BossMother_MoveRangeRage2[];
extern unsigned char        g_BossMother_BladeVtable[];
extern unsigned char        g_BossMother_BladeAiVtable[];
extern int                  g_BossMother_GridScaleRow[];
extern int                  g_BossMother_GridScaleCol[];
extern int                  g_BossMother_GridOrigin[];
extern unsigned char        g_BossMother_CoreIntroParam[];
extern unsigned char        g_BossMother_CoreIntroVtable[];
extern unsigned char        g_BossMother_CoreBeamVtable[];
extern unsigned char        g_BossMother_CoreRageVtable[];
extern unsigned char        g_BossMother_CoreDeathVtable[];
extern unsigned char        g_BossMother_CoreSwipeVtable[];
extern unsigned char        g_BossMother_CoreSummonVtable[];
extern unsigned char        g_BossMother_CoreMeteorVtable[];
extern int                  g_BossMother_CloseRangeDist;
extern unsigned char        g_BossMother_CoreIdleVtable[];
extern int                  g_BossMother_CoreParams[];
extern signed char          g_BossMother_BlockCellRow0[];
extern signed char          g_BossMother_BlockCellCol1[];
extern signed char          g_BossMother_BlockCellCol2[];
extern signed char          g_BossMother_BlockCellRow1[];
extern signed char          g_BossMother_BlockCellCol0[];
extern int                  g_BossMother_CoreMoveSpeed;
extern int                  g_BossMother_MeteorSpreadRadius;
extern int                  g_BossMother_CoreDescentSteps;
#ifndef OV031_CPP_METEOR_FX
extern int                  g_BossMother_MeteorDropSpeed;
#endif
extern int                  g_BossMother_CorePhase2Stagger;
extern BossMotherVec3       g_BossMother_CoreStartPos;
extern BossMotherVec3       g_BossMother_ArenaCenterPos;
extern BossMotherVec3       g_BossMother_CorePhase2Pos;
extern BossMotherVec3       g_BossMother_CoreForwardPos;
extern BossMotherVec3       g_BossMother_ComboPairPos0;
extern BossMotherVec3       g_BossMother_ComboPairPos1;
extern BossMotherVec3       g_BossMother_ComboTriplePos0;
extern BossMotherVec3       g_BossMother_ComboTriplePos1;
extern BossMotherVec3       g_BossMother_ComboTriplePos2;
extern unsigned char        g_BossMother_CoreVtable[];
extern unsigned char        g_BossMother_CoreAiVtable[];
extern unsigned char        g_BossMother_BlastParamA[];
extern unsigned char        g_BossMother_BlastParamB[];
extern unsigned char        g_BossMother_BlastFxVtable[];
extern unsigned char        g_BossMother_MeteorFxVtable[];
extern unsigned char        g_BossMother_ReticleFxVtable[];
extern void                *g_BossMother_GridInstance;
extern unsigned int         g_BossMother_GridInitGuard;
extern unsigned char        g_BossMother_GridAtExitNodeA[];
extern unsigned char        g_BossMother_GridStorage[];
extern unsigned char        g_BossMother_GridAtExitNodeB[];
extern unsigned char        g_BossMother_GridAtExitNodeC[];

/* ---- ARM9 extern prototypes ---- */
extern unsigned int   SoftFloat_Mul(unsigned int, unsigned int);
extern int            SoftFloat_ToInt(unsigned int);
extern unsigned int   SoftFloat_FromInt(int);
extern unsigned int   SoftFloat_FromUint(unsigned int);
extern unsigned int   SoftFloat_Div(unsigned int, unsigned int);
extern unsigned long long crt_mul64(unsigned long long, unsigned long long);

#ifdef OV031_ARM_CALL_ATEXIT
#pragma thumb off
extern void           crt_register_atexit(void *, void (*)(void *), void *);
#pragma thumb on
#else
extern void           crt_register_atexit(void *, void *, void *);
#endif

#ifdef OV031_ARM_CALL_ZEROBYTES
#pragma thumb off
extern void           FbMem_ZeroBytes(void *, int);
#pragma thumb on
#else
extern void           FbMem_ZeroBytes(void *, int);
#endif

extern void          *G8ColMgr_GetInstance(void);
extern int            G8ColMgr_Register(void *, const void *);
extern void           G9TriggerMgr_RemoveBox(void *, int);
extern void          *FieldActorMgr_FindSlot(void *, int);
extern unsigned char *FieldActorSlot_GetActor(void *);
extern void           EnemyActor_Ctor(void *, unsigned int, unsigned int);
extern void           vec3_set(void *, int, int, int);
extern void          *StageActor_BaseDtorV5(void *);
extern unsigned int   FieldRand_Mod(int);
#ifndef OV031_CPP_VEC3_SUB_RETVAL
extern void           G10_Vec3Sub(void *, const void *, const void *);
#endif
extern void           G10_Vec3Add(void *, const void *, const void *);
extern void           G10_ProjDescInit(void *);
extern void           G10_Vec3AddInPlace(void *, const void *);
extern void           StageActor_SetScaleAndRefresh(void *, int);
extern int            G8EnemyActor_GetSpeed(void *);
extern void           StageActor_LockFxBit(void *, unsigned int);
extern int            StageActor_RandRange(void *, int);
extern int            StageAudio_PlayCueAtPos(void *, unsigned int, unsigned int, void *, unsigned int);
extern void           StageActor_SetStateFlagBit3(void *);
extern void           StageActor_ClearStateFlagBit3(void *);
extern int            StageQuest_GetDifficulty(void *);
extern void          *StageStateHost_CtorA(void *);
extern void          *StageStateHost_DtorB(void *);
extern void           StageStateMachine_QueueNext(void *, void *);
extern void           PlayerActor_TeleportVec(void *, const void *);
extern void          *ActorReg_GetPlayer(void *);
extern int            PlayerActor_IsActive(void *);
extern int            G8Actor_IsReadyForWarp(void *);
extern void          *EnemyResourceCache_GetSubResource(void *, int, int);
extern void           StageEvent_StartTrack(void *, int, int, int, int);
extern int            StageEvent_IsTrackEmpty(void *, int);
extern void           G10_ModelGetJointTransform(void *, int, void *, void *);
extern void           Upper4_StaticFxParam_Init(void *, int);
extern void           CombatActor_NotifyHitV5(unsigned int);
extern void           ModelPartList_SetPartVisible(void *, int, int);
extern void           ModelPartList_SetPartOffset(void *, int, const void *);
extern void           G9EnemyPart_SetHitFlag(void *, int, int);
extern void           ColliderList_SetSlotActive(void *, int, int);
extern void          *G10_ProjSpawnObject(void *, int, int);
extern void           EffectSpawnReq_BindKind(void *, int);
extern void           FieldEnemy_InitBase(void *);
extern void           AuraFx_InitFromRequest(void *, const void *, int);
extern void          *Gp4_SaveActorBaseDtor(void *);
extern int            EffectBase_Update(void *);
extern int            AuraFx_IsStateFinished(void *);
extern void          *G9ColShape_Copy(void *, void *);
extern void           G9Effect_RegisterHazardVol(void *, const void *, const int *, const int *);
extern void          *G9Effect_SpawnProjectileEx(void *, int);
extern void           TechHit_SubmitParams(int, int, int, int);
extern void           EffectNode_CopyHeader(void *, void *);
extern void           EffectNode_RefreshTransform(void *);
extern void          *BattleParty_GetMember(int);

#ifdef OV031_ARM_CALL_VECLEN
#pragma thumb off
extern int            VecFx32_LengthV5(const void *);
#pragma thumb on
#else
extern int            VecFx32_LengthV5(const void *);
#endif

extern unsigned short AT1_FX_Atan2Idx(int, int);
extern void           FieldCache_InsertOrUpdate(void *, int, int, void *, int, int);
extern int           *NetRecordTable_FindByPair(void *, int, int);
extern unsigned int  *NetRecordTable_FindNthByKey(void *, unsigned int, int);
extern int            ActionEntryPool_CountByKey(void *, unsigned int);
extern int            HandleTable_FindFreeSlot(void *);
extern int            HandleTable_BindSlot(void *, void *, int, int);
extern char          *HandleTable_ResolveObject(void *, int);
extern void           FieldHandleTable_ReleaseEntry(void *, int);
extern int            HandleTable_IsEmpty(void *);
extern int            FieldActorId_IsValid(int);
extern int            GameConfig_IsLocalPlayerContext(void *);
#ifndef OV031_CPP_ACTOR_POS_VPTR
extern int            G10_ActorGetWorldPos(int, void *);
#endif
extern int            PartyMgr_FindNearestMember(void *);
extern void          *Vec3_CopyFromPtrs(void *, const int *, const int *, const int *);
extern void          *SubHud_GetGlobalContext(void);
extern void           SubHud_CalcSpatialAudio(short *, void *, const void *, int);
extern void           CurveSpline_ScaleVec3InPlace(void *, const void *);
extern void          *psz_new(unsigned int);
extern void           psz_delete(void *);
#ifndef OV031_CPP_FX_RETVAL
extern void           Fx32_MulToDst(void *, const void *, const void *);
extern void           Fx32_DivPtr(void *, const void *, const void *);
#endif
extern void           Fx32_InvPtr(void *, const void *);
extern void           Fx32_AbsToDst(int *, int *);
extern unsigned int   NetSession_SendPacket(void *);
extern void          *ColliderMgr_GetInstance(void);
extern void           Col2D_SetSlotGroup(void *, int, int);
extern int            Col2DMgr_RegisterObject(void *, void *, int, const void *, const void *);
extern void           ColliderMgr_ReleaseHandle(void *, int);
extern void           ColCircle_Init(void *, const int *, unsigned int);
extern void           Col2DSegment_Init(void *, void *, void *);
extern void           Col2D_OnNullNotify(void *, int);
extern void           Col2DQueryWork_Reset(void *);
extern void           StageAudio_PlayCue(int, int, int, int, int);
extern void           AudioMgr_PlayStreamSlot(int, int, int, int, int);

/* ---- Overlay ov031 extern prototypes (guarded by OV_SELF_<ADDR8>) ---- */
#ifndef OV_SELF_02197FDC
extern void *BossMother_DebrisFxCtor(void *, void *, void *, int *);
#endif
#ifndef OV_SELF_021981B8
extern void *BossMother_PillarFxCtor(void *, void *, int *, int);
#endif
#ifndef OV_SELF_021982C8
extern void BossMother_PillarFxSetup(void *, void *);
#endif
#ifndef OV_SELF_021983B4
extern void *BossMother_RingFxCtor(void *, const void *, const void *);
#endif
#ifndef OV_SELF_02198440
extern void *BossMother_ShockwaveFxCtor(void *, void *, int *, int, int);
#endif
#ifndef OV_SELF_02198528
extern void BossMother_ShockwaveFxSetup(void *, void *);
#endif
#ifndef OV_SELF_02198700
extern void *BossMother_OrbPartCtor(void *);
#endif
#ifndef OV_SELF_02198738
extern void BossMother_OrbPartDtor(void *);
#endif
#ifndef OV_SELF_0219873C
extern void BossMother_OrbPartBind(void *, void *, int);
#endif
#ifndef OV_SELF_0219876C
extern void BossMother_OrbPartUpdate(void *);
#endif
#ifndef OV_SELF_0219883C
extern int BossMother_OrbPartIsReady(void *);
#endif
#ifndef OV_SELF_0219886C
extern void BossMother_OrbPartRecall(void *);
#endif
#ifndef OV_SELF_021988B4
extern void BossMother_OrbPartDestroy(void *);
#endif
#ifndef OV_SELF_02198968
extern void BossMother_OrbPartCalcHomePos(void *, void *);
#endif
#ifndef OV_SELF_021989EC
extern void BossMother_OrbPartLerpPos(void *, void *, int, int);
#endif
#ifndef OV_SELF_021995EC
#ifndef OV031_CPP_GRID_SINGLETON_ARG
extern void *BossMother_GridGetInstance(void);
#endif
#endif
#ifndef OV_SELF_0219982C
extern void BossMother_BladeMoveGridCell(void *, const void *);
#endif
#ifndef OV_SELF_02199860
extern void BossMother_BladeReleaseGridCells(void *);
#endif
#ifndef OV_SELF_02199880
extern void BossMother_BladePlayRiseSfx(void *);
#endif
#ifndef OV_SELF_021998A4
extern void BossMother_BladePlayJumpSfx(void *);
#endif
#ifndef OV_SELF_021998C8
extern void BossMother_BladePlayLandSfx(void *);
#endif
#ifndef OV_SELF_021998EC
extern void BossMother_BladePlayTurnSfx(void *);
#endif
#ifndef OV_SELF_02199910
extern void BossMother_BladeLaunchOrb(void *, const void *, int);
#endif
#ifndef OV_SELF_0219991C
extern void BossMother_BladeResolveCombo(void *, unsigned int);
#endif
#ifndef OV_SELF_021999BC
extern int BossMother_BladeSelectNextCell(void *);
#endif
#ifndef OV_SELF_02199BCC
extern unsigned short BossMother_BladeCalcCardinalYaw(void *);
#endif
#ifndef OV_SELF_02199C5C
extern void BossMother_BladeSyncRageState(void *);
#endif
#ifndef OV_SELF_02199CF4
extern void BossMother_BladeUpdateEnragedAura(void *);
#endif
#ifndef OV_SELF_02199DD8
extern void BossMother_BladeFireWave(void *, unsigned short);
#endif
#ifndef OV_SELF_02199F50
extern void BossMother_BladeSpawnPillarGrid(void *);
#endif
#ifndef OV_SELF_0219A06C
extern void BossMother_BladeSpawnBurstFx(void *);
#endif
#ifndef OV_SELF_0219A0AC
extern void BossMother_BladeSpawnPillarFx(void *, void *, int);
#endif
#ifndef OV_SELF_0219A0EC
extern void BossMother_BladeSpawnRingFx(void *);
#endif
#ifndef OV_SELF_0219A128
extern void BossMother_BladeSpawnShockwaveFx(void *, int);
#endif
#ifndef OV_SELF_0219A17C
extern void BossMother_CopyFxParam(void *, const int *);
#endif
#ifndef OV_SELF_0219A1E4
extern void BossMother_BladeSendNetCmd(void *, int);
#endif
#ifndef OV_SELF_0219A2B4
extern void *BossMother_BladeAiCtor(void *);
#endif
#ifndef OV_SELF_0219A374
extern void *BossMother_BladeEntryStateCtor(void *);
#endif
#ifndef OV_SELF_0219A388
extern void *BossMother_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_0219A398
extern void *BossMother_BladeDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3AC
extern void *BossMother_BladeAttackStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3C0
extern void *BossMother_BladeIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3D4
extern void *BossMother_BladeJumpStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3E8
extern void *BossMother_BladeTurnStateCtor(void *);
#endif
#ifndef OV_SELF_0219A3FC
extern void *BossMother_BladeComboStateCtor(void *);
#endif
#ifndef OV_SELF_0219A410
extern void *BossMother_BladeFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219A638
extern int BossMother_BladeAiQueueCmd(void *, int);
#endif
extern void BossMother_BladeAiApplyNetCmd(void *, unsigned int, int, unsigned int);
#ifndef OV_SELF_0219A714
extern void BossMother_BladeAiScaleStagger(void *, const void *);
#endif
#ifndef OV_SELF_0219A750
extern void *BossMother_GridCtor(void *);
#endif
#ifndef OV_SELF_0219A768
#ifdef OV031_ARM_CALL_ATEXIT
extern void BossMother_GridDtor(void *);
#else
extern void *BossMother_GridDtor(void *);
#endif
#endif
#ifndef OV_SELF_0219A774
extern int BossMother_GridIsCellFree(void *, signed char *);
#endif
#ifndef OV_SELF_0219A798
extern int BossMother_GridIsValidCell(void *, const signed char *);
#endif
#ifndef OV_SELF_0219A7AC
extern void BossMother_GridReserveCell(void *, signed char *);
#endif
#ifndef OV_SELF_0219A7C8
extern void BossMother_GridOccupyCell(void *, signed char *);
#endif
#ifndef OV_SELF_0219A7E8
extern void BossMother_GridReleaseReserved(void *, signed char *);
#endif
#ifndef OV_SELF_0219A808
extern void BossMother_GridReleaseOccupied(void *, signed char *);
#endif
#ifndef OV_SELF_0219A828
extern void BossMother_GridBlockCell(void *, signed char *);
#endif
#ifndef OV_SELF_0219A844
#ifndef OV031_CPP_GRID_POS_RETVAL
extern void BossMother_GridCellToWorldPos(void *, void *, const signed char *);
#endif
#endif
#ifndef OV_SELF_0219A914
extern int BossMother_GridCoordsToCell(void *, const signed char *, const signed char *);
#endif
#ifndef OV_SELF_0219A944
extern void BossMother_GridCellToCoords(void *, const signed char *, signed char *, signed char *);
#endif
#ifndef OV_SELF_0219A9D8
extern void BossMother_CoreSendNetCmd(void *, int, int, unsigned short);
#endif
#ifndef OV_SELF_0219B2A4
extern void BossMother_CoreTriggerRage(void *);
#endif
#ifndef OV_SELF_0219B318
extern void BossMother_CoreEnterPhase2(void *);
#endif
#ifndef OV_SELF_0219B488
extern void BossMother_Vec3ScaleFx(void *, const void *, const void *);
#endif
#ifndef OV_SELF_0219B520
extern void BossMother_CoreBlockCenterCells(void *);
#endif
#ifndef OV_SELF_0219B594
extern void BossMother_CoreStartFormation(void *);
#endif
#ifndef OV_SELF_0219B640
extern void BossMother_CoreCommitCombo(void *);
#endif
#ifndef OV_SELF_0219B6BC
extern unsigned short BossMother_CoreCalcClampedYaw(void *);
#endif
#ifndef OV_SELF_0219B724
extern void BossMother_CoreCollectBlades(void *, void *);
#endif
#ifndef OV_SELF_0219B78C
extern void BossMother_CoreMoveTowardPos(void *, const void *, const void *);
#endif
#ifndef OV_SELF_0219B80C
extern unsigned short BossMother_CoreTurnTowardYaw(void *, unsigned short, unsigned int);
#endif
#ifndef OV_SELF_0219B87C
extern void BossMother_CoreLaunchPlayerMeteor(void *, int *);
#endif
#ifndef OV_SELF_0219B9B0
extern void BossMother_CoreSpawnMeteorFx(void *, void *, void *, int);
#endif
#ifndef OV_SELF_0219B9F8
extern void BossMother_CoreSpawnBlastFx(void *, void *);
#endif
#ifndef OV_SELF_0219BA38
extern void BossMother_CoreSpawnDebrisFx(void *);
#endif
#ifndef OV_SELF_0219BAD4
extern BossMotherVec3 *BossMother_Vec3CopyRet(BossMotherVec3 *, const BossMotherVec3 *);
#endif
#ifndef OV_SELF_0219BAE8
extern void *BossMother_CoreAiCtor(void *);
#endif
#ifndef OV_SELF_0219BBCC
extern void *BossMother_CoreIntroStateCtor(void *);
#endif
#ifndef OV_SELF_0219BBE0
extern void *BossMother_CoreDeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219BBF4
extern void *BossMother_CoreFlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC08
extern void *BossMother_CoreIdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC1C
extern void *BossMother_CoreCastStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC30
extern void *BossMother_CoreRageStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC44
extern void *BossMother_CoreSummonStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC58
extern void *BossMother_CoreMeteorStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC6C
extern void *BossMother_CoreSwipeStateCtor(void *);
#endif
#ifndef OV_SELF_0219BC80
extern void *BossMother_CoreBeamStateCtor(void *);
#endif
#ifndef OV_SELF_0219BFA4
extern int BossMother_CoreAiQueueCmd(void *, int);
#endif
#ifndef OV_SELF_0219BFC0
extern int BossMother_CoreAiGetTargetPos(void *, void *);
#endif
#ifndef OV_SELF_0219BFCC
extern void BossMother_CoreAiScaleStagger(void *, const void *);
#endif
#ifndef OV_SELF_0219BFFC
extern void *BossMother_ReticleFxCtor(void *, void *, void *, int *, int *, int);
#endif
#ifndef OV_SELF_0219C0BC
extern void BossMother_ReticleFxSetup(void *, void *);
#endif
#ifndef OV_SELF_0219C25C
extern void *BossMother_MeteorFxCtor(void *, void *, void *, int, int *);
#endif
#ifndef OV_SELF_0219C32C
extern void *BossMother_BlastFxCtor(void *, void *, int *);
#endif
#ifndef OV_SELF_0219C410
extern void BossMother_BlastFxSetup(void *, const void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ helper types for C++ twins ---- */
class BossMotherBladeNetScope {};
typedef void (BossMotherBladeNetScope::*BossMotherBladeNetHandler)(const signed char *);

class BossMotherCoreNetScope {};
typedef void (BossMotherCoreNetScope::*BossMotherCoreNetHandler)(const signed char *);

struct BossMotherVec3Cpp {
    int v[3];
    inline int len_sq() const {
        long long zz = (long long)v[2] * v[2];
        long long xx = (long long)v[0] * v[0];
        long long yy = (long long)v[1] * v[1];
        return (int)((zz + 0x800) >> 12) + ((int)((xx + 0x800) >> 12) + (int)((yy + 0x800) >> 12));
    }
};

struct BossMotherFxCpp {
    int v;
    inline BossMotherFxCpp() {}
    inline BossMotherFxCpp(int raw) : v(raw) {}
    inline BossMotherFxCpp(const BossMotherFxCpp &other) : v(other.v) {}
    inline BossMotherFxCpp operator-() const { return BossMotherFxCpp(-v); }
    inline int val() const { return v; }
};

struct BossMotherGridPairCpp {
    signed char a[2];
};

struct BossMotherMovePatternCpp {
    BossMotherGridPairCpp *offsets;
    int                    count;
    int                    range;
};

static inline int BossMother_FxMulInline(int a, int b)
{
    return (int)(((long long)a * b + 0x800) >> 12);
}

static inline int BossMother_AddFxInline(const BossMotherFxCpp &a, const BossMotherFxCpp &b)
{
    return a.v + b.v;
}

extern "C" {
extern BossMotherBladeNetHandler g_BossMother_BladeNetDispatch[];
extern BossMotherCoreNetHandler  g_BossMother_CoreNetDispatch[];

#ifdef OV031_CPP_JUMP_FX
extern BossMotherFxCpp g_BossMother_JumpPeakHeight;
extern BossMotherFxCpp g_BossMother_JumpDuration;
extern BossMotherFxCpp Fx32_MulToDst(const BossMotherFxCpp *, const BossMotherFxCpp *);
extern BossMotherFxCpp Fx32_DivPtr(const BossMotherFxCpp *, const BossMotherFxCpp *);
#endif

#ifdef OV031_CPP_METEOR_FX
extern BossMotherFxCpp g_BossMother_MeteorDropSpeed;
extern BossMotherFxCpp Fx32_MulToDst(const BossMotherFxCpp &, const int &);
#endif

#ifdef OV031_CPP_VEC3_ZERO
extern BossMotherVec3Cpp g_BossMother_ZeroVec3;
#endif

#ifdef OV031_CPP_MOVE_PATTERNS
extern BossMotherMovePatternCpp g_BossMother_MovePatternsNorm[];
extern BossMotherMovePatternCpp g_BossMother_MovePatternsRage[];
#endif

#ifdef OV031_CPP_GRID_SINGLETON_ARG
extern void *BossMother_GridGetInstance(void *);
#endif

#ifdef OV031_CPP_GRID_POS_RETVAL
extern BossMotherVec3Cpp BossMother_GridCellToWorldPos(void *, signed char *);
#endif

#ifdef OV031_CPP_VEC3_SUB_RETVAL
extern BossMotherVec3Cpp G10_Vec3Sub(const BossMotherVec3Cpp *, const BossMotherVec3Cpp *);
#endif

#ifdef OV031_CPP_ACTOR_POS_VPTR
extern void G10_ActorGetWorldPos(void *, BossMotherVec3Cpp *);
#endif
}

#endif /* __cplusplus */

#endif /* PSZ_OV031_H */
