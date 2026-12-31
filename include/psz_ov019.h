/* Readable-layer structs, constants, and symbol bridges for overlay ov019
 * (BossDarkFalz — Dark Falz final boss AI, phases, attacks, sub-objects,
 * and animations).
 */
#ifndef PSZ_OV019_H
#define PSZ_OV019_H

#include "psz_ov_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
typedef void  (*BossDarkFalzVcallVoidFn)(void *);
typedef void  (*BossDarkFalzVcallIntFn)(void *, int);
typedef int   (*BossDarkFalzVcallPredFn)(void *);
typedef void  (*BossDarkFalzVcallOwnerFn)(void *, void *);
typedef void  (*BossDarkFalzVcallOwnerIntFn)(void *, void *, int);
typedef void *(*BossDarkFalzVcallDtorFn)(void *);
typedef void  (*BossDarkFalzStaticFxInitFn)(unsigned int *, unsigned int);

typedef enum BossDarkFalzBoolEnum {
    BOSS_DARK_FALZ_FALSE = 0,
    BOSS_DARK_FALZ_TRUE  = 1
} BossDarkFalzBoolEnum;

#define DF_VOLATILE_S32(v)              (*(volatile int *)&(v))
#define DF_VOLATILE_U32_AT(p, off)      (*(OvVu32 *)((char *)(p) + (off)))
#define DF_VCALL_VOID(obj, slot)        (((BossDarkFalzVcallVoidFn *)(*(void **)(obj)))[(slot)](obj))
#define DF_VCALL_INT(obj, slot, a0)     (((BossDarkFalzVcallIntFn)(*(unsigned int **)(obj))[(slot)])((obj), (a0)))
#define DF_VCALL_PRED(obj, slot)        (((BossDarkFalzVcallPredFn)(*(unsigned int **)(obj))[(slot)])(obj))
#define DF_VCALL_OWNER(obj, slot, own)  ((*(BossDarkFalzVcallOwnerFn *)(*(unsigned int *)(obj) + ((slot) * 4)))((obj), (own)))
#define DF_VCALL_OWNER_INT(obj, slot, own, a0) \
    (((BossDarkFalzVcallOwnerIntFn)(*(unsigned int **)(obj))[(slot)])((obj), (own), (a0)))
#define DF_VCALL_DTOR(obj, slot)        (((*(BossDarkFalzVcallDtorFn **)(obj))[(slot)])(obj))
#define DF_CALL_STATIC_FX_INIT(sym, dst, val) \
    (((BossDarkFalzStaticFxInitFn)((unsigned int)(sym) + 0u))((unsigned int *)((unsigned int)(dst) + 0u), (val)))
#define DF_BOOL_ENUM(expr)              ((expr) ? BOSS_DARK_FALZ_TRUE : BOSS_DARK_FALZ_FALSE)
#define DF_COND_SELECT_PTR(cond, a, b)  (*((cond) ? &(a) : &(b)))
#define DF_NEZ(v)                       ((v) != 0)

/* ---- Constants & enums ---- */
#define DF_SUBOBJ_MAX_SLOTS             40
#define DF_CRYSTAL_RING_COUNT           8
#define DF_ORBIT_ORB_COUNT              4
#define DF_METEOR_VOLLEY_COUNT          12
#define DF_FX_ONE                       0x1000
#define DF_FX_HALF                      0x800
#define DF_YAW_HALF_TURN                0x8000
#define DF_YAW_FULL_TURN                0x10000
#define DF_SUBOBJ_CAT_SHADOW_AURA       1
#define DF_SUBOBJ_CAT_CRYSTAL           2
#define DF_SUBOBJ_CAT_ORBIT_ORB         3

/* ---- Math & shared structures ---- */
typedef struct BossDarkFalzVec3 {
    int x;
    int y;
    int z;
} BossDarkFalzVec3;

typedef struct BossDarkFalzMat43 {
    int m[12];
} BossDarkFalzMat43;

typedef struct BossDarkFalzMat33 {
    int m[9];
} BossDarkFalzMat33;

typedef struct BossDarkFalzActionCmd {
    signed char kind;
    signed char immediate;
    signed char variant;
    signed char reserved;
    int primary_target;
    int alternate_target;
} BossDarkFalzActionCmd;

typedef struct BossDarkFalzVolatileCmd {
    signed char bytes[4];
    volatile int words[2];
} BossDarkFalzVolatileCmd;

typedef struct BossDarkFalzNetMsg {
    unsigned char header[4];
    int sender_id;
    unsigned char padding[4];
    BossDarkFalzVolatileCmd payload;
} BossDarkFalzNetMsg;

typedef struct BossDarkFalzSubEventMsg {
    unsigned char header[4];
    int sender_id;
    unsigned char padding[4];
    BossDarkFalzActionCmd payload;
} BossDarkFalzSubEventMsg;

typedef struct BossDarkFalzBeamDesc {
    int duration_fx;
    BossDarkFalzVec3 start_pos;
    BossDarkFalzVec3 end_pos;
    BossDarkFalzVec3 scale;
    int collider_kind;
    int use_mega_fx;
    int has_muzzle_fx;
    int track_mouth_pos;
    int track_mouth_yaw;
    int is_heavy_variant;
} BossDarkFalzBeamDesc;

typedef struct BossDarkFalzProjRequest {
    unsigned short slot_a;
    unsigned short slot_b;
    unsigned short extra_slots[5];
    unsigned short pad_0e;
    int owner_tag;
    int target_tag;
    int speed_scale;
    int flags;
    BossDarkFalzVec3 position;
    BossDarkFalzVec3 scale;
    unsigned short rot_x;
    unsigned short rot_y;
    unsigned short rot_z;
    unsigned short rot_pad;
    int param_40;
    int param_44;
    int param_48;
    int param_4c;
    int param_50;
    int effect_id;
    int actor_id;
    int param_5c;
    int param_60;
} BossDarkFalzProjRequest;

typedef struct BossDarkFalzTargetQuery {
    BossDarkFalzVec3 position;
    BossDarkFalzActionCmd command;
} BossDarkFalzTargetQuery;

typedef struct BossDarkFalzCrystalPairs {
    int slot_ids[4][2];
} BossDarkFalzCrystalPairs;

typedef struct BossDarkFalzAltBounds {
    int descend_step;
    int ascend_step;
    int min_y;
    int max_y;
} BossDarkFalzAltBounds;

typedef struct BossDarkFalzActor {
    void *vtable;
    int unk_04;
    int unk_08;
    int actor_id;
    void *ai_ctrl;
    int unk_14;
    short current_hp;
    short pad_1a;
    int unk_1c[6];
    unsigned int base_hp;
    BossDarkFalzVec3 pos;
    unsigned short yaw;
    unsigned short pad_46;
    unsigned char pad_48[0x6c];
    int intro_timer;
    unsigned char pad_b8[0x1c];
    unsigned int anim_flags;
    void *sub_objects[DF_SUBOBJ_MAX_SLOTS];
    unsigned int sub_handle_counter;
    unsigned int orbs_active;
    int beam_hold_flag;
    int crystals_active;
    int orbit_speed_scale;
    unsigned short orbit_phase_angle;
    unsigned short pad_18e;
    int orbit_amp;
    int guard_mode;
    int turn_accel;
    int is_turning;
} BossDarkFalzActor;

typedef struct BossDarkFalzSubObjBase {
    void *vtable;
    int handle;
    int category;
    BossDarkFalzVec3 pos;
    unsigned short yaw;
    unsigned short pad_1a;
    int is_done;
    int elapsed_fx;
    int state;
    int slot_index;
    int captured_player_id;
} BossDarkFalzSubObjBase;

typedef struct BossDarkFalzAi {
    void *vtable;
    BossDarkFalzActor *actor;
    void *cur_state;
    void *next_state;
    void *default_state;
    int unk_14[6];
    unsigned int lock_flags;
    void *state_spawn;
    void *state_flinch;
    void *state_death;
    void *state_orb_meteor;
    void *state_alt_shift;
    void *state_aerial_swoop;
    void *state_mega_beam;
    void *state_ground_pillar;
    void *state_idle;
    void *state_pursue;
    void *state_crystal_summon;
    void *state_crystal_laser;
    void *state_null;
    BossDarkFalzActionCmd current_cmd;
    BossDarkFalzActionCmd pending_cmd;
    BossDarkFalzActionCmd queued_cmd;
    unsigned int phase_flags;
    unsigned int stagger_accum;
    int is_airborne;
    int force_redecide;
    int orb_cooldown_turns;
} BossDarkFalzAi;

typedef struct BossDarkFalzStateBase {
    void *vtable;
    BossDarkFalzActor *actor;
    BossDarkFalzAi *ai;
    unsigned int step;
    int variant;
} BossDarkFalzStateBase;

typedef struct BossDarkFalzSwoopState {
    void *vtable;
    BossDarkFalzActor *actor;
    BossDarkFalzAi *ai;
    int base_y;
    int bob_amp;
    int accel_fx;
    unsigned short bob_angle;
    unsigned short pad_1a;
    int phase;
    int turn_idx;
} BossDarkFalzSwoopState;

typedef struct BossDarkFalzTuningConfig {
    int meteor_speed_0;       /* 0x00: 0219d170 */
    int beam_travel_speed;    /* 0x04: 0219d174 */
    int meteor_vert_0;        /* 0x08: 0219d178 */
    int meteor_vert_2;        /* 0x0c: 0219d17c */
    int meteor_speed_2;       /* 0x10: 0219d180 */
    int pad_14;               /* 0x14: 0219d184 */
    int meteor_vert_1;        /* 0x18: 0219d188 */
    int meteor_speed_1;       /* 0x1c: 0219d18c */
    int meteor_gravity;       /* 0x20: 0219d190 */
    int pad_24[2];            /* 0x24..0x28 */
    int crystal_beam_dur;     /* 0x2c: 0219d19c */
    int crystal_height;       /* 0x30: 0219d1a0 */
    int crystal_scale_step;   /* 0x34: 0219d1a4 */
    int crystal_max_radius;   /* 0x38: 0219d1a8 */
    int crystal_ring_radius;  /* 0x3c: 0219d1ac */
    int crystal_move_speed;   /* 0x40: 0219d1b0 */
    int shadow_scale_num;     /* 0x44: 0219d1b4 */
    int shadow_height_bias;   /* 0x48: 0219d1b8 */
    int shadow_fade_step;     /* 0x4c: 0219d1bc */
    int orb_bounce_floor_y;   /* 0x50: 0219d1c0 */
    int orb_bounce_gravity;   /* 0x54: 0219d1c4 */
    int orb_bounce_vel_y;     /* 0x58: 0219d1c8 */
    int orb_inner_radius;     /* 0x5c: 0219d1cc */
    int orb_outer_radius;     /* 0x60: 0219d1d0 */
    int orb_scale_step;       /* 0x64: 0219d1d4 */
    int orb_hit_thresh;       /* 0x68: 0219d1d8 */
    int orb_scan_max_dist;    /* 0x6c: 0219d1dc */
    int orb_orbit_radius;     /* 0x70: 0219d1e0 */
    int pad_74;               /* 0x74: 0219d1e4 */
    int beam_depth_scale;     /* 0x78: 0219d1e8 */
    int beam_width_scale;     /* 0x7c: 0219d1ec */
} BossDarkFalzTuningConfig;

/* ---- Established ARM9 & cross-overlay symbol bridges ---- */
#define Mem_FillZeroBytes               FUN_02001540
#define FbMem_ZeroBytes                 FUN_0200c938
#define vec3_copy                       FUN_020345f0
#define FieldActorMgr_FindSlot          FUN_020352a4
#define EnemyActor_Ctor                 FUN_020352dc
#define vec3_set                        FUN_02035408
#define StageActor_BaseDtorV5           FUN_02035518
#define G10_Vec3Sub                     FUN_02036348
#define G8EnemyActor_SetPos             FUN_02036384
#define G10_Vec3Add                     FUN_0203647c
#define G10_Vec3AddInPlace              FUN_02036848
#define G8EnemyActor_GetSpeed           FUN_02036c34
#define G9Actor_GetModelSlot            FUN_02036c88
#define StageActor_LockFxBit            FUN_02036f08
#define G8EnemyActor_GetForward         FUN_02036f7c
#define StageActor_SetYawFromVec        FUN_02036fa8
#define StageActor_GetDeltaToTarget     FUN_020370b8
#define StageActor_ClampTurnDirV5       FUN_02037128
#define StageActor_RandRange            FUN_02037208
#define StageAudio_PlayCueAtPos         FUN_02037214
#define StageAudio_PlaySfxAtPos         FUN_02037254
#define G10_Vec3Length                  FUN_02037390
#define StageStateHost_CtorA            FUN_02037760
#define StageStateHost_DtorB            FUN_02037848
#define StageStateMachine_QueueNext     FUN_02037910
#define StageStateMachine_QueueDefault  FUN_02037924
#define PlayerActor_TeleportVec         FUN_02037ff0
#define ActorReg_GetPlayer              FUN_02039200
#define BattlePartyActor_IsDead         FUN_0203ae60
#define Actor_IsIncapacitated           FUN_0203b41c
#define G8Actor_IsReadyForWarp          FUN_0203bf48
#define StageEvent_StartTrack           FUN_02040c0c
#define StageEvent_IsTrackEnding        FUN_02040d44
#define StageEvent_IsTrackComplete      FUN_02041474
#define G10_ModelGetJointTransform      FUN_0204260c
#define Upper4_StaticFxParam_Init       FUN_02042960
#define G9EnemyPart_SetHitFlag          FUN_02044570
#define ColliderList_SetSlotActive      FUN_020445a8
#define G9EnemyPart_SetGuardFlag        FUN_02044630
#define ColliderList_SetSlotParams      FUN_0204477c
#define G10_ProjSpawnObject             FUN_02046d94
#define EffectNode_RefreshTransform     FUN_0204bf88
#define EnemyPoolMgr_LockPartyActors    FUN_020510f4
#define EnemyPoolMgr_UnlockPartyActors  FUN_02051128
#define FbMtx33_MultVec                 FUN_0205b0f0
#define NITRO_V4_MtxMultVec43           FUN_0205b960
#define Arm_VecDotV5                    FUN_0205c7ac
#define VecFx32_LengthV5                FUN_0205c86c
#define StageVec3_NormalizeHw           FUN_0205c8cc
#define AT1_FX_Atan2Idx                 FUN_0205c9e4
#define EffectPool_AllocSlot            FUN_02072650
#define ColliderPool_ReleaseSlot        FUN_02072724
#define ColliderPool_SetSlotPos         FUN_02072750
#define ColliderPool_SetSlotModeOne     FUN_020727e0
#define ColliderPool_GetSlotState       FUN_0207281c
#define FieldPropMgr_SpawnActor         FUN_02074e9c
#define HandleTable_FindFreeSlot        FUN_02074f94
#define HandleTable_BindSlot            FUN_02074fc4
#define HandleTable_ResolveObject       FUN_02075040
#define FieldHandleTable_ReleaseEntry   FUN_02075068
#define PartyActor_NotifyLeave          FUN_02080ae0
#define GameConfig_GetMode              FUN_02084bd4
#define G8NetMode_CanRecruitNpc         FUN_02084be8
#define G8NetMode_GetLocalSlot          FUN_02084cc0
#define GameConfig_IsLocalPlayerContext FUN_02084d00
#define G10_LocalPlayerGetId            FUN_0208546c
#define Gp3_PartyGetActorBySlot         FUN_0208558c
#define G10_ActorGetWorldPos            FUN_020866b4
#define PartyMgr_FindNearestMember      FUN_020868f0
#define PartyMgr_FindFarthestMember     FUN_02086948
#define Vec3_CopyFromPtrs               FUN_0208e78c
#define G9Player_SyncLocalState         FUN_02090754
#define SubHud_GetGlobalContext         FUN_02090c20
#define SubHud_CalcSpatialAudio         FUN_02090f74
#define CurveVec3_ScaleFx32             FUN_02091cc0
#define G8Actor_BeginWarp               FUN_020946a0
#define NetPlayer_SendIdleSync          FUN_02094848
#define G10_AiMgrGetInstance            FUN_02096488
#define FieldChatMgr_ForwardDefault     FUN_02096b08
#define G8Vec3_ScaleByFx                FUN_020991c0
#define Vec3Fx_CopyNormalize            FUN_020b78d0
#define psz_new                         FUN_020ba894
#define psz_delete                      FUN_020ba8ac
#define Math_RotateVecY                 FUN_020bbfbc
#define Fx32_MulToDst                   FUN_020bc5cc
#define Fx32_MulInPlace                 FUN_020bc5e8
#define Fx32_DivPtr                     FUN_020bc610
#define NetSession_SendPacket           FUN_020bce3c
#define StageAudio_PlayCue              FUN_020c193c
#define FieldHud_MinimapGetInstanceRaw  FUN_02129ed4
#define FieldHud_MinimapUpdateEntityDot FUN_0212a294
#define FieldHud_MinimapGetInstance     FUN_overlay_4__02129ed4
#define FieldHud_MinimapClearGroupBSlot FUN_overlay_4__0212a9a0

/* ---- ARM9 global symbol bridges ---- */
#define g_BossDarkFalz_StaticFxInitSym      DAT_02042961
#define g_BossDarkFalz_InvalidCollider      DAT_020ed0a0
#define g_BossDarkFalz_InvalidColliderArr   D_020ed0a0
#define g_BossDarkFalz_SinCosTable          DAT_020ed83c
#define g_BossDarkFalz_StateBaseVtable      DAT_020f6fb0
#define g_BossDarkFalz_ZeroVec              DAT_020fc958
#define g_BossDarkFalz_ZeroFx               DAT_020fc988
#define g_BossDarkFalz_ZeroFxArr            D_020fc988
#define g_BossDarkFalz_ZeroFxData           data_020fc988
#define g_BossDarkFalz_CameraMgr            DAT_02108c84
#define g_BossDarkFalz_FieldActorMgr        DAT_02108cf4
#define g_BossDarkFalz_LocalPlayer          DAT_02108d04
#define g_BossDarkFalz_EnemyPoolMgr         DAT_0210e24c
#define g_BossDarkFalz_EnemyPoolMgrRaw      G_0210E24C
#define g_BossDarkFalz_GameConfig           DAT_0211a51c

/* ---- ov019 global symbol bridges ---- */
#define g_BossDarkFalz_BeamAxisUnit         DAT_overlay_19__0219cd4c
#define g_BossDarkFalz_CrystalPairTable     DAT_overlay_19__0219cd5c
#define g_BossDarkFalz_SwoopTurnAngles      DAT_overlay_19__0219cd7c
#define g_BossDarkFalz_MoveSpeedFx          DAT_overlay_19__0219d100
#define g_BossDarkFalz_ActorVtable          DAT_overlay_19__0219d10c
#define g_BossDarkFalz_PacketHandlerTable   DAT_overlay_19__0219d160
#define g_BossDarkFalz_TuningTable          DAT_overlay_19__0219d170
#define g_BossDarkFalz_BeamTravelSpeed      DAT_overlay_19__0219d174
#define g_BossDarkFalz_MeteorVert0          DAT_overlay_19__0219d178
#define g_BossDarkFalz_MeteorVert2          DAT_overlay_19__0219d17c
#define g_BossDarkFalz_MeteorSpeed2         DAT_overlay_19__0219d180
#define g_BossDarkFalz_Tune184              DAT_overlay_19__0219d184
#define g_BossDarkFalz_MeteorVert1          DAT_overlay_19__0219d188
#define g_BossDarkFalz_MeteorSpeed1         DAT_overlay_19__0219d18c
#define g_BossDarkFalz_MeteorGravity        DAT_overlay_19__0219d190
#define g_BossDarkFalz_Tune194              DAT_overlay_19__0219d194
#define g_BossDarkFalz_Tune198              DAT_overlay_19__0219d198
#define g_BossDarkFalz_CrystalBeamDur       DAT_overlay_19__0219d19c
#define g_BossDarkFalz_CrystalHeight        DAT_overlay_19__0219d1a0
#define g_BossDarkFalz_CrystalScaleStep     DAT_overlay_19__0219d1a4
#define g_BossDarkFalz_CrystalMaxRadius     DAT_overlay_19__0219d1a8
#define g_BossDarkFalz_CrystalRingRadius    DAT_overlay_19__0219d1ac
#define g_BossDarkFalz_CrystalMoveSpeed     DAT_overlay_19__0219d1b0
#define g_BossDarkFalz_ShadowScaleNum       DAT_overlay_19__0219d1b4
#define g_BossDarkFalz_ShadowHeightBias     DAT_overlay_19__0219d1b8
#define g_BossDarkFalz_ShadowFadeStep       DAT_overlay_19__0219d1bc
#define g_BossDarkFalz_OrbBounceFloorY      DAT_overlay_19__0219d1c0
#define g_BossDarkFalz_OrbBounceGravity     DAT_overlay_19__0219d1c4
#define g_BossDarkFalz_OrbBounceVelY        DAT_overlay_19__0219d1c8
#define g_BossDarkFalz_OrbInnerRadius       DAT_overlay_19__0219d1cc
#define g_BossDarkFalz_OrbOuterRadius       DAT_overlay_19__0219d1d0
#define g_BossDarkFalz_OrbScaleStep         DAT_overlay_19__0219d1d4
#define g_BossDarkFalz_OrbHitThresh         DAT_overlay_19__0219d1d8
#define g_BossDarkFalz_OrbScanMaxDist       DAT_overlay_19__0219d1dc
#define g_BossDarkFalz_OrbOrbitRadius       DAT_overlay_19__0219d1e0
#define g_BossDarkFalz_Tune1e4              DAT_overlay_19__0219d1e4
#define g_BossDarkFalz_BeamDepthScale       DAT_overlay_19__0219d1e8
#define g_BossDarkFalz_BeamWidthScale       DAT_overlay_19__0219d1ec
#define g_BossDarkFalz_CrystalVtable        DAT_overlay_19__0219d1f8
#define g_BossDarkFalz_BurstFxVtable        DAT_overlay_19__0219d21c
#define g_BossDarkFalz_TrailFxVtable        DAT_overlay_19__0219d240
#define g_BossDarkFalz_ShadowAuraVtable     DAT_overlay_19__0219d264
#define g_BossDarkFalz_MeteorVtable         DAT_overlay_19__0219d288
#define g_BossDarkFalz_SubObjBaseVtable     DAT_overlay_19__0219d2ac
#define g_BossDarkFalz_ChargeOrbVtable      DAT_overlay_19__0219d2d0
#define g_BossDarkFalz_BeamVtable           DAT_overlay_19__0219d2f4
#define g_BossDarkFalz_GroundPillarVtable   DAT_overlay_19__0219d318
#define g_BossDarkFalz_OrbitOrbVtable       DAT_overlay_19__0219d33c
#define g_BossDarkFalz_AiParam35c           DAT_overlay_19__0219d35c
#define g_BossDarkFalz_AiParam360           DAT_overlay_19__0219d360
#define g_BossDarkFalz_AiParam364           DAT_overlay_19__0219d364
#define g_BossDarkFalz_AiParam368           DAT_overlay_19__0219d368
#define g_BossDarkFalz_AiParam36c           DAT_overlay_19__0219d36c
#define g_BossDarkFalz_AiVtable             DAT_overlay_19__0219d378
#define g_BossDarkFalz_SpawnHeights         DAT_overlay_19__0219d394
#define g_BossDarkFalz_SpawnGroundY         DAT_overlay_19__0219d398
#define g_BossDarkFalz_SpawnStartY          DAT_overlay_19__0219d39c
#define g_BossDarkFalz_SpawnStateVtable     DAT_overlay_19__0219d3a8
#define g_BossDarkFalz_CrystalSummonVtable  DAT_overlay_19__0219d3c4
#define g_BossDarkFalz_CrystalLaserVtable   DAT_overlay_19__0219d3e0
#define g_BossDarkFalz_NullStateVtable      DAT_overlay_19__0219d3fc
#define g_BossDarkFalz_FlinchStateVtable    DAT_overlay_19__0219d418
#define g_BossDarkFalz_DeathStateVtable     DAT_overlay_19__0219d434
#define g_BossDarkFalz_OrbSpawnRadius       DAT_overlay_19__0219d448
#define g_BossDarkFalz_OrbMeteorVtable      DAT_overlay_19__0219d454
#define g_BossDarkFalz_AltBounds            DAT_overlay_19__0219d468
#define g_BossDarkFalz_AltAscendStep        DAT_overlay_19__0219d46c
#define g_BossDarkFalz_AltMinY              DAT_overlay_19__0219d470
#define g_BossDarkFalz_AltMaxY              DAT_overlay_19__0219d474
#define g_BossDarkFalz_AltShiftVtable       DAT_overlay_19__0219d480
#define g_BossDarkFalz_SwoopTuning          DAT_overlay_19__0219d494
#define g_BossDarkFalz_SwoopSpeedFx         DAT_overlay_19__0219d498
#define g_BossDarkFalz_SwoopTune49c         DAT_overlay_19__0219d49c
#define g_BossDarkFalz_SwoopAccelStep       DAT_overlay_19__0219d4a0
#define g_BossDarkFalz_SwoopTune4a4         DAT_overlay_19__0219d4a4
#define g_BossDarkFalz_SwoopBobDamp         DAT_overlay_19__0219d4a8
#define g_BossDarkFalz_SwoopBobScale        DAT_overlay_19__0219d4ac
#define g_BossDarkFalz_SwoopTune4b0         DAT_overlay_19__0219d4b0
#define g_BossDarkFalz_SwoopTune4b4         DAT_overlay_19__0219d4b4
#define g_BossDarkFalz_AerialSwoopVtable    DAT_overlay_19__0219d4c0
#define g_BossDarkFalz_MegaBeamRange        DAT_overlay_19__0219d4d4
#define g_BossDarkFalz_MegaBeamVtable       DAT_overlay_19__0219d4e0
#define g_BossDarkFalz_GroundPillarStateVt  DAT_overlay_19__0219d4fc
#define g_BossDarkFalz_IdleStateVtable      DAT_overlay_19__0219d518
#define g_BossDarkFalz_PursueStateVtable    DAT_overlay_19__0219d534

/* ---- ov019 function bridges: Actor & Core ---- */
#define BossDarkFalz_Create                 FUN_overlay_19__02197f80
#define BossDarkFalz_Ctor                   FUN_overlay_19__02197f98
#define BossDarkFalz_Dtor                   FUN_overlay_19__0219803c
#define BossDarkFalz_DeletingDtor           FUN_overlay_19__0219807c
#define BossDarkFalz_CreateAi               FUN_overlay_19__021980c4
#define BossDarkFalz_SetAnimFlagWithCam     FUN_overlay_19__021980d8
#define BossDarkFalz_SetAnimFlag            FUN_overlay_19__02198114
#define BossDarkFalz_ClearAnimFlag          FUN_overlay_19__0219814c
#define BossDarkFalz_UpdateTurnAndSubObjs   FUN_overlay_19__02198188
#define BossDarkFalz_OnGuardEvent           FUN_overlay_19__021981d4
#define BossDarkFalz_ApplyScaledMotion      FUN_overlay_19__021981f4
#define BossDarkFalz_IsFlagBit6Set          FUN_overlay_19__02198294
#define BossDarkFalz_IsFlagBit11Set         FUN_overlay_19__021982a8
#define BossDarkFalz_ConsumeSwoopTrailFlags FUN_overlay_19__021982bc
#define BossDarkFalz_ConsumeMeteorFlag      FUN_overlay_19__0219833c
#define BossDarkFalz_ConsumeBurstFxFlag     FUN_overlay_19__02198360
#define BossDarkFalz_ConsumeOrbitOrbFlag    FUN_overlay_19__02198384
#define BossDarkFalz_ConsumeLaserFireFlag   FUN_overlay_19__021983a8
#define BossDarkFalz_ConsumeEvenCrystalFlag FUN_overlay_19__021983d4
#define BossDarkFalz_ConsumeOddCrystalFlag  FUN_overlay_19__021983f4
#define BossDarkFalz_HasFreeSubObjSlot      FUN_overlay_19__02198418
#define BossDarkFalz_AddSubObj              FUN_overlay_19__02198438
#define BossDarkFalz_SubObjNullAttach       FUN_overlay_19__02198488
#define BossDarkFalz_FindSubObjByHandle     FUN_overlay_19__0219848c
#define BossDarkFalz_RemoveSubObjByHandle   FUN_overlay_19__021984b4
#define BossDarkFalz_SubObjNullDtor         FUN_overlay_19__021984f0
#define BossDarkFalz_SubObjBaseDeletingDtor FUN_overlay_19__021984f4
#define BossDarkFalz_FindCrystalBySlot      FUN_overlay_19__02198500
#define BossDarkFalz_SubObjAlwaysReady      FUN_overlay_19__02198548
#define BossDarkFalz_FindNearestCrystalToYaw FUN_overlay_19__0219854c
#define BossDarkFalz_FindOrbitOrbBySlot     FUN_overlay_19__021985f8
#define BossDarkFalz_UpdateSubObjs          FUN_overlay_19__02198640
#define BossDarkFalz_SubObjNullUpdate       FUN_overlay_19__021986f0
#define BossDarkFalz_ReleaseAllSubObjs      FUN_overlay_19__021986f4
#define BossDarkFalz_HasActiveOrbitOrb      FUN_overlay_19__02198718
#define BossDarkFalz_HasActiveCrystal       FUN_overlay_19__0219874c
#define BossDarkFalz_SendOrbCapturePacket   FUN_overlay_19__02198780
#define BossDarkFalz_TurnTowardDir          FUN_overlay_19__021987c4
#define BossDarkFalz_TurnAndMoveTowardDir   FUN_overlay_19__02198814
#define BossDarkFalz_HasAudioTriggerFlag    FUN_overlay_19__021988f8
#define BossDarkFalz_GetForwardOffsetPos    FUN_overlay_19__02198920
#define BossDarkFalz_IsAirborne             FUN_overlay_19__02198954
#define BossDarkFalz_IsOrbScatterCommand    FUN_overlay_19__02198968
#define BossDarkFalz_CopyActionCmd          FUN_overlay_19__02198990
#define BossDarkFalz_IsOrbSpinFastCommand   FUN_overlay_19__021989b4
#define BossDarkFalz_FadeOutShadowAuras     FUN_overlay_19__021989dc
#define BossDarkFalz_SubObjNullAction       FUN_overlay_19__02198a18
#define BossDarkFalz_HasActiveShadowAura    FUN_overlay_19__02198a1c
#define BossDarkFalz_ResetOrbitPhaseAngle   FUN_overlay_19__02198a50
#define BossDarkFalz_GetPartHitScale        FUN_overlay_19__02198a5c
#define BossDarkFalz_SetOrbsActive          FUN_overlay_19__02198a80
#define BossDarkFalz_DispatchNetPacket      FUN_overlay_19__02198aa4
#define BossDarkFalz_OnRemoteActionPacket   FUN_overlay_19__02198ae8
#define BossDarkFalz_BroadcastActionCmd     FUN_overlay_19__02198b10
#define BossDarkFalz_NetMsgInitHeader       FUN_overlay_19__02198b84
#define BossDarkFalz_NetMsgSetKindAndSize   FUN_overlay_19__02198b94
#define BossDarkFalz_SendSubEventPacket     FUN_overlay_19__02198bac
#define BossDarkFalz_ResetSubEventCmd       FUN_overlay_19__02198c00
#define BossDarkFalz_ApplyLocalActionPacket FUN_overlay_19__02198c18
#define BossDarkFalz_IsOnlineHost           FUN_overlay_19__02198c34

/* ---- ov019 function bridges: Sub-Objects & Projectiles ---- */
#define BossDarkFalz_SubObjBaseCtor         FUN_overlay_19__02198c5c
#define BossDarkFalz_ResolveWarpablePlayer  FUN_overlay_19__02198c94
#define BossDarkFalz_MeteorCtor             FUN_overlay_19__02198ce4
#define BossDarkFalz_MeteorDtor             FUN_overlay_19__02198d84
#define BossDarkFalz_MeteorDeletingDtor     FUN_overlay_19__02198d88
#define BossDarkFalz_MeteorUpdate           FUN_overlay_19__02198d94
#define BossDarkFalz_MeteorCleanup          FUN_overlay_19__02198f28
#define BossDarkFalz_BurstFxCtor            FUN_overlay_19__02198f70
#define BossDarkFalz_BurstFxDtor            FUN_overlay_19__02198f98
#define BossDarkFalz_BurstFxDeletingDtor    FUN_overlay_19__02198f9c
#define BossDarkFalz_BurstFxUpdate          FUN_overlay_19__02198fa8
#define BossDarkFalz_BurstFxCleanup         FUN_overlay_19__02198ff8
#define BossDarkFalz_GroundPillarCtor       FUN_overlay_19__02199018
#define BossDarkFalz_GroundPillarDtor       FUN_overlay_19__02199060
#define BossDarkFalz_GroundPillarDeletingDtor FUN_overlay_19__02199064
#define BossDarkFalz_GroundPillarUpdate     FUN_overlay_19__02199070
#define BossDarkFalz_GroundPillarCleanup    FUN_overlay_19__02199284
#define BossDarkFalz_BeamDescInit           FUN_overlay_19__021992f4
#define BossDarkFalz_BeamCtor               FUN_overlay_19__0219933c
#define BossDarkFalz_BeamDescCopy           FUN_overlay_19__02199378
#define BossDarkFalz_BeamDtor               FUN_overlay_19__021993cc
#define BossDarkFalz_BeamDeletingDtor       FUN_overlay_19__021993d0
#define BossDarkFalz_BeamUpdate             FUN_overlay_19__021993dc
#define BossDarkFalz_BeamCleanup            FUN_overlay_19__0219976c
#define BossDarkFalz_ChargeOrbCtor          FUN_overlay_19__021997b8
#define BossDarkFalz_ChargeOrbDtor          FUN_overlay_19__021997e0
#define BossDarkFalz_ChargeOrbDeletingDtor  FUN_overlay_19__021997e4
#define BossDarkFalz_ChargeOrbUpdate        FUN_overlay_19__021997f0
#define BossDarkFalz_ChargeOrbCleanup       FUN_overlay_19__021999a4
#define BossDarkFalz_OrbitOrbCtor           FUN_overlay_19__021999c4
#define BossDarkFalz_OrbitOrbDtor           FUN_overlay_19__02199a80
#define BossDarkFalz_OrbitOrbDeletingDtor   FUN_overlay_19__02199ad4
#define BossDarkFalz_OrbitOrbAttach         FUN_overlay_19__02199b2c
#define BossDarkFalz_OrbitOrbUpdate         FUN_overlay_19__02199c28
#define BossDarkFalz_OrbitOrbCleanup        FUN_overlay_19__02199c7c
#define BossDarkFalz_OrbitOrbApplyDamage    FUN_overlay_19__02199cdc
#define BossDarkFalz_OrbitOrbStepMotion     FUN_overlay_19__02199d20
#define BossDarkFalz_OrbitOrbUpdateHitAndMap FUN_overlay_19__0219a2f0
#define BossDarkFalz_OrbitOrbUpdateState    FUN_overlay_19__0219a424
#define BossDarkFalz_OrbitOrbReflectDir     FUN_overlay_19__0219a504
#define BossDarkFalz_OrbitOrbPlayBounceSfx  FUN_overlay_19__0219a59c
#define BossDarkFalz_ShadowAuraCtor         FUN_overlay_19__0219a5c8
#define BossDarkFalz_ShadowAuraDtor         FUN_overlay_19__0219a600
#define BossDarkFalz_ShadowAuraDeletingDtor FUN_overlay_19__0219a604
#define BossDarkFalz_ShadowAuraUpdate       FUN_overlay_19__0219a610
#define BossDarkFalz_ShadowAuraCleanup      FUN_overlay_19__0219a750
#define BossDarkFalz_ShadowAuraStartFadeOut FUN_overlay_19__0219a770
#define BossDarkFalz_TrailFxCtor            FUN_overlay_19__0219a778
#define BossDarkFalz_TrailFxDtor            FUN_overlay_19__0219a7a4
#define BossDarkFalz_TrailFxDeletingDtor    FUN_overlay_19__0219a7a8
#define BossDarkFalz_TrailFxUpdate          FUN_overlay_19__0219a7b4
#define BossDarkFalz_TrailFxCleanup         FUN_overlay_19__0219a7fc
#define BossDarkFalz_CrystalCtor            FUN_overlay_19__0219a81c
#define BossDarkFalz_CrystalDtor            FUN_overlay_19__0219a8d4
#define BossDarkFalz_CrystalDeletingDtor    FUN_overlay_19__0219a8d8
#define BossDarkFalz_CrystalUpdate          FUN_overlay_19__0219a8e4
#define BossDarkFalz_CrystalCleanup         FUN_overlay_19__0219ab7c
#define BossDarkFalz_CrystalTriggerFire     FUN_overlay_19__0219ab9c
#define BossDarkFalz_CrystalIsReady         FUN_overlay_19__0219abb0
#define BossDarkFalz_StateNullExit          FUN_overlay_19__0219abc0

/* ---- ov019 function bridges: AI Controller & States ---- */
#define BossDarkFalz_ActionCmdInit          FUN_overlay_19__0219abc4
#define BossDarkFalz_ActionCmdClear         FUN_overlay_19__0219abdc
#define BossDarkFalz_ActionCmdInitWithVariant FUN_overlay_19__0219abf4
#define BossDarkFalz_IdleStateCtor          FUN_overlay_19__0219ac10
#define BossDarkFalz_StateBaseCtor          FUN_overlay_19__0219ac28
#define BossDarkFalz_AiCtor                 FUN_overlay_19__0219ac38
#define BossDarkFalz_SpawnStateCtor         FUN_overlay_19__0219ad80
#define BossDarkFalz_CrystalSummonStateCtor FUN_overlay_19__0219ad94
#define BossDarkFalz_CrystalLaserStateCtor  FUN_overlay_19__0219ada8
#define BossDarkFalz_NullStateCtor          FUN_overlay_19__0219adbc
#define BossDarkFalz_FlinchStateCtor        FUN_overlay_19__0219add0
#define BossDarkFalz_DeathStateCtor         FUN_overlay_19__0219ade4
#define BossDarkFalz_OrbMeteorStateCtor     FUN_overlay_19__0219adf8
#define BossDarkFalz_AltShiftStateCtor      FUN_overlay_19__0219ae0c
#define BossDarkFalz_AerialSwoopStateCtor   FUN_overlay_19__0219ae20
#define BossDarkFalz_MegaBeamStateCtor      FUN_overlay_19__0219ae34
#define BossDarkFalz_GroundPillarStateCtor  FUN_overlay_19__0219ae48
#define BossDarkFalz_PursueStateCtor        FUN_overlay_19__0219ae5c
#define BossDarkFalz_AiDtor                 FUN_overlay_19__0219ae70
#define BossDarkFalz_AiDeletingDtor         FUN_overlay_19__0219af70
#define BossDarkFalz_AiReceiveCmd           FUN_overlay_19__0219b078
#define BossDarkFalz_AiCopyCmd              FUN_overlay_19__0219b094
#define BossDarkFalz_AiHandleSubEvent       FUN_overlay_19__0219b0b8
#define BossDarkFalz_AiOnDamaged            FUN_overlay_19__0219b154
#define BossDarkFalz_AiEnterDeath           FUN_overlay_19__0219b254
#define BossDarkFalz_AiTick                 FUN_overlay_19__0219b268
#define BossDarkFalz_AiIsBusy               FUN_overlay_19__0219b290
#define BossDarkFalz_AiDispatchCmd          FUN_overlay_19__0219b2c0
#define BossDarkFalz_AiSelectNextAction     FUN_overlay_19__0219b3f4
#define BossDarkFalz_AiShouldAscend         FUN_overlay_19__0219b584
#define BossDarkFalz_AiShouldDescend        FUN_overlay_19__0219b5b8
#define BossDarkFalz_AiShouldUseCrystals    FUN_overlay_19__0219b5dc
#define BossDarkFalz_AiShouldFireMegaBeam   FUN_overlay_19__0219b60c
#define BossDarkFalz_AiShouldCastOrbMeteor  FUN_overlay_19__0219b650
#define BossDarkFalz_AiShouldCastPillar     FUN_overlay_19__0219b6a4
#define BossDarkFalz_AiShouldIdleTaunt      FUN_overlay_19__0219b6d8
#define BossDarkFalz_AiHasPlayerInFrontCone FUN_overlay_19__0219b6fc
#define BossDarkFalz_AiGetSpawnState        FUN_overlay_19__0219b76c
#define BossDarkFalz_SpawnStateEnter        FUN_overlay_19__0219b770
#define BossDarkFalz_SpawnStateExit         FUN_overlay_19__0219b8e0
#define BossDarkFalz_SpawnStateDeletingDtor FUN_overlay_19__0219b940
#define BossDarkFalz_CrystalSummonEnter     FUN_overlay_19__0219b94c
#define BossDarkFalz_CrystalSummonUpdate    FUN_overlay_19__0219b970
#define BossDarkFalz_CrystalSummonSpawnEven FUN_overlay_19__0219b9c4
#define BossDarkFalz_CrystalSummonSpawnOdd  FUN_overlay_19__0219ba30
#define BossDarkFalz_CrystalSummonDeletingDtor FUN_overlay_19__0219baa0
#define BossDarkFalz_CrystalLaserEnter      FUN_overlay_19__0219baac
#define BossDarkFalz_CrystalLaserUpdate     FUN_overlay_19__0219badc
#define BossDarkFalz_CrystalLaserSpawnCharge FUN_overlay_19__0219bbe4
#define BossDarkFalz_CrystalLaserFireBeam   FUN_overlay_19__0219bc10
#define BossDarkFalz_CrystalLaserTriggerPairs FUN_overlay_19__0219bd78
#define BossDarkFalz_CrystalLaserDeletingDtor FUN_overlay_19__0219bdfc
#define BossDarkFalz_NullStateDeletingDtor  FUN_overlay_19__0219be18
#define BossDarkFalz_FlinchStateEnter       FUN_overlay_19__0219be24
#define BossDarkFalz_FlinchStateUpdate      FUN_overlay_19__0219be64
#define BossDarkFalz_FlinchStateDeletingDtor FUN_overlay_19__0219be84
#define BossDarkFalz_DeathStateEnter        FUN_overlay_19__0219be90
#define BossDarkFalz_DeathStateDeletingDtor FUN_overlay_19__0219bfb4
#define BossDarkFalz_OrbMeteorStateEnter    FUN_overlay_19__0219bfc0
#define BossDarkFalz_OrbMeteorStateUpdate   FUN_overlay_19__0219bfec
#define BossDarkFalz_OrbMeteorSpawnMeteors  FUN_overlay_19__0219c094
#define BossDarkFalz_OrbMeteorSpawnBurstFx  FUN_overlay_19__0219c158
#define BossDarkFalz_OrbMeteorSpawnOrbs     FUN_overlay_19__0219c1cc
#define BossDarkFalz_OrbMeteorDeletingDtor  FUN_overlay_19__0219c274
#define BossDarkFalz_AltShiftStateEnter     FUN_overlay_19__0219c280
#define BossDarkFalz_AltShiftStepHeight     FUN_overlay_19__0219c38c
#define BossDarkFalz_AltShiftDeletingDtor   FUN_overlay_19__0219c414
#define BossDarkFalz_AerialSwoopEnter       FUN_overlay_19__0219c420
#define BossDarkFalz_AerialSwoopUpdate      FUN_overlay_19__0219c470
#define BossDarkFalz_AerialSwoopDeletingDtor FUN_overlay_19__0219c7d4
#define BossDarkFalz_MegaBeamStateEnter     FUN_overlay_19__0219c7e0
#define BossDarkFalz_MegaBeamStateUpdate    FUN_overlay_19__0219c838
#define BossDarkFalz_MegaBeamSpawnCharge    FUN_overlay_19__0219c99c
#define BossDarkFalz_MegaBeamFireLaser      FUN_overlay_19__0219c9cc
#define BossDarkFalz_MegaBeamDeletingDtor   FUN_overlay_19__0219cb38
#define BossDarkFalz_GroundPillarStateEnter FUN_overlay_19__0219cb44
#define BossDarkFalz_GroundPillarStateUpdate FUN_overlay_19__0219cb5c
#define BossDarkFalz_GroundPillarSpawnVolley FUN_overlay_19__0219cbbc
#define BossDarkFalz_GroundPillarStateDeletingDtor FUN_overlay_19__0219cc6c
#define BossDarkFalz_IdleStateEnter         FUN_overlay_19__0219cc78
#define BossDarkFalz_IdleStateUpdate        FUN_overlay_19__0219cca4
#define BossDarkFalz_IdleStateDeletingDtor  FUN_overlay_19__0219ccc4
#define BossDarkFalz_PursueStateEnter       FUN_overlay_19__0219ccd0
#define BossDarkFalz_PursueStateUpdate      FUN_overlay_19__0219ccec
#define BossDarkFalz_PursueStateDeletingDtor FUN_overlay_19__0219cd30
#define BossDarkFalz_StaticInitMoveSpeed    FUN_overlay_19__0219cd88
#define BossDarkFalz_StaticInitSubObjTuning FUN_overlay_19__0219cd98
#define BossDarkFalz_StaticInitAiTuning     FUN_overlay_19__0219cf70
#define BossDarkFalz_StaticInitSpawnHeights FUN_overlay_19__0219cfbc
#define BossDarkFalz_StaticInitOrbRadius    FUN_overlay_19__0219cfec
#define BossDarkFalz_StaticInitAltBounds    FUN_overlay_19__0219d000
#define BossDarkFalz_StaticInitSwoopTuning  FUN_overlay_19__0219d040
#define BossDarkFalz_StaticInitMegaBeamRange FUN_overlay_19__0219d0c8

/* ---- ARM9 & ov019 external data declarations ---- */
extern unsigned char g_BossDarkFalz_StaticFxInitSym[];
#ifdef OV019_CONST_INVALID_COL
extern const int g_BossDarkFalz_InvalidCollider;
#else
extern int g_BossDarkFalz_InvalidCollider;
#endif
extern int g_BossDarkFalz_InvalidColliderArr[];
extern short g_BossDarkFalz_SinCosTable[];
extern unsigned char g_BossDarkFalz_StateBaseVtable[];
extern BossDarkFalzVec3 g_BossDarkFalz_ZeroVec;
extern int g_BossDarkFalz_ZeroFx;
extern const int g_BossDarkFalz_ZeroFxArr[];
extern int g_BossDarkFalz_ZeroFxData[];
#ifndef OV019_CUSTOM_CAMERA_MGR
extern char *g_BossDarkFalz_CameraMgr;
#endif
extern void *g_BossDarkFalz_FieldActorMgr;
#ifndef OV019_CUSTOM_LOCAL_PLAYER
extern void *g_BossDarkFalz_LocalPlayer;
#endif
extern void *g_BossDarkFalz_EnemyPoolMgr;
extern char g_BossDarkFalz_EnemyPoolMgrRaw[];
extern unsigned char g_BossDarkFalz_GameConfig[];

extern BossDarkFalzVec3 g_BossDarkFalz_BeamAxisUnit;
extern const BossDarkFalzCrystalPairs g_BossDarkFalz_CrystalPairTable;
extern unsigned short g_BossDarkFalz_SwoopTurnAngles[];
extern int g_BossDarkFalz_MoveSpeedFx;
extern unsigned char g_BossDarkFalz_ActorVtable[];
#ifdef OV019_CUSTOM_TUNING
extern BossDarkFalzTuningConfig g_BossDarkFalz_TuningTable;
#else
extern int g_BossDarkFalz_TuningTable[];
#endif
extern int g_BossDarkFalz_BeamTravelSpeed;
extern unsigned char g_BossDarkFalz_MeteorVert0[];
extern unsigned char g_BossDarkFalz_MeteorVert2[];
extern unsigned char g_BossDarkFalz_MeteorSpeed2[];
extern unsigned char g_BossDarkFalz_Tune184[];
extern unsigned char g_BossDarkFalz_MeteorVert1[];
extern unsigned char g_BossDarkFalz_MeteorSpeed1[];
extern unsigned char g_BossDarkFalz_MeteorGravity[];
extern unsigned char g_BossDarkFalz_Tune194[];
extern unsigned char g_BossDarkFalz_Tune198[];
extern unsigned char g_BossDarkFalz_CrystalBeamDur[];
extern unsigned char g_BossDarkFalz_CrystalHeight[];
extern unsigned char g_BossDarkFalz_CrystalScaleStep[];
extern unsigned char g_BossDarkFalz_CrystalMaxRadius[];
extern int g_BossDarkFalz_CrystalRingRadius;
extern int g_BossDarkFalz_CrystalMoveSpeed;
extern int g_BossDarkFalz_ShadowScaleNum;
extern unsigned char g_BossDarkFalz_ShadowHeightBias[];
extern unsigned char g_BossDarkFalz_ShadowFadeStep[];
extern unsigned char g_BossDarkFalz_OrbBounceFloorY[];
extern unsigned char g_BossDarkFalz_OrbBounceGravity[];
extern unsigned char g_BossDarkFalz_OrbBounceVelY[];
extern unsigned char g_BossDarkFalz_OrbInnerRadius[];
extern unsigned char g_BossDarkFalz_OrbOuterRadius[];
extern unsigned char g_BossDarkFalz_OrbScaleStep[];
extern unsigned char g_BossDarkFalz_OrbHitThresh[];
extern unsigned char g_BossDarkFalz_OrbScanMaxDist[];
extern int g_BossDarkFalz_OrbOrbitRadius;
extern unsigned char g_BossDarkFalz_Tune1e4[];
extern int g_BossDarkFalz_BeamDepthScale;
extern int g_BossDarkFalz_BeamWidthScale;
extern unsigned char g_BossDarkFalz_CrystalVtable[];
extern unsigned char g_BossDarkFalz_BurstFxVtable[];
extern unsigned char g_BossDarkFalz_TrailFxVtable[];
extern unsigned char g_BossDarkFalz_ShadowAuraVtable[];
extern unsigned char g_BossDarkFalz_MeteorVtable[];
extern unsigned char g_BossDarkFalz_SubObjBaseVtable[];
extern unsigned char g_BossDarkFalz_ChargeOrbVtable[];
extern unsigned char g_BossDarkFalz_BeamVtable[];
extern unsigned char g_BossDarkFalz_GroundPillarVtable[];
extern void *g_BossDarkFalz_OrbitOrbVtable[];
extern unsigned char g_BossDarkFalz_AiParam35c[];
extern unsigned char g_BossDarkFalz_AiParam360[];
extern unsigned char g_BossDarkFalz_AiParam364[];
extern unsigned char g_BossDarkFalz_AiParam368[];
extern unsigned char g_BossDarkFalz_AiParam36c[];
extern unsigned char g_BossDarkFalz_AiVtable[];
extern int g_BossDarkFalz_SpawnHeights[];
extern unsigned char g_BossDarkFalz_SpawnGroundY[];
extern unsigned char g_BossDarkFalz_SpawnStartY[];
extern unsigned char g_BossDarkFalz_SpawnStateVtable[];
extern unsigned char g_BossDarkFalz_CrystalSummonVtable[];
extern unsigned char g_BossDarkFalz_CrystalLaserVtable[];
extern unsigned char g_BossDarkFalz_NullStateVtable[];
extern unsigned char g_BossDarkFalz_FlinchStateVtable[];
extern unsigned char g_BossDarkFalz_DeathStateVtable[];
extern int g_BossDarkFalz_OrbSpawnRadius;
extern unsigned char g_BossDarkFalz_OrbMeteorVtable[];
#ifdef OV019_CUSTOM_ALT_BOUNDS
extern BossDarkFalzAltBounds g_BossDarkFalz_AltBounds;
#else
extern int g_BossDarkFalz_AltBounds[];
#endif
extern unsigned char g_BossDarkFalz_AltAscendStep[];
extern unsigned char g_BossDarkFalz_AltMinY[];
extern unsigned char g_BossDarkFalz_AltMaxY[];
extern unsigned char g_BossDarkFalz_AltShiftVtable[];
extern int g_BossDarkFalz_SwoopTuning[];
extern int g_BossDarkFalz_SwoopSpeedFx;
extern unsigned char g_BossDarkFalz_SwoopTune49c[];
extern unsigned char g_BossDarkFalz_SwoopAccelStep[];
extern unsigned char g_BossDarkFalz_SwoopTune4a4[];
extern int g_BossDarkFalz_SwoopBobDamp;
extern int g_BossDarkFalz_SwoopBobScale;
extern unsigned char g_BossDarkFalz_SwoopTune4b0[];
extern unsigned char g_BossDarkFalz_SwoopTune4b4[];
extern unsigned char g_BossDarkFalz_AerialSwoopVtable[];
extern int g_BossDarkFalz_MegaBeamRange;
extern unsigned char g_BossDarkFalz_MegaBeamVtable[];
extern unsigned char g_BossDarkFalz_GroundPillarStateVt[];
extern unsigned char g_BossDarkFalz_IdleStateVtable[];
extern unsigned char g_BossDarkFalz_PursueStateVtable[];

/* ---- ARM9 & cross-overlay external prototypes ---- */
extern void *Mem_FillZeroBytes(void *, int, unsigned int);
#ifdef OV019_ARM_FBMEM_ZERO
#pragma thumb off
#endif
extern void FbMem_ZeroBytes(void *, unsigned int);
#ifdef OV019_ARM_FBMEM_ZERO
#pragma thumb on
#endif
extern BossDarkFalzVec3 *vec3_copy(void *, const void *);
extern void *FieldActorMgr_FindSlot(void *, int);
extern void EnemyActor_Ctor(void *, int, int);
extern void *vec3_set(void *, int, int, int);
extern void *StageActor_BaseDtorV5(void *);
extern void G10_Vec3Sub(void *, const void *, const void *);
extern void G8EnemyActor_SetPos(void *, const void *);
extern void G10_Vec3Add(void *, const void *, const void *);
extern void G10_Vec3AddInPlace(void *, const void *);
extern int G8EnemyActor_GetSpeed(void *);
extern void *G9Actor_GetModelSlot(void *, int);
extern void StageActor_LockFxBit(void *, int);
extern int G8EnemyActor_GetForward(void *, void *);
extern void StageActor_SetYawFromVec(void *, const void *);
extern int StageActor_GetDeltaToTarget(void *, int, void *);
extern int StageActor_ClampTurnDirV5(void *, void *, const void *, const void *, unsigned short);
extern int StageActor_RandRange(void *, unsigned int);
extern void StageAudio_PlayCueAtPos(void *, int, int, const void *, int);
extern int StageAudio_PlaySfxAtPos(void *, int, int, const void *, int);
extern void G10_Vec3Length(int *, const void *);
extern void StageStateHost_CtorA(void *);
extern void StageStateHost_DtorB(void *);
extern void StageStateMachine_QueueNext(void *, void *);
extern void StageStateMachine_QueueDefault(void *);
extern void PlayerActor_TeleportVec(void *, const void *);
extern void *ActorReg_GetPlayer(void *);
extern int BattlePartyActor_IsDead(void *);
extern int Actor_IsIncapacitated(void *);
extern int G8Actor_IsReadyForWarp(void *);
extern void StageEvent_StartTrack(void *, int, int, int, unsigned int);
extern int StageEvent_IsTrackEnding(void *, unsigned int);
extern int StageEvent_IsTrackComplete(void *, int);
extern int G10_ModelGetJointTransform(void *, int, void *, void *);
extern void Upper4_StaticFxParam_Init(void *, int);
extern void G9EnemyPart_SetHitFlag(void *, int, int);
extern void ColliderList_SetSlotActive(void *, int, int);
extern void G9EnemyPart_SetGuardFlag(void *, int, int);
extern void ColliderList_SetSlotParams(void *, int, int, int);
extern void *G10_ProjSpawnObject(void *, int, int);
extern void EffectNode_RefreshTransform(void *);
extern void EnemyPoolMgr_LockPartyActors(void *);
extern void EnemyPoolMgr_UnlockPartyActors(void *);
extern void FbMtx33_MultVec(void *, const void *, void *);
#ifdef OV019_ARM_MTX_MULT43
#pragma thumb off
#endif
extern void NITRO_V4_MtxMultVec43(const void *, const void *, void *);
#ifdef OV019_ARM_MTX_MULT43
#pragma thumb on
#endif
#pragma thumb off
extern int Arm_VecDotV5(const void *, const void *);
#pragma thumb on
#ifdef OV019_ARM_VEC_LEN
#pragma thumb off
#endif
extern int VecFx32_LengthV5(const void *);
#ifdef OV019_ARM_VEC_LEN
#pragma thumb on
#endif
#ifdef OV019_ARM_VEC_NORM
#pragma thumb off
#endif
extern void StageVec3_NormalizeHw(const void *, void *);
#ifdef OV019_ARM_VEC_NORM
#pragma thumb on
#endif
#ifdef OV019_ARM_ATAN2
#pragma thumb off
#endif
extern unsigned short AT1_FX_Atan2Idx(int, int);
#ifdef OV019_ARM_ATAN2
#pragma thumb on
#endif
extern int EffectPool_AllocSlot(void *, int, int, int);
extern void ColliderPool_ReleaseSlot(void *, int);
extern void ColliderPool_SetSlotPos(void *, int, const void *);
extern void ColliderPool_SetSlotModeOne(void *, int, int, int, int);
extern int ColliderPool_GetSlotState(void *, int);
extern int FieldPropMgr_SpawnActor(void *, int, int, int);
extern int HandleTable_FindFreeSlot(void *);
extern int HandleTable_BindSlot(void *, void *, int, int);
extern void *HandleTable_ResolveObject(void *, int);
extern void FieldHandleTable_ReleaseEntry(void *, int);
extern void PartyActor_NotifyLeave(int, int);
extern int GameConfig_GetMode(void *);
extern int G8NetMode_CanRecruitNpc(void *);
extern int G8NetMode_GetLocalSlot(void *);
extern int GameConfig_IsLocalPlayerContext(void *);
extern int G10_LocalPlayerGetId(void);
extern void *Gp3_PartyGetActorBySlot(int);
extern int G10_ActorGetWorldPos(int, void *);
extern int PartyMgr_FindNearestMember(void *);
extern int PartyMgr_FindFarthestMember(void *);
extern void Vec3_CopyFromPtrs(void *, const int *, const int *, const int *);
extern void G9Player_SyncLocalState(void *);
extern int SubHud_GetGlobalContext(void);
extern void SubHud_CalcSpatialAudio(short *, int, const void *, int);
extern void CurveVec3_ScaleFx32(void *, const void *, const int *);
extern void G8Actor_BeginWarp(void *);
extern void NetPlayer_SendIdleSync(void *);
extern void *G10_AiMgrGetInstance(void);
extern void FieldChatMgr_ForwardDefault(void *, int);
extern void *G8Vec3_ScaleByFx(void *, void *);
extern void Vec3Fx_CopyNormalize(void *, void *);
extern void *psz_new(unsigned int);
extern void psz_delete(void *);
extern void Math_RotateVecY(void *, unsigned int);
extern void Fx32_MulToDst(int *, const int *, const int *);
extern void Fx32_MulInPlace(int *, const int *);
extern void Fx32_DivPtr(int *, const int *, const int *);
extern unsigned int NetSession_SendPacket(void *);
extern void StageAudio_PlayCue(int, int, int, int, int);
extern void *FieldHud_MinimapGetInstanceRaw(void);
extern void FieldHud_MinimapUpdateEntityDot(void *, int, int, int, int);
extern void *FieldHud_MinimapGetInstance(void);
extern void FieldHud_MinimapClearGroupBSlot(void *, int);

/* ---- ov019 internal function prototypes (OV_SELF_ guarded) ---- */
#ifndef OV_SELF_02197F80
extern void *BossDarkFalz_Create(void *);
#endif
#ifndef OV_SELF_02197F98
extern void *BossDarkFalz_Ctor(void *, void *);
#endif
#ifndef OV_SELF_0219803C
extern void *BossDarkFalz_Dtor(void *);
#endif
#ifndef OV_SELF_0219807C
extern void *BossDarkFalz_DeletingDtor(void *);
#endif
#ifndef OV_SELF_021980C4
extern void *BossDarkFalz_CreateAi(void);
#endif
#ifndef OV_SELF_021980D8
extern void BossDarkFalz_SetAnimFlagWithCam(void *, int);
#endif
#ifndef OV_SELF_02198114
extern void BossDarkFalz_SetAnimFlag(void *, int);
#endif
#ifndef OV_SELF_0219814C
extern void BossDarkFalz_ClearAnimFlag(void *, int);
#endif
#ifndef OV_SELF_02198188
extern void BossDarkFalz_UpdateTurnAndSubObjs(void *);
#endif
#ifndef OV_SELF_021981D4
extern void BossDarkFalz_OnGuardEvent(void *, unsigned int *, unsigned int);
#endif
#ifndef OV_SELF_021981F4
extern void BossDarkFalz_ApplyScaledMotion(void *, const void *);
#endif
#ifndef OV_SELF_02198294
extern int BossDarkFalz_IsFlagBit6Set(void *);
#endif
#ifndef OV_SELF_021982A8
extern int BossDarkFalz_IsFlagBit11Set(void *);
#endif
#ifndef OV_SELF_021982BC
extern int BossDarkFalz_ConsumeSwoopTrailFlags(void *);
#endif
#ifndef OV_SELF_0219833C
extern int BossDarkFalz_ConsumeMeteorFlag(void *);
#endif
#ifndef OV_SELF_02198360
extern int BossDarkFalz_ConsumeBurstFxFlag(void *);
#endif
#ifndef OV_SELF_02198384
extern int BossDarkFalz_ConsumeOrbitOrbFlag(void *);
#endif
#ifndef OV_SELF_021983A8
extern int BossDarkFalz_ConsumeLaserFireFlag(void *);
#endif
#ifndef OV_SELF_021983D4
extern int BossDarkFalz_ConsumeEvenCrystalFlag(void *);
#endif
#ifndef OV_SELF_021983F4
extern int BossDarkFalz_ConsumeOddCrystalFlag(void *);
#endif
#ifndef OV_SELF_02198418
extern int BossDarkFalz_HasFreeSubObjSlot(void *);
#endif
#ifndef OV_SELF_02198438
extern int BossDarkFalz_AddSubObj(void *, void *);
#endif
#ifndef OV_SELF_0219848C
extern void *BossDarkFalz_FindSubObjByHandle(void *, unsigned int);
#endif
#ifndef OV_SELF_021984B4
extern void BossDarkFalz_RemoveSubObjByHandle(void *, unsigned int);
#endif
#ifndef OV_SELF_02198500
extern void *BossDarkFalz_FindCrystalBySlot(void *, int);
#endif
#ifndef OV_SELF_0219854C
extern void *BossDarkFalz_FindNearestCrystalToYaw(void *, unsigned int);
#endif
#ifndef OV_SELF_021985F8
extern void *BossDarkFalz_FindOrbitOrbBySlot(void *, int);
#endif
#ifndef OV_SELF_02198640
extern void BossDarkFalz_UpdateSubObjs(void *);
#endif
#ifndef OV_SELF_021986F4
extern void BossDarkFalz_ReleaseAllSubObjs(void *);
#endif
#ifndef OV_SELF_02198718
extern int BossDarkFalz_HasActiveOrbitOrb(void *);
#endif
#ifndef OV_SELF_0219874C
extern int BossDarkFalz_HasActiveCrystal(void *);
#endif
#ifndef OV_SELF_02198780
extern void BossDarkFalz_SendOrbCapturePacket(void *, int);
#endif
#ifndef OV_SELF_021987C4
extern void BossDarkFalz_TurnTowardDir(void *, const void *);
#endif
#ifndef OV_SELF_02198814
extern void BossDarkFalz_TurnAndMoveTowardDir(void *, const void *);
#endif
#ifndef OV_SELF_021988F8
extern int BossDarkFalz_HasAudioTriggerFlag(void *);
#endif
#ifndef OV_SELF_02198920
extern void BossDarkFalz_GetForwardOffsetPos(void *, void *);
#endif
#ifndef OV_SELF_02198954
extern int BossDarkFalz_IsAirborne(void *);
#endif
#ifndef OV_SELF_02198968
extern int BossDarkFalz_IsOrbScatterCommand(void *);
#endif
#ifndef OV_SELF_02198990
extern void *BossDarkFalz_CopyActionCmd(void *, const void *);
#endif
#ifndef OV_SELF_021989B4
extern int BossDarkFalz_IsOrbSpinFastCommand(void *);
#endif
#ifndef OV_SELF_021989DC
extern void BossDarkFalz_FadeOutShadowAuras(void *);
#endif
#ifndef OV_SELF_02198A1C
extern int BossDarkFalz_HasActiveShadowAura(void *);
#endif
#ifndef OV_SELF_02198A50
extern void *BossDarkFalz_ResetOrbitPhaseAngle(void *);
#endif
#ifndef OV_SELF_02198A5C
extern void BossDarkFalz_GetPartHitScale(void *, int, unsigned int *);
#endif
#ifndef OV_SELF_02198A80
extern void BossDarkFalz_SetOrbsActive(void *, unsigned int);
#endif
#ifndef OV_SELF_02198B10
extern void BossDarkFalz_BroadcastActionCmd(const void *, const void *);
#endif
#ifndef OV_SELF_02198B84
extern void BossDarkFalz_NetMsgInitHeader(void *);
#endif
#ifndef OV_SELF_02198B94
extern void *BossDarkFalz_NetMsgSetKindAndSize(void *, unsigned char, int);
#endif
#ifndef OV_SELF_02198BAC
extern void BossDarkFalz_SendSubEventPacket(const void *, const void *);
#endif
#ifndef OV_SELF_02198C00
extern int BossDarkFalz_ResetSubEventCmd(void *);
#endif
#ifndef OV_SELF_02198C18
extern void BossDarkFalz_ApplyLocalActionPacket(void *, void *);
#endif
#ifndef OV_SELF_02198C34
extern int BossDarkFalz_IsOnlineHost(void);
#endif
#ifndef OV_SELF_02198C5C
extern void *BossDarkFalz_SubObjBaseCtor(void *);
#endif
#ifndef OV_SELF_02198C94
extern void *BossDarkFalz_ResolveWarpablePlayer(void *, int);
#endif
#ifndef OV_SELF_02198CE4
extern void *BossDarkFalz_MeteorCtor(void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_02198F70
extern void *BossDarkFalz_BurstFxCtor(void *, const void *);
#endif
#ifndef OV_SELF_02199018
extern void *BossDarkFalz_GroundPillarCtor(void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_021992F4
extern void *BossDarkFalz_BeamDescInit(void *);
#endif
#ifndef OV_SELF_0219933C
extern void *BossDarkFalz_BeamCtor(void *, const void *);
#endif
#ifndef OV_SELF_02199378
extern void *BossDarkFalz_BeamDescCopy(void *, const void *);
#endif
#ifndef OV_SELF_021997B8
extern void *BossDarkFalz_ChargeOrbCtor(void *, unsigned int, unsigned int);
#endif
#ifndef OV_SELF_021999C4
extern void *BossDarkFalz_OrbitOrbCtor(void *, void *, unsigned short, int);
#endif
#ifndef OV_SELF_02199D20
extern void BossDarkFalz_OrbitOrbStepMotion(void *, void *);
#endif
#ifndef OV_SELF_0219A2F0
extern void BossDarkFalz_OrbitOrbUpdateHitAndMap(void *, void *);
#endif
#ifndef OV_SELF_0219A504
extern int BossDarkFalz_OrbitOrbReflectDir(void *, void *, const void *, const void *);
#endif
#ifndef OV_SELF_0219A59C
extern int BossDarkFalz_OrbitOrbPlayBounceSfx(void *, void *);
#endif
#ifndef OV_SELF_0219A5C8
extern void *BossDarkFalz_ShadowAuraCtor(void *, const void *, int);
#endif
#ifndef OV_SELF_0219A778
extern void *BossDarkFalz_TrailFxCtor(void *, const void *);
#endif
#ifndef OV_SELF_0219A81C
extern void *BossDarkFalz_CrystalCtor(void *, void *, unsigned int, int);
#endif
#ifndef OV_SELF_0219ABC4
extern void *BossDarkFalz_ActionCmdInit(void *);
#endif
#ifndef OV_SELF_0219ABDC
extern int BossDarkFalz_ActionCmdClear(void *);
#endif
#ifndef OV_SELF_0219ABF4
extern void *BossDarkFalz_ActionCmdInitWithVariant(void *);
#endif
#ifndef OV_SELF_0219AC10
extern void *BossDarkFalz_IdleStateCtor(void *);
#endif
#ifndef OV_SELF_0219AC28
extern void *BossDarkFalz_StateBaseCtor(void *);
#endif
#ifndef OV_SELF_0219AC38
extern void *BossDarkFalz_AiCtor(void *);
#endif
#ifndef OV_SELF_0219AD80
extern void *BossDarkFalz_SpawnStateCtor(void *);
#endif
#ifndef OV_SELF_0219AD94
extern void *BossDarkFalz_CrystalSummonStateCtor(void *);
#endif
#ifndef OV_SELF_0219ADA8
extern void *BossDarkFalz_CrystalLaserStateCtor(void *);
#endif
#ifndef OV_SELF_0219ADBC
extern void *BossDarkFalz_NullStateCtor(void *);
#endif
#ifndef OV_SELF_0219ADD0
extern void *BossDarkFalz_FlinchStateCtor(void *);
#endif
#ifndef OV_SELF_0219ADE4
extern void *BossDarkFalz_DeathStateCtor(void *);
#endif
#ifndef OV_SELF_0219ADF8
extern void *BossDarkFalz_OrbMeteorStateCtor(void *);
#endif
#ifndef OV_SELF_0219AE0C
extern void *BossDarkFalz_AltShiftStateCtor(void *);
#endif
#ifndef OV_SELF_0219AE20
extern void *BossDarkFalz_AerialSwoopStateCtor(void *);
#endif
#ifndef OV_SELF_0219AE34
extern void *BossDarkFalz_MegaBeamStateCtor(void *);
#endif
#ifndef OV_SELF_0219AE48
extern void *BossDarkFalz_GroundPillarStateCtor(void *);
#endif
#ifndef OV_SELF_0219AE5C
extern void *BossDarkFalz_PursueStateCtor(void *);
#endif
#ifndef OV_SELF_0219B078
extern void BossDarkFalz_AiReceiveCmd(void *, void *);
#endif
#ifndef OV_SELF_0219B094
extern void *BossDarkFalz_AiCopyCmd(void *, const void *);
#endif
#ifndef OV_SELF_0219B290
extern int BossDarkFalz_AiIsBusy(void *);
#endif
#ifndef OV_SELF_0219B2C0
extern void BossDarkFalz_AiDispatchCmd(void *);
#endif
#ifndef OV_SELF_0219B3F4
extern void BossDarkFalz_AiSelectNextAction(void *);
#endif
#ifndef OV_SELF_0219B584
extern int BossDarkFalz_AiShouldAscend(void *);
#endif
#ifndef OV_SELF_0219B5B8
extern int BossDarkFalz_AiShouldDescend(void *);
#endif
#ifndef OV_SELF_0219B5DC
extern int BossDarkFalz_AiShouldUseCrystals(void *);
#endif
#ifndef OV_SELF_0219B60C
extern int BossDarkFalz_AiShouldFireMegaBeam(void *);
#endif
#ifndef OV_SELF_0219B650
extern int BossDarkFalz_AiShouldCastOrbMeteor(void *);
#endif
#ifndef OV_SELF_0219B6A4
extern int BossDarkFalz_AiShouldCastPillar(void *);
#endif
#ifndef OV_SELF_0219B6D8
extern int BossDarkFalz_AiShouldIdleTaunt(void *);
#endif
#ifndef OV_SELF_0219B6FC
extern int BossDarkFalz_AiHasPlayerInFrontCone(void *, const int *);
#endif
#ifndef OV_SELF_0219B9C4
extern void BossDarkFalz_CrystalSummonSpawnEven(void *);
#endif
#ifndef OV_SELF_0219BA30
extern void BossDarkFalz_CrystalSummonSpawnOdd(void *);
#endif
#ifndef OV_SELF_0219BBE4
extern void BossDarkFalz_CrystalLaserSpawnCharge(void *);
#endif
#ifndef OV_SELF_0219BC10
extern void BossDarkFalz_CrystalLaserFireBeam(void *);
#endif
#ifndef OV_SELF_0219BD78
extern void BossDarkFalz_CrystalLaserTriggerPairs(void *);
#endif
#ifndef OV_SELF_0219C094
extern void BossDarkFalz_OrbMeteorSpawnMeteors(void *);
#endif
#ifndef OV_SELF_0219C158
extern void BossDarkFalz_OrbMeteorSpawnBurstFx(void *);
#endif
#ifndef OV_SELF_0219C1CC
extern void BossDarkFalz_OrbMeteorSpawnOrbs(void *);
#endif
#ifndef OV_SELF_0219C99C
extern void BossDarkFalz_MegaBeamSpawnCharge(void *);
#endif
#ifndef OV_SELF_0219C9CC
extern void BossDarkFalz_MegaBeamFireLaser(void *);
#endif
#ifndef OV_SELF_0219CBBC
extern void BossDarkFalz_GroundPillarSpawnVolley(void *);
#endif

#ifdef __cplusplus
}

/* ---- C++ virtual interface wrappers (for C++ twins in ov019) ---- */
class BossDarkFalzCamSlot {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual void onCameraShake(int, int);
};

struct BossDarkFalzCamMgr {
    int pad[16];
    BossDarkFalzCamSlot *slots[9];
    int active_idx;
};

struct BossDarkFalzDeathCamCtrl {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(int); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(int); virtual void v22(int); virtual void v23(void *);
    virtual void v24(int);
};

struct BossDarkFalzSubObjAttachIf {
    virtual void v0();
    virtual void v1();
    virtual void attach(void *);
    unsigned int handle;
};

class BossDarkFalzSubObjDeleteIf {
public:
    int handle;
    virtual ~BossDarkFalzSubObjDeleteIf();
    virtual void v2();
    virtual void v3();
    virtual void onRemove(void *);
};

struct BossDarkFalzOrbUpdateIf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void updateState(void *);
};

struct BossDarkFalzCrystalTriggerIf {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void triggerFire(void *, int);
};

struct BossDarkFalzPlayerIf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void resetWarp(); virtual void onOrbRelease();
    unsigned int pad[147];
    unsigned int status_flags;
};

struct BossDarkFalzUnionVec {
    union {
        struct {
            int x;
            int y;
            int z;
        };
        int w[3];
    };
};

class BossDarkFalzPacketTarget {};
typedef void (BossDarkFalzPacketTarget::*BossDarkFalzPacketHandler)(const signed char *);
extern "C" BossDarkFalzPacketHandler g_BossDarkFalz_PacketHandlerTable[];
#ifdef OV019_CUSTOM_CAMERA_MGR
extern "C" BossDarkFalzCamMgr *g_BossDarkFalz_CameraMgr;
#endif
#ifdef OV019_CUSTOM_LOCAL_PLAYER
extern "C" BossDarkFalzPlayerIf *g_BossDarkFalz_LocalPlayer;
#endif
#endif

#endif /* PSZ_OV019_H */
