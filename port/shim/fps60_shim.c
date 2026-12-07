/* Clean-room 60 FPS 3D Interpolation Engine for Phantasy Star Zero native port.
 *
 * PSZ runs game logic at a fixed 30 Hz (2 VBlanks per tick via FUN_0200d024(2)).
 * Rather than speeding up physics/timers/combat/netplay, when 60 FPS mode is active
 * we keep game logic at authentic 30.0 Hz (1.0x speed) and synthesize the exact
 * midpoint 3D frame (t = 0.5) on VBlank 1 by interpolating:
 *   - Active 3D camera (eye, target, up -> recomputes NNS_G3dGlb camera matrix)
 *   - Every active 3D ModelObject (vtable DAT_020f8e08) in the 13 scene buckets:
 *       world position (+0x6c), scale (+0x78), 3x3 rotation matrix (+0x90),
 *       and all attached NSBCA/NSBTA/NSBMA animation frames (+0xcc[0..4])
 * and rendering the true interpolated 3D geometry via FUN_020343fc() + GX_SwapBuffers,
 * then immediately restoring exact state[N] before returning to game code.
 *
 * Result: chronological 0.0 -> 0.5 -> 1.0 -> 1.5 -> 2.0 60.0 FPS 3D motion at
 * 100% authentic 1.0x speed, with automatic teleport/scene-cut snap guards.
 */
#include "port_host_api.h"

extern int  FUN_0200d16c(void);
extern int  FUN_0200d418(int);
extern int  FUN_0200d3f8(int);
extern void FUN_02068450(void);
extern void FUN_020343fc(void);
extern void FUN_02034600(void *cam);
extern void psz_inline_shop_render_3d(u8 *scene, int is_midpoint);

extern int   D_02101dd4[];
extern void *DAT_02108c74[];
extern u8    DAT_020f8e08[]; /* ModelObject (FUN_02041d80 / FUN_02041f0c) vtable */

static int g_fps60_in_midpoint = 0;

/* Override 0x020343fc (single 3D render entry point for both 30Hz and 60Hz frames):
 * routes through psz_inline_shop_render_3d() for seamless in-game 3D shop camera
 * glide and player invisibility while keeping normal gameplay zero-overhead. */
void FUN_020343fc(void) {
    u8 *s = (u8 *)DAT_02108c74[4];
    if (s) psz_inline_shop_render_3d(s, g_fps60_in_midpoint);
}

#define FPS60_MAX_OBJS     256
#define FPS60_POS_CUT_FX   (8 * 4096)   /* > 8.0 world units = teleport/cut -> snap */
#define FPS60_CAM_CUT_FX   (12 * 4096)  /* > 12.0 world units = camera cut -> snap */
#define FPS60_ANM_CUT_FX   (4 * 4096)   /* > 4.0 anim frames = anim switch -> snap */

typedef struct {
    u8 *obj;
    s32 pos[3];
    s32 scale[3];
    s32 rot[9];
    s32 *anm_ptr[5];
    s32 anm_frame[5];
} ObjSnap;

typedef struct {
    int  valid;
    u8  *scene;
    u8  *cam;
    s32  cam_eye[3];
    s32  cam_target[3];
    s32  cam_up[3];
    int  count;
    ObjSnap objs[FPS60_MAX_OBJS];
} SceneSnap;

static SceneSnap g_prev_snap;
static SceneSnap g_curr_snap;

static inline s32 iabs32(s32 x) { return x < 0 ? -x : x; }

static inline s32 lerp_half(s32 a, s32 b) {
    return (s32)(((s64)a + (s64)b) >> 1);
}

static u32 isqrt32(u64 x) {
    u64 res = 0;
    u64 bit = 1ULL << 62;
    while (bit > x) bit >>= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return (u32)res;
}

static void capture_scene(SceneSnap *dst) {
    dst->valid = 0;
    dst->scene = (u8 *)0;
    dst->cam   = (u8 *)0;
    dst->count = 0;

    u8 *s = (u8 *)DAT_02108c74[4];
    if (!s || !(*(u32 *)(s + 36) & 1u)) return;

    u32 cam_idx = *(u32 *)(s + 100);
    if (cam_idx >= 9u) return;
    u8 *cam = ((u8 **)(s + 64))[cam_idx];
    if (!cam) return;

    dst->valid = 1;
    dst->scene = s;
    dst->cam   = cam;
    dst->cam_eye[0]    = *(s32 *)(cam + 24);
    dst->cam_eye[1]    = *(s32 *)(cam + 28);
    dst->cam_eye[2]    = *(s32 *)(cam + 32);
    dst->cam_target[0] = *(s32 *)(cam + 36);
    dst->cam_target[1] = *(s32 *)(cam + 40);
    dst->cam_target[2] = *(s32 *)(cam + 44);
    dst->cam_up[0]     = *(s32 *)(cam + 48);
    dst->cam_up[1]     = *(s32 *)(cam + 52);
    dst->cam_up[2]     = *(s32 *)(cam + 56);

    int b;
    for (b = 0; b < 13 && dst->count < FPS60_MAX_OBJS; b++) {
        u8 *p = *(u8 **)(s + 128 + b * 4);
        int guard = 0;
        while (p && dst->count < FPS60_MAX_OBJS && guard++ < 256) {
            if (*(void **)p == (void *)DAT_020f8e08) {
                ObjSnap *os = &dst->objs[dst->count++];
                int k;
                os->obj      = p;
                os->pos[0]   = *(s32 *)(p + 108);
                os->pos[1]   = *(s32 *)(p + 112);
                os->pos[2]   = *(s32 *)(p + 116);
                os->scale[0] = *(s32 *)(p + 120);
                os->scale[1] = *(s32 *)(p + 124);
                os->scale[2] = *(s32 *)(p + 128);
                for (k = 0; k < 9; k++) os->rot[k] = *(s32 *)(p + 144 + k * 4);
                for (k = 0; k < 5; k++) {
                    u8 *slot = *(u8 **)(p + 204 + k * 4);
                    s32 *fp = slot ? *(s32 **)(slot + 0x14) : (s32 *)0;
                    os->anm_ptr[k]   = fp;
                    os->anm_frame[k] = fp ? *fp : 0;
                }
            }
            p = *(u8 **)(p + 12);
        }
    }
}

static const ObjSnap *find_prev_obj(const SceneSnap *prev, u8 *obj) {
    int i;
    for (i = 0; i < prev->count; i++) {
        if (prev->objs[i].obj == obj) return &prev->objs[i];
    }
    return (const ObjSnap *)0;
}

static void apply_midpoint(const SceneSnap *prev, const SceneSnap *curr) {
    int i, k;
    /* 1. Interpolate camera unless it jumped (scene cut / camera swap) */
    if (prev->cam == curr->cam) {
        s32 max_d = 0;
        for (i = 0; i < 3; i++) {
            s32 de = iabs32(curr->cam_eye[i] - prev->cam_eye[i]);
            s32 dt = iabs32(curr->cam_target[i] - prev->cam_target[i]);
            if (de > max_d) max_d = de;
            if (dt > max_d) max_d = dt;
        }
        if (max_d < FPS60_CAM_CUT_FX) {
            u8 *cam = curr->cam;
            for (i = 0; i < 3; i++) {
                *(s32 *)(cam + 24 + i * 4) = lerp_half(prev->cam_eye[i], curr->cam_eye[i]);
                *(s32 *)(cam + 36 + i * 4) = lerp_half(prev->cam_target[i], curr->cam_target[i]);
                *(s32 *)(cam + 48 + i * 4) = lerp_half(prev->cam_up[i], curr->cam_up[i]);
            }
            FUN_02034600(cam);
        }
    }

    /* 2. Interpolate every matched 3D model object */
    for (i = 0; i < curr->count; i++) {
        const ObjSnap *cs = &curr->objs[i];
        const ObjSnap *ps = find_prev_obj(prev, cs->obj);
        if (!ps) continue;

        u8 *p = cs->obj;
        s32 dpos = iabs32(cs->pos[0] - ps->pos[0])
                 + iabs32(cs->pos[1] - ps->pos[1])
                 + iabs32(cs->pos[2] - ps->pos[2]);
        if (dpos < FPS60_POS_CUT_FX) {
            *(s32 *)(p + 108) = lerp_half(ps->pos[0], cs->pos[0]);
            *(s32 *)(p + 112) = lerp_half(ps->pos[1], cs->pos[1]);
            *(s32 *)(p + 116) = lerp_half(ps->pos[2], cs->pos[2]);
        }

        *(s32 *)(p + 120) = lerp_half(ps->scale[0], cs->scale[0]);
        *(s32 *)(p + 124) = lerp_half(ps->scale[1], cs->scale[1]);
        *(s32 *)(p + 128) = lerp_half(ps->scale[2], cs->scale[2]);

        /* Interpolate 3x3 rotation matrix rows and re-normalize each row (fx32 len=4096) */
        {
            s64 dot = (s64)ps->rot[0] * cs->rot[0] + (s64)ps->rot[1] * cs->rot[1] + (s64)ps->rot[2] * cs->rot[2];
            if (dot > (s64)2048 * 4096) {
                int r;
                for (r = 0; r < 3; r++) {
                    s32 m0 = lerp_half(ps->rot[r * 3 + 0], cs->rot[r * 3 + 0]);
                    s32 m1 = lerp_half(ps->rot[r * 3 + 1], cs->rot[r * 3 + 1]);
                    s32 m2 = lerp_half(ps->rot[r * 3 + 2], cs->rot[r * 3 + 2]);
                    u64 len2 = (u64)((s64)m0 * m0 + (s64)m1 * m1 + (s64)m2 * m2);
                    u32 len = isqrt32(len2);
                    if (len > 1024u) {
                        *(s32 *)(p + 144 + (r * 3 + 0) * 4) = (s32)(((s64)m0 * 4096) / (s64)len);
                        *(s32 *)(p + 144 + (r * 3 + 1) * 4) = (s32)(((s64)m1 * 4096) / (s64)len);
                        *(s32 *)(p + 144 + (r * 3 + 2) * 4) = (s32)(((s64)m2 * 4096) / (s64)len);
                    }
                }
            }
        }

        /* Interpolate attached NSBCA/NSBTA/NSBMA animation frames */
        for (k = 0; k < 5; k++) {
            if (cs->anm_ptr[k] && cs->anm_ptr[k] == ps->anm_ptr[k]) {
                s32 df = cs->anm_frame[k] - ps->anm_frame[k];
                if (df > 0 && df < FPS60_ANM_CUT_FX) {
                    *cs->anm_ptr[k] = lerp_half(ps->anm_frame[k], cs->anm_frame[k]);
                }
            }
        }
    }
}

static void restore_curr(const SceneSnap *curr) {
    int i, k;
    u8 *cam = curr->cam;
    for (i = 0; i < 3; i++) {
        *(s32 *)(cam + 24 + i * 4) = curr->cam_eye[i];
        *(s32 *)(cam + 36 + i * 4) = curr->cam_target[i];
        *(s32 *)(cam + 48 + i * 4) = curr->cam_up[i];
    }
    FUN_02034600(cam);

    for (i = 0; i < curr->count; i++) {
        const ObjSnap *cs = &curr->objs[i];
        u8 *p = cs->obj;
        *(s32 *)(p + 108) = cs->pos[0];
        *(s32 *)(p + 112) = cs->pos[1];
        *(s32 *)(p + 116) = cs->pos[2];
        *(s32 *)(p + 120) = cs->scale[0];
        *(s32 *)(p + 124) = cs->scale[1];
        *(s32 *)(p + 128) = cs->scale[2];
        for (k = 0; k < 9; k++) *(s32 *)(p + 144 + k * 4) = cs->rot[k];
        for (k = 0; k < 5; k++) {
            if (cs->anm_ptr[k]) *cs->anm_ptr[k] = cs->anm_frame[k];
        }
    }
}

/* Override FUN_0200d024 (App_WaitFrameVBlanks, called with a0 = 2 in App_TickFrame) */
void FUN_0200d024(int a0) {
    int gsm_addr = FUN_0200d16c();
    if (FUN_0200d418(gsm_addr)) {
        g_prev_snap.valid = 0;
        return;
    }

    /* Only run 60 FPS midpoint 3D interpolation in GameState 1 (ov004 City/Field/Boss/Tower),
     * where all 3D geometry is rendered via FUN_020343fc() AFTER FUN_0200d024(2).
     * Other GameStates (ov000 Title clouds, ov011 CharCreate 3D portraits, ov017 VN events,
     * ov006 Ending) submit custom GXFIFO geometry during Update() BEFORE FUN_0200d024(2),
     * so firing an extra FUN_020343fc() + SWAP_BUFFERS mid-frame wipes or flickers them! */
    int cur_gs = gsm_addr ? *(s32 *)((u8 *)(unsigned long)gsm_addr + 12) : -1;
    if (a0 != 2 || psz_host_fps_mode() != 60u || cur_gs != 1) {
        g_prev_snap.valid = 0;
        do {
            FUN_02068450();
        } while (a0 > D_02101dd4[1]);
        D_02101dd4[1] = 0;
        return;
    }

    /* VBlank 0: presents state[N-1] (drawn at the end of the previous logic tick) */
    FUN_02068450();

    /* Synthesize and render midpoint frame state[N-0.5] into GX draw buffer */
    capture_scene(&g_curr_snap);
    if (g_curr_snap.valid && g_prev_snap.valid && g_curr_snap.scene == g_prev_snap.scene) {
        apply_midpoint(&g_prev_snap, &g_curr_snap);
        g_fps60_in_midpoint = 1;
        FUN_020343fc();
        g_fps60_in_midpoint = 0;
        if (FUN_0200d3f8(FUN_0200d16c()) == 1) {
            *(volatile int *)0x04000540 = 1;
        } else {
            *(volatile int *)0x04000540 = 3;
        }
        restore_curr(&g_curr_snap);
    }
    g_prev_snap = g_curr_snap;

    /* VBlank 1: presents interpolated midpoint state[N-0.5] exactly 16.67ms later! */
    while (a0 > D_02101dd4[1]) {
        FUN_02068450();
    }
    D_02101dd4[1] = 0;
}
